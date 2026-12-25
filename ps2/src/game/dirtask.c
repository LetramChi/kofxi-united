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

extern CTRL_CMD D_003D0D40[];
extern SPRITE_CMD D_003D0DA0[];
extern DIR_CTRL_LINE D_01DCC410[];
extern DIR_SPRITE D_01DC9410[];
extern unsigned short D_0092F348;
extern POS16 camera_ptr;
extern short g_8C368982[];
extern QUAD D_009BC8A0;
extern int D_009B4154;
extern unsigned char D_009B4171;
extern unsigned char D_009B4172[];
extern unsigned char D_009B4175[];

/* the work area of the task func_00328B70 starts */
typedef struct {
    short s0;
    short s2;
    char unk4[34];
    short s38;                  /* 38 */
} SUB_WORK;

int func_00321F70(int slot);
void func_00322B40(DIR_SPRITE *p);
void func_00322EB0(unsigned short n, float z0, float dz, int unused, int slot);
void func_00323780(int i, int slot);
TASK *func_00323890(int i, int mode, int slot);
void func_00323820(int i, int x, int y, int slot);
void func_003239E0(int i, int y, int x, int mode, int obj, int slot);
void func_00323BA0(TEXTUREH_VTX *vtx, short x, short y, short w, short h, short tw, short th, unsigned int col);
void func_00323C60(TEXTUREH_VTX *vtx, short x, short y, float z, short w, short h,
                unsigned short flags, unsigned short mode, int obj, unsigned short rot);
void func_00324000(TEXTUREH_VTX *vtx, short x, short y, float z, short w, short h, short dw, short dh,
                unsigned short flags, unsigned short mode, int obj);
void func_00324230(TEXTUREH_VTX *vtx, unsigned char alpha);
void func_00324260(SPRITE_TASK *w);
void func_00324E30(SPRITE_TASK *w);
unsigned short func_003250E0(short id, unsigned short def);
TASK *func_00155B50(void (*func)(void), const char *name, int a, int b, int c);
void func_00155CA0(TASK *t);
void func_0014E3F0(int id, int n);
void func_0019ADF0(void);
void func_0019B8C0(int x, ...);
int sprintf(char *s, const char *fmt, ...);
void func_0019C4D0(float z);
short func_0015EAA0(int a, unsigned char b, unsigned char c, unsigned char d);
float func_003234F0(int line, int spr);
void func_001A0560(void);
void func_0031F4C0(void);

/* a sprite task, each frame: its animation frame's piece of texture, scaled or turned, at its
 * place; value sprites (quad) first look up the frame that shows their value */
/* a texture of a list (12 bytes) */
typedef struct {
    int l0;
    int l4;
    void *l8;                   /* 8 */
} TEXREC;
extern unsigned char D_009E9780;
extern unsigned char D_0092F35A;
extern struct { short s0; short s2; short s4; short s6; } D_009B4482;
extern FRAME D_0035D470[];
extern FRAME D_0035C960[];
extern FRAME D_003642B0[];
extern struct { short y; short y1; short x; short x1; } D_009BDB2C;     /* the screen's edges */
extern short D_009BC8DC;
extern POINT3 D_009BC8D0;
extern int D_0092EF68;
void func_0031B310(void *v, int kind, int tex, int n);
void func_0031B0D0(void *t, int i, unsigned int col, unsigned int ofs, float z, float sx, float sy, int x, int y,
                   unsigned short flags, unsigned short u, unsigned short v, int w, int h);
void func_0031AD50(void *t, int i, unsigned int col, unsigned int ofs, float z, float sx, float sy, int x, int y,
                   unsigned short flags, unsigned short u, unsigned short v, int w, int h, unsigned short ang,
                   unsigned short q);
/* a sprite task, each frame: its animation frame's piece of texture, scaled or turned, at its
 * place; value sprites (quad) first look up the frame that shows their value */
