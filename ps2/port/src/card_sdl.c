/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* card_sdl.c - the graphics card with Vulkan or Direct3D 12, through SDL's GPU library: draws the same as card_gl.c (shaders/game.src) and takes
 * it to the window, with the filters and all that goes over it. Everything in the thread of the game. */
#if defined _WIN32 || defined WITH_SDL
#define SDL_MAIN_HANDLED
#include <pthread.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#ifdef _WIN32
#include <windows.h>
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "options.h"
#include "over.h"
#include "shaders.h"

#define WIDE 640
#define HIGH 480
#define PICTURES SDL_GPU_TEXTUREFORMAT_R16G16B16A16_FLOAT      /* the console blends with up to twice a colour */

char sdl_name[160];
int sdl_took;
static SDL_GPUDevice *dev;
static SDL_Window *win;
static SDL_GPUGraphicsPipeline *show, *ways[4][3][2];           /* blending, looking at the depth, writing it */
static SDL_GPUShader *game_vs, *game_fs;
static SDL_GPUSampler *samplers[2];         /* the nearest dot, and smooth */
static SDL_GPUTexture *slots[CARD_SLOTS], *blank, *depth, *aims[CARD_AIMS];
static int slot_w[CARD_SLOTS], slot_h[CARD_SLOTS], times;
static SDL_GPUTextureFormat zformat;
static SDL_GPUBuffer *corners;
static SDL_GPUTransferBuffer *load;
static Uint32 corners_size, load_size;
/* new textures, until something is drawn */
static struct { int slot, w, h, y, rows; Uint32 at; } *news;
#define ON_THE_WAY (8u << 20)               /* no more than this at once: Windows gives a 32-bit program 2 GB in all, and the card's driver takes from them too */
static u8 *bytes;
static int news_n, news_most;
static Uint32 bytes_n, bytes_most;
/* pictures of the port's own: what goes over the game, and window_progress's */
typedef struct { SDL_GPUTexture *t; SDL_GPUTransferBuffer *way; int w, h; } OWN;
static OWN own[OVERS + 1];

#ifdef _WIN32
/* ---- Direct3D takes the shaders already compiled, and the compiler comes with Windows (8.1 and later) ---- */
typedef struct COMPILED {
    struct {
        HRESULT (WINAPI *QueryInterface)(struct COMPILED *, const void *, void **);
        ULONG (WINAPI *AddRef)(struct COMPILED *);
        ULONG (WINAPI *Release)(struct COMPILED *);
        void *(WINAPI *data)(struct COMPILED *);
        SIZE_T (WINAPI *size)(struct COMPILED *);
    } *f;
} COMPILED;
typedef HRESULT (WINAPI *COMPILE)(const void *, SIZE_T, const char *, const void *, void *, const char *, const char *, UINT, UINT, COMPILED **, COMPILED **);

static COMPILED *hlsl(const char *text, const char *entry, const char *target)
{
    static COMPILE compile;
    COMPILED *code = 0, *wrong = 0;
    HMODULE m;

    if (!compile && (m = LoadLibraryA("d3dcompiler_47.dll"))) compile = (COMPILE)(void *)GetProcAddress(m, "D3DCompile");
    if (!compile) return port_log("there is no d3dcompiler_47.dll\n"), (COMPILED *)0;
    if (compile(text, strlen(text), entry, 0, 0, entry, target, 1 << 15, 0, &code, &wrong) < 0) port_log("shader %s: %s\n", entry, wrong ? (char *)wrong->f->data(wrong) : "?"), code = 0;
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
    i.num_samplers = fragment, i.num_uniform_buffers = fragment || game;
    if (SDL_GetGPUShaderFormats(dev) & SDL_GPU_SHADERFORMAT_SPIRV) {
        i.format = SDL_GPU_SHADERFORMAT_SPIRV, i.entrypoint = "main";
        i.code = (const Uint8 *)(game ? fragment ? game_frag : game_vert : fragment ? show_frag : show_vert);
        i.code_size = game ? fragment ? sizeof game_frag : sizeof game_vert : fragment ? sizeof show_frag : sizeof show_vert;
        return SDL_CreateGPUShader(dev, &i);
    }
#ifdef _WIN32
    {
        COMPILED *b = hlsl(game ? game_hlsl : show_hlsl, fragment ? "ps" : "vs", fragment ? "ps_5_1" : "vs_5_1");
        if (!b) return 0;
        i.format = SDL_GPU_SHADERFORMAT_DXBC, i.entrypoint = fragment ? "ps" : "vs";
        i.code = b->f->data(b), i.code_size = b->f->size(b);
        s = SDL_CreateGPUShader(dev, &i);
        b->f->Release(b);
        return s;
    }
#else
    return s;
#endif
}

