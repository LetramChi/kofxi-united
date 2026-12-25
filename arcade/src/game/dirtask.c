/* dirtask.c - the director's tasks: drawing a sprite from its animation frame, and the
 * "Director Ctrl" and "Director Sprite" tasks, which run their script's commands each frame.
 * Then the
 * script commands: each gets the script just past its code, the task's work area and the task,
 * and returns how many words it used, plus 0x100 to wait, 0x200 to end, 0x400 to stop here
 * after it, 0x800 to start over, 0x1000 to stop before it. @base 8C064788 */
#include "kofxi.h"
#include "sprite.h"

/* a task of the game's scheduler: its work area at 16 */
typedef struct {
    long unk[4];
    void *work;
} TASK;

/* a control task's work area */
typedef struct {
    long l0;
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
    long task;                  /* 0 */
    long b;                     /* 4 */
    long c;                     /* 8 */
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
typedef long (*CTRL_CMD)(unsigned short *pc, CTRL_WORK *w, TASK *t);
typedef long (*SPRITE_CMD)(unsigned short *pc, SPRITE_TASK *w, TASK *t);

extern CTRL_CMD g_8C127270[];
extern SPRITE_CMD g_8C1272CC[];
extern DIR_CTRL_LINE g_8C18AB10[];
extern DIR_SPRITE g_8C18BF14[];
extern unsigned short g_8C2179C4;
extern POS16 g_8C27CAA8;
extern short g_8C368982[];
extern QUAD g_8C359ED0;
extern long g_8C368998;
extern unsigned char g_8C3689B5;
#ifdef KOFXI_PORT
int event_goes_on(void);
#endif
extern unsigned char g_8C3689B6[];
extern unsigned char g_8C3689B9[];

/* the work area of the task f_8C065EEC starts */
typedef struct {
    short s0;
    short s2;
    char unk4[34];
    short s38;                  /* 38 */
} SUB_WORK;

long f_8C060ABC(long slot);
void f_8C060FC8(DIR_SPRITE *p);
void f_8C061128(unsigned short n, float z0, float dz, long unused, long slot);
void f_8C061440(long i, long slot);
TASK *f_8C06154C(long i, long mode, long slot);
void f_8C0614E8(long i, long x, long y, long slot);
void f_8C061670(long i, long y, long x, long mode, long obj, long slot);
void f_8C0617DC(TEXTUREH_VTX *vtx, short x, short y, short w, short h, short tw, short th, unsigned long col);
void f_8C0618EE(TEXTUREH_VTX *vtx, short x, short y, float z, short w, short h,
                unsigned short flags, unsigned short mode, long obj, unsigned short rot);
void f_8C061DAE(TEXTUREH_VTX *vtx, short x, short y, float z, short w, short h, short dw, short dh,
                unsigned short flags, unsigned short mode, long obj);
void f_8C061FBA(TEXTUREH_VTX *vtx, unsigned char alpha);
void f_8C062010(SPRITE_TASK *w);
void f_8C062B0C(SPRITE_TASK *w);
short f_8C062E20(short id, short def);
TASK *f_8C079918(void (*func)(void), const char *name, long a, long b, long c);
void f_8C079A54(TASK *t);
void f_8C0A2060(long id, long n);
void f_8C0C75A0(void);
void f_8C0C88E4(long x, ...);
int sprintf(char *s, const char *fmt, ...);
void f_8C0C9F94(float z);
short f_8C0D3524(long a, unsigned char b, unsigned char c, unsigned char d);
float f_8C0611CC(long line, long spr);
void f_8C0950EE(void);
void f_8C0DB580(void);

/* a sprite task, each frame: its animation frame's piece of texture, scaled or turned, at its
 * place; value sprites (quad) first look up the frame that shows their value */
void f_8C064788(SPRITE_TASK *w)
{
    DRAW *p;
    FRAME *rec;
    long unused68;
    unsigned short k;
    short unused56[5];
    long scale[8] = { 8, 16, 32, 64, 128, 256, 512, 1024 };
    DIR_ENTRY *f;
    TEXSIZE *tex;
    long line;
    unsigned short base;
    DIR_CTRL *e;
    long i;

    base = f_8C060ABC(w->slot);
    line = base + w->anim.line;
    e = f_8C060AD8(w->anim.line, w->slot);
    f = f_8C060B10(w->anim.line, w->slot);
    if (e->hidden) {
        return;
    }
    if (w->quad) {
        w->frame = f_8C062E20(w->quad, w->frame);
    }
    w->sx = w->x + e->dx;
    w->sy = w->y + e->dy;
    if (w->frame == 0xFFFF) {
        switch (w->quad) {
        case 280:
            g_8C27CAA8.x = -w->sx + 766;
            g_8C27CAA8.y = -w->sy + 352;
            f_8C0DB580();
            break;
        }
        return;
    }
    rec = &w->anim.frames[w->frame];
    PORT_ONLY(rec = port_rank_frame(w->anim.frames, w->frame);)
    p = &w->draw;
    p->l0 = 0;
    p->tex = f->tex;
    k = (unsigned char)rec->tex_index;
    tex = f->texlist + k;
    if (rec->whole) {
        f_8C0617DC(p->v, 0, 0, rec->w, rec->h, tex->w, tex->h, w->tex_col);
        p->w = w->w / rec->w * scale[p->sx];
        p->h = w->h / rec->h * scale[p->sy];
        f_8C061DAE(p->v, w->sx, w->sy, w->z, rec->w, rec->h, p->w, p->h, w->anim.flags,
                   w->pos_mode, w->obj);
        f_8C061FBA(p->v, w->alpha);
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
        f_8C0617DC(p->v, rec->x, rec->y, rec->w, rec->h, tex->w, tex->h, w->tex_col);
        f_8C0618EE(p->v, w->sx, w->sy, w->z, w->w, w->h, w->anim.flags, w->pos_mode, w->obj,
                   w->rot);
        f_8C061FBA(p->v, w->alpha);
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
        p->tex_index = g_8C368982[1];
        break;
    case 2:
        p->tex_index = g_8C368982[2];
        break;
    case 3:
        p->tex_index = g_8C368982[3];
        break;
    case 4:
        p->tex_index = g_8C368982[0];
        break;
    case 281:
        for (i = 0; i < 4; i++) {
            g_8C359ED0.v[i].x = p->v[i].x - g_8C27CAB8;
            g_8C359ED0.v[i].y = p->v[i].y - g_8C27CAB4;
            g_8C359ED0.v[i].z = p->v[i].z;
        }
        g_8C359ED0.alpha = w->alpha;
        return;
    }
    f_8C092CFC(p, 1);
}

/* script commands that do nothing */
long f_8C064E28(unsigned short *pc, void *w, TASK *t)
{
    return 0;
}

long f_8C064E3E(unsigned short *pc, void *w, TASK *t)
{
    return 0;
}

/* where piece n of line's script starts */
unsigned short *f_8C064E54(unsigned short line, unsigned short n, long slot)
{
    unsigned short *d;
    short a;
    short b;
    short c;
    unsigned short ofs;
    DIR_ENTRY *e;

    e = f_8C060B10(line, slot);
    d = (unsigned short *)e->script;
    a = d[2];
    b = d[3];
    c = d[4];
    ofs = d[n + 5] / 2;
    return d + ofs;
}

/* "Director Ctrl": runs the control line's script until a command waits, jumps or ends it */
void f_8C064EBC(TASK *t)
{
    long ret;
    CTRL_WORK *w;
    unsigned short *pc;
    unsigned short *prev;
    unsigned short op;
    DIR_CTRL *e;

    w = t->work;
    e = f_8C060AD8(w->line, w->slot);
    e->f16 = 0xFFFF;
    if (w->flags & 0x40) {
        f_8C079A54(t);
        return;
    } else if (w->flags & 0x20) {
        e->flag = -2;
        e->task = 0;
        f_8C079A54(t);
        return;
    } else if (w->pos_mode == 2 && (g_8C2179C4 & 0x20)) {
        return;
    } else {
        e->count++;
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
                f_8C0950EE();
            }
            ret = g_8C127270[op](pc, w, t);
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
            f_8C0950EE();
        }
        w->pc = pc;
    }
    return;
}

