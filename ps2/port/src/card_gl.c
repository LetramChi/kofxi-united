/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* card_gl.c - the graphics card, with OpenGL 3.0 (see card.c). The sums are the console's, in whole numbers: shaders/game.src. The context
 * is the one of the thread that calls. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port.h"
#ifdef _WIN32
#include <windows.h>
#include <GL/gl.h>
#include "shaders.h"

#define APIS(F) \
    F(GLuint, CreateShader, (GLenum)) F(void, ShaderSource, (GLuint, GLsizei, const char **, const GLint *)) F(void, CompileShader, (GLuint)) \
    F(void, GetShaderiv, (GLuint, GLenum, GLint *)) F(void, GetShaderInfoLog, (GLuint, GLsizei, GLsizei *, char *)) F(GLuint, CreateProgram, (void)) \
    F(void, AttachShader, (GLuint, GLuint)) F(void, LinkProgram, (GLuint)) F(void, GetProgramiv, (GLuint, GLenum, GLint *)) F(void, UseProgram, (GLuint)) \
    F(void, BindAttribLocation, (GLuint, GLuint, const char *)) F(GLint, GetUniformLocation, (GLuint, const char *)) F(void, Uniform1i, (GLint, GLint)) \
    F(void, Uniform4i, (GLint, GLint, GLint, GLint, GLint)) F(void, Uniform1f, (GLint, GLfloat)) \
    F(void, GenBuffers, (GLsizei, GLuint *)) F(void, BindBuffer, (GLenum, GLuint)) F(void, BufferData, (GLenum, INT_PTR, const void *, GLenum)) \
    F(void, EnableVertexAttribArray, (GLuint)) F(void, DisableVertexAttribArray, (GLuint)) F(void, VertexAttribPointer, (GLuint, GLint, GLenum, GLboolean, GLsizei, const void *)) \
    F(void, GenFramebuffers, (GLsizei, GLuint *)) F(void, BindFramebuffer, (GLenum, GLuint)) F(void, FramebufferTexture2D, (GLenum, GLenum, GLenum, GLuint, GLint)) \
    F(GLenum, CheckFramebufferStatus, (GLenum)) F(void, BlendEquation, (GLenum)) F(void, BlitFramebuffer, (GLint, GLint, GLint, GLint, GLint, GLint, GLint, GLint, GLbitfield, GLenum))
#define DECLARE(r, n, a) static r (APIENTRY *gl##n) a;
APIS(DECLARE)
static void (APIENTRY *glClipControl)(GLenum, GLenum);     /* not all have it */

#define WIDE 640
#define HIGH 480
#define AIMS CARD_AIMS
#define SLOTS CARD_SLOTS
static GLuint program, buffer, slots[SLOTS], aim_fb[AIMS], aim_tex[AIMS], depth;
static int slot_w[SLOTS], slot_h[SLOTS], uni_how, uni_test, uni_deep, times;
static GLuint shader(GLenum kind, const char *text)
{
    GLuint s = glCreateShader(kind);
    GLint ok = 0;
    char why[600] = "";

    glShaderSource(s, 1, &text, 0), glCompileShader(s), glGetShaderiv(s, 0x8B81, &ok);
    if (!ok) glGetShaderInfoLog(s, sizeof why, 0, why), port_log("the card does not take the shader: %s\n", why);
    return ok ? s : 0;
}