static SDL_GPUTexture *texture(SDL_GPUTextureFormat f, SDL_GPUTextureUsageFlags use, int w, int h)
{
    SDL_GPUTextureCreateInfo t;

    SDL_zero(t);
    t.format = f, t.usage = use, t.width = w, t.height = h, t.layer_count_or_depth = 1, t.num_levels = 1;
    return SDL_CreateGPUTexture(dev, &t);
}
static SDL_GPUTransferBuffer *transfer(Uint32 size)
{
    SDL_GPUTransferBufferCreateInfo b;

    SDL_zero(b);
    b.usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD, b.size = size;
    return SDL_CreateGPUTransferBuffer(dev, &b);
}

/* ---- the game ---- */
static int sdl_size(int n)
{
    SDL_GPUCommandBuffer *c = SDL_AcquireGPUCommandBuffer(dev);
    int i;

    times = n;
    if (!c) return 0;
    if (depth) SDL_ReleaseGPUTexture(dev, depth);
    depth = texture(zformat, SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET, WIDE * n, HIGH * n);
    for (i = 0; i < CARD_AIMS; i++) {
        SDL_GPUColorTargetInfo colour;
        SDL_GPUDepthStencilTargetInfo z;
        if (aims[i]) SDL_ReleaseGPUTexture(dev, aims[i]);
        aims[i] = texture(PICTURES, SDL_GPU_TEXTUREUSAGE_COLOR_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER, WIDE * n, HIGH * n);
        if (!aims[i] || !depth) { SDL_SubmitGPUCommandBuffer(c); return 0; }
        SDL_zero(colour), SDL_zero(z);
        colour.texture = aims[i], colour.clear_color.a = 1, colour.load_op = SDL_GPU_LOADOP_CLEAR, colour.store_op = SDL_GPU_STOREOP_STORE;
        z.texture = depth, z.clear_depth = 1, z.load_op = SDL_GPU_LOADOP_CLEAR, z.store_op = SDL_GPU_STOREOP_STORE;
        z.stencil_load_op = SDL_GPU_LOADOP_DONT_CARE, z.stencil_store_op = SDL_GPU_STOREOP_DONT_CARE;
        SDL_EndGPURenderPass(SDL_BeginGPURenderPass(c, &colour, 1, &z));
    }
    return SDL_SubmitGPUCommandBuffer(c);
}

static SDL_GPUGraphicsPipeline *way_made(int blend, int look, int writes)
{
    SDL_GPUGraphicsPipeline *p;
    SDL_GPUGraphicsPipelineCreateInfo i;
    SDL_GPUColorTargetDescription target;
    SDL_GPUVertexBufferDescription buffer;
    SDL_GPUVertexAttribute at[3];

    SDL_zero(i), SDL_zero(target), SDL_zero(buffer), SDL_zeroa(at);
    buffer.pitch = sizeof(CARD_DOT);
    at[0].format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3;
    at[1].location = 1, at[1].format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT2, at[1].offset = 12;
    at[2].location = 2, at[2].format = SDL_GPU_VERTEXELEMENTFORMAT_UBYTE4, at[2].offset = 20;
    i.vertex_shader = game_vs, i.fragment_shader = game_fs;
    i.vertex_input_state.vertex_buffer_descriptions = &buffer, i.vertex_input_state.num_vertex_buffers = 1;
    i.vertex_input_state.vertex_attributes = at, i.vertex_input_state.num_vertex_attributes = 3;
    i.primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
    i.rasterizer_state.enable_depth_clip = true;
    i.depth_stencil_state.enable_depth_test = look || writes;
    i.depth_stencil_state.enable_depth_write = writes;
    i.depth_stencil_state.compare_op = look == 1 ? SDL_GPU_COMPAREOP_LESS_OR_EQUAL : look == 2 ? SDL_GPU_COMPAREOP_LESS : SDL_GPU_COMPAREOP_ALWAYS;
    target.format = PICTURES;
    if (blend) {
        target.blend_state.enable_blend = true;
        target.blend_state.src_color_blendfactor = target.blend_state.src_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ONE;
        target.blend_state.dst_color_blendfactor = target.blend_state.dst_alpha_blendfactor = blend == 1 ? SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_ALPHA : SDL_GPU_BLENDFACTOR_ONE;
        target.blend_state.color_blend_op = target.blend_state.alpha_blend_op = blend == 1 ? SDL_GPU_BLENDOP_ADD : blend == 2 ? SDL_GPU_BLENDOP_MIN : SDL_GPU_BLENDOP_MAX;
    }
    i.target_info.num_color_targets = 1, i.target_info.color_target_descriptions = &target;
    i.target_info.has_depth_stencil_target = true, i.target_info.depth_stencil_format = zformat;
    if (!(p = SDL_CreateGPUGraphicsPipeline(dev, &i))) port_log("%s\n", SDL_GetError());
    return p;
}

/* A way of drawing takes an Intel card 20 to 40 ms to have ready, and three of them came at once with the main menu. So a thread makes them all as the card is opened, first those that
 * come first; one that is asked for before is made there, as always */
