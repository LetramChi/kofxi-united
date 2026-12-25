/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* show_gl.c - how the picture goes to the window, with OpenGL: the filters (shaders/show.src), for the picture the card has
 * drawn and for the processor's too.
 *   part: where in the texture the picture is, and how much of it it takes */
#ifdef _WIN32
#include <windows.h>
#include <GL/gl.h>
#include "port.h"
#include "options.h"
#include "shaders.h"

#define APIS(F) \
    F(GLuint, CreateShader, (GLenum)) F(void, ShaderSource, (GLuint, GLsizei, const char **, const GLint *)) F(void, CompileShader, (GLuint)) \
    F(void, GetShaderiv, (GLuint, GLenum, GLint *)) F(void, GetShaderInfoLog, (GLuint, GLsizei, GLsizei *, char *)) F(GLuint, CreateProgram, (void)) \
    F(void, AttachShader, (GLuint, GLuint)) F(void, LinkProgram, (GLuint)) F(void, GetProgramiv, (GLuint, GLenum, GLint *)) F(void, UseProgram, (GLuint)) \
    F(GLint, GetUniformLocation, (GLuint, const char *)) F(void, Uniform4f, (GLint, GLfloat, GLfloat, GLfloat, GLfloat))
#define DECLARE(r, n, a) static r (APIENTRY *gl##n) a;
APIS(DECLARE)

static GLuint program;
static GLint uni_size, uni_what, uni_part;

static int make(void)
{
    static const GLenum kind[2] = { 0x8B31, 0x8B30 };
    GLint ok = 0;
    int i;

#define LOAD(r, n, a) *(PROC *)&gl##n = wglGetProcAddress("gl" #n); if (!gl##n) return 0;
    APIS(LOAD)
    program = glCreateProgram();
    for (i = 0; i < 2; i++) {
        const char *text = i ? show_gl_frag : show_gl_vert;
        GLuint s = glCreateShader(kind[i]);
        glShaderSource(s, 1, &text, 0), glCompileShader(s), glGetShaderiv(s, 0x8B81, &ok);
        if (!ok) { char why[600] = ""; glGetShaderInfoLog(s, sizeof why, 0, why), port_log("the card does not take the filters: %s\n", why); return 0; }
        glAttachShader(program, s);
    }
    glLinkProgram(program), glGetProgramiv(program, 0x8B82, &ok);
    if (!ok) return 0;
    uni_size = glGetUniformLocation(program, "size"), uni_what = glGetUniformLocation(program, "what"), uni_part = glGetUniformLocation(program, "part");
    return 1;
}

/* the texture that is bound, on the viewport, of w x h dots; wide x high: the picture; at: where in the texture it is, left, top, width and height, of 1 */
void show_picture(int w, int h, int wide, int high, const float at[4], int times)
{
    static int there = -1;
    float s = at[0], t = at[1], s1 = s + at[2], t1 = t + at[3];
    int smooth = options.filter > 1 ? GL_LINEAR : GL_NEAREST;

    if (there < 0) there = make();
    while (glGetError()) {}
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, smooth), glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, smooth);
    if (there) glUseProgram(program), glUniform4f(uni_size, wide, high, w, h), glUniform4f(uni_what, options.filter, 1, times, 0), glUniform4f(uni_part, at[0], at[1], at[2], at[3]);
    glBegin(GL_QUADS);
    glTexCoord2f(s, t1), glVertex2f(-1, -1), glTexCoord2f(s1, t1), glVertex2f(1, -1), glTexCoord2f(s1, t), glVertex2f(1, 1), glTexCoord2f(s, t), glVertex2f(-1, 1);
    glEnd();
    if (there) glUseProgram(0);
}
#endif