static int gl_size(int n)
{
    int i, ok = 1;

    times = n;
    glBindTexture(GL_TEXTURE_2D, depth);
    glTexImage2D(GL_TEXTURE_2D, 0, 0x8CAC /* DEPTH_COMPONENT32F */, WIDE * n, HIGH * n, 0, GL_DEPTH_COMPONENT, GL_FLOAT, 0);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST), glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    for (i = 0; i < AIMS; i++) {
        glBindTexture(GL_TEXTURE_2D, aim_tex[i]);
        glTexImage2D(GL_TEXTURE_2D, 0, 0x881A /* RGBA16F: the console blends with up to twice a colour */, WIDE * n, HIGH * n, 0, GL_RGBA, GL_FLOAT, 0);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR), glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, 0x812F), glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, 0x812F);
        glBindFramebuffer(0x8D40, aim_fb[i]);
        glFramebufferTexture2D(0x8D40, 0x8CE0, GL_TEXTURE_2D, aim_tex[i], 0);
        glFramebufferTexture2D(0x8D40, 0x8D00, GL_TEXTURE_2D, depth, 0);
        if (glCheckFramebufferStatus(0x8D40) != 0x8CD5) ok = 0;
        glClearColor(0, 0, 0, 1), glDepthMask(1), glClearDepth(1), glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    }
    glBindFramebuffer(0x8D40, 0);
    return ok && !glGetError();
}

static const CARD card_gl;
int gl_open(int n)
{
    GLuint v, f;
    GLint ok = 0;

#define LOAD(r, n, a) *(PROC *)&gl##n = wglGetProcAddress("gl" #n); if (!gl##n) return 0;
    APIS(LOAD)
    *(PROC *)&glClipControl = wglGetProcAddress("glClipControl");
    if (!(v = shader(0x8B31, game_gl_vert)) || !(f = shader(0x8B30, game_gl_frag))) return 0;
    program = glCreateProgram();
    glAttachShader(program, v), glAttachShader(program, f);
    glBindAttribLocation(program, 0, "place"), glBindAttribLocation(program, 1, "look"), glBindAttribLocation(program, 2, "colour");
    glLinkProgram(program), glGetProgramiv(program, 0x8B82, &ok);
    if (!ok) return 0;
    uni_how = glGetUniformLocation(program, "how"), uni_test = glGetUniformLocation(program, "test"), uni_deep = glGetUniformLocation(program, "deep");
    if (slots[0]) glDeleteTextures(SLOTS, slots), glDeleteTextures(AIMS, aim_tex), glDeleteTextures(1, &depth);     /* another card has drawn meanwhile: all is made again */
    memset(slot_w, 0, sizeof slot_w), memset(slot_h, 0, sizeof slot_h);
    glGenBuffers(1, &buffer), glGenTextures(SLOTS, slots), glGenTextures(AIMS, aim_tex), glGenTextures(1, &depth), glGenFramebuffers(AIMS, aim_fb);
    while (glGetError()) {}
    return card_open(&card_gl, n);
}

static void gl_texture(int slot, int w, int h, int y, int rows, const u32 *dots)
{
    glBindTexture(GL_TEXTURE_2D, slots[slot]);
    if (!dots) { glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, 0), slot_w[slot] = slot_h[slot] = 1; return; }     /* nobody wants it */
    if (slot_w[slot] == w && slot_h[slot] == h) { glTexSubImage2D(GL_TEXTURE_2D, 0, 0, y, w, rows, GL_RGBA, GL_UNSIGNED_BYTE, dots); return; }
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST), glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, rows == h ? dots : 0);
    if (rows != h) glTexSubImage2D(GL_TEXTURE_2D, 0, 0, y, w, rows, GL_RGBA, GL_UNSIGNED_BYTE, dots);
    slot_w[slot] = w, slot_h[slot] = h;
}