static const signed char early[][3] = { { 0, 0, 1 }, { 1, 0, 1 }, { 1, 0, 0 }, { 1, 1, 1 }, { 2, 1, 1 }, { 3, 1, 1 }, { 1, 1, 0 }, { 0, 1, 1 }, { 0, 1, 0 }, { 0, 0, 0 }, { 2, 1, 0 }, { 3, 1, 0 },
    { 2, 0, 0 }, { 3, 0, 0 }, { 2, 0, 1 }, { 3, 0, 1 } };
static SDL_GPUGraphicsPipeline *ready[4][3][2];         /* the thread's, until they are taken */
static pthread_t maker;
static int maker_on, maker_stops;
static void *makes(void *nothing)
{
    double from = SDL_GetTicksNS() / 1e6;
    unsigned i;
    for (i = 0; i < sizeof early / sizeof *early && !__atomic_load_n(&maker_stops, __ATOMIC_ACQUIRE); i++)
        __atomic_store_n(&ready[early[i][0]][early[i][1]][early[i][2]], way_made(early[i][0], early[i][1], early[i][2]), __ATOMIC_RELEASE);
    port_log("the card's ways of drawing: %u, %.0f ms, apart\n", i, SDL_GetTicksNS() / 1e6 - from);
    return nothing;
}
static void maker_starts(void) { maker_stops = 0, maker_on = !pthread_create(&maker, 0, makes, 0); }
static void maker_ends(void)
{
    int i;
    if (maker_on) __atomic_store_n(&maker_stops, 1, __ATOMIC_RELEASE), pthread_join(maker, 0), maker_on = 0;
    for (i = 0; i < 4 * 3 * 2; i++) if ((&ready[0][0][0])[i]) SDL_ReleaseGPUGraphicsPipeline(dev, (&ready[0][0][0])[i]), (&ready[0][0][0])[i] = 0;
}

static SDL_GPUGraphicsPipeline *way(const CARD_HOW *h)
{
    int blend = h->blend & 3, look = h->ztest == 2 ? 1 : h->ztest == 3 ? 2 : 0, writes = h->zwrite != 0;
    SDL_GPUGraphicsPipeline **p = &ways[blend][look][writes];

    if (!*p) *p = __atomic_exchange_n(&ready[blend][look][writes], 0, __ATOMIC_ACQ_REL);
    if (!*p) *p = way_made(blend, look, writes);
    return *p;
}

/* a line of a texture takes a number of 256 bytes on its way (Direct3D wants them so), and each thing starts at one of 512 */
static int line_of(int w) { return (w + 63) & ~63; }
static Uint32 round_up(Uint32 n) { return (n + 511) & ~511u; }
static void lines(u8 *to, const void *from, int w, int h)
{
    int y, line = line_of(w) * 4;

    for (y = 0; y < h; y++) memcpy(to + y * line, (const u8 *)from + y * w * 4, w * 4);
}

#define LOAD_LEAST (8 << 20)                /* a part of a HD sheet fits: it does not grow in the middle of something */
static int unseen;                          /* drawn since the window last had a picture */

