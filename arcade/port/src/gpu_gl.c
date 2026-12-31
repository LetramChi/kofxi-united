/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* gpu_gl.c - the graphics card through OpenGL 2 and framebuffer objects: the cards from about 2006 on, that
 * have neither Vulkan nor Direct3D 12. It does the same as gpu_sdl.c, by the rules of raster.c. */
#include <windows.h>
#include <GL/gl.h>
#include <GL/glext.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "gfx.h"
#include "gpu.h"
#include "options.h"
#include "over.h"
#include "shaders.h"
#include "swap.h"
#include "net.h"

#define CALLS \
    X(PFNGLCREATESHADERPROC, CreateShader) X(PFNGLSHADERSOURCEPROC, ShaderSource) X(PFNGLCOMPILESHADERPROC, CompileShader) \
    X(PFNGLGETSHADERIVPROC, GetShaderiv) X(PFNGLGETSHADERINFOLOGPROC, GetShaderInfoLog) X(PFNGLCREATEPROGRAMPROC, CreateProgram) \
    X(PFNGLATTACHSHADERPROC, AttachShader) X(PFNGLBINDATTRIBLOCATIONPROC, BindAttribLocation) X(PFNGLLINKPROGRAMPROC, LinkProgram) \
    X(PFNGLGETPROGRAMIVPROC, GetProgramiv) X(PFNGLUSEPROGRAMPROC, UseProgram) X(PFNGLGETUNIFORMLOCATIONPROC, GetUniformLocation) \
    X(PFNGLUNIFORM1IPROC, Uniform1i) X(PFNGLUNIFORM2FPROC, Uniform2f) X(PFNGLUNIFORM4FPROC, Uniform4f) \
    X(PFNGLVERTEXATTRIBPOINTERPROC, VertexAttribPointer) X(PFNGLENABLEVERTEXATTRIBARRAYPROC, EnableVertexAttribArray) \
    X(PFNGLGENBUFFERSPROC, GenBuffers) X(PFNGLBINDBUFFERPROC, BindBuffer) X(PFNGLBUFFERDATAPROC, BufferData) \
    X(PFNGLACTIVETEXTUREPROC, ActiveTexture) X(PFNGLBLENDFUNCSEPARATEPROC, BlendFuncSeparate) \
    X(PFNGLGENFRAMEBUFFERSPROC, GenFramebuffers) X(PFNGLBINDFRAMEBUFFERPROC, BindFramebuffer) \
    X(PFNGLFRAMEBUFFERTEXTURE2DPROC, FramebufferTexture2D) X(PFNGLGENRENDERBUFFERSPROC, GenRenderbuffers) \
    X(PFNGLBINDRENDERBUFFERPROC, BindRenderbuffer) X(PFNGLRENDERBUFFERSTORAGEPROC, RenderbufferStorage) \
    X(PFNGLFRAMEBUFFERRENDERBUFFERPROC, FramebufferRenderbuffer) X(PFNGLCHECKFRAMEBUFFERSTATUSPROC, CheckFramebufferStatus)
#define X(type, name) static type p##name;
CALLS
#undef X

typedef struct { float x, y, z, q, u, v; DWORD col, off; BYTE how[4]; float edges[4]; } CORNER;
typedef struct CARD_TEX {
    struct CARD_TEX *next, **self;
    TEX *of;
    GLuint t;
} CARD_TEX;
static CARD_TEX *textures;
static HWND win, own;                   /* own: a hidden one, for tests */
static HDC dc;
static HGLRC rc;
static GLuint game, show, corners, target, scene, zbuffer, palette, blank, picture, layers[OVERS];
static GLint game_size, show_size, show_what;
static int scene_times, most_times;     /* scene's size: times 640 x 480 */
static CORNER *list;
static int list_room;

static GLuint program(const char *vertex, const char *fragment)
{
    static const char *const at[6] = { "at", "uv", "col", "off", "how", "edge" };
    GLuint p = pCreateProgram();
    GLint ok;
    char wrong[600];
    int i;

    for (i = 0; i < 2; i++) {
        const char *text = i ? fragment : vertex;
        GLuint s = pCreateShader(i ? GL_FRAGMENT_SHADER : GL_VERTEX_SHADER);
        pShaderSource(s, 1, &text, 0);
        pCompileShader(s);
        pGetShaderiv(s, GL_COMPILE_STATUS, &ok);
        if (!ok) {
            pGetShaderInfoLog(s, sizeof wrong, 0, wrong);
            fprintf(stderr, "OpenGL's compiler: %s\n", wrong);
            return 0;
        }
        pAttachShader(p, s);
    }
    for (i = 0; i < 6; i++) pBindAttribLocation(p, i, at[i]);
    pLinkProgram(p);
    pGetProgramiv(p, GL_LINK_STATUS, &ok);
    return ok ? p : 0;
}