/* "Director Sprite": runs the sprite's script, then draws it the way its flags say */
void f_8C0650F0(TASK *t)
{
    SPRITE_TASK *w;
    unsigned short *pc;
    unsigned short *prev;
    unsigned short op;
    long ret;
    long unused4;
    DIR_CTRL *e;

    w = t->work;
    if (w->anim.flags & 0x40) {
        f_8C079A54(t);
        return;
    } else if (w->anim.flags & 0x20) {
        f_8C060FC8(&g_8C18BF14[w->spr]);
        f_8C079A54(t);
        return;
    } else if (w->pos_mode == 2 && (g_8C2179C4 & 0x20)) {
        w->anim.flags &= 0xFFF7;
    } else {
        g_8C18BF14[w->spr].count++;
        w->anim.flags |= 8;
        if (w->anim.flags & 4) {
            w->anim.script = f_8C064E54(w->anim.line, w->anim.f16, w->slot);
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
                f_8C0950EE();
            }
            ret = g_8C1272CC[op](pc, w, t);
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
        if (w->slot == 1 && (g_8C2179C4 & 2)) {
            return;
        }
    }
    if (g_8C18BF14[w->spr].flag & 1) {
        if (w->anim.flags & 0x80) {
            f_8C064788(w);
        } else if (w->anim.flags & 0x100) {
            f_8C062010(w);
        } else if (w->anim.flags & 0x200) {
            f_8C062B0C(w);
        } else if (w->anim.flags & 0x400) {
            e = f_8C060AD8(w->ctrl, w->slot);
            w->sx = w->x - e->w / 2;
            w->sy = w->y - e->h / 2;
            e = f_8C060AD8(w->anim.line, w->slot);
            w->sx += e->dx;
            w->sy += e->dy;
            f_8C0614E8(w->ctrl, w->sx, w->sy, w->slot);
        }
    }
    return;
}