static void sdl_draw(const CARD_BATCH *b, int n, const CARD_DOT *d, int dots)
{
    SDL_GPUCommandBuffer *c = SDL_AcquireGPUCommandBuffer(dev);
    SDL_GPUCopyPass *copy;
    SDL_GPURenderPass *pass = 0;
    SDL_GPUGraphicsPipeline *mix = 0;
    Uint32 size = dots * sizeof *d, need = round_up(size) + bytes_n;
    float deep[4] = { (0.5f - 1 / 32.0f) / times };    /* the first of the dots into which each is split falls where the console's was */
    int i, aim = -1, tex = -2, told[6], first = 1, clean = 0;
    float paint[4];
    u8 *p;

    if (!c) { news_n = bytes_n = 0; return; }
    if (need > load_size || (load_size > 24 << 20 && need < load_size / 8)) {
        if (load) SDL_ReleaseGPUTransferBuffer(dev, load);
        load_size = need + need / 2;
        if (load_size < LOAD_LEAST) load_size = LOAD_LEAST;
        load = transfer(load_size);
    }
    if (size > corners_size) {
        SDL_GPUBufferCreateInfo v;
        SDL_zero(v);
        if (corners) SDL_ReleaseGPUBuffer(dev, corners);
        v.usage = SDL_GPU_BUFFERUSAGE_VERTEX, v.size = corners_size = size * 2;
        corners = SDL_CreateGPUBuffer(dev, &v);
    }
    if (!load || (size && !corners) || !(p = SDL_MapGPUTransferBuffer(dev, load, true))) { SDL_SubmitGPUCommandBuffer(c), news_n = bytes_n = 0; return; }
    memcpy(p, d, size), memcpy(p + round_up(size), bytes, bytes_n);
    SDL_UnmapGPUTransferBuffer(dev, load);
    copy = SDL_BeginGPUCopyPass(c);
    if (size) {
        SDL_GPUTransferBufferLocation from = { load, 0 };
        SDL_GPUBufferRegion to = { corners, 0, size };
        SDL_UploadToGPUBuffer(copy, &from, &to, true);
    }
    for (i = 0; i < news_n; i++) {
        SDL_GPUTextureTransferInfo from = { load, round_up(size) + news[i].at, line_of(news[i].w), news[i].rows };
        SDL_GPUTextureRegion to;
        SDL_zero(to);
        to.texture = slots[news[i].slot], to.w = news[i].w, to.y = news[i].y, to.h = news[i].rows, to.d = 1;
        if (to.texture && slot_w[news[i].slot] == news[i].w && slot_h[news[i].slot] == news[i].h) SDL_UploadToGPUTexture(copy, &from, &to, false);
    }
    news_n = bytes_n = 0;
    SDL_EndGPUCopyPass(copy);
    for (i = 0; i < n; i++) {
        const CARD_HOW *h = &b[i].how;
        int k = card_aim(h->fbp), t = h->look ? h->slot : -1, tell[6] = { h->look, h->modulate, h->own_alpha, h->blend, h->test, h->against };
        SDL_GPUGraphicsPipeline *m = way(h);
        if (!m) continue;
        if (k != aim) {
            SDL_GPUColorTargetInfo colour;
            SDL_GPUDepthStencilTargetInfo z;
            SDL_GPUBufferBinding v = { corners, 0 };
            if (pass) SDL_EndGPURenderPass(pass);
            SDL_zero(colour), SDL_zero(z);
            colour.texture = aims[aim = k], colour.load_op = SDL_GPU_LOADOP_LOAD, colour.store_op = SDL_GPU_STOREOP_STORE;
            z.texture = depth, z.load_op = SDL_GPU_LOADOP_LOAD, z.store_op = SDL_GPU_STOREOP_STORE;
            z.stencil_load_op = SDL_GPU_LOADOP_DONT_CARE, z.stencil_store_op = SDL_GPU_STOREOP_DONT_CARE;
            if ((clean = card_clears(&b[i], n - i, d, paint, &z.clear_depth))) {
                colour.clear_color = (SDL_FColor){ paint[0], paint[1], paint[2], paint[3] };
                colour.load_op = z.load_op = SDL_GPU_LOADOP_CLEAR;
            }
            if (!(pass = SDL_BeginGPURenderPass(c, &colour, 1, &z))) break;
            SDL_BindGPUVertexBuffers(pass, 0, &v, 1);
            mix = 0, tex = -2;
            if (clean) { i += clean - 1; continue; }
        }
        if (m != mix) SDL_BindGPUGraphicsPipeline(pass, mix = m);
        if (t != tex) {
            SDL_GPUTextureSamplerBinding s = { t >= 0 && slots[t] ? slots[t] : blank, samplers[0] };
            SDL_BindGPUFragmentSamplers(pass, 0, &s, 1), tex = t;
        }
        if (first) SDL_PushGPUVertexUniformData(c, 0, deep, sizeof deep);
        if (first || memcmp(tell, told, sizeof told)) {
            int u[8] = { tell[0], tell[1], tell[2], tell[3], tell[4], tell[5] };
            SDL_PushGPUFragmentUniformData(c, 0, u, sizeof u), memcpy(told, tell, sizeof told), first = 0;
        }
        SDL_DrawGPUPrimitives(pass, b[i].n, 1, b[i].first, 0);
    }
    if (pass) SDL_EndGPURenderPass(pass);
    SDL_SubmitGPUCommandBuffer(c);
    /* with Vulkan, SDL only lets go of what is finished when the window gets a picture, and on the way to the start positions it gets none */
    if (++unseen >= 60) SDL_WaitForGPUIdle(dev), unseen = 0;
}

static void sdl_texture(int slot, int w, int h, int y, int rows, const u32 *dots)
{
    Uint32 size, part = ON_THE_WAY / 2 / (line_of(w) * 4), n;

    if (slots[slot] && (!dots || slot_w[slot] != w || slot_h[slot] != h)) SDL_ReleaseGPUTexture(dev, slots[slot]), slots[slot] = 0;
    if (!dots) { slot_w[slot] = slot_h[slot] = 0; return; }
    if (!slots[slot]) slots[slot] = texture(SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, SDL_GPU_TEXTUREUSAGE_SAMPLER, w, h);
    slot_w[slot] = w, slot_h[slot] = h;
    for (; rows > 0; y += n, rows -= n, dots += n * w) {               /* a large one goes in pieces */
        n = rows < (int)part ? rows : part, size = round_up(line_of(w) * n * 4);
        if (bytes_n && bytes_n + size > ON_THE_WAY) sdl_draw(0, 0, 0, 0), SDL_WaitForGPUIdle(dev);      /* many at once, or nobody draws and they keep coming: not all of them in memory */
        if (news_n == news_most) news = realloc(news, (news_most = news_most * 2 + 100) * sizeof *news);
        if (bytes_n + size > bytes_most) bytes = realloc(bytes, bytes_most = bytes_n + size > ON_THE_WAY / 2 ? ON_THE_WAY : ON_THE_WAY / 2);
        if (!bytes || !news) port_fail("there is no memory for the pictures");
        news[news_n].slot = slot, news[news_n].w = w, news[news_n].h = h, news[news_n].y = y, news[news_n].rows = n, news[news_n++].at = bytes_n;
        lines(bytes + bytes_n, dots, w, n);
        bytes_n += size;
    }
}