static GLuint texture(int inside, int format, int w, int h)
{
    GLuint t;

    glGenTextures(1, &t);
    glBindTexture(GL_TEXTURE_2D, t);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexImage2D(GL_TEXTURE_2D, 0, inside, w, h, 0, format, GL_UNSIGNED_BYTE, 0);
    return t;
}

static int make_scene(int times)
{
    if (times > most_times) times = most_times;
    if (times == scene_times) return 1;
    glBindTexture(GL_TEXTURE_2D, scene);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, 640 * times, 480 * times, 0, GL_BGRA, GL_UNSIGNED_BYTE, 0);
    pBindRenderbuffer(GL_RENDERBUFFER, zbuffer);
    pRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, 640 * times, 480 * times);
    scene_times = times;
    pBindFramebuffer(GL_FRAMEBUFFER, target);
    return pCheckFramebufferStatus(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE;
}

static int make(void)
{
    GLint most;
    int i;

    glGetIntegerv(GL_MAX_TEXTURE_SIZE, &most);
    most_times = most / 640;
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glDisable(GL_DITHER);
    if (!(game = program(game_gl_vert, game_gl_frag)) || !(show = program(show_gl_vert, show_gl_frag))) return 0;
    game_size = pGetUniformLocation(game, "size");
    pUseProgram(game);
    pUniform1i(pGetUniformLocation(game, "t"), 0);
    pUniform1i(pGetUniformLocation(game, "colours"), 1);
    show_size = pGetUniformLocation(show, "size");
    show_what = pGetUniformLocation(show, "what");
    pUseProgram(show);
    pUniform1i(pGetUniformLocation(show, "t"), 0);
    pGenBuffers(1, &corners);
    scene_times = 1;
    scene = texture(GL_RGBA8, GL_BGRA, 640, 480);
    picture = texture(GL_RGBA8, GL_BGRA, 640, 480);
    palette = texture(GL_RGBA8, GL_BGRA, 1024, 1);
    blank = texture(GL_RGBA8, GL_BGRA, 8, 8);
    for (i = 0; i < OVERS; i++) {
        layers[i] = texture(GL_RGBA8, GL_BGRA, 8, 8);
        over[i].fresh = 1;
    }
    pGenRenderbuffers(1, &zbuffer);
    pBindRenderbuffer(GL_RENDERBUFFER, zbuffer);
    pRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, 640, 480);
    pGenFramebuffers(1, &target);
    pBindFramebuffer(GL_FRAMEBUFFER, target);
    pFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, scene, 0);
    pFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, zbuffer);
    if (pCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) return 0;
    pBindFramebuffer(GL_FRAMEBUFFER, 0);
    return glGetError() == GL_NO_ERROR;
}

static void let_go(CARD_TEX *c)
{
    glDeleteTextures(1, &c->t);
    if (c->next) c->next->self = c->self;
    *c->self = c->next;
    c->of->card = 0;
    free(c);
}

static void gl_forget(TEX *t) { if (t->card) let_go(t->card); }

static void gl_close(void)
{
    if (rc) {
        wglMakeCurrent(dc, rc);         /* the names of its textures are of nobody else */
        while (textures) let_go(textures);
        wglMakeCurrent(0, 0);
        wglDeleteContext(rc);           /* and all that was made in it */
    }
    if (dc) ReleaseDC(win, dc);
    if (own) DestroyWindow(own);
    free(list);
    win = own = 0; dc = 0; rc = 0; list = 0; list_room = 0;
    gfx_parts = 0;
}

static void gl_present(void) { swap_again(); }

static void *call(const char *name)
{
    char s[60];
    void *p;

    sprintf(s, "gl%s", name);
    if ((p = (void *)wglGetProcAddress(s))) return p;
    strcat(s, "EXT");                   /* framebuffers, before OpenGL 3 */
    return (void *)wglGetProcAddress(s);
}