/* a sprite that follows a control line lets that line go */
long f_8C0654B6(SPRITE_TASK *w)
{
    TASK *ct;
    CTRL_WORK *cw;
    DIR_CTRL *e;

    if (w->anim.flags & 0x400) {
        e = f_8C060AD8(w->ctrl, w->slot);
        ct = e->task;
        if (ct) {
            cw = ct->work;
            cw->flags |= 0x20;
            f_8C061440(w->ctrl, w->slot);
        }
        return 1;
    }
    return 0;
}

/* control: start sprite line y at x (plus the line's offset) */
long f_8C065536(unsigned short *pc, CTRL_WORK *w, TASK *t)
{
    long unused4;
    unsigned short x;
    unsigned short y;

    x = *pc++;
    y = *pc++;
    x += w->f22;
    f_8C061670(w->line, y, x, w->pos_mode, w->obj, w->slot);
    return 2;
}

/* control: wait n frames */
long f_8C0655AC(unsigned short *pc, CTRL_WORK *w, TASK *t)
{
    w->f14++;
    if (w->f14 >= *pc) {
        w->f14 = 0;
        return 0x401;
    }
    return 0x101;
}

/* control: end, start over, stop */
long f_8C0655E8(unsigned short *pc, CTRL_WORK *w, TASK *t)
{
    w->flags |= 0x10;
    return 0x200;
}

long f_8C065608(unsigned short *pc, CTRL_WORK *w, TASK *t)
{
    w->flags |= 0x10;
    return 0x1000;
}

long f_8C065628(unsigned short *pc, CTRL_WORK *w, TASK *t)
{
    w->flags |= 0x10;
    return 0x800;
}

/* control: the line's size */
long f_8C065648(unsigned short *pc, CTRL_WORK *w, TASK *t)
{
    DIR_CTRL *e;

    e = f_8C060AD8(w->line, w->slot);
    e->w = *pc++;
    e->h = *pc++;
    return 2;
}

long f_8C06569C(unsigned short *pc, CTRL_WORK *w, TASK *t)
{
    DIR_CTRL *e;

    e = f_8C060AD8(w->line, w->slot);
    e->f16 = *pc++;
    return 1;
}

/* sprite: wait n frames */
long f_8C0656E4(unsigned short *pc, SPRITE_TASK *w, TASK *t)
{
    w->anim.f14++;
    if (w->anim.f14 >= *pc) {
        w->anim.f14 = 0;
        return 0x401;
    }
    return 0x101;
}

