/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* gpu_sdl.c - the picture on the screen by the graphics card, through SDL's GPU library: Vulkan or
 * Direct3D 12. The card draws the game's strips in a picture of its own, by the same rules as raster.c,
 * and takes it to the size of the window with the filter of the options. A frame with something written
 * over it (the menu, the board's test) comes drawn, in gfx_screen, and it only shows it. */
#define SDL_MAIN_HANDLED
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <stdio.h>
#include <string.h>
#include "gfx.h"
#include "gpu.h"
#include "options.h"
#include "over.h"
#include "united.h"
#include "shaders.h"

static SDL_GPUDevice *dev;
static SDL_Window *win;
static SDL_GPUGraphicsPipeline *pipe;
static SDL_GPUTexture *picture;
static SDL_GPUTransferBuffer *way;      /* the picture's way to the card */
static SDL_GPUSampler *samplers[2];     /* the nearest dot, and smooth */

/* ---- the game ---- */
typedef struct { float x, y, z, u, v; Uint32 col, off, flags; float edges[4]; } CARD_VTX;
typedef struct CARD_TEX {
    struct CARD_TEX *next, **self;
    TEX *of;
    SDL_GPUTexture *t;
    int index;                          /* it has numbers of colours, a byte each */
} CARD_TEX;
static CARD_TEX *textures;
static SDL_GPUTexture *scene, *zbuffer, *palette, *blank;
static SDL_GPUShader *game_vs, *game_fs;
static SDL_GPUGraphicsPipeline *mixes[2][11][11];       /* opaque or not, and Ninja's two factors */
static SDL_GPUBuffer *corners;
static SDL_GPUTransferBuffer *load;     /* the frame's vertices, palette and new textures */
static SDL_GPUTexture *layers[OVERS];
static SDL_GPUTransferBuffer *layer_way[OVERS];        /* how each goes to the card */
static int layer_size[OVERS][2];
static int scene_times;                 /* its size: times 640 x 480 */
static Uint32 corners_size, load_size;
static SDL_GPUTextureFormat zformat;

#ifdef _WIN32
#include <windows.h>
/* Direct3D takes the shaders already compiled, and the compiler comes with Windows (8.1 and later) */
typedef struct COMPILED {
    struct {
        HRESULT (WINAPI *QueryInterface)(struct COMPILED *, const void *, void **);
        ULONG (WINAPI *AddRef)(struct COMPILED *);
        ULONG (WINAPI *Release)(struct COMPILED *);
        void *(WINAPI *data)(struct COMPILED *);
        SIZE_T (WINAPI *size)(struct COMPILED *);
    } *f;
} COMPILED;
typedef HRESULT (WINAPI *COMPILE)(const void *, SIZE_T, const char *, const void *, void *, const char *, const char *,
                                  UINT, UINT, COMPILED **, COMPILED **);

static COMPILED *hlsl(const char *text, const char *entry, const char *target)
{
    static COMPILE compile;
    COMPILED *code = 0, *wrong = 0;
    HMODULE m;

    if (!compile && (m = LoadLibraryA("d3dcompiler_47.dll"))) compile = (COMPILE)(void *)GetProcAddress(m, "D3DCompile");
    if (!compile) return 0;
    if (compile(text, strlen(text), entry, 0, 0, entry, target, 1 << 15, 0, &code, &wrong) < 0) {
        fprintf(stderr, "shader %s: %s\n", entry, wrong ? (char *)wrong->f->data(wrong) : "?");
        code = 0;
    }
    if (wrong) wrong->f->Release(wrong);
    return code;
}
#endif

static SDL_GPUShader *shader(int game, int fragment)
{
    SDL_GPUShaderCreateInfo i;
    SDL_GPUShader *s = 0;

    SDL_zero(i);
    i.stage = fragment ? SDL_GPU_SHADERSTAGE_FRAGMENT : SDL_GPU_SHADERSTAGE_VERTEX;
    i.num_samplers = fragment ? 1 + game : 0;
    i.num_uniform_buffers = fragment && !game;
    if (SDL_GetGPUShaderFormats(dev) & SDL_GPU_SHADERFORMAT_SPIRV) {
        i.format = SDL_GPU_SHADERFORMAT_SPIRV;
        i.entrypoint = "main";
        i.code = (const Uint8 *)(game ? fragment ? game_frag : game_vert : fragment ? show_frag : show_vert);
        i.code_size = game ? fragment ? sizeof game_frag : sizeof game_vert : fragment ? sizeof show_frag : sizeof show_vert;
        s = SDL_CreateGPUShader(dev, &i);
    }
#ifdef _WIN32
    else {
        const char *text = game ? game_hlsl : show_hlsl;
        COMPILED *b = fragment ? hlsl(text, "ps", "ps_5_1") : hlsl(text, "vs", "vs_5_1");
        if (!b) return 0;
        i.format = SDL_GPU_SHADERFORMAT_DXBC;
        i.entrypoint = fragment ? "ps" : "vs";
        i.code = b->f->data(b);
        i.code_size = b->f->size(b);
        s = SDL_CreateGPUShader(dev, &i);
        b->f->Release(b);
    }
#endif
    return s;
}

static SDL_GPUTexture *texture(SDL_GPUTextureFormat f, SDL_GPUTextureUsageFlags use, int w, int h)
{
    SDL_GPUTextureCreateInfo t;

    SDL_zero(t);
    t.format = f; t.usage = use;
    t.width = w; t.height = h; t.layer_count_or_depth = 1; t.num_levels = 1;
    return SDL_CreateGPUTexture(dev, &t);
}

static int make_scene(int times)
{
    if (times == scene_times) return 1;
    if (scene) SDL_ReleaseGPUTexture(dev, scene);
    if (zbuffer) SDL_ReleaseGPUTexture(dev, zbuffer);
    scene = texture(SDL_GPU_TEXTUREFORMAT_B8G8R8A8_UNORM, SDL_GPU_TEXTUREUSAGE_COLOR_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER, 640 * times, 480 * times);
    zbuffer = texture(zformat, SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET, 640 * times, 480 * times);
    scene_times = times;
    return scene && zbuffer;
}

static int make_game(void)
{
    zformat = SDL_GPU_TEXTUREFORMAT_D32_FLOAT;
    if (!SDL_GPUTextureSupportsFormat(dev, zformat, SDL_GPU_TEXTURETYPE_2D, SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET))
        zformat = SDL_GPU_TEXTUREFORMAT_D24_UNORM;
    palette = texture(SDL_GPU_TEXTUREFORMAT_B8G8R8A8_UNORM, SDL_GPU_TEXTUREUSAGE_SAMPLER, 1024, 1);
    blank = texture(SDL_GPU_TEXTUREFORMAT_B8G8R8A8_UNORM, SDL_GPU_TEXTUREUSAGE_SAMPLER, 8, 8);
    game_vs = shader(1, 0);
    game_fs = shader(1, 1);
    return make_scene(1) && palette && blank && game_vs && game_fs;
}

/* Ninja's numbers for a factor. The alpha's cannot be one of the colour's: they are the same there */
static SDL_GPUBlendFactor factor(int mode, int alpha)
{
    switch (mode) {
    case 2: return SDL_GPU_BLENDFACTOR_DST_ALPHA;
    case 3: return alpha ? SDL_GPU_BLENDFACTOR_DST_ALPHA : SDL_GPU_BLENDFACTOR_DST_COLOR;
    case 4: return SDL_GPU_BLENDFACTOR_ONE_MINUS_DST_ALPHA;
    case 5: return alpha ? SDL_GPU_BLENDFACTOR_ONE_MINUS_DST_ALPHA : SDL_GPU_BLENDFACTOR_ONE_MINUS_DST_COLOR;
    case 6: return SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_ALPHA;
    case 7: return alpha ? SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_ALPHA : SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_COLOR;
    case 8: return SDL_GPU_BLENDFACTOR_SRC_ALPHA;
    case 9: return alpha ? SDL_GPU_BLENDFACTOR_SRC_ALPHA : SDL_GPU_BLENDFACTOR_SRC_COLOR;
    case 10: return SDL_GPU_BLENDFACTOR_ONE;
    default: return SDL_GPU_BLENDFACTOR_ZERO;
    }
}

static SDL_GPUGraphicsPipeline *mix_of(const STRIP *s)
{
    int a = s->trans && s->src > 0 && s->src < 11 ? s->src : 0, b = s->trans && s->dst > 0 && s->dst < 11 ? s->dst : 0;
    SDL_GPUGraphicsPipeline **p = &mixes[s->trans != 0][a][b];
    SDL_GPUGraphicsPipelineCreateInfo i;
    SDL_GPUColorTargetDescription target;
    SDL_GPUVertexBufferDescription buffer;
    SDL_GPUVertexAttribute at[6];
    int k;

    if (*p) return *p;
    SDL_zero(i); SDL_zero(target); SDL_zero(buffer); SDL_zeroa(at);
    buffer.pitch = sizeof(CARD_VTX);
    for (k = 0; k < 6; k++) at[k].location = k;
    at[0].format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3; at[0].offset = 0;
    at[1].format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT2; at[1].offset = 12;
    at[2].format = SDL_GPU_VERTEXELEMENTFORMAT_UBYTE4_NORM; at[2].offset = 20;
    at[3].format = SDL_GPU_VERTEXELEMENTFORMAT_UBYTE4_NORM; at[3].offset = 24;
    at[4].format = SDL_GPU_VERTEXELEMENTFORMAT_UINT; at[4].offset = 28;
    at[5].format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT4; at[5].offset = 32;
    i.vertex_shader = game_vs;
    i.fragment_shader = game_fs;
    i.vertex_input_state.vertex_buffer_descriptions = &buffer;
    i.vertex_input_state.num_vertex_buffers = 1;
    i.vertex_input_state.vertex_attributes = at;
    i.vertex_input_state.num_vertex_attributes = 6;
    i.primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
    i.rasterizer_state.enable_depth_clip = true;
    i.depth_stencil_state.enable_depth_test = true;
    i.depth_stencil_state.enable_depth_write = !s->trans;
    i.depth_stencil_state.compare_op = SDL_GPU_COMPAREOP_GREATER_OR_EQUAL;
    target.format = SDL_GPU_TEXTUREFORMAT_B8G8R8A8_UNORM;
    if (s->trans) {
        target.blend_state.enable_blend = true;
        target.blend_state.src_color_blendfactor = factor(a, 0);
        target.blend_state.dst_color_blendfactor = factor(b, 0);
        target.blend_state.src_alpha_blendfactor = factor(a, 1);
        target.blend_state.dst_alpha_blendfactor = factor(b, 1);
        target.blend_state.color_blend_op = target.blend_state.alpha_blend_op = SDL_GPU_BLENDOP_ADD;
    }
    i.target_info.num_color_targets = 1;
    i.target_info.color_target_descriptions = &target;
    i.target_info.has_depth_stencil_target = true;
    i.target_info.depth_stencil_format = zformat;
    return *p = SDL_CreateGPUGraphicsPipeline(dev, &i);
}

/* those that the fights have: the card's driver makes each one the first time, and that can take longer than a frame */
static void mixes_early(void)
{
    static const signed char used[][3] = { { 0, 0, 0 }, { 1, 8, 6 }, { 1, 8, 10 }, { 1, 10, 10 } };
    unsigned i;
    for (i = 0; i < sizeof used / sizeof *used; i++) {
        STRIP s = { 0 };
        s.trans = used[i][0]; s.src = used[i][1]; s.dst = used[i][2];
        mix_of(&s);
    }
}

static void let_go(CARD_TEX *c)
{
    if (c->t) SDL_ReleaseGPUTexture(dev, c->t);
    if (c->next) c->next->self = c->self;
    *c->self = c->next;
    c->of->card = 0;
    SDL_free(c);
}

static void sdl_forget(TEX *t) { if (t->card) let_go(t->card); }

static int indexed(const TEX *t) { int k = t->type >> 8 & 0xFF; return k >= 5 && k <= 8; }

static CARD_TEX *card_of(TEX *t)
{
    CARD_TEX *c = t->card;

    if (c) return c;
    if (!(c = SDL_calloc(1, sizeof *c))) return 0;
    c->index = indexed(t);
    c->t = texture(c->index ? SDL_GPU_TEXTUREFORMAT_R8_UNORM : SDL_GPU_TEXTUREFORMAT_B8G8R8A8_UNORM, SDL_GPU_TEXTUREUSAGE_SAMPLER, t->w, t->h);
    c->of = t;
    c->self = &textures;
    if ((c->next = textures)) c->next->self = &c->next;
    textures = c;
    t->card = c;
    t->fresh = 1; t->sent = 0;
    return c;
}

static Uint32 round_up(Uint32 n) { return (n + 511) & ~511; }

/* the last frame, in scene. 0: it could not be */
static int draw_game(SDL_GPUCommandBuffer *c, int times)
{
    Uint32 n = 0, need, at, size;
    TEX *soon;
    int hurry, some_rows = 0;
    SDL_GPUCopyPass *copy;
    SDL_GPURenderPass *pass;
    SDL_GPUColorTargetInfo colour;
    SDL_GPUDepthStencilTargetInfo z;
    SDL_GPUTextureTransferInfo from;
    SDL_GPUTextureRegion to;
    SDL_GPUTransferBufferLocation vfrom;
    SDL_GPUBufferRegion vto;
    SDL_GPUBufferBinding vb;
    CARD_VTX *v;
    Uint8 *p;
    int i, k;

    if (!make_scene(times)) return 0;
    gfx_hd(times);
    for (i = 0; i < gfx_sorted_n; i++) {
        STRIP *s = gfx_sorted[i];
        if (s->n > 2) n += (s->n - 2) * 3;
    }
    size = n * sizeof *v;
    need = round_up(size) + round_up(sizeof gfx_colours);
    for (i = 0; i < gfx_sorted_n; i++) {        /* what is new of the textures */
        TEX *t = gfx_sorted[i]->tex;
        if (!t || !gfx_sorted[i]->n) continue;
        if (!card_of(t) || !((CARD_TEX *)t->card)->t) return 0;
        if (t->fresh == 1) { need += round_up(t->w * ((t->rows ? t->rows : t->h) - t->sent) * (indexed(t) ? 1 : 4)); t->fresh = 2; }
    }
    if ((soon = gfx_soon(&hurry)) && soon->fresh != 2 && card_of(soon) && ((CARD_TEX *)soon->card)->t) {       /* and some rows of one that comes later: 2 MB, or 6 */
        some_rows = ((hurry ? 6 : 2) << 20) / (soon->w * 4);
        if (some_rows > (int)soon->h - soon->sent) some_rows = soon->h - soon->sent;
        need += round_up(soon->w * some_rows * 4);
    }
    if (need > load_size || (load_size > 24 << 20 && need < load_size / 8)) {     /* a big texture may have come once */
        SDL_GPUTransferBufferCreateInfo b;
        if (load) SDL_ReleaseGPUTransferBuffer(dev, load);
        SDL_zero(b);
        b.usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD;
        load_size = need * 2;
        if (load_size < 8 << 20) load_size = 8 << 20;           /* a part of a HD sheet fits: it does not grow in the middle of a fight */
        b.size = load_size;
        if (!(load = SDL_CreateGPUTransferBuffer(dev, &b))) { load_size = 0; return 0; }
    }
    if (size > corners_size) {
        SDL_GPUBufferCreateInfo b;
        if (corners) SDL_ReleaseGPUBuffer(dev, corners);
        SDL_zero(b);
        b.usage = SDL_GPU_BUFFERUSAGE_VERTEX;
        b.size = corners_size = size * 2;
        if (!(corners = SDL_CreateGPUBuffer(dev, &b))) { corners_size = 0; return 0; }
    }
    if (!(p = SDL_MapGPUTransferBuffer(dev, load, true))) return 0;
    v = (CARD_VTX *)p;
    for (i = 0; i < gfx_sorted_n; i++) {
        const STRIP *s = gfx_sorted[i];
        const VTX *g = &gfx_vtx[s->first];
        int kind = s->tex ? s->tex->type >> 8 & 0xFF : 0;
        Uint32 flags = !s->tex ? 0 : !indexed(s->tex) ? 1 : 2 | (s->bank & (kind < 7 ? 63 : 48)) * 16 << 8;

        float edges[4];

        gfx_edges(s, times, edges);
        if (s->filter) flags |= 4;
        if (s->clamp) flags |= 8;
        if (!s->trans) flags |= 16; else if (s->src == 8 && s->dst == 6) flags |= 32;
        for (k = 0; k < (s->n - 2) * 3; k++, v++) {
            const VTX *q = &g[k / 3 + k % 3];
            v->x = q->x; v->y = q->y; v->z = q->z; v->u = q->u; v->v = q->v;
            v->col = q->col; v->off = q->off; v->flags = flags;
            memcpy(v->edges, edges, sizeof edges);
        }
    }
    copy = SDL_BeginGPUCopyPass(c);
    SDL_zero(vfrom); SDL_zero(vto);
    vfrom.transfer_buffer = load;
    vto.buffer = corners;
    vto.size = size;
    if (size) SDL_UploadToGPUBuffer(copy, &vfrom, &vto, true);
    at = round_up(size);
    SDL_zero(from); SDL_zero(to);
    from.transfer_buffer = load;
    from.offset = at;
    memcpy(p + at, gfx_colours, sizeof gfx_colours);
    to.texture = palette;
    to.w = 1024; to.h = to.d = 1;
    SDL_UploadToGPUTexture(copy, &from, &to, true);
    at += round_up(sizeof gfx_colours);
    for (i = 0; i < gfx_sorted_n; i++) {
        TEX *t = gfx_sorted[i]->tex;
        if (!t || !gfx_sorted[i]->n || t->fresh != 2) continue;
        t->fresh = 0;
        to.y = t->sent;
        to.h = (t->rows ? t->rows : t->h) - t->sent;
        size = t->w * to.h;
        if (indexed(t)) {
            for (k = 0; k < (int)size; k++) p[at + k] = t->pix[k];
        } else {
            memcpy(p + at, t->pix + t->w * t->sent, size *= 4);
        }
        from.offset = at;
        to.texture = ((CARD_TEX *)t->card)->t;
        to.w = t->w;
        SDL_UploadToGPUTexture(copy, &from, &to, !t->sent);     /* true: it may be another one inside, with nothing of what this had */
        t->sent = 0;
        at += round_up(size);
    }
    if (some_rows) {
        to.y = soon->sent;
        to.h = some_rows;
        to.w = soon->w;
        size = soon->w * some_rows * 4;
        memcpy(p + at, soon->pix + soon->w * soon->sent, size);
        from.offset = at;
        to.texture = ((CARD_TEX *)soon->card)->t;
        SDL_UploadToGPUTexture(copy, &from, &to, !soon->sent);
        soon->sent += some_rows;
        if (soon->sent == (int)soon->h) soon->fresh = soon->sent = 0;
    }
    SDL_EndGPUCopyPass(copy);
    SDL_UnmapGPUTransferBuffer(dev, load);

    SDL_zero(colour); SDL_zero(z);
    colour.texture = scene;
    colour.clear_color.r = (gfx_back[0] >> 16 & 255) / 255.0f;
    colour.clear_color.g = (gfx_back[0] >> 8 & 255) / 255.0f;
    colour.clear_color.b = (gfx_back[0] & 255) / 255.0f;
    colour.clear_color.a = 1;
    colour.load_op = SDL_GPU_LOADOP_CLEAR;
    colour.store_op = SDL_GPU_STOREOP_STORE;
    colour.cycle = true;
    z.texture = zbuffer;
    z.clear_depth = 0;
    z.load_op = SDL_GPU_LOADOP_CLEAR;
    z.store_op = SDL_GPU_STOREOP_DONT_CARE;
    z.stencil_load_op = SDL_GPU_LOADOP_DONT_CARE;
    z.stencil_store_op = SDL_GPU_STOREOP_DONT_CARE;
    z.cycle = true;
    if (!(pass = SDL_BeginGPURenderPass(c, &colour, 1, &z))) return 0;
    if (n) {
        SDL_GPUGraphicsPipeline *mix = 0;
        SDL_GPUTexture *tex = 0;
        Uint32 first = 0, some = 0;

        SDL_zero(vb);
        vb.buffer = corners;
        SDL_BindGPUVertexBuffers(pass, 0, &vb, 1);
        for (i = 0; i <= gfx_sorted_n; i++) {   /* what goes on with the same texture goes together */
            const STRIP *s = i < gfx_sorted_n ? gfx_sorted[i] : 0;
            SDL_GPUGraphicsPipeline *m;
            SDL_GPUTexture *t;
            if (s && s->n < 3) continue;
            m = s ? mix_of(s) : 0;
            t = s && s->tex ? ((CARD_TEX *)s->tex->card)->t : blank;
            if (!s || m != mix || t != tex) {
                if (some) SDL_DrawGPUPrimitives(pass, some, 1, first, 0);
                first += some;
                some = 0;
                if (!s) break;
                if (!m) { SDL_EndGPURenderPass(pass); return 0; }
                if (m != mix) SDL_BindGPUGraphicsPipeline(pass, mix = m);
                {
                    SDL_GPUTextureSamplerBinding b[2] = { { tex = t, samplers[0] }, { palette, samplers[0] } };
                    SDL_BindGPUFragmentSamplers(pass, 0, b, 2);
                }
            }
            some += (s->n - 2) * 3;
        }
    }
    SDL_EndGPURenderPass(pass);
    return 1;
}

/* what the port draws (over.c), taken to the card if it has changed */
static void layer(SDL_GPUCommandBuffer *c, int i)
{
    LAYER *l = &over[i];
    SDL_GPUTransferBufferCreateInfo b;
    SDL_GPUTextureTransferInfo from;
    SDL_GPUTextureRegion to;
    SDL_GPUCopyPass *copy;
    void *p;

    if (!l->dots || (layers[i] && !l->fresh)) return;
    if (layers[i] && (layer_size[i][0] != l->w || layer_size[i][1] != l->h)) {
        SDL_ReleaseGPUTexture(dev, layers[i]); layers[i] = 0;
        if (layer_way[i]) SDL_ReleaseGPUTransferBuffer(dev, layer_way[i]);
        layer_way[i] = 0;
    }
    if (!layers[i] && !(layers[i] = texture(SDL_GPU_TEXTUREFORMAT_B8G8R8A8_UNORM, SDL_GPU_TEXTUREUSAGE_SAMPLER, l->w, l->h))) return;
    layer_size[i][0] = l->w; layer_size[i][1] = l->h;
    SDL_zero(b); SDL_zero(from); SDL_zero(to);
    b.usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD;
    b.size = l->w * l->h * 4;
    if (!layer_way[i] && !(layer_way[i] = SDL_CreateGPUTransferBuffer(dev, &b))) return;       /* it stays: a new one each time is memory to ask for */
    if ((p = SDL_MapGPUTransferBuffer(dev, layer_way[i], true))) {
        memcpy(p, l->dots, b.size);
        SDL_UnmapGPUTransferBuffer(dev, layer_way[i]);
        from.transfer_buffer = layer_way[i];
        to.texture = layers[i];
        to.w = l->w; to.h = l->h; to.d = 1;
        copy = SDL_BeginGPUCopyPass(c);
        SDL_UploadToGPUTexture(copy, &from, &to, true);
        SDL_EndGPUCopyPass(copy);
        l->fresh = 0;
    }
}

static void show_layer(SDL_GPUCommandBuffer *c, SDL_GPURenderPass *pass, int i)
{
    const LAYER *l = &over[i];
    float u[8] = { l->w, l->h, l->w * l->times, l->h * l->times, 6, 1, 1 };
    SDL_GPUViewport at = { l->x, l->y, l->w * l->times, l->h * l->times, 0, 1 };
    SDL_GPUTextureSamplerBinding bind = { layers[i], samplers[0] };

    if (!l->dots || !layers[i]) return;
    SDL_SetGPUViewport(pass, &at);
    SDL_BindGPUFragmentSamplers(pass, 0, &bind, 1);
    SDL_PushGPUFragmentUniformData(c, 0, u, sizeof u);
    SDL_DrawGPUPrimitives(pass, 3, 1, 0, 0);
}

static int make(void)
{
    SDL_GPUGraphicsPipelineCreateInfo p;
    SDL_GPUColorTargetDescription target;
    SDL_GPUTextureCreateInfo t;
    SDL_GPUTransferBufferCreateInfo b;
    SDL_GPUSamplerCreateInfo s;
    int i;

    SDL_zero(p); SDL_zero(target); SDL_zero(t); SDL_zero(b); SDL_zero(s);
    p.vertex_shader = shader(0, 0);
    p.fragment_shader = shader(0, 1);
    if (p.vertex_shader && p.fragment_shader) {
        target.format = win ? SDL_GetGPUSwapchainTextureFormat(dev, win) : SDL_GPU_TEXTUREFORMAT_B8G8R8A8_UNORM;
        target.blend_state.enable_blend = true;
        target.blend_state.src_color_blendfactor = SDL_GPU_BLENDFACTOR_SRC_ALPHA;
        target.blend_state.dst_color_blendfactor = SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_ALPHA;
        target.blend_state.src_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ONE;
        target.blend_state.dst_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ONE;
        target.blend_state.color_blend_op = target.blend_state.alpha_blend_op = SDL_GPU_BLENDOP_ADD;
        p.primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
        p.target_info.num_color_targets = 1;
        p.target_info.color_target_descriptions = &target;
        pipe = SDL_CreateGPUGraphicsPipeline(dev, &p);
    }
    if (p.vertex_shader) SDL_ReleaseGPUShader(dev, p.vertex_shader);
    if (p.fragment_shader) SDL_ReleaseGPUShader(dev, p.fragment_shader);
    t.format = SDL_GPU_TEXTUREFORMAT_B8G8R8A8_UNORM;
    t.usage = SDL_GPU_TEXTUREUSAGE_SAMPLER;
    t.width = 640; t.height = 480; t.layer_count_or_depth = 1; t.num_levels = 1;
    picture = SDL_CreateGPUTexture(dev, &t);
    b.usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD;
    b.size = sizeof gfx_screen;
    way = SDL_CreateGPUTransferBuffer(dev, &b);
    s.address_mode_u = s.address_mode_v = s.address_mode_w = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE;
    for (i = 0; i < 2; i++) {
        s.min_filter = s.mag_filter = i ? SDL_GPU_FILTER_LINEAR : SDL_GPU_FILTER_NEAREST;
        samplers[i] = SDL_CreateGPUSampler(dev, &s);
    }
    return pipe && picture && way && samplers[0] && samplers[1] && make_game();
}

static void sdl_close(void)
{
    int i;

    if (dev) {
        SDL_WaitForGPUIdle(dev);
        if (pipe) SDL_ReleaseGPUGraphicsPipeline(dev, pipe);
        if (picture) SDL_ReleaseGPUTexture(dev, picture);
        if (way) SDL_ReleaseGPUTransferBuffer(dev, way);
        while (textures) let_go(textures);
        if (scene) SDL_ReleaseGPUTexture(dev, scene);
        if (zbuffer) SDL_ReleaseGPUTexture(dev, zbuffer);
        if (palette) SDL_ReleaseGPUTexture(dev, palette);
        if (blank) SDL_ReleaseGPUTexture(dev, blank);
        if (game_vs) SDL_ReleaseGPUShader(dev, game_vs);
        if (game_fs) SDL_ReleaseGPUShader(dev, game_fs);
        for (i = 0; i < 2 * 11 * 11; i++) if ((&mixes[0][0][0])[i]) SDL_ReleaseGPUGraphicsPipeline(dev, (&mixes[0][0][0])[i]);
        for (i = 0; i < OVERS; i++) {
            if (layers[i]) SDL_ReleaseGPUTexture(dev, layers[i]);
            if (layer_way[i]) SDL_ReleaseGPUTransferBuffer(dev, layer_way[i]);
            layer_way[i] = 0;
        }
        if (corners) SDL_ReleaseGPUBuffer(dev, corners);
        if (load) SDL_ReleaseGPUTransferBuffer(dev, load);
        for (i = 0; i < 2; i++) if (samplers[i]) SDL_ReleaseGPUSampler(dev, samplers[i]);
#ifndef KOFXI_UNITED                    /* they are the PS2 version's */
        if (win) SDL_ReleaseWindowFromGPUDevice(dev, win);
        SDL_DestroyGPUDevice(dev);
#endif
    }
#ifndef KOFXI_UNITED
    if (win) SDL_DestroyWindow(win);
#endif
    memset(layers, 0, sizeof layers);
    scene_times = 0;
    scene = zbuffer = palette = blank = 0; game_vs = game_fs = 0; corners = 0; load = 0; corners_size = load_size = 0;
    memset(mixes, 0, sizeof mixes);
    gfx_parts = 0;
    dev = 0; win = 0; pipe = 0; picture = 0; way = 0; samplers[0] = samplers[1] = 0;
}

static void sdl_present(void);

static int start(void *window, const char *driver, int any)
{
    const char *card;
#ifdef KOFXI_UNITED
    dev = united->device;
    win = united->sdl;
    gfx_parts = 1;
    if (!dev || !win || !make()) {
        fprintf(stderr, "%s: %s\n", driver, SDL_GetError());
        sdl_close();
        return 0;
    }
    mixes_early();
#else
    SDL_PropertiesID p = SDL_CreateProperties();

    SDL_SetStringProperty(p, SDL_PROP_GPU_DEVICE_CREATE_NAME_STRING, driver);
    SDL_SetBooleanProperty(p, SDL_PROP_GPU_DEVICE_CREATE_SHADERS_SPIRV_BOOLEAN, true);
    SDL_SetBooleanProperty(p, SDL_PROP_GPU_DEVICE_CREATE_SHADERS_DXBC_BOOLEAN, true);
    SDL_SetBooleanProperty(p, SDL_PROP_GPU_DEVICE_CREATE_DEBUGMODE_BOOLEAN, false);
    if (options.card) SDL_SetBooleanProperty(p, SDL_PROP_GPU_DEVICE_CREATE_PREFERLOWPOWER_BOOLEAN, options.card == 1);
    /* nothing here needs what the older cards do not have */
    SDL_SetBooleanProperty(p, SDL_PROP_GPU_DEVICE_CREATE_FEATURE_CLIP_DISTANCE_BOOLEAN, false);
    SDL_SetBooleanProperty(p, SDL_PROP_GPU_DEVICE_CREATE_FEATURE_DEPTH_CLAMPING_BOOLEAN, false);
    SDL_SetBooleanProperty(p, SDL_PROP_GPU_DEVICE_CREATE_FEATURE_INDIRECT_DRAW_FIRST_INSTANCE_BOOLEAN, false);
    SDL_SetBooleanProperty(p, SDL_PROP_GPU_DEVICE_CREATE_FEATURE_ANISOTROPY_BOOLEAN, false);
    SDL_SetBooleanProperty(p, SDL_PROP_GPU_DEVICE_CREATE_D3D12_ALLOW_FEWER_RESOURCE_SLOTS_BOOLEAN, true);
    /* a Vulkan without a card is slower than drawing it here: only if it is asked for by its name */
    SDL_SetBooleanProperty(p, SDL_PROP_GPU_DEVICE_CREATE_VULKAN_REQUIRE_HARDWARE_ACCELERATION_BOOLEAN, !any);
    dev = SDL_CreateGPUDeviceWithProperties(p);
    SDL_DestroyProperties(p);
    if (dev && window) {
        p = SDL_CreateProperties();
        SDL_SetPointerProperty(p, SDL_PROP_WINDOW_CREATE_WIN32_HWND_POINTER, window);
        win = SDL_CreateWindowWithProperties(p);
        SDL_DestroyProperties(p);
    }
    if (dev && win) gpu_took = gfx_parts = 1;
    if (!dev || (window && (!win || !SDL_ClaimWindowForGPUDevice(dev, win))) || !make()) {
        fprintf(stderr, "%s: %s\n", driver, SDL_GetError());
        sdl_close();
        return 0;
    }
    mixes_early();
    SDL_SetGPUAllowedFramesInFlight(dev, 1);    /* the newest picture, not one that was waiting */
    sdl_present();
#endif
    card = SDL_GetStringProperty(SDL_GetGPUDeviceProperties(dev), SDL_PROP_GPU_DEVICE_NAME_STRING, "");
    snprintf(gpu_what, sizeof gpu_what, "%s: %s", strcmp(driver, "vulkan") ? "DIRECT3D 12" : "VULKAN", card);
    return 1;
}

static int sdl_open(void *window, int renderer, int any)
{
#ifndef KOFXI_UNITED
    static int ready;

    if (!ready) {
        SDL_SetMainReady();
        SDL_SetHint(SDL_HINT_VIDEO_ALLOW_SCREENSAVER, "0");
        if (!SDL_Init(SDL_INIT_VIDEO)) {
            fprintf(stderr, "SDL: %s\n", SDL_GetError());
            return 0;
        }
        ready = 1;
    }
#endif
    return start(window, renderer == DRAW_VULKAN ? "vulkan" : "direct3d12", any);
}

static void sdl_present(void)
{
#ifdef KOFXI_UNITED
    united->present(options.present);
#else
    static const SDL_GPUPresentMode modes[3] = { SDL_GPU_PRESENTMODE_VSYNC, SDL_GPU_PRESENTMODE_MAILBOX, SDL_GPU_PRESENTMODE_IMMEDIATE };
    SDL_GPUPresentMode m = modes[options.present];

    if (!dev || !win) return;
    if (!SDL_WindowSupportsGPUPresentMode(dev, win, m)) m = SDL_GPU_PRESENTMODE_VSYNC;
    SDL_SetGPUSwapchainParameters(dev, win, SDL_GPU_SWAPCHAINCOMPOSITION_SDR, m);
#endif
}

static int sdl_show(int w, int h)
{
    SDL_GPUCommandBuffer *c;
    SDL_GPUTexture *screen;
    SDL_GPUCopyPass *copy;
    SDL_GPUTextureTransferInfo from;
    SDL_GPUTextureRegion to;
    SDL_GPUColorTargetInfo target;
    SDL_GPUTextureSamplerBinding bind;
    SDL_GPURenderPass *pass;
    SDL_GPUViewport at;
    Uint32 sw, sh;
    float u[8] = { 640, 480 };
    void *p;
    int x, y, i;

    if (!dev) return 0;
#ifdef KOFXI_UNITED
    united->sized(w, h);
#else
    SDL_FlushEvents(SDL_EVENT_FIRST, SDL_EVENT_LAST);           /* the window has its own (window_win32.c) */
#endif
    if (!(c = SDL_AcquireGPUCommandBuffer(dev))) goto lost;
    if (!SDL_WaitAndAcquireGPUSwapchainTexture(c, win, &screen, &sw, &sh)) {
        SDL_CancelGPUCommandBuffer(c);
        goto lost;
    }
    if (!screen) return SDL_SubmitGPUCommandBuffer(c);          /* the window is minimized */
    SDL_zero(from); SDL_zero(to); SDL_zero(target); SDL_zero(at);
    u[5] = u[6] = 1;
    if (gfx_waiting) {
        if (!draw_game(c, gpu_times(sw, sh))) {
            SDL_SubmitGPUCommandBuffer(c);
            goto lost;
        }
        bind.texture = scene;
        u[6] = scene_times;
        u[0] = 640 * scene_times; u[1] = 480 * scene_times;
        if (gfx_fade < 1.0f) u[5] = gfx_fade < 0 ? 0 : gfx_fade;
    } else {
        if (!(p = SDL_MapGPUTransferBuffer(dev, way, true))) {
            SDL_SubmitGPUCommandBuffer(c);
            goto lost;
        }
        memcpy(p, gfx_screen, sizeof gfx_screen);
        SDL_UnmapGPUTransferBuffer(dev, way);
        from.transfer_buffer = way;
        to.texture = picture;
        to.w = 640; to.h = 480; to.d = 1;
        copy = SDL_BeginGPUCopyPass(c);
        SDL_UploadToGPUTexture(copy, &from, &to, true);
        SDL_EndGPUCopyPass(copy);
        bind.texture = picture;
    }
    over_frame(sw, sh);
    for (i = 0; i < OVERS; i++) layer(c, i);
    target.texture = screen;
    target.clear_color.a = 1;
    target.load_op = SDL_GPU_LOADOP_CLEAR;
    target.store_op = SDL_GPU_STOREOP_STORE;
    pass = SDL_BeginGPURenderPass(c, &target, 1, 0);
    SDL_BindGPUGraphicsPipeline(pass, pipe);
    show_layer(c, pass, OVER_ART);
    over_place(sw, sh, &x, &y, &w, &h);
    at.x = x; at.y = y;
    at.w = w; at.h = h;
    at.max_depth = 1;
    SDL_SetGPUViewport(pass, &at);
    bind.sampler = samplers[options.filter > 1];
    SDL_BindGPUFragmentSamplers(pass, 0, &bind, 1);
    u[2] = w; u[3] = h; u[4] = options.filter;
    SDL_PushGPUFragmentUniformData(c, 0, u, sizeof u);
    SDL_DrawGPUPrimitives(pass, 3, 1, 0, 0);
    for (i = OVER_ART + 1; i < OVERS; i++) show_layer(c, pass, i);
    SDL_EndGPURenderPass(pass);
    if (SDL_SubmitGPUCommandBuffer(c)) return 1;
lost:
    fprintf(stderr, "%s\n", SDL_GetError());
    return 0;
}

static int sdl_draw(unsigned long *out, int times)
{
    SDL_GPUTransferBufferCreateInfo b;
    SDL_GPUTransferBuffer *back;
    SDL_GPUTextureRegion from;
    SDL_GPUTextureTransferInfo to;
    SDL_GPUCommandBuffer *c;
    SDL_GPUCopyPass *copy;
    SDL_GPUFence *done;
    void *p;
    int ok = 0;

    SDL_zero(b); SDL_zero(from); SDL_zero(to);
    b.usage = SDL_GPU_TRANSFERBUFFERUSAGE_DOWNLOAD;
    b.size = sizeof gfx_screen * times * times;
    back = SDL_CreateGPUTransferBuffer(dev, &b);
    c = SDL_AcquireGPUCommandBuffer(dev);
    if (draw_game(c, times)) {
        copy = SDL_BeginGPUCopyPass(c);
        from.texture = scene;
        from.w = 640 * times; from.h = 480 * times; from.d = 1;
        to.transfer_buffer = back;
        SDL_DownloadFromGPUTexture(copy, &from, &to);
        SDL_EndGPUCopyPass(copy);
        ok = 1;
    }
    done = SDL_SubmitGPUCommandBufferAndAcquireFence(c);
    SDL_WaitForGPUFences(dev, true, &done, 1);
    SDL_ReleaseGPUFence(dev, done);
    if (ok && (p = SDL_MapGPUTransferBuffer(dev, back, false))) {
        memcpy(out, p, sizeof gfx_screen * times * times);
        SDL_UnmapGPUTransferBuffer(dev, back);
    }
    SDL_ReleaseGPUTransferBuffer(dev, back);
    return ok;
}

const CARD card_sdl = { sdl_open, sdl_close, sdl_show, sdl_present, sdl_forget, sdl_draw };