static int gl_open(void *window, int renderer, int any)
{
    PIXELFORMATDESCRIPTOR f = { sizeof f, 1, PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER, PFD_TYPE_RGBA, 24 };
    const char *card, *version;
    int have = 1, i;

    if (!(win = window)) win = own = CreateWindowA("STATIC", "", WS_POPUP, 0, 0, 64, 64, 0, 0, GetModuleHandleA(0), 0);
    dc = GetDC(win);
    if ((i = ChoosePixelFormat(dc, &f))) {
        PIXELFORMATDESCRIPTOR got;
        DescribePixelFormat(dc, i, sizeof got, &got);
        /* Windows' own, without a driver: OpenGL 1.1, by the processor */
        if ((got.dwFlags & PFD_GENERIC_FORMAT) && !(got.dwFlags & PFD_GENERIC_ACCELERATED)) i = 0;
    }
    if (!i) {
        fprintf(stderr, "OpenGL: there is no driver\n");
        gl_close();
        return 0;
    }
    if (window) gpu_took = 2;
    if ((!GetPixelFormat(dc) && !SetPixelFormat(dc, i, &f)) || !(rc = wglCreateContext(dc)) || !wglMakeCurrent(dc, rc)) {
        fprintf(stderr, "OpenGL: it does not start (%lu)\n", GetLastError());
        gl_close();
        return 0;
    }
    card = (const char *)glGetString(GL_RENDERER);
    version = (const char *)glGetString(GL_VERSION);
#define X(type, name) if (!(p##name = (type)call(#name))) have = 0;
    CALLS
#undef X
    if (!have || !version || atof(version) < 2 || !make()) {
        fprintf(stderr, "OpenGL: %s, version %s: it is not enough\n", card ? card : "?", version ? version : "?");
        gl_close();
        return 0;
    }
    gl_present();
    snprintf(gpu_what, sizeof gpu_what, "OPENGL: %s", card);
    gfx_parts = window != 0;
    return 1;
}

static int indexed(const TEX *t) { int k = t->type >> 8 & 0xFF; return k >= 5 && k <= 8; }

/* its place in the card */
static CARD_TEX *place_of(TEX *t)
{
    CARD_TEX *c = t->card;

    if (c) return c;
    if (!(c = calloc(1, sizeof *c))) return 0;
    c->t = indexed(t) ? texture(GL_LUMINANCE8, GL_LUMINANCE, t->w, t->h) : texture(GL_RGBA8, GL_BGRA, t->w, t->h);
    c->of = t;
    c->self = &textures;
    if ((c->next = textures)) c->next->self = &c->next;
    textures = c;
    t->card = c;
    t->fresh = 1; t->sent = 0;
    return c;
}

/* the texture, as it is now: what the card has not got yet */
static GLuint card_of(TEX *t)
{
    CARD_TEX *c = place_of(t);

    if (!c) return 0;
    if (t->fresh) {
        int h = (t->rows ? t->rows : t->h) - t->sent;
        glBindTexture(GL_TEXTURE_2D, c->t);
        if (indexed(t)) {
            int i, n = t->w * h;
            BYTE *b = malloc(n);
            if (!b) return 0;
            for (i = 0; i < n; i++) b[i] = t->pix[t->w * t->sent + i];
            glTexSubImage2D(GL_TEXTURE_2D, 0, 0, t->sent, t->w, h, GL_LUMINANCE, GL_UNSIGNED_BYTE, b);
            free(b);
        } else {
            glTexSubImage2D(GL_TEXTURE_2D, 0, 0, t->sent, t->w, h, GL_BGRA, GL_UNSIGNED_BYTE, t->pix + t->w * t->sent);
        }
        t->fresh = t->sent = 0;
    }
    return c->t;
}

/* and some rows of one that comes later, 2 MB, or 6, as gpu_sdl.c does: the signs of the fight, all at once, were 40 ms */
static void some_rows(void)
{
    int hurry, rows;
    TEX *t = gfx_soon(&hurry);
    CARD_TEX *c = t && t->fresh ? place_of(t) : 0;

    if (!c) return;
    rows = ((hurry ? 6 : 2) << 20) / (t->w * 4);
    if (rows > (int)t->h - t->sent) rows = t->h - t->sent;
    glBindTexture(GL_TEXTURE_2D, c->t);
    glTexSubImage2D(GL_TEXTURE_2D, 0, 0, t->sent, t->w, rows, GL_BGRA, GL_UNSIGNED_BYTE, t->pix + t->w * t->sent);
    if ((t->sent += rows) == (int)t->h) t->fresh = t->sent = 0;
}