static void sdl_read(u32 *to)                    /* tests: the picture, in the console's size: the first dot of each */
{
    SDL_GPUTransferBufferCreateInfo b;
    SDL_GPUTransferBuffer *back;
    SDL_GPUTexture *eight = texture(SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, SDL_GPU_TEXTUREUSAGE_COLOR_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER, WIDE * times, HIGH * times);
    SDL_GPUCommandBuffer *c = SDL_AcquireGPUCommandBuffer(dev);
    SDL_GPUBlitInfo i;
    SDL_GPUTextureRegion from;
    SDL_GPUTextureTransferInfo into;
    SDL_GPUCopyPass *copy;
    SDL_GPUFence *done;
    const u32 *p;
    int x, y, line = line_of(WIDE * times);

    SDL_zero(b), SDL_zero(i), SDL_zero(from), SDL_zero(into);
    b.usage = SDL_GPU_TRANSFERBUFFERUSAGE_DOWNLOAD, b.size = line * HIGH * times * 4;
    back = SDL_CreateGPUTransferBuffer(dev, &b);
    i.source.texture = aims[card_seen()], i.destination.texture = eight;
    i.source.w = i.destination.w = WIDE * times, i.source.h = i.destination.h = HIGH * times;
    SDL_BlitGPUTexture(c, &i);
    copy = SDL_BeginGPUCopyPass(c);
    from.texture = eight, from.w = WIDE * times, from.h = HIGH * times, from.d = 1;
    into.transfer_buffer = back, into.pixels_per_row = line, into.rows_per_layer = HIGH * times;
    SDL_DownloadFromGPUTexture(copy, &from, &into);
    SDL_EndGPUCopyPass(copy);
    done = SDL_SubmitGPUCommandBufferAndAcquireFence(c);
    SDL_WaitForGPUFences(dev, true, &done, 1), SDL_ReleaseGPUFence(dev, done);
    if ((p = SDL_MapGPUTransferBuffer(dev, back, false))) {
        for (y = 0; y < HIGH; y++) for (x = 0; x < WIDE; x++) to[y * WIDE + x] = p[y * times * line + x * times] & 0xFFFFFF;
        SDL_UnmapGPUTransferBuffer(dev, back);
    }
    SDL_ReleaseGPUTransferBuffer(dev, back), SDL_ReleaseGPUTexture(dev, eight);
}
static const CARD card_sdl = { sdl_size, sdl_texture, sdl_draw, sdl_read };

/* ---- the window ---- */
static int take(SDL_GPUCommandBuffer *c, OWN *o, const void *dots, int w, int h)      /* a picture of the port's own, to the card */
{
    SDL_GPUTextureTransferInfo from;
    SDL_GPUTextureRegion to;
    SDL_GPUCopyPass *copy;
    u8 *p;

    if (!o->t || o->w != w || o->h != h) {
        if (o->t) SDL_ReleaseGPUTexture(dev, o->t);
        if (o->way) SDL_ReleaseGPUTransferBuffer(dev, o->way);
        o->t = texture(SDL_GPU_TEXTUREFORMAT_B8G8R8A8_UNORM, SDL_GPU_TEXTUREUSAGE_SAMPLER, w, h), o->way = transfer(line_of(w) * h * 4);
        o->w = w, o->h = h;
    }
    if (!o->t || !o->way || !(p = SDL_MapGPUTransferBuffer(dev, o->way, true))) return 0;
    lines(p, dots, w, h);
    SDL_UnmapGPUTransferBuffer(dev, o->way);
    SDL_zero(from), SDL_zero(to);
    from.transfer_buffer = o->way, from.pixels_per_row = line_of(w), from.rows_per_layer = h;
    to.texture = o->t, to.w = w, to.h = h, to.d = 1;
    copy = SDL_BeginGPUCopyPass(c);
    SDL_UploadToGPUTexture(copy, &from, &to, true);
    SDL_EndGPUCopyPass(copy);
    return 1;
}
static void put(SDL_GPUCommandBuffer *c, SDL_GPURenderPass *pass, SDL_GPUTexture *t, int smooth, int x, int y, int w, int h, int wide, int high, float what, float n, const float part[4])
{
    static const float all[4] = { 0, 0, 1, 1 };
    SDL_GPUViewport at = { x, y, w, h, 0, 1 };
    SDL_GPUTextureSamplerBinding s = { t, samplers[smooth] };
    float u[12] = { wide, high, w, h, what, 1, n };

    memcpy(u + 8, part ? part : all, sizeof all);
    SDL_SetGPUViewport(pass, &at);
    SDL_BindGPUFragmentSamplers(pass, 0, &s, 1);
    SDL_PushGPUFragmentUniformData(c, 0, u, sizeof u);
    SDL_DrawGPUPrimitives(pass, 3, 1, 0, 0);
}
static void layer(SDL_GPUCommandBuffer *c, SDL_GPURenderPass *pass, int i)
{
    LAYER *l = &over[i];

    if (l->dots && own[i].t) put(c, pass, own[i].t, 0, l->x, l->y, l->w * l->times, l->h * l->times, l->w, l->h, 6, 1, 0);
}