/* sprite: take size and draw settings from the current animation frame */
long f_8C065728(unsigned short *pc, SPRITE_TASK *w, TASK *t)
{
    FRAME *rec;

    rec = &w->anim.frames[w->frame];
    PORT_ONLY(rec = port_rank_frame(w->anim.frames, w->frame);)
    if (rec->whole) {
        w->alpha = 255;
        w->w = rec->w;
        w->h = rec->h;
        w->draw.b141 = rec->x;
        w->draw.b142 = rec->y;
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
long f_8C065828(unsigned short *pc, SPRITE_TASK *w, TASK *t)
{
    f_8C0654B6(w);
    w->anim.flags &= 0xF87F;
    w->anim.flags |= 0x80;
    w->frame = *pc++;
    w->quad = *pc;
    return 2;
}

/* sprite: follow control line n */
long f_8C065880(unsigned short *pc, SPRITE_TASK *w, TASK *t)
{
    unsigned short n;
    TASK *ct;
    CTRL_WORK *cw;

    f_8C0654B6(w);
    w->anim.flags &= 0xF87F;
    w->anim.flags |= 0x400;
    n = *pc++;
    switch (w->pos_mode) {
    case 0:
    case 1:
        ct = f_8C06154C(n, w->pos_mode, w->slot);
        if (ct) {
            cw = ct->work;
            cw->obj = w->obj;
            w->ctrl = n;
        }
        break;
    case 2:
        ct = f_8C06154C(n, w->pos_mode, w->slot);
        if (ct) {
            /* the ROM has the float nearest to 0.001 (0x3A83126F); this SHC reads "0.001f"
             * one step low, so the literal is written a little past it */
            f_8C061128(n, w->z, 0.0010000001f, w->pos_mode, w->slot);
            cw = ct->work;
            cw->obj = w->obj;
            w->ctrl = n;
        }
        break;
    }
    return 1;
}

/* sprite: draw nothing */
long f_8C0659A8(unsigned short *pc, SPRITE_TASK *w, TASK *t)
{
    f_8C0654B6(w);
    w->anim.flags &= 0xF87F;
    return 0;
}

/* sprite: place, move, move for n frames, size */
long f_8C0659DC(unsigned short *pc, SPRITE_TASK *w, TASK *t)
{
    w->x = *pc++;
    w->y = *pc++;
    return 2;
}

long f_8C065A0E(unsigned short *pc, SPRITE_TASK *w, TASK *t)
{
    w->x += *pc++;
    w->y += *pc++;
    return 2;
}

long f_8C065A48(unsigned short *pc, SPRITE_TASK *w, TASK *t)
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

long f_8C065AB0(unsigned short *pc, SPRITE_TASK *w, TASK *t)
{
    w->w = *pc++;
    w->h = *pc++;
    return 2;
}

/* sprite: turn, flip, alpha */
long f_8C065AF2(unsigned short *pc, SPRITE_TASK *w, TASK *t)
{
    long unused;

    w->rot = *pc;
    return 1;
}

long f_8C065B12(unsigned short *pc, SPRITE_TASK *w, TASK *t)
{
    w->anim.flags &= 0xFFFC;
    w->anim.flags |= *pc & 3;
    return 1;
}

long f_8C065B4C(unsigned short *pc, SPRITE_TASK *w, TASK *t)
{
    w->alpha = *pc;
    return 1;
}

/* sprite: draw it as a plain sprite in mode, with a colour */
long f_8C065B6C(unsigned short *pc, SPRITE_TASK *w, TASK *t)
{
    unsigned long col = 0;

    f_8C0654B6(w);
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
long f_8C065BF4(unsigned short *pc, SPRITE_TASK *w, TASK *t)
{
    long unused16;
    long unused12;
    unsigned short lo;
    unsigned short hi;
    unsigned long col;
    short *q;

    f_8C0654B6(w);
    w->anim.flags &= 0xF87F;
    w->anim.flags |= 0x200;
    w->tw = *pc++;
    w->th = *pc++;
    hi = *pc++;
    lo = *pc++;
    col = (hi << 16) | lo;
    w->corner[0].col = col;
    w->corner[1].col = col;
    hi = *pc++;
    lo = *pc++;
    col = (hi << 16) | lo;
    w->corner[2].col = col;
    w->corner[3].col = col;
    q = (short *)pc;
    w->corner[0].dx = *q++;
    w->corner[0].dy = *q++;
    w->corner[2].dx = *q++;
    w->corner[2].dy = *q++;
    w->corner[3].dx = *q++;
    w->corner[3].dy = *q++;
    w->corner[1].dx = *q++;
    w->corner[1].dy = *q++;
    return 15;
}

/* sprite: a sound, by player (slot 1) or not */
long f_8C065D8E(unsigned short *pc, SPRITE_TASK *w, TASK *t)
{
    unsigned short kind;
    unsigned short id;

    kind = *pc++;
    id = *pc++;
    switch (w->slot) {
    case 1:
        switch (kind) {
        case 0:
            f_8C0A2060((id & 0xFF) | 0x400, 0);
            break;
        case 1:
            f_8C0A2060((id & 0xFF) | 0x600, 0);
            break;
        }
        break;
    default:
        switch (kind) {
        case 0:
            f_8C0A2060((id & 0xFF) | 0x400, 0);
            break;
        case 1:
            f_8C0A2060((id & 0xFF) | 0x100, 0);
            break;
        }
        break;
    }
    return 2;
}

/* sprite: nothing */
long f_8C065E5A(unsigned short *pc, SPRITE_TASK *w, TASK *t)
{
    return 0;
}

/* sprite: end, stop, start over */
long f_8C065E7A(unsigned short *pc, SPRITE_TASK *w, TASK *t)
{
    w->anim.flags |= 0x10;
    return 0x200;
}

long f_8C065EA0(unsigned short *pc, SPRITE_TASK *w, TASK *t)
{
    w->anim.flags |= 0x10;
    return 0x1000;
}

long f_8C065EC6(unsigned short *pc, SPRITE_TASK *w, TASK *t)
{
    w->anim.flags |= 0x10;
    return 0x800;
}

/* sprite: start the task f_8C0C75A0 with two values (kind 0 also works one out) */
long f_8C065EEC(unsigned short *pc, SPRITE_TASK *w, TASK *t)
{
    unsigned short kind;
    unsigned short a;
    unsigned short b;
    SUB_WORK *nw;
    TASK *nt;

    kind = *pc++;
    a = *pc++;
    b = *pc++;
    w->anim.flags &= 0xFE7F;
    nt = f_8C079918(f_8C0C75A0, "", 59, 1596, 0);
    nw = nt->work;
    nw->s0 = a;
    nw->s2 = b;
    switch (kind) {
    case 0:
#ifdef KOFXI_PORT
        if (event_goes_on()) {          /* port/src/event.c: what the winner says, not the farewell */
            nw->s38 = f_8C0D3524(g_8C368998, g_8C3689B6[0], g_8C3689B9[0], 0);
        } else
#endif
        nw->s38 = f_8C0D3524(g_8C368998, g_8C3689B6[0], g_8C3689B9[0], g_8C3689B5);
        break;
    }
    PORT_ONLY({ extern char *g_8C35BE7C[]; nw->s2 -= port_lift(g_8C35BE7C[4], nw->s38); })
    f_8C0C9F94(f_8C0611CC(w->anim.line, w->spr));
    return 3;
}

/* sprite: the colour of its texture */
long f_8C065FE8(unsigned short *pc, SPRITE_TASK *w, TASK *t)
{
    unsigned long col = 0;

    col = *pc++;
    col = col << 16;
    col |= *pc++;
    w->tex_col = col;
    return 2;
}

/* debug: control line 6's counter, then every live sprite line (number, script, z, counter) */
void f_8C066030(void)
{
    long i;
    long x;
    long y;
    char buf[64];

    x = 5;
    y = 5;
    i = 6;
    sprintf(buf, "M-%03X TIME-%d", i, g_8C18AB10[i].count);
    f_8C0C88E4(x, 4, 15.5f, 12, buf);
    x = 5;
    y = 5;
    for (i = 0; i < 512; i++) {
        if (g_8C18BF14[i].task) {
            njPrintColor(-1);
            sprintf(buf, "SPR%03d(%03X):M-%03X Z-%.3f %d", i, i, g_8C18BF14[i].c, g_8C18BF14[i].z,
                    g_8C18BF14[i].count);
            f_8C0C88E4(x, y, 15.5f, 12, buf);
            y++;
            if (y >= 29) {
                x += 22;
                y = 5;
            }
        }
    }
}

/* the commands of the two scripts */
CTRL_CMD g_8C127270[] = {
    f_8C065536, f_8C0655AC, f_8C064E28, f_8C064E28, f_8C064E28, f_8C064E28, f_8C064E28,
    f_8C064E28, f_8C064E28, f_8C064E28, f_8C064E28, f_8C064E28, f_8C064E28, f_8C064E28,
    f_8C064E28, f_8C064E28, f_8C064E28, f_8C0655E8, f_8C065608, f_8C065628, f_8C064E28,
    f_8C065648, f_8C06569C
};
SPRITE_CMD g_8C1272CC[] = {
    f_8C064E3E, f_8C0656E4, f_8C065728, f_8C065828, f_8C065880, f_8C0659A8, f_8C0659DC,
    f_8C065A0E, f_8C065A48, f_8C065AB0, f_8C065AF2, f_8C065B12, f_8C065B4C, f_8C065B6C,
    f_8C065BF4, f_8C065D8E, f_8C065E5A, f_8C065E7A, f_8C065EA0, f_8C065EC6, f_8C065EEC,
    f_8C064E3E, f_8C064E3E, f_8C065FE8
};