/* Ninja's numbers for a factor. As the alpha's, one of the colour's is the alpha's: OpenGL does it so */
static GLenum factor(int mode)
{
    static const GLenum f[11] = { GL_ZERO, GL_ZERO, GL_DST_ALPHA, GL_DST_COLOR, GL_ONE_MINUS_DST_ALPHA, GL_ONE_MINUS_DST_COLOR,
                                  GL_ONE_MINUS_SRC_ALPHA, GL_ONE_MINUS_SRC_COLOR, GL_SRC_ALPHA, GL_SRC_COLOR, GL_ONE };
    return mode < 0 || mode > 10 ? GL_ZERO : f[mode];
}

static void arrays(void)
{
    int i;

    pBindBuffer(GL_ARRAY_BUFFER, corners);
    pVertexAttribPointer(0, 4, GL_FLOAT, 0, sizeof(CORNER), (void *)offsetof(CORNER, x));
    pVertexAttribPointer(1, 2, GL_FLOAT, 0, sizeof(CORNER), (void *)offsetof(CORNER, u));
    pVertexAttribPointer(2, 4, GL_UNSIGNED_BYTE, 1, sizeof(CORNER), (void *)offsetof(CORNER, col));
    pVertexAttribPointer(3, 4, GL_UNSIGNED_BYTE, 1, sizeof(CORNER), (void *)offsetof(CORNER, off));
    pVertexAttribPointer(4, 4, GL_UNSIGNED_BYTE, 0, sizeof(CORNER), (void *)offsetof(CORNER, how));
    pVertexAttribPointer(5, 4, GL_FLOAT, 0, sizeof(CORNER), (void *)offsetof(CORNER, edges));
    for (i = 0; i < 6; i++) pEnableVertexAttribArray(i);
}

/* the last frame, in scene, its first line first. 0: it could not be */
static int draw_game(int times)
{
    const STRIP *before = 0;
    GLuint tex = 0;
    CORNER *c;
    int i, k, n = 0, first = 0, some = 0;

    if (!make_scene(times)) return 0;
    gfx_hd(times);
    for (i = 0; i < gfx_sorted_n; i++) if (gfx_sorted[i]->n > 2) n += (gfx_sorted[i]->n - 2) * 3;
    if (n > list_room) {
        free(list);
        if (!(list = malloc(n * 2 * sizeof *list))) { list_room = 0; return 0; }
        list_room = n * 2;
    }
    for (c = list, i = 0; i < gfx_sorted_n; i++) {
        const STRIP *s = gfx_sorted[i];
        const VTX *g = &gfx_vtx[s->first];
        int level = 1;                  /* it does not need perspective */
        float edges[4];

        gfx_edges(s, scene_times, edges);
        for (k = 1; k < s->n; k++) if (g[k].z != g[0].z) level = 0;
        for (k = 0; k < (s->n - 2) * 3; k++, c++) {
            const VTX *p = &g[k / 3 + k % 3];
            c->x = p->x; c->y = p->y; c->z = p->z / (1 + (p->z < 0 ? -p->z : p->z));
            c->q = level || p->z <= 0 ? 1 : p->z;
            c->u = p->u; c->v = p->v; c->col = p->col; c->off = p->off;
            memcpy(c->edges, edges, sizeof edges);
            c->how[0] = !s->tex ? 0 : indexed(s->tex) ? 2 : 1;
            c->how[1] = (s->filter != 0) + (s->clamp != 0) * 2;
            c->how[2] = !s->trans ? 1 : s->src == 8 && s->dst == 6 ? 2 : 0;
            c->how[3] = !s->tex ? 0 : s->bank & ((s->tex->type >> 8 & 0xFF) < 7 ? 63 : 48);
        }
    }
    pActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, palette);
    glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, 1024, 1, GL_BGRA, GL_UNSIGNED_BYTE, gfx_colours);
    pActiveTexture(GL_TEXTURE0);

    pBindFramebuffer(GL_FRAMEBUFFER, target);
    glViewport(0, 0, 640 * scene_times, 480 * scene_times);
    glDepthMask(1);
    glClearColor((gfx_back[0] >> 16 & 255) / 255.0f, (gfx_back[0] >> 8 & 255) / 255.0f, (gfx_back[0] & 255) / 255.0f, 1);
    glClearDepth(0);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_GEQUAL);
    pUseProgram(game);
    arrays();
    pBufferData(GL_ARRAY_BUFFER, n * sizeof *list, list, GL_STREAM_DRAW);
    for (i = 0; i <= gfx_sorted_n; i++) {       /* what goes on with the same texture goes together */
        const STRIP *s = i < gfx_sorted_n ? gfx_sorted[i] : 0;
        GLuint t;

        if (s && s->n < 3) continue;
        if (!s || !before || s->tex != before->tex || s->trans != before->trans || s->src != before->src || s->dst != before->dst) {
            if (some) glDrawArrays(GL_TRIANGLES, first, some);
            first += some;
            some = 0;
            if (!s) break;
            if (!(t = s->tex ? card_of(s->tex) : blank)) return 0;
            glBindTexture(GL_TEXTURE_2D, t);
            if (t != tex) pUniform2f(game_size, s->tex ? s->tex->w : 8, s->tex ? s->tex->h : 8);
            tex = t;
            glDepthMask(!s->trans);
            if (s->trans) {
                glEnable(GL_BLEND);
                pBlendFuncSeparate(factor(s->src), factor(s->dst), factor(s->src), factor(s->dst));
            } else {
                glDisable(GL_BLEND);
            }
            before = s;
        }
        some += (s->n - 2) * 3;
    }
    glDisable(GL_BLEND);
    glDisable(GL_DEPTH_TEST);
    some_rows();
    return 1;
}

