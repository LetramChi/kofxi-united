/* dirtask.c - the director's tasks: drawing a sprite from its animation frame, and the
 * "Director Ctrl" and "Director Sprite" tasks, which run their script's commands each frame.
 * Then the
 * script commands: each gets the script just past its code, the task's work area and the task,
 * and returns how many words it used, plus 0x100 to wait, 0x200 to end, 0x400 to stop here
 * after it, 0x800 to start over, 0x1000 to stop before it. @base 8C064788 */
#include "game/kofxi.h"
#include "game/sprite.h"

/* a task of the game's scheduler: its work area at 16 */
typedef struct {
    int unk[4];
    void *work;
} TASK;

/* a control task's work area */
typedef struct {
    int l0;
    unsigned short *script;     /* 4 */
    unsigned short *pc;         /* 8 */
    unsigned short flags;       /* 12: bit 5 end, bit 6 killed */
    unsigned short f14;         /* 14: frames waited */
    short f16;
    unsigned short line;        /* 18 */
    short slot;                 /* 20 */
    short f22;
    unsigned short pos_mode;    /* 24 */
    unsigned short obj;         /* 26 */
} CTRL_WORK;

/* director.c's control table (20 bytes a line) */
typedef struct {
    void *task;                 /* 0 */
    char flag;
    short f6;
    short f8;
    short f10;
    short f12;
    short f14;
    unsigned short f16;
    unsigned short count;       /* 18 */
} DIR_CTRL_LINE;

/* director.c's sprite table (24 bytes a line) */
typedef struct {
    int task;                  /* 0 */
    int b;                     /* 4 */
    int c;                     /* 8 */
    unsigned char flag;         /* 12: bit 0 drawn */
    float z;                    /* 16 */
    unsigned short count;       /* 20 */
} DIR_SPRITE;

/* a screen position (SNK keeps it as a struct: as two shorts the code differs) */
typedef struct {
    short x;
    short y;
} POS16;

/* a script command: what it returns says how the script goes on */
typedef int (*CTRL_CMD)(unsigned short *pc, CTRL_WORK *w, TASK *t);
typedef int (*SPRITE_CMD)(unsigned short *pc, SPRITE_TASK *w, TASK *t);

extern CTRL_CMD g_clip_commands[];
extern SPRITE_CMD g_clip_sprite_commands[];
extern DIR_CTRL_LINE g_clip_ctrls[];
extern DIR_SPRITE g_clip_sprites[];
extern unsigned short g_stage_flags;
extern POS16 camera_ptr;
extern short g_8C368982[];
extern QUAD g_timer_places;
extern int D_009B4154;
extern unsigned char D_009B4171;
extern unsigned char g_victory_members[];
extern unsigned char D_009B4175[];

/* the work area of the task clip_sprite_cmd_message starts */
typedef struct {
    short s0;
    short s2;
    char unk4[34];
    short s38;                  /* 38 */
} SUB_WORK;

int movie_first_clip(int slot);
void clip_sprite_clear(DIR_SPRITE *p);
void clip_set_depth(unsigned short n, float z0, float dz, int unused, int slot);
void clip_sprites_stop(int i, int slot);
TASK *clip_play(int i, int mode, int slot);
void clip_move(int i, int x, int y, int slot);
void clip_sprite_start(int i, int y, int x, int mode, int obj, int slot);
void quad_uv(TEXTUREH_VTX *vtx, short x, short y, short w, short h, short tw, short th, unsigned int col);
void quad_place(TEXTUREH_VTX *vtx, short x, short y, float z, short w, short h,
                unsigned short flags, unsigned short mode, int obj, unsigned short rot);
void quad_place_cut(TEXTUREH_VTX *vtx, short x, short y, float z, short w, short h, short dw, short dh,
                unsigned short flags, unsigned short mode, int obj);
void quad_alpha(TEXTUREH_VTX *vtx, unsigned char alpha);
void clip_sprite_draw(SPRITE_TASK *w);
void clip_sprite_draw_stretched(SPRITE_TASK *w);
unsigned short clip_value_frame(short id, unsigned short def);
TASK *task_start(void (*func)(void), const char *name, int a, int b, int c);
void task_end(TASK *t);
void sound_play(int id, int n);
void message_window_start(void);
void fixed_font_print_scaled(int x, ...);
int sprintf(char *s, const char *fmt, ...);
void message_font_depth(float z);
short victory_quote_pick(int a, unsigned char b, unsigned char c, unsigned char d);
float clip_sprite_depth(int line, int spr);
void halt(void);
void camera_edges(void);

