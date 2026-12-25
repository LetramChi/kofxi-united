/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* gpu.h - the graphics card. gpu.c chooses who talks to it: gpu_sdl.c (Vulkan and Direct3D 12; gpu_none.c in
 * a build without SDL) or gpu_gl.c (OpenGL, for the older cards; only in Windows). */
#ifndef PORT_GPU_H
#define PORT_GPU_H

enum { DRAW_AUTO, DRAW_VULKAN, DRAW_D3D12, DRAW_OPENGL, DRAW_SOFTWARE };        /* options.renderer */

struct TEX;
typedef struct {
    int (*open)(void *window, int renderer, int any);   /* any: a card made of software will do too */
    void (*close)(void);
    int (*show)(int w, int h);
    void (*present)(void);
    void (*forget)(struct TEX *t);
    int (*draw)(unsigned long *out, int times);
} CARD;
extern const CARD card_sdl, card_gl;
extern char gpu_what[160];              /* they write their name here */

int gpu_open(void *window);             /* starts what the options ask for in that window; 0: it cannot be */
void gpu_close(void);
extern int gpu_took;                    /* who has had that window (1 SDL, 2 OpenGL): nobody else can draw in it any more */
extern int gpu_again;                   /* gpu_open() failed only for that: with a new window it goes on */
int gpu_times(int w, int h);            /* the picture for a window of that size: times 640 x 480 */
extern int gpu_drawn;                   /* the last answer */
extern int gpu_most;                    /* with RESOLUTION in AUTO, no more than those: fewer if the card cannot */
int gpu_show(int w, int h);             /* the frame in a window of that size; 0: it failed, use something else */
void gpu_present(void);                 /* the options about when the picture is shown have changed */
void gpu_forget(struct TEX *t);         /* it is about to be freed */
int gpu_draw(unsigned long *out, int times);    /* a test: the last frame, drawn by the card times 640 x 480 */
const char *gpu_name(void);             /* what is working, for the menu */

#endif