/* the program show, with the texture that is bound */
static void put(int x, int y, int w, int h, int sh, float wide, float high, float what, float fade, float times)
{
    glViewport(x, sh - h - y, w, h);
    pUniform4f(show_size, wide, high, w, h);
    pUniform4f(show_what, what, fade, times, 0);
    glDrawArrays(GL_TRIANGLES, 0, 3);
}

/* what the port draws (over.c) */
static void layer(int i, int sh)
{
    LAYER *l = &over[i];

    if (!l->dots) return;
    glBindTexture(GL_TEXTURE_2D, layers[i]);
    if (l->fresh) glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, l->w, l->h, 0, GL_BGRA, GL_UNSIGNED_BYTE, l->dots);
    l->fresh = 0;
    glEnable(GL_BLEND);
    pBlendFuncSeparate(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA, GL_ONE, GL_ONE);
    put(l->x, l->y, l->w * l->times, l->h * l->times, sh, l->w, l->h, 6, 1, 1);
    glDisable(GL_BLEND);
}

static int gl_show(int w, int h)
{
    static const float all[3][2] = { { 0, 0 }, { 2, 0 }, { 0, 2 } };
    CORNER c[3];
    float fade = 1;
    GLuint t = picture;
    int sw = w, sh = h, x, y, i, times = 1, smooth = options.filter > 1 ? GL_LINEAR : GL_NEAREST;

    if (!w || !h) return 1;                     /* the window is minimized */
    if (gfx_waiting) {
        if (!draw_game(gpu_times(sw, sh))) return 0;
        t = scene;
        times = scene_times;
        if (gfx_fade < 1.0f) fade = gfx_fade < 0 ? 0 : gfx_fade;
    }
    pBindFramebuffer(GL_FRAMEBUFFER, 0);
    glBindTexture(GL_TEXTURE_2D, t);
    if (t == picture) glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, 640, 480, GL_BGRA, GL_UNSIGNED_BYTE, gfx_screen);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, smooth);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, smooth);
    glViewport(0, 0, sw, sh);
    glClearColor(0, 0, 0, 1);
    glClear(GL_COLOR_BUFFER_BIT);
    pUseProgram(show);
    memset(c, 0, sizeof c);
    for (i = 0; i < 3; i++) { c[i].x = all[i][0]; c[i].y = all[i][1]; }
    arrays();
    pBufferData(GL_ARRAY_BUFFER, sizeof c, c, GL_STREAM_DRAW);
    over_frame(sw, sh);
    layer(OVER_ART, sh);
    glBindTexture(GL_TEXTURE_2D, t);
    over_place(sw, sh, &x, &y, &w, &h);
    put(x, y, w, h, sh, 640 * times, 480 * times, options.filter, fade, times);
    for (i = OVER_ART + 1; i < OVERS; i++) layer(i, sh);
    if (!swap_picture(dc, options.present, net_on())) return 0;        /* online, each picture as soon as it can be */
    return glGetError() != GL_OUT_OF_MEMORY;
}

static int gl_draw(unsigned long *out, int times)
{
    if (!draw_game(times) || scene_times != times) return 0;
    glReadPixels(0, 0, 640 * times, 480 * times, GL_BGRA, GL_UNSIGNED_BYTE, out);
    return glGetError() == GL_NO_ERROR;
}

const CARD card_gl = { gl_open, gl_close, gl_show, gl_present, gl_forget, gl_draw };

#ifdef KOFXI_UNITED
void gl_here(void) { if (rc) wglMakeCurrent(dc, rc); }          /* the other version may have used its own */
#endif