/* a sprite task, each frame: its animation frame's piece of texture, scaled or turned, at its
 * place; value sprites (quad) first look up the frame that shows their value */
/* a texture of a list (12 bytes) */
typedef struct {
    int l0;
    int l4;
    void *l8;                   /* 8 */
} TEXREC;
extern unsigned char game_mode;
extern unsigned char D_0092F35A;
extern struct { short s0; short s2; short s4; short s6; } D_009B4482;
extern FRAME D_0035D470[];
extern FRAME D_0035C960[];
extern FRAME D_003642B0[];
extern struct { short y; short y1; short x; short x1; } g_view_top;     /* the screen's edges */
extern short D_009BC8DC;
extern POINT3 D_009BC8D0;
extern int D_0092EF68;
void stage_quad_add(void *v, int kind, int tex, int n);
void scaled_sprite_add_tiled(void *t, int i, unsigned int col, unsigned int ofs, float z, float sx, float sy, int x, int y,
                   unsigned short flags, unsigned short u, unsigned short v, int w, int h);
void scaled_sprite_add_2(void *t, int i, unsigned int col, unsigned int ofs, float z, float sx, float sy, int x, int y,
                   unsigned short flags, unsigned short u, unsigned short v, int w, int h, unsigned short ang,
                   unsigned short q);
/* a sprite task, each frame: its animation frame's piece of texture, scaled or turned, at its
 * place; value sprites (quad) first look up the frame that shows their value */