void func_00327240(SPRITE_TASK *w)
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

    func_00321F70(w->slot);
    e = func_00321F90(w->anim.line, w->slot);
    f = func_00321FE0(w->anim.line, w->slot);
    if (e->hidden) {
        return;
    }
    if (w->quad) {
        w->frame = func_003250E0(w->quad, w->frame);
    }
    w->sx = w->x + e->dx;
    w->sy = w->y + e->dy;
    if (w->frame == 0xFFFF) {
        switch (w->quad) {
        case 280:
            camera_ptr.x = 766 - w->sx;
            camera_ptr.y = 352 - w->sy;
            func_0031F4C0();
            break;
        }
        return;
    }
    if (D_009E9780 != 13) {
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
        func_00323BA0(p->v, 0, 0, rec->w, rec->h, tex->w, tex->h, w->tex_col);
        p->w = (w->w / rec->w * scale[p->sx]);
        p->h = (w->h / rec->h * scale[p->sy]);
        func_00324000(p->v, w->sx, w->sy, w->z, rec->w, rec->h, p->w, p->h, w->anim.flags,
                   w->pos_mode, w->obj);
        func_00324230(p->v, w->alpha);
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
        func_00323BA0(p->v, rec->x, rec->y, rec->w, rec->h, tex->w, tex->h, w->tex_col);
        func_00323C60(p->v, w->sx, w->sy, w->z, w->w, w->h, w->anim.flags, w->pos_mode, w->obj,
                   w->rot);
        func_00324230(p->v, w->alpha);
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
            D_009BC8A0.v[i].x = p->v[i].x - D_009BDB2C.x;
            D_009BC8A0.v[i].y = p->v[i].y - D_009BDB2C.y;
            D_009BC8A0.v[i].z = p->v[i].z;
        }
        D_009BC8DC = w->alpha;
        return;
    }
    if (w->anim.frames == D_003642B0) {
        if (w->frame == 3) {
            D_009BC8D0.x = p->v[0].x - D_009BDB2C.x;
            D_009BC8D0.y = p->v[0].y - D_009BDB2C.y;
        }
    }
    v = p->v;
    x = w->sx - w->w / 2.0f;
    y = w->sy - w->h / 2.0f;
    sx = w->w / rec->w;
    sy = w->h / rec->h;
    if (w->pos_mode == 2) {
        for (i = 0; i < 4; i++) {
            p->v[i].x -= D_009BDB2C.x + 320;
            p->v[i].y -= D_009BDB2C.y + 240;
        }
        func_0031B310(p->v, (unsigned char)p->kind, D_0092EF68, p->tex_index + 1);
    } else if ((unsigned char)p->kind == 3) {
        func_0031B0D0((*(TEXREC **)p->tex)[p->tex_index].l8, p->tex_index, v->col, v->offset, v->z, sx, sy, x, y,
                      w->anim.flags, rec->x, rec->y, (unsigned short)rec->w, (unsigned short)rec->h);
    } else {
        func_0031AD50((*(TEXREC **)p->tex)[p->tex_index].l8, p->tex_index, v->col, v->offset, v->z, sx, sy, x, y,
                      w->anim.flags, rec->x, rec->y, rec->w, rec->h, w->rot, w->spr);
    }
}

/* script commands that do nothing */
int func_00327C80(unsigned short *pc, void *w, TASK *t)
{
    return 0;
}

int func_00327C90(unsigned short *pc, void *w, TASK *t)
{
    return 0;
}

/* where piece n of line's script starts */
unsigned short *func_00327CA0(unsigned short line, unsigned short n, int slot)
{
    unsigned short *d;
    short a;
    short b;
    short c;
    unsigned short ofs;
    DIR_ENTRY *e;

    e = func_00321FE0(line, slot);
    d = (unsigned short *)e->script;
    a = d[2];
    b = d[3];
    c = d[4];
    ofs = d[n + 5] / 2;
    return d + ofs;
}