/* 1, and what: the window's picture; 0: the card has stopped; -1: there is nowhere to show it (minimized) */
#ifdef _WIN32
extern bool SDL_SendWindowEvent(SDL_Window *window, SDL_EventType type, int a, int b);    /* SDL's own, inside its library */
/* the messages of the window go to window_win32.c, in another thread, and SDL sees none: it is told the only thing it needs */
void sdl_sized(int w, int h)
{
    static int was_w, was_h;

    if (w != was_w || h != was_h) SDL_SendWindowEvent(win, SDL_EVENT_WINDOW_RESIZED, was_w = w, was_h = h);
    SDL_FlushEvents(SDL_EVENT_FIRST, SDL_EVENT_LAST);
}
#else
void sdl_sized(int w, int h) { }        /* the window is SDL's own */
#endif
static int begin(SDL_GPUCommandBuffer **c, SDL_GPUTexture **screen, int *sw, int *sh)
{
    Uint32 w, h;

    sdl_sized(*sw, *sh);
    if (!(*c = SDL_AcquireGPUCommandBuffer(dev))) return port_log("%s\n", SDL_GetError()), 0;
    if (!SDL_WaitAndAcquireGPUSwapchainTexture(*c, win, screen, &w, &h)) return port_log("%s\n", SDL_GetError()), SDL_CancelGPUCommandBuffer(*c), 0;
    if (!*screen) return SDL_SubmitGPUCommandBuffer(*c) ? -1 : 0;
    *sw = w, *sh = h;
    return 1;
}
static SDL_GPURenderPass *pass_on(SDL_GPUCommandBuffer *c, SDL_GPUTexture *screen)
{
    SDL_GPUColorTargetInfo target;
    SDL_GPURenderPass *pass;

    SDL_zero(target);
    target.texture = screen, target.clear_color.a = 1, target.load_op = SDL_GPU_LOADOP_CLEAR, target.store_op = SDL_GPU_STOREOP_STORE;
    if ((pass = SDL_BeginGPURenderPass(c, &target, 1, 0))) SDL_BindGPUGraphicsPipeline(pass, show);
    return pass;
}

int sdl_show(int sw, int sh, int x, int y, int w, int h)
{
    SDL_GPUCommandBuffer *c;
    SDL_GPUTexture *screen;
    SDL_GPURenderPass *pass;
    int i, k, ww = sw, wh = sh;
    float at[4] = { gs_view[0] / (float)WIDE, gs_view[1] / (float)HIGH, gs_view[2] / (float)WIDE, gs_view[3] / (float)HIGH };

    if ((k = begin(&c, &screen, &ww, &wh)) < 1) return k;
    unseen = 0;
    for (i = 0; i < OVERS; i++) if (over[i].fresh || (over[i].dots && !own[i].t)) { if (over[i].dots) take(c, &own[i], over[i].dots, over[i].w, over[i].h); over[i].fresh = 0; }
    if ((pass = pass_on(c, screen))) {
        layer(c, pass, OVER_ART);
        put(c, pass, aims[card_seen()], options.filter > 1, x, y, w, h, gs_view[2] * times, gs_view[3] * times, options.filter, times, at);
        for (i = OVER_ART + 1; i < OVERS; i++) layer(c, pass, i);
        SDL_EndGPURenderPass(pass);
    }
    if (SDL_SubmitGPUCommandBuffer(c)) return 1;
    port_log("%s\n", SDL_GetError());
    return 0;
}

int sdl_dots(const u32 *dots, int w, int h)
{
    SDL_GPUCommandBuffer *c;
    SDL_GPUTexture *screen;
    SDL_GPURenderPass *pass;
    int k, sw = w, sh = h;

    if ((k = begin(&c, &screen, &sw, &sh)) < 1) return k;
    if (take(c, &own[OVERS], dots, w, h) && (pass = pass_on(c, screen))) put(c, pass, own[OVERS].t, 0, 0, 0, sw, sh, w, h, 0, 1, 0), SDL_EndGPURenderPass(pass);
    return SDL_SubmitGPUCommandBuffer(c);
}

void *sdl_device(void) { return dev; }    /* for the arcade version, that draws with them too */
void *sdl_window(void) { return win; }