void clip_sprite_draw_scaled(SPRITE_TASK *w)
{
    DRAW *p;
    FRAME *rec;
    unsigned short k;
    int scale[8] = { 8, 16, 32, 64, 128, 256, 512, 1024 };
    DIR_ENTRY *f;
    TEXSIZE *tex;
    TEXTUREH_VTX *v;
    int x;
    int y;
    float sx;
    float sy;
    DIR_CTRL *e;
    int i;

    movie_first_clip(w->slot);
    e = clip_ctrl(w->anim.line, w->slot);
    f = clip_entry(w->anim.line, w->slot);
    if (e->hidden) {
        return;
    }
    if (w->quad) {
        w->frame = clip_value_frame(w->quad, w->frame);
    }
    w->sx = w->x + e->dx;
    w->sy = w->y + e->dy;
    if (w->frame == 0xFFFF) {
        switch (w->quad) {
        case 280:
            camera_ptr.x = 766 - w->sx;
            camera_ptr.y = 352 - w->sy;
            camera_edges();
            break;
        }
        return;
    }
    if (game_mode != 13) {
        if (w->anim.frames == D_0035C960) {
            if (w->frame == 9) {
                return;
            }
            if (w->frame >= 10 && w->frame <= 30) {
                return;
            }
        }
        if (w->anim.frames == D_0035D470) {
            if (w->frame == 67) {
                return;
            }
            if (w->frame >= 57 && w->frame <= 66) {
                return;
            }
            if ((D_0092F35A == 1 || D_0092F35A == 3) && w->frame == 3) {
                return;
            }
        }
    } else if (w->anim.frames == D_0035D470 && D_0092F35A == 1) {
        if (w->frame == 67) {
            return;
        }
        if (w->frame >= 57 && w->frame <= 66) {
            return;
        }
        if (w->frame == 3) {
            return;
        }
    }
    rec = &w->anim.frames[w->frame];
    p = &w->draw;
    p->l0 = 0;
    p->tex = f->tex;
    k = (unsigned char)rec->tex_index;
    tex = f->texlist + k;
    if (rec->whole) {
        quad_uv(p->v, 0, 0, rec->w, rec->h, tex->w, tex->h, w->tex_col);
        p->w = (w->w / rec->w * scale[p->sx]);
        p->h = (w->h / rec->h * scale[p->sy]);
        quad_place_cut(p->v, w->sx, w->sy, w->z, rec->w, rec->h, p->w, p->h, w->anim.flags,
                   w->pos_mode, w->obj);
        quad_alpha(p->v, w->alpha);
        switch (rec->blend) {
        case 0:
            p->blend = 0;
            break;
        case 1:
            p->blend = 0;
            break;
        case 2:
            p->blend = 0x2000;
            break;
        }
        p->l124 = 1;
        p->tex_index = k;
        p->s134 = 0;
        p->s136 = 0;
        p->b138 = 0;
        p->kind = 3;
        p->b140 = 0;
    } else {
        quad_uv(p->v, rec->x, rec->y, rec->w, rec->h, tex->w, tex->h, w->tex_col);
        quad_place(p->v, w->sx, w->sy, w->z, w->w, w->h, w->anim.flags, w->pos_mode, w->obj,
                   w->rot);
        quad_alpha(p->v, w->alpha);
        if (w->rot) {
            p->blend = 0x2000;
        } else {
            switch (rec->blend) {
            case 0:
                p->blend = 0;
                break;
            case 1:
                p->blend = 0;
                break;
            case 2:
                p->blend = 0x2000;
                break;
            }
        }
        p->l124 = 1;
        p->tex_index = k;
        p->s134 = 0;
        p->s136 = 0;
        p->b138 = 0;
        p->kind = 0;
        p->b140 = 0;
    }
    switch (w->quad) {
    case 0:
        p->tex_index = k;
        break;
    case 1:
        p->tex_index = D_009B4482.s2;
        break;
    case 2:
        p->tex_index = D_009B4482.s4;
        break;
    case 3:
        p->tex_index = D_009B4482.s6;
        break;
    case 4:
        p->tex_index = D_009B4482.s0;
        break;
    case 281:
        for (i = 0; i < 4; i++) {
            g_timer_places.v[i].x = p->v[i].x - g_view_top.x;
            g_timer_places.v[i].y = p->v[i].y - g_view_top.y;
            g_timer_places.v[i].z = p->v[i].z;
        }
        D_009BC8DC = w->alpha;
        return;
    }
    if (w->anim.frames == D_003642B0) {
        if (w->frame == 3) {
            D_009BC8D0.x = p->v[0].x - g_view_top.x;
            D_009BC8D0.y = p->v[0].y - g_view_top.y;
        }
    }
    v = p->v;
    x = w->sx - w->w / 2.0f;
    y = w->sy - w->h / 2.0f;
    sx = w->w / rec->w;
    sy = w->h / rec->h;
    if (w->pos_mode == 2) {
        for (i = 0; i < 4; i++) {
            p->v[i].x -= g_view_top.x + 320;
            p->v[i].y -= g_view_top.y + 240;
        }
        stage_quad_add(p->v, (unsigned char)p->kind, D_0092EF68, p->tex_index + 1);
    } else if ((unsigned char)p->kind == 3) {
        scaled_sprite_add_tiled((*(TEXREC **)p->tex)[p->tex_index].l8, p->tex_index, v->col, v->offset, v->z, sx, sy, x, y,
                      w->anim.flags, rec->x, rec->y, (unsigned short)rec->w, (unsigned short)rec->h);
    } else {
        scaled_sprite_add_2((*(TEXREC **)p->tex)[p->tex_index].l8, p->tex_index, v->col, v->offset, v->z, sx, sy, x, y,
                      w->anim.flags, rec->x, rec->y, rec->w, rec->h, w->rot, w->spr);
    }
}

/* script commands that do nothing */
int clip_command_none(unsigned short *pc, void *w, TASK *t)
{
    return 0;
}

int clip_sprite_cmd_none(unsigned short *pc, void *w, TASK *t)
{
    return 0;
}

/* where piece n of line's script starts */
unsigned short *clip_script_piece(unsigned short line, unsigned short n, int slot)
{
    unsigned short *d;
    short a;
    short b;
    short c;
    unsigned short ofs;
    DIR_ENTRY *e;

    e = clip_entry(line, slot);
    d = (unsigned short *)e->script;
    a = d[2];
    b = d[3];
    c = d[4];
    ofs = d[n + 5] / 2;
    return d + ofs;
}