/* "Director Ctrl": runs the control line's script until a command waits, jumps or ends it */
void func_00327CF0(TASK *t)
{
    int ret;
    CTRL_WORK *w;
    unsigned short *pc;
    unsigned short *prev;
    unsigned short op;
    DIR_CTRL *e;

    w = t->work;
    e = func_00321F90(w->line, w->slot);
    e->f16 = 0xFFFF;
    if (w->flags & 0x40) {
        func_00155CA0(t);
        return;
    } else if (w->flags & 0x20) {
        e->flag = -2;
        e->task = 0;
        func_00155CA0(t);
        return;
    } else if (w->pos_mode == 2 && (D_0092F348 & 0x20)) {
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
                func_001A0560();
            }
            ret = D_003D0D40[op](pc, w, t);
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
            func_001A0560();
        }
        w->pc = pc;
    }
    return;
}

void func_00327240(SPRITE_TASK *w);

/* "Director Sprite": runs the sprite's script, then draws it the way its flags say */
void func_00327F10(TASK *t)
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
        func_00155CA0(t);
        return;
    } else if (w->anim.flags & 0x20) {
        func_00322B40(&D_01DC9410[w->spr]);
        func_00155CA0(t);
        return;
    } else if (w->pos_mode == 2 && (D_0092F348 & 0x20)) {
        w->anim.flags &= 0xFFF7;
    } else {
        D_01DC9410[w->spr].count++;
        w->anim.flags |= 8;
        if (w->anim.flags & 4) {
            w->anim.script = func_00327CA0(w->anim.line, w->anim.f16, w->slot);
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
                func_001A0560();
            }
            ret = D_003D0DA0[op](pc, w, t);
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
        if (w->slot == 1 && (D_0092F348 & 2)) {
            return;
        }
    }
    if (D_01DC9410[w->spr].flag & 1) {
        if (w->anim.flags & 0x80) {
            func_00327240(w);
        } else if (w->anim.flags & 0x100) {
            func_00324260(w);
        } else if (w->anim.flags & 0x200) {
            func_00324E30(w);
        } else if (w->anim.flags & 0x400) {
            e = func_00321F90(w->ctrl, w->slot);
            w->sx = w->x - e->w / 2;
            w->sy = w->y - e->h / 2;
            e = func_00321F90(w->anim.line, w->slot);
            w->sx += e->dx;
            w->sy += e->dy;
            func_00323820(w->ctrl, w->sx, w->sy, w->slot);
        }
    }
    return;
}

/* a sprite that follows a control line lets that line go */
int func_00328240(SPRITE_TASK *w)
{
    TASK *ct;
    CTRL_WORK *cw;
    DIR_CTRL *e;

    if (w->anim.flags & 0x400) {
        e = func_00321F90(w->ctrl, w->slot);
        ct = e->task;
        if (ct) {
            cw = ct->work;
            cw->flags |= 0x20;
            func_00323780(w->ctrl, w->slot);
        }
        return 1;
    }
    return 0;
}

/* control: start sprite line y at x (plus the line's offset) */
int func_003282B0(unsigned short *pc, CTRL_WORK *w, TASK *t)
{
    int unused4;
    unsigned short x;
    unsigned short y;

    x = *pc++;
    y = *pc++;
    x += w->f22;
    func_003239E0(w->line, y, x, w->pos_mode, w->obj, w->slot);
    return 2;
}

/* control: wait n frames */
int func_00328300(unsigned short *pc, CTRL_WORK *w, TASK *t)
{
    w->f14++;
    if (w->f14 >= *pc) {
        w->f14 = 0;
        return 0x401;
    }
    return 0x101;
}

/* control: end, start over, stop */
int func_00328330(unsigned short *pc, CTRL_WORK *w, TASK *t)
{
    w->flags |= 0x10;
    return 0x200;
}

int func_00328350(unsigned short *pc, CTRL_WORK *w, TASK *t)
{
    w->flags |= 0x10;
    return 0x1000;
}