void sdl_present(void)
{
    static const SDL_GPUPresentMode modes[3] = { SDL_GPU_PRESENTMODE_VSYNC, SDL_GPU_PRESENTMODE_MAILBOX, SDL_GPU_PRESENTMODE_IMMEDIATE };
    static const char *const names[3] = { "off", "on", "on, the newest picture" };
#ifdef _WIN32
    HDC dc = GetDC(0);
    int hertz = GetDeviceCaps(dc, VREFRESH);
#else
    const SDL_DisplayMode *is = SDL_GetCurrentDisplayMode(SDL_GetDisplayForWindow(win));
    int hertz = is ? (int)(is->refresh_rate + 0.5f) : 0;
#endif
    SDL_GPUPresentMode m = modes[options.present == 0 && hertz > 1 && hertz < 59 ? 1 : options.present];       /* the time is this program's: a slower screen is not to stop it */

#ifdef _WIN32
    ReleaseDC(0, dc);
#endif
    if (!SDL_WindowSupportsGPUPresentMode(dev, win, m)) m = SDL_GPU_PRESENTMODE_VSYNC;
    SDL_SetGPUSwapchainParameters(dev, win, SDL_GPU_SWAPCHAINCOMPOSITION_SDR, m);
    port_log("v-sync: %s; the screen is of %d Hz\n", names[m == SDL_GPU_PRESENTMODE_IMMEDIATE ? 0 : m == SDL_GPU_PRESENTMODE_VSYNC ? 1 : 2], hertz);
}

static int make(void)
{
    SDL_GPUGraphicsPipelineCreateInfo p;
    SDL_GPUColorTargetDescription target;
    SDL_GPUSamplerCreateInfo s;
    int i;

    SDL_zero(p), SDL_zero(target), SDL_zero(s);
    p.vertex_shader = shader(0, 0), p.fragment_shader = shader(0, 1);
    if (p.vertex_shader && p.fragment_shader) {
        target.format = SDL_GetGPUSwapchainTextureFormat(dev, win);
        target.blend_state.enable_blend = true;
        target.blend_state.src_color_blendfactor = SDL_GPU_BLENDFACTOR_SRC_ALPHA, target.blend_state.dst_color_blendfactor = SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_ALPHA;
        target.blend_state.src_alpha_blendfactor = target.blend_state.dst_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ONE;
        target.blend_state.color_blend_op = target.blend_state.alpha_blend_op = SDL_GPU_BLENDOP_ADD;
        p.primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
        p.target_info.num_color_targets = 1, p.target_info.color_target_descriptions = &target;
        show = SDL_CreateGPUGraphicsPipeline(dev, &p);
    }
    if (p.vertex_shader) SDL_ReleaseGPUShader(dev, p.vertex_shader);
    if (p.fragment_shader) SDL_ReleaseGPUShader(dev, p.fragment_shader);
    s.address_mode_u = s.address_mode_v = s.address_mode_w = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE;
    for (i = 0; i < 2; i++) s.min_filter = s.mag_filter = i ? SDL_GPU_FILTER_LINEAR : SDL_GPU_FILTER_NEAREST, samplers[i] = SDL_CreateGPUSampler(dev, &s);
    zformat = SDL_GPU_TEXTUREFORMAT_D32_FLOAT;
    if (!SDL_GPUTextureSupportsFormat(dev, zformat, SDL_GPU_TEXTURETYPE_2D, SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET)) return port_log("it has no depth of 32 bits\n"), 0;
    blank = texture(SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, SDL_GPU_TEXTUREUSAGE_SAMPLER, 8, 8);
    if (!show || !samplers[0] || !samplers[1] || !blank || !(game_vs = shader(1, 0)) || !(game_fs = shader(1, 1))) return 0;
    maker_starts();
    return 1;
}

void sdl_none(void)                      /* as if it had never been */
{
    int i;

    if (dev) {
        maker_ends();
        SDL_WaitForGPUIdle(dev);
        if (show) SDL_ReleaseGPUGraphicsPipeline(dev, show);
        if (blank) SDL_ReleaseGPUTexture(dev, blank);
        if (depth) SDL_ReleaseGPUTexture(dev, depth);
        for (i = 0; i < CARD_AIMS; i++) if (aims[i]) SDL_ReleaseGPUTexture(dev, aims[i]);
        if (game_vs) SDL_ReleaseGPUShader(dev, game_vs);
        if (game_fs) SDL_ReleaseGPUShader(dev, game_fs);
        for (i = 0; i < 2; i++) if (samplers[i]) SDL_ReleaseGPUSampler(dev, samplers[i]);
        for (i = 0; i < CARD_SLOTS; i++) if (slots[i]) SDL_ReleaseGPUTexture(dev, slots[i]);
        for (i = 0; i <= OVERS; i++) { if (own[i].t) SDL_ReleaseGPUTexture(dev, own[i].t); if (own[i].way) SDL_ReleaseGPUTransferBuffer(dev, own[i].way); }
        for (i = 0; i < 4 * 3 * 2; i++) if ((&ways[0][0][0])[i]) SDL_ReleaseGPUGraphicsPipeline(dev, (&ways[0][0][0])[i]);
        if (corners) SDL_ReleaseGPUBuffer(dev, corners);
        if (load) SDL_ReleaseGPUTransferBuffer(dev, load);
        if (win) SDL_ReleaseWindowFromGPUDevice(dev, win);
        SDL_DestroyGPUDevice(dev);
    }
#ifdef _WIN32
    if (win) SDL_DestroyWindow(win);
#endif
    dev = 0, win = 0, show = 0, blank = depth = 0, game_vs = game_fs = 0, corners = 0, load = 0, corners_size = load_size = 0, news_n = bytes_n = 0;
    memset(slots, 0, sizeof slots), memset(own, 0, sizeof own), memset(ways, 0, sizeof ways);
    memset(aims, 0, sizeof aims), memset(samplers, 0, sizeof samplers);
}