/* "Director Ctrl": runs the control line's script until a command waits, jumps or ends it */
void clip_ctrl_task(TASK *t)
{
    int ret;
    CTRL_WORK *w;
    unsigned short *pc;
    unsigned short *prev;
    unsigned short op;
    DIR_CTRL *e;

    w = t->work;
    e = clip_ctrl(w->line, w->slot);
    e->f16 = 0xFFFF;
    if (w->flags & 0x40) {
        task_end(t);
        return;
    } else if (w->flags & 0x20) {
        e->flag = -2;
        e->task = 0;
        task_end(t);
        return;
    } else if (w->pos_mode == 2 && (g_stage_flags & 0x20)) {
        return;
    } else {
        (*(unsigned short *)&e->count)++;
        pc = w->pc;
        for (;;) {
            prev = pc;
            op = *pc++;
            if (op == 0xFFFF) {
                break;
            }
            if ((op & 0xF000) == 0xA000 || (op & 0xF000) == 0xC000) {
                op &= 0xFFF;
            } else {
                halt();
            }
            ret = g_clip_commands[op](pc, w, t);
            if ((ret & 0xFF00) == 0x100) {
                pc = prev;
                break;
            } else if ((ret & 0xFF00) == 0x400) {
                pc += (unsigned char)ret;
                break;
            } else if ((ret & 0xFF00) == 0x1000) {
                e->flag = 1;
                pc = prev;
                break;
            } else if ((ret & 0xFF00) == 0x800) {
                pc = w->script;
                e->flag++;
                break;
            } else {
                pc += (unsigned char)ret;
            }
            if ((ret & 0xFF00) == 0x200) {
                w->flags |= 0x20;
                break;
            }
        }
        op = *pc;
        if ((op & 0xF000) == 0xA000 || (op & 0xF000) == 0xC000) {
            if ((op & 0xFF) == 19) {
                pc = w->script;
                e->flag++;
            }
        } else {
            halt();
        }
        w->pc = pc;
    }
    return;
}

void clip_sprite_draw_scaled(SPRITE_TASK *w);

/* "Director Sprite": runs the sprite's script, then draws it the way its flags say */
void clip_sprite_task(TASK *t)
{
    SPRITE_TASK *w;
    unsigned short *pc;
    unsigned short *prev;
    unsigned short op;
    int ret;
    int unused4;
    DIR_CTRL *e;

    w = t->work;
    if (w->anim.flags & 0x40) {
        task_end(t);
        return;
    } else if (w->anim.flags & 0x20) {
        clip_sprite_clear(&g_clip_sprites[w->spr]);
        task_end(t);
        return;
    } else if (w->pos_mode == 2 && (g_stage_flags & 0x20)) {
        w->anim.flags &= 0xFFF7;
    } else {
        g_clip_sprites[w->spr].count++;
        w->anim.flags |= 8;
        if (w->anim.flags & 4) {
            w->anim.script = clip_script_piece(w->anim.line, w->anim.f16, w->slot);
            w->anim.pc = w->anim.script;
            w->anim.flags &= 0xFFFB;
            w->anim.f14 = 0;
        }
        pc = w->anim.pc;
        for (;;) {
            prev = pc;
            op = *pc++;
            if (op == 0xFFFF) {
                break;
            }
            if ((op & 0xF000) == 0xA000) {
                op &= 0xFFF;
            } else {
                halt();
            }
            ret = g_clip_sprite_commands[op](pc, w, t);
            if ((ret & 0xFF00) == 0x100) {
                pc = prev;
                break;
            } else if ((ret & 0xFF00) == 0x400) {
                pc += (unsigned char)ret;
                break;
            } else if ((ret & 0xFF00) == 0x1000) {
                pc = prev;
                break;
            } else if ((ret & 0xFF00) == 0x800) {
                pc = w->anim.script;
                break;
            } else {
                pc += (unsigned char)ret;
            }
            if ((ret & 0xFF00) == 0x200) {
                w->anim.flags |= 0x20;
                break;
            }
        }
        w->anim.pc = pc;
        if (w->slot == 1 && (g_stage_flags & 2)) {
            return;
        }
    }
    if (g_clip_sprites[w->spr].flag & 1) {
        if (w->anim.flags & 0x80) {
            clip_sprite_draw_scaled(w);
        } else if (w->anim.flags & 0x100) {
            clip_sprite_draw(w);
        } else if (w->anim.flags & 0x200) {
            clip_sprite_draw_stretched(w);
        } else if (w->anim.flags & 0x400) {
            e = clip_ctrl(w->ctrl, w->slot);
            w->sx = w->x - e->w / 2;
            w->sy = w->y - e->h / 2;
            e = clip_ctrl(w->anim.line, w->slot);
            w->sx += e->dx;
            w->sy += e->dy;
            clip_move(w->ctrl, w->sx, w->sy, w->slot);
        }
    }
    return;
}