int func_00328370(unsigned short *pc, CTRL_WORK *w, TASK *t)
{
    w->flags |= 0x10;
    return 0x800;
}

/* control: the line's size */
int func_00328390(unsigned short *pc, CTRL_WORK *w, TASK *t)
{
    DIR_CTRL *e;

    e = func_00321F90(w->line, w->slot);
    e->w = *pc++;
    e->h = *pc++;
    return 2;
}

int func_003283D0(unsigned short *pc, CTRL_WORK *w, TASK *t)
{
    DIR_CTRL *e;

    e = func_00321F90(w->line, w->slot);
    e->f16 = *pc++;
    return 1;
}

/* sprite: wait n frames */
int func_00328410(unsigned short *pc, SPRITE_TASK *w, TASK *t)
{
    w->anim.f14++;
    if (w->anim.f14 >= *pc) {
        w->anim.f14 = 0;
        return 0x401;
    }
    return 0x101;
}

/* sprite: take size and draw settings from the current animation frame */
int func_00328440(unsigned short *pc, SPRITE_TASK *w, TASK *t)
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
int func_003285A0(unsigned short *pc, SPRITE_TASK *w, TASK *t)
{
    func_00328240(w);
    w->anim.flags &= 0xF87F;
    w->anim.flags |= 0x80;
    w->frame = *pc++;
    w->quad = *pc;
    return 2;
}

/* sprite: follow control line n */
int func_00328600(unsigned short *pc, SPRITE_TASK *w, TASK *t)
{
    unsigned short n;
    TASK *ct;
    CTRL_WORK *cw;

    func_00328240(w);
    w->anim.flags &= 0xF87F;
    w->anim.flags |= 0x400;
    n = *pc++;
    switch (w->pos_mode) {
    case 0:
    case 1:
        ct = func_00323890(n, w->pos_mode, w->slot);
        if (ct) {
            cw = ct->work;
            cw->obj = w->obj;
            w->ctrl = n;
        }
        break;
    case 2:
        ct = func_00323890(n, w->pos_mode, w->slot);
        if (ct) {
            /* the ROM has the float nearest to 0.001 (0x3A83126F); this SHC reads "0.001f"
             * one step low, so the literal is written a little past it */
            func_00322EB0(n, w->z, 0.0010000001f, w->pos_mode, w->slot);
            cw = ct->work;
            cw->obj = w->obj;
            w->ctrl = n;
        }
        break;
    }
    return 1;
}

/* sprite: draw nothing */
int func_00328700(unsigned short *pc, SPRITE_TASK *w, TASK *t)
{
    func_00328240(w);
    w->anim.flags &= 0xF87F;
    return 0;
}

/* sprite: place, move, move for n frames, size */
int func_00328740(unsigned short *pc, SPRITE_TASK *w, TASK *t)
{
    w->x = *pc++;
    w->y = *pc++;
    return 2;
}

int func_00328760(unsigned short *pc, SPRITE_TASK *w, TASK *t)
{
    w->x += *pc++;
    w->y += *pc++;
    return 2;
}

int func_00328790(unsigned short *pc, SPRITE_TASK *w, TASK *t)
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

int func_003287E0(unsigned short *pc, SPRITE_TASK *w, TASK *t)
{
    w->w = *pc++;
    w->h = *pc++;
    return 2;
}

/* sprite: turn, flip, alpha */
int func_00328850(unsigned short *pc, SPRITE_TASK *w, TASK *t)
{
    int unused;

    w->rot = *pc;
    return 1;
}

int func_00328860(unsigned short *pc, SPRITE_TASK *w, TASK *t)
{
    w->anim.flags &= 0xFFFC;
    w->anim.flags |= *pc & 3;
    return 1;
}

int func_00328890(unsigned short *pc, SPRITE_TASK *w, TASK *t)
{
    w->alpha = *pc;
    return 1;
}