int sdl_open(void *window, int d3d12, int any, int n)
{
    static int ready;
    const char *driver = d3d12 ? "direct3d12" : "vulkan";
    SDL_PropertiesID p;

    if (!ready) {
        SDL_SetMainReady();
        SDL_SetHint(SDL_HINT_VIDEO_ALLOW_SCREENSAVER, "0");
        if (!SDL_Init(SDL_INIT_VIDEO)) return port_log("SDL: %s\n", SDL_GetError()), 0;
        ready = 1;
    }
    p = SDL_CreateProperties();
    SDL_SetStringProperty(p, SDL_PROP_GPU_DEVICE_CREATE_NAME_STRING, driver);
    SDL_SetBooleanProperty(p, SDL_PROP_GPU_DEVICE_CREATE_SHADERS_SPIRV_BOOLEAN, true);
    SDL_SetBooleanProperty(p, SDL_PROP_GPU_DEVICE_CREATE_SHADERS_DXBC_BOOLEAN, true);
    SDL_SetBooleanProperty(p, SDL_PROP_GPU_DEVICE_CREATE_DEBUGMODE_BOOLEAN, getenv("KOFXI_CHECK") != 0);
    if (options.card) SDL_SetBooleanProperty(p, SDL_PROP_GPU_DEVICE_CREATE_PREFERLOWPOWER_BOOLEAN, options.card == 1);
    /* nothing here needs what the older cards do not have */
    SDL_SetBooleanProperty(p, SDL_PROP_GPU_DEVICE_CREATE_FEATURE_CLIP_DISTANCE_BOOLEAN, false);
    SDL_SetBooleanProperty(p, SDL_PROP_GPU_DEVICE_CREATE_FEATURE_DEPTH_CLAMPING_BOOLEAN, false);
    SDL_SetBooleanProperty(p, SDL_PROP_GPU_DEVICE_CREATE_FEATURE_INDIRECT_DRAW_FIRST_INSTANCE_BOOLEAN, false);
    SDL_SetBooleanProperty(p, SDL_PROP_GPU_DEVICE_CREATE_FEATURE_ANISOTROPY_BOOLEAN, false);
    SDL_SetBooleanProperty(p, SDL_PROP_GPU_DEVICE_CREATE_D3D12_ALLOW_FEWER_RESOURCE_SLOTS_BOOLEAN, true);
    SDL_SetBooleanProperty(p, SDL_PROP_GPU_DEVICE_CREATE_VULKAN_REQUIRE_HARDWARE_ACCELERATION_BOOLEAN, !any);  /* without a card it is slower than gs.c */
    dev = SDL_CreateGPUDeviceWithProperties(p);
    SDL_DestroyProperties(p);
    if (dev) {
        sdl_took = 1;
#ifdef _WIN32
        LONG_PTR proc;
        proc = GetWindowLongPtrA(window, GWLP_WNDPROC);
        p = SDL_CreateProperties();
        SDL_SetPointerProperty(p, SDL_PROP_WINDOW_CREATE_WIN32_HWND_POINTER, window);
        win = SDL_CreateWindowWithProperties(p);
        SDL_DestroyProperties(p);
        SetWindowLongPtrA(window, GWLP_WNDPROC, proc);         /* SDL had put itself before it */
#else
        win = window;                       /* it is window_sdl.c's: it stays */
#endif
    }
    if (dev && win && SDL_ClaimWindowForGPUDevice(dev, win) && make()) {
        if (card_open(&card_sdl, n)) {
            SDL_SetGPUAllowedFramesInFlight(dev, 1);        /* the newest picture, not one that was waiting */
            sdl_present();
            snprintf(sdl_name, sizeof sdl_name, "%s: %s", d3d12 ? "DIRECT3D 12" : "VULKAN", SDL_GetStringProperty(SDL_GetGPUDeviceProperties(dev), SDL_PROP_GPU_DEVICE_NAME_STRING, "?"));
            return 1;
        }
    }
    port_log("%s: %s\n", driver, SDL_GetError());
    sdl_none();
    return 0;
}
#endif