/* a sprite that follows a control line lets that line go */
int clip_sprite_release(SPRITE_TASK *w)
{
    TASK *ct;
    CTRL_WORK *cw;
    DIR_CTRL *e;

    if (w->anim.flags & 0x400) {
        e = clip_ctrl(w->ctrl, w->slot);
        ct = e->task;
        if (ct) {
            cw = ct->work;
            cw->flags |= 0x20;
            clip_sprites_stop(w->ctrl, w->slot);
        }
        return 1;
    }
    return 0;
}

/* control: start sprite line y at x (plus the line's offset) */
int clip_cmd_sprite(unsigned short *pc, CTRL_WORK *w, TASK *t)
{
    int unused4;
    unsigned short x;
    unsigned short y;

    x = *pc++;
    y = *pc++;
    x += w->f22;
    clip_sprite_start(w->line, y, x, w->pos_mode, w->obj, w->slot);
    return 2;
}

/* control: wait n frames */
int clip_cmd_wait(unsigned short *pc, CTRL_WORK *w, TASK *t)
{
    w->f14++;
    if (w->f14 >= *pc) {
        w->f14 = 0;
        return 0x401;
    }
    return 0x101;
}

/* control: end, start over, stop */
int clip_cmd_end(unsigned short *pc, CTRL_WORK *w, TASK *t)
{
    w->flags |= 0x10;
    return 0x200;
}

int clip_cmd_restart(unsigned short *pc, CTRL_WORK *w, TASK *t)
{
    w->flags |= 0x10;
    return 0x1000;
}

int clip_cmd_stop(unsigned short *pc, CTRL_WORK *w, TASK *t)
{
    w->flags |= 0x10;
    return 0x800;
}

/* control: the line's size */
int clip_cmd_size(unsigned short *pc, CTRL_WORK *w, TASK *t)
{
    DIR_CTRL *e;

    e = clip_ctrl(w->line, w->slot);
    e->w = *pc++;
    e->h = *pc++;
    return 2;
}

int clip_cmd_mark(unsigned short *pc, CTRL_WORK *w, TASK *t)
{
    DIR_CTRL *e;

    e = clip_ctrl(w->line, w->slot);
    e->f16 = *pc++;
    return 1;
}

/* sprite: wait n frames */
int clip_sprite_cmd_wait(unsigned short *pc, SPRITE_TASK *w, TASK *t)
{
    w->anim.f14++;
    if (w->anim.f14 >= *pc) {
        w->anim.f14 = 0;
        return 0x401;
    }
    return 0x101;
}

/* sprite: take size and draw settings from the current animation frame */
int clip_sprite_cmd_from_frame(unsigned short *pc, SPRITE_TASK *w, TASK *t)
{
    FRAME *rec;

    rec = &w->anim.frames[w->frame];
    if (*(unsigned short *)&rec->whole) {
        w->alpha = 255;
        w->w = rec->w;
        w->h = rec->h;
        w->draw.b141 = (unsigned short)rec->x;
        w->draw.b142 = (unsigned short)rec->y;
        w->draw.sx = (rec->tex_index >> 8) & 15;
        w->draw.sy = (rec->tex_index >> 12) & 15;
        w->rot = 0;
        w->tex_col = -1;
    } else {
        w->alpha = 255;
        w->w = rec->w;
        w->h = rec->h;
        w->rot = 0;
        w->tex_col = -1;
    }
    return 0;
}

/* sprite: draw it as a scaled or turned sprite showing frame, or value quad */
int clip_sprite_cmd_scaled(unsigned short *pc, SPRITE_TASK *w, TASK *t)
{
    clip_sprite_release(w);
    w->anim.flags &= 0xF87F;
    w->anim.flags |= 0x80;
    w->frame = *pc++;
    w->quad = *pc;
    return 2;
}