/* sprite: draw it as a plain sprite in mode, with a colour */
int func_003288A0(unsigned short *pc, SPRITE_TASK *w, TASK *t)
{
    unsigned int col = 0;

    func_00328240(w);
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
int func_00328920(unsigned short *pc, SPRITE_TASK *w, TASK *t_p)
{
    short *q;
    unsigned short hi;
    unsigned int col;
    func_00328240(w);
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
int func_00328A50(unsigned short *pc, SPRITE_TASK *w, TASK *t)
{
    unsigned short kind;
    unsigned short id;

    kind = *pc++;
    id = *pc++;
    switch (w->slot) {
    case 1:
        switch (kind) {
        case 0:
            func_0014E3F0((id & 0xFF) | 0x400, 0);
            break;
        case 1:
            func_0014E3F0((id & 0xFF) | 0x600, 0);
            break;
        }
        break;
    default:
        switch (kind) {
        case 0:
            func_0014E3F0((id & 0xFF) | 0x400, 0);
            break;
        case 1:
            func_0014E3F0((id & 0xFF) | 0x100, 0);
            break;
        }
        break;
    }
    return 2;
}

/* sprite: nothing */
int func_00328B00(unsigned short *pc, SPRITE_TASK *w, TASK *t)
{
    return 0;
}

/* sprite: end, stop, start over */
int func_00328B10(unsigned short *pc, SPRITE_TASK *w, TASK *t)
{
    w->anim.flags |= 0x10;
    return 0x200;
}

int func_00328B30(unsigned short *pc, SPRITE_TASK *w, TASK *t)
{
    w->anim.flags |= 0x10;
    return 0x1000;
}

int func_00328B50(unsigned short *pc, SPRITE_TASK *w, TASK *t)
{
    w->anim.flags |= 0x10;
    return 0x800;
}

#ifdef KOFXI_PORT
int port_quote_up(int quote);               /* port/src/language.c */
#endif

/* sprite: start the task func_0019ADF0 with two values (kind 0 also works one out) */
int func_00328B70(unsigned short *pc, SPRITE_TASK *w, TASK *t)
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
    nt = func_00155B50(func_0019ADF0, "", 59, 1596, 0);
    nw = nt->work;
    nw->s0 = a;
    nw->s2 = b;
    switch (kind) {
    case 0:
        nw->s38 = func_0015EAA0(D_009B4154, D_009B4172[0], D_009B4175[0], D_009B4171);
        break;
    }
    PORT_ONLY(nw->s2 -= port_quote_up(nw->s38);)
    func_0019C4D0(func_003234F0(w->anim.line, w->spr));
    return 3;
}

/* sprite: the colour of its texture */
int func_00328C50(unsigned short *pc, SPRITE_TASK *w, TASK *t)
{
    unsigned int col = 0;

    col = *pc++;
    col = col << 16;
    col |= *pc++;
    w->tex_col = col;
    return 2;
}

/* the commands of the two scripts */
CTRL_CMD D_003D0D40[] = {
    func_003282B0, func_00328300, func_00327C80, func_00327C80, func_00327C80, func_00327C80, func_00327C80,
    func_00327C80, func_00327C80, func_00327C80, func_00327C80, func_00327C80, func_00327C80, func_00327C80,
    func_00327C80, func_00327C80, func_00327C80, func_00328330, func_00328350, func_00328370, func_00327C80,
    func_00328390, func_003283D0
};

int func_00328920(unsigned short *pc, SPRITE_TASK *w, TASK *t);

SPRITE_CMD D_003D0DA0[] = {
    func_00327C90, func_00328410, func_00328440, func_003285A0, func_00328600, func_00328700, func_00328740,
    func_00328760, func_00328790, func_003287E0, func_00328850, func_00328860, func_00328890, func_003288A0,
    func_00328920, func_00328A50, func_00328B00, func_00328B10, func_00328B30, func_00328B50, func_00328B70,
    func_00327C90, func_00327C90, func_00328C50
};