static void gl_draw(const CARD_BATCH *batches, int batches_n, const CARD_DOT *dots, int dots_n)
{
    int i, aim = -1, tex = -1;
    CARD_HOW was;
    void (APIENTRY *uniform2i)(GLint, GLint, GLint), (APIENTRY *uniform2f)(GLint, GLfloat, GLfloat);
    static PROC two[2];

    if (!two[0]) two[0] = wglGetProcAddress("glUniform2i"), two[1] = wglGetProcAddress("glUniform2f");
    *(PROC *)&uniform2i = two[0], *(PROC *)&uniform2f = two[1];
    glDisable(GL_TEXTURE_2D);
    glUseProgram(program);
    if (glClipControl) glClipControl(0x8CA1, 0x935F);       /* depth from 0 to 1: nothing is lost on the way */
    uniform2f(uni_deep, glClipControl ? 1 : 0, (0.5f - 1 / 32.0f) / times);     /* the first of the dots into which each is split falls where the console's was */
    glViewport(0, 0, WIDE * times, HIGH * times);
    glBindBuffer(0x8892, buffer);
    glBufferData(0x8892, dots_n * sizeof *dots, dots, 0x88E0);
    for (i = 0; i < 3; i++) glEnableVertexAttribArray(i);
    glVertexAttribPointer(0, 3, GL_FLOAT, 0, sizeof *dots, (void *)0);
    glVertexAttribPointer(1, 2, GL_FLOAT, 0, sizeof *dots, (void *)12);
    glVertexAttribPointer(2, 4, GL_UNSIGNED_BYTE, 0, sizeof *dots, (void *)20);
    memset(&was, 0xFF, sizeof was);
    for (i = 0; i < batches_n; i++) {
        const CARD_HOW *h = &batches[i].how;
        int k = card_aim(h->fbp);
        if (k != aim) {
            float paint[4], deep;
            int clean = card_clears(&batches[i], batches_n - i, dots, paint, &deep);
            glBindFramebuffer(0x8D40, aim_fb[aim = k]);
            if (clean) {
                glClearColor(paint[0], paint[1], paint[2], paint[3]), glClearDepth(deep), glDepthMask(1), glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
                memset(&was, 0xFF, sizeof was), i += clean - 1;
                continue;
            }
        }
        if (h->look && h->slot != tex) glBindTexture(GL_TEXTURE_2D, slots[tex = h->slot]);
        if (h->look != was.look || h->modulate != was.modulate || h->own_alpha != was.own_alpha || h->blend != was.blend) glUniform4i(uni_how, h->look, h->modulate, h->own_alpha, h->blend);
        if (h->test != was.test || h->against != was.against) uniform2i(uni_test, h->test, h->against);
        if (h->blend != was.blend) {
            if (h->blend) glEnable(GL_BLEND); else glDisable(GL_BLEND);
            glBlendEquation(h->blend == 2 ? 0x8007 : h->blend == 3 ? 0x8008 : 0x8006);     /* the lesser, the greater, the sum */
            glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
        }
        if (h->ztest != was.ztest || h->zwrite != was.zwrite) {
            if (h->ztest || h->zwrite) glEnable(GL_DEPTH_TEST); else glDisable(GL_DEPTH_TEST);
            glDepthFunc(h->ztest == 2 ? GL_LEQUAL : h->ztest == 3 ? GL_LESS : GL_ALWAYS), glDepthMask(h->zwrite);
        }
        glDrawArrays(GL_TRIANGLES, batches[i].first, batches[i].n);
        was = *h;
    }
    for (i = 0; i < 3; i++) glDisableVertexAttribArray(i);
    if (glClipControl) glClipControl(0x8CA1, 0x935E);
    glBindBuffer(0x8892, 0), glUseProgram(0), glBindFramebuffer(0x8D40, 0);
    glDisable(GL_BLEND), glDisable(GL_DEPTH_TEST), glBlendEquation(0x8006), glDepthMask(1);
}

unsigned gl_picture(void) { return aim_tex[card_seen()]; }      /* the texture with what is to be seen */

static void gl_read(u32 *to)                     /* tests: the picture, in the console's size */
{
    static u32 *all;
    int x, y, w = WIDE * times;

    all = realloc(all, w * HIGH * times * 4);
    glBindFramebuffer(0x8D40, aim_fb[card_seen()]);
    glReadPixels(0, 0, w, HIGH * times, GL_RGBA, GL_UNSIGNED_BYTE, all);
    glBindFramebuffer(0x8D40, 0);
    for (y = 0; y < HIGH; y++) for (x = 0; x < WIDE; x++) to[y * WIDE + x] = all[y * times * w + x * times] & 0xFFFFFF;
}
static const CARD card_gl = { gl_size, gl_texture, gl_draw, gl_read };
#endif