/* sprite: follow control line n */
int clip_sprite_cmd_follow(unsigned short *pc, SPRITE_TASK *w, TASK *t)
{
    unsigned short n;
    TASK *ct;
    CTRL_WORK *cw;

    clip_sprite_release(w);
    w->anim.flags &= 0xF87F;
    w->anim.flags |= 0x400;
    n = *pc++;
    switch (w->pos_mode) {
    case 0:
    case 1:
        ct = clip_play(n, w->pos_mode, w->slot);
        if (ct) {
            cw = ct->work;
            cw->obj = w->obj;
            w->ctrl = n;
        }
        break;
    case 2:
        ct = clip_play(n, w->pos_mode, w->slot);
        if (ct) {
            /* the ROM has the float nearest to 0.001 (0x3A83126F); this SHC reads "0.001f"
             * one step low, so the literal is written a little past it */
            clip_set_depth(n, w->z, 0.0010000001f, w->pos_mode, w->slot);
            cw = ct->work;
            cw->obj = w->obj;
            w->ctrl = n;
        }
        break;
    }
    return 1;
}

/* sprite: draw nothing */
int clip_sprite_cmd_hide(unsigned short *pc, SPRITE_TASK *w, TASK *t)
{
    clip_sprite_release(w);
    w->anim.flags &= 0xF87F;
    return 0;
}

/* sprite: place, move, move for n frames, size */
int clip_sprite_cmd_place(unsigned short *pc, SPRITE_TASK *w, TASK *t)
{
    w->x = *pc++;
    w->y = *pc++;
    return 2;
}

int clip_sprite_cmd_move(unsigned short *pc, SPRITE_TASK *w, TASK *t)
{
    w->x += *pc++;
    w->y += *pc++;
    return 2;
}

int clip_sprite_cmd_move_for(unsigned short *pc, SPRITE_TASK *w, TASK *t)
{
    w->x += *pc++;
    w->y += *pc++;
    w->anim.f14++;
    if (w->anim.f14 >= *pc) {
        w->anim.f14 = 0;
        return 0x403;
    }
    return 0x103;
}

int clip_sprite_cmd_size(unsigned short *pc, SPRITE_TASK *w, TASK *t)
{
    w->w = *pc++;
    w->h = *pc++;
    return 2;
}

/* sprite: turn, flip, alpha */
int clip_sprite_cmd_turn(unsigned short *pc, SPRITE_TASK *w, TASK *t)
{
    int unused;

    w->rot = *pc;
    return 1;
}

int clip_sprite_cmd_flip(unsigned short *pc, SPRITE_TASK *w, TASK *t)
{
    w->anim.flags &= 0xFFFC;
    w->anim.flags |= *pc & 3;
    return 1;
}

int clip_sprite_cmd_alpha(unsigned short *pc, SPRITE_TASK *w, TASK *t)
{
    w->alpha = *pc;
    return 1;
}

/* sprite: draw it as a plain sprite in mode, with a colour */
int clip_sprite_cmd_plain(unsigned short *pc, SPRITE_TASK *w, TASK *t)
{
    unsigned int col = 0;

    clip_sprite_release(w);
    w->anim.flags &= 0xF87F;
    w->anim.flags |= 0x100;
    w->mode = *pc++;
    col = *pc++; col = col << 16;
    col |= *pc++;
    w->col = col;
    w->quad = *pc;
    return 4;
}

/* sprite: draw it stretched: the size the offsets are for, two colours, then how far each
 * corner is pulled in */
int clip_sprite_cmd_stretched(unsigned short *pc, SPRITE_TASK *w, TASK *t_p)
{
    short *q;
    unsigned short hi;
    unsigned int col;
    clip_sprite_release(w);
    w->anim.flags &= 0xF87F;
    w->anim.flags |= 0x200;
    w->tw = *(pc++);
    w->th = *(pc++);
    hi = *(pc++);
    col = (hi << 16) | (*(pc++));
    w->corner[1].col = (w->corner[0].col = col);
    hi = *(pc++);
    w->corner[2].col = (col = (hi << 16) | (*(pc++)));
    q = pc;
    w->corner[3].col = col;
    w->corner[0].dx = *(q++);
    w->corner[0].dy = *(q++);
    w->corner[2].dx = *(q++);
    w->corner[2].dy = *(q++);
    w->corner[3].dx = *(q++);
    w->corner[3].dy = *(q++);
    w->corner[1].dx = *(q++);
    w->corner[1].dy = *(q++);
    return 15;
}

/* sprite: a sound, by player (slot 1) or not */
int clip_sprite_cmd_sound(unsigned short *pc, SPRITE_TASK *w, TASK *t)
{
    unsigned short kind;
    unsigned short id;

    kind = *pc++;
    id = *pc++;
    switch (w->slot) {
    case 1:
        switch (kind) {
        case 0:
            sound_play((id & 0xFF) | 0x400, 0);
            break;
        case 1:
            sound_play((id & 0xFF) | 0x600, 0);
            break;
        }
        break;
    default:
        switch (kind) {
        case 0:
            sound_play((id & 0xFF) | 0x400, 0);
            break;
        case 1:
            sound_play((id & 0xFF) | 0x100, 0);
            break;
        }
        break;
    }
    return 2;
}

/* sprite: nothing */
int clip_sprite_cmd_none2(unsigned short *pc, SPRITE_TASK *w, TASK *t)
{
    return 0;
}

/* sprite: end, stop, start over */
int clip_sprite_cmd_end(unsigned short *pc, SPRITE_TASK *w, TASK *t)
{
    w->anim.flags |= 0x10;
    return 0x200;
}

int clip_sprite_cmd_stop(unsigned short *pc, SPRITE_TASK *w, TASK *t)
{
    w->anim.flags |= 0x10;
    return 0x1000;
}

int clip_sprite_cmd_restart(unsigned short *pc, SPRITE_TASK *w, TASK *t)
{
    w->anim.flags |= 0x10;
    return 0x800;
}

#ifdef KOFXI_PORT
int port_quote_up(int quote);               /* port/src/language.c */
#endif

/* sprite: start the task message_window_start with two values (kind 0 also works one out) */
int clip_sprite_cmd_message(unsigned short *pc, SPRITE_TASK *w, TASK *t)
{
    unsigned short kind;
    short a;
    short b;
    SUB_WORK *nw;
    TASK *nt;

    kind = *pc++;
    a = *pc++;
    b = *pc++;
    w->anim.flags &= 0xFE7F;
    nt = task_start(message_window_start, "", 59, 1596, 0);
    nw = nt->work;
    nw->s0 = a;
    nw->s2 = b;
    switch (kind) {
    case 0:
        nw->s38 = victory_quote_pick(D_009B4154, g_victory_members[0], D_009B4175[0], D_009B4171);
        break;
    }
    PORT_ONLY(nw->s2 -= port_quote_up(nw->s38);)
    message_font_depth(clip_sprite_depth(w->anim.line, w->spr));
    return 3;
}

/* sprite: the colour of its texture */
int clip_sprite_cmd_color(unsigned short *pc, SPRITE_TASK *w, TASK *t)
{
    unsigned int col = 0;

    col = *pc++;
    col = col << 16;
    col |= *pc++;
    w->tex_col = col;
    return 2;
}

/* the commands of the two scripts */
CTRL_CMD g_clip_commands[] = {
    clip_cmd_sprite, clip_cmd_wait, clip_command_none, clip_command_none, clip_command_none, clip_command_none, clip_command_none,
    clip_command_none, clip_command_none, clip_command_none, clip_command_none, clip_command_none, clip_command_none, clip_command_none,
    clip_command_none, clip_command_none, clip_command_none, clip_cmd_end, clip_cmd_restart, clip_cmd_stop, clip_command_none,
    clip_cmd_size, clip_cmd_mark
};

int clip_sprite_cmd_stretched(unsigned short *pc, SPRITE_TASK *w, TASK *t);

SPRITE_CMD g_clip_sprite_commands[] = {
    clip_sprite_cmd_none, clip_sprite_cmd_wait, clip_sprite_cmd_from_frame, clip_sprite_cmd_scaled, clip_sprite_cmd_follow, clip_sprite_cmd_hide, clip_sprite_cmd_place,
    clip_sprite_cmd_move, clip_sprite_cmd_move_for, clip_sprite_cmd_size, clip_sprite_cmd_turn, clip_sprite_cmd_flip, clip_sprite_cmd_alpha, clip_sprite_cmd_plain,
    clip_sprite_cmd_stretched, clip_sprite_cmd_sound, clip_sprite_cmd_none2, clip_sprite_cmd_end, clip_sprite_cmd_stop, clip_sprite_cmd_restart, clip_sprite_cmd_message,
    clip_sprite_cmd_none, clip_sprite_cmd_none, clip_sprite_cmd_color
};
