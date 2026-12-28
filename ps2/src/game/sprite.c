/* sprite.c - SNK's 2D sprites: the texture coordinates of a quad, drawing a sprite with
 * its flips and offsets, and the director's sprite task. @base 8C0617DC */
#include "game/kofxi.h"
#include "game/sprite.h"
#include "game/lib.h"

/* the four corners' u, v of a w x h piece at x, y of a tw x th texture */
void quad_uv(TEXTUREH_VTX *vtx, short x, short y, short w, short h, short tw, short th, unsigned int col)
{
    float u0;
    float v0;
    float u1;
    float v1;
    TEXTUREH_VTX *p;
    int unused;

    u0 = (float)x / (float)tw;
    v0 = (float)y / (float)th;
    u1 = (float)(x + w) / (float)tw;
    v1 = (float)(y + h) / (float)th;
    p = vtx;
    p->u = u0;
    p->v = v0;
    p->col = col;
    p->offset = 0;
    p++;
    p->u = u0;
    p->v = v1;
    p->col = col;
    p->offset = 0;
    p++;
    p->u = u1;
    p->v = v0;
    p->col = col;
    p->offset = 0;
    p++;
    p->u = u1;
    p->v = v1;
    p->col = col;
    p->offset = 0;
}

short layer_offset(int obj, int axis);
void point_turn(POINT3 *center, POINT3 *in, int *ang, POINT3 *out);

/* a w x h sprite at x, y (its centre) and depth z into four vertices: flipped by flags bit 0
 * (x) and 1 (y), moved by mode (1: the camera, 2: an object's offset) and, with rot, turned
 * around its centre by rot / 100 (a Ninja angle) */
void quad_place(TEXTUREH_VTX *vtx, short x, short y, float z, short w, short h,
                unsigned short flags, unsigned short mode, int obj, unsigned short rot)
{
    short sx[4];
    short sy[4];
    short unk[8];       /* not used: they keep the frame as SNK's */
    short unkA;
    short px;
    short py;
    int i;
    TEXTUREH_VTX *p;
    TEXTUREH_VTX tmp[4];
    POINT3 c;
    POINT3 in;
    int ang[3];
    POINT3 out;
    int cx;
    int cy;

    px = x - w / 2;
    py = y - h / 2;
    switch (mode) {
    case 0:
        break;
    case 1:
        px += g_view_left_as2;
        py += g_view_top_as2;
        break;
    case 2:
        px += layer_offset(obj, 0);
        py += layer_offset(obj, 1);
        break;
    }
    cx = px + w / 2;
    cy = py + h / 2;
    if (flags & 1) {
        sx[2] = px;
        sx[0] = px + w;
        sx[1] = sx[0];
        sx[3] = sx[2];
    } else {
        sx[0] = px;
        sx[2] = px + w;
        sx[1] = sx[0];
        sx[3] = sx[2];
    }
    if (flags & 2) {
        sy[1] = py;
        sy[0] = py + h;
        sy[2] = sy[0];
        sy[3] = sy[1];
    } else {
        sy[0] = py;
        sy[1] = py + h;
        sy[2] = sy[0];
        sy[3] = sy[1];
    }
    if (rot) {
        p = tmp;
        p->x = sx[0];
        p->y = sy[0];
        p->z = z;
        p++;
        p->x = sx[1];
        p->y = sy[1];
        p->z = z;
        p++;
        p->x = sx[2];
        p->y = sy[2];
        p->z = z;
        p++;
        p->x = sx[3];
        p->y = sy[3];
        p->z = z;
        p = vtx;
        c.x = cx;
        c.y = cy;
        c.z = z;
        for (i = 0; i < 4; i++) {
            in.x = tmp[i].x;
            in.y = tmp[i].y;
            in.z = tmp[i].z;
            ang[0] = 0;
            ang[1] = 0;
            ang[2] = rot / 100.0f;
            point_turn(&c, &in, ang, &out);
            p->x = out.x;
            p->y = out.y;
            p->z = z;
            p++;
        }
    } else {
        p = vtx;
        p->x = sx[0];
        p->y = sy[0];
        p->z = z;
        p++;
        p->x = sx[1];
        p->y = sy[1];
        p->z = z;
        p++;
        p->x = sx[2];
        p->y = sy[2];
        p->z = z;
        p++;
        p->x = sx[3];
        p->y = sy[3];
        p->z = z;
    }
}

/* the same without turning, and with the size drawn (dw x dh) apart from the size centred */
void quad_place_cut(TEXTUREH_VTX *vtx, short x, short y, float z, short w, short h, short dw, short dh,
                unsigned short flags, unsigned short mode, int obj)
{
    short sx[4];
    short sy[4];
    short unk[8];       /* not used: they keep the frame as SNK's */
    TEXTUREH_VTX *p;
    short unkA;
    short px;
    short py;

    px = x - w / 2;
    py = y - h / 2;
    switch (mode) {
    case 0:
        break;
    case 1:
        px += g_view_left_as2;
        py += g_view_top_as2;
        break;
    case 2:
        px += layer_offset(obj, 0);
        py += layer_offset(obj, 1);
        break;
    }
    if (flags & 1) {
        sx[2] = px;
        sx[0] = px + dw;
        sx[1] = sx[0];
        sx[3] = sx[2];
    } else {
        sx[0] = px;
        sx[2] = px + dw;
        sx[1] = sx[0];
        sx[3] = sx[2];
    }
    if (flags & 2) {
        sy[1] = py;
        sy[0] = py + dh;
        sy[2] = sy[0];
        sy[3] = sy[1];
    } else {
        sy[0] = py;
        sy[1] = py + dh;
        sy[2] = sy[0];
        sy[3] = sy[1];
    }
    p = vtx;
    p->x = sx[0];
    p->y = sy[0];
    p->z = z;
    p++;
    p->x = sx[1];
    p->y = sy[1];
    p->z = z;
    p++;
    p->x = sx[2];
    p->y = sy[2];
    p->z = z;
    p++;
    p->x = sx[3];
    p->y = sy[3];
    p->z = z;
}

/* the four vertices' alpha */
void quad_alpha(TEXTUREH_VTX *vtx, unsigned char alpha)
{
    TEXTUREH_VTX *p;
    unsigned int col;

    p = vtx;
    col = (p->col & 0xFFFFFF) | (alpha << 24);
    p->col = col;
    p++;
    p->col = col;
    p++;
    p->col = col;
    p++;
    p->col = col;
    p++;
}

/* the 12 quads the sprite task can copy its corners into */

/* a sprite task, each frame: the quad of its animation frame at its place plus the camera's */
/* the corners of a gauge (64 bytes) */
typedef struct {
    POINT3 v[4];
    char unk48[12];
    short alpha;                /* 60 */
} BARQUAD;
extern BARQUAD g_life_bar_places[4][3];
extern BARQUAD g_gauge_places[4][2];
extern struct { POINT3 v[4]; short alpha; short w50; char b52; } g_stun_places[4];
extern struct { short y; short y1; short x; short x1; } g_view_top;     /* the screen's edges */
void njDrawPolygon2DExSetData(void *v, int n);
void circle_add(unsigned int col, float s, float x, float y, float z, float r, short n);
float game_fabsf_as2(float x);
/* a sprite task, each frame: the quad of its animation frame at its place plus the camera's */
void clip_sprite_draw(SPRITE_TASK *w)
{
    DRAW *p;
    FRAME *rec;
    unsigned short k;
    unsigned int col;
    int draw = 0;
    int i;
    unsigned int flags;
    DIR_ENTRY *f;
    TEXSIZE *tex;
    DIR_CTRL *e;
    float x;
    float y;
    CORNER q[4];

    e = clip_ctrl(w->anim.line, w->slot);
    f = clip_entry(w->anim.line, w->slot);
    if (e->hidden) {
        return;
    }
    rec = &w->anim.frames[w->frame];
    p = &w->draw;
    p->l0 = 0;
    p->tex = f->tex;
    w->sx = w->x + e->dx;
    w->sy = w->y + e->dy;
    k = rec->tex_index;
    tex = f->texlist + k;
    flags = w->anim.flags;
    if (flags & 1) {
        p->v[2].x = w->sx + g_view_top.x;
        p->v[3].x = p->v[2].x;
        p->v[0].x = p->v[2].x + w->w;
        p->v[1].x = p->v[0].x;
    } else {
        p->v[0].x = w->sx + g_view_top.x;
        p->v[1].x = p->v[0].x;
        p->v[2].x = p->v[0].x + w->w;
        p->v[3].x = p->v[2].x;
    }
    if (flags & 2) {
        p->v[1].y = w->sy + g_view_top.y;
        p->v[0].y = p->v[0].y + w->h;
        p->v[2].y = p->v[0].y;
        p->v[3].y = p->v[1].y;
    } else {
        p->v[0].y = w->sy + g_view_top.y;
        p->v[1].y = p->v[0].y + w->h;
        p->v[2].y = p->v[0].y;
        p->v[3].y = p->v[1].y;
    }
    p->v[0].z = w->z;
    p->v[1].z = w->z;
    p->v[2].z = w->z;
    p->v[3].z = w->z;
    col = (w->alpha << 24) | (w->col & 0xFFFFFF);
    p->v[0].col = col;
    p->v[0].offset = 0;
    p->v[1].col = col;
    p->v[1].offset = 0;
    p->v[2].col = col;
    p->v[2].offset = 0;
    p->v[3].col = col;
    p->v[3].offset = 0;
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
    p->tex_index = rec->tex_index;
    p->s134 = 0;
    p->s136 = 0;
    p->b138 = 0;
    p->b140 = 0;
    switch (w->mode) {
    case 0:
        p->kind = 2;
        draw = 1;
        break;
    case 1:
        p->kind = 1;
        switch (w->quad) {
        case 1:
            for (i = 0; i < 4; i++) {
                g_life_bar_places[0][0].v[i].x = p->v[i].x;
                g_life_bar_places[0][0].v[i].y = p->v[i].y;
                g_life_bar_places[0][0].v[i].z = p->v[i].z;
            }
            g_life_bar_places[0][0].alpha = w->alpha;
            break;
        case 2:
            for (i = 0; i < 4; i++) {
                g_life_bar_places[0][1].v[i].x = p->v[i].x;
                g_life_bar_places[0][1].v[i].y = p->v[i].y;
                g_life_bar_places[0][1].v[i].z = p->v[i].z;
            }
            g_life_bar_places[0][1].alpha = w->alpha;
            break;
        case 3:
            for (i = 0; i < 4; i++) {
                g_life_bar_places[0][2].v[i].x = p->v[i].x;
                g_life_bar_places[0][2].v[i].y = p->v[i].y;
                g_life_bar_places[0][2].v[i].z = p->v[i].z;
            }
            g_life_bar_places[0][2].alpha = w->alpha;
            break;
        case 4:
            for (i = 0; i < 4; i++) {
                g_life_bar_places[1][0].v[i].x = p->v[i].x;
                g_life_bar_places[1][0].v[i].y = p->v[i].y;
                g_life_bar_places[1][0].v[i].z = p->v[i].z;
            }
            g_life_bar_places[1][0].alpha = w->alpha;
            break;
        case 5:
            for (i = 0; i < 4; i++) {
                g_life_bar_places[1][1].v[i].x = p->v[i].x;
                g_life_bar_places[1][1].v[i].y = p->v[i].y;
                g_life_bar_places[1][1].v[i].z = p->v[i].z;
            }
            g_life_bar_places[1][1].alpha = w->alpha;
            break;
        case 6:
            for (i = 0; i < 4; i++) {
                g_life_bar_places[1][2].v[i].x = p->v[i].x;
                g_life_bar_places[1][2].v[i].y = p->v[i].y;
                g_life_bar_places[1][2].v[i].z = p->v[i].z;
            }
            g_life_bar_places[1][2].alpha = w->alpha;
            break;
        case 7:
            for (i = 0; i < 4; i++) {
                g_gauge_places[0][0].v[i].x = p->v[i].x;
                g_gauge_places[0][0].v[i].y = p->v[i].y;
                g_gauge_places[0][0].v[i].z = p->v[i].z;
            }
            g_gauge_places[0][0].alpha = w->alpha;
            break;
        case 8:
            for (i = 0; i < 4; i++) {
                g_gauge_places[1][0].v[i].x = p->v[i].x;
                g_gauge_places[1][0].v[i].y = p->v[i].y;
                g_gauge_places[1][0].v[i].z = p->v[i].z;
            }
            g_gauge_places[1][0].alpha = w->alpha;
            break;
        case 9:
            for (i = 0; i < 4; i++) {
                g_gauge_places[0][1].v[i].x = p->v[i].x;
                g_gauge_places[0][1].v[i].y = p->v[i].y;
                g_gauge_places[0][1].v[i].z = p->v[i].z;
            }
            g_gauge_places[0][1].alpha = w->alpha;
            break;
        case 10:
            for (i = 0; i < 4; i++) {
                g_gauge_places[1][1].v[i].x = p->v[i].x;
                g_gauge_places[1][1].v[i].y = p->v[i].y;
                g_gauge_places[1][1].v[i].z = p->v[i].z;
            }
            g_gauge_places[1][1].alpha = w->alpha;
            break;
        case 11:
            for (i = 0; i < 4; i++) {
                g_stun_places[0].v[i].x = p->v[i].x;
                g_stun_places[0].v[i].y = p->v[i].y;
                g_stun_places[0].v[i].z = p->v[i].z;
            }
            g_stun_places[0].alpha = w->alpha;
            break;
        case 12:
            for (i = 0; i < 4; i++) {
                g_stun_places[1].v[i].x = p->v[i].x;
                g_stun_places[1].v[i].y = p->v[i].y;
                g_stun_places[1].v[i].z = p->v[i].z;
            }
            g_stun_places[1].alpha = w->alpha;
            break;
        case 0:
            draw = 1;
            break;
        default:
            draw = 1;
            break;
        }
        break;
    case 2:
    case 3:
        p->kind = 1;
        draw = 1;
        break;
    }
    if (draw) {
        if ((unsigned char)p->kind == 1) {
            for (i = 0; i < 4; i++) {
                q[i].dx = p->v[i].x - g_view_top.x;
                q[i].dy = p->v[i].y - g_view_top.y;
                q[i].f8 = p->v[i].z;
                q[i].col = p->v[i].col;
            }
            njDrawPolygon2DExSetData(q, 4);
        } else {
            x = p->v[0].x - g_view_top.x;
            y = p->v[0].y - g_view_top.y;
            circle_add(p->v[0].col, 1.0f, x, y, p->v[0].z, game_fabsf_as2(p->v[0].x - p->v[2].x) / 2.0f, 56);
        }
    }
}

unsigned short movie_first_clip(int slot);
int njRoundUp();                /* called without a prototype: its float goes as a double */
#define njAbs(n) ((float)game_fabsf((float)(n)))

/* a stretched sprite task, each frame: like clip_sprite_draw, with its top-left corner pulled in by
 * corner[0] scaled from tw x th to w x h, and a colour per corner */
/* The compiler gives the registers another order once the file has used a double. */
#ifdef __MWERKS__
static int double_seen(double x)
{
    return x < 0;
}
#endif

/* a stretched sprite task, each frame: like clip_sprite_draw, with its top-left corner pulled in by
 * corner[0] scaled from tw x th to w x h, and a colour per corner */
void clip_sprite_draw_stretched(SPRITE_TASK *w)
{
    DRAW *p;
    FRAME *rec;
    int unused44;
    unsigned short k;
    unsigned int col;
    int i;
    float rx;
    float ry;
    int unused20;
    DIR_ENTRY *f;
    TEXSIZE *tex;
    int line;
    unsigned short base;
    DIR_CTRL *e;

    base = movie_first_clip(w->slot);
    line = base + w->anim.line;
    e = clip_ctrl(w->anim.line, w->slot);
    f = clip_entry(w->anim.line, w->slot);
    if (e->hidden) {
        return;
    }
    rec = &w->anim.frames[w->frame];
    p = &w->draw;
    p->l0 = 0;
    p->tex = f->tex;
    w->sx = w->x + e->dx;
    w->sy = w->y + e->dy;
    k = rec->tex_index;
    tex = f->texlist + k;
    rx = (float)w->w / (float)w->tw;
    ry = (float)w->h / (float)w->th;
    p->v[0].x = (float)(w->sx + g_view_left_as2) - njAbs(njRoundUp(w->corner[0].dx * rx));
    p->v[1].x = p->v[0].x;
    p->v[2].x = p->v[0].x + w->w;
    p->v[3].x = p->v[2].x;
    p->v[0].y = (float)(w->sy + g_view_top_as2) - njAbs(njRoundUp(w->corner[0].dy * ry));
    p->v[1].y = p->v[0].y + w->h;
    p->v[2].y = p->v[0].y;
    p->v[3].y = p->v[1].y;
    for (i = 0; i < 4; i++) {
        col = (w->alpha << 24) | (w->corner[i].col & 0xFFFFFF);
        p->v[i].col = col;
    }
    p->v[0].z = w->z;
    p->v[1].z = w->z;
    p->v[2].z = w->z;
    p->v[3].z = w->z;
    p->v[0].offset = 0;
    p->v[1].offset = 0;
    p->v[2].offset = 0;
    p->v[3].offset = 0;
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
    p->tex_index = rec->tex_index;
    p->s134 = 0;
    p->s136 = 0;
    p->b138 = 0;
    p->b140 = 0;
    p->kind = 1;
    texture_user_add(p, 1);
}

/* KOF XI's player state, as far as the director's values read it */
typedef struct {
    char unk0[1];
    unsigned char b1;           /* 1 */
    char unk2[30];
} TEAM_MEMBER;

typedef struct {
    char unk0[9];
    unsigned char b9;           /* 9 */
    char unk10[30];
    unsigned char sel[3];       /* 40: the team order */
    char unk43[13];
    int gauge;                 /* 56 */
    int l60;                   /* 60 */
    char unk64[268];
    TEAM_MEMBER team[3];        /* 252 */ /* +0x14C here */
    char unk1AC[156];
} PLAYER;                       /* 0x248 bytes; a field's name carries its place on the arcade */

/* a record with its date and time: 10 with a score, then 10 with a two-digit value */
typedef struct {
    short year;                 /* 0 */
    short month;                /* 2 */
    short day;                  /* 4 */
    char hour;                  /* 6 */
    char min;                   /* 7 */
    char sec;                   /* 8 */
    int score;                 /* 12 */
} RECORD;

typedef struct {
    short year;                 /* 0 */
    short month;                /* 2 */
    short day;                  /* 4 */
    char hour;                  /* 6 */
    char min;                   /* 7 */
    char sec;                   /* 8 */
    unsigned short value;       /* 10 */
} RECORD2;

extern PLAYER teams[];
extern PLAYER g_8C27CD9C[];
extern short g_round_timer[3];
extern unsigned char g_victory_members[3];
extern unsigned char game_language;
extern int g_8C36899C;
extern int g_8C3689A0;
extern int g_8C3689A4;
extern int g_8C3689A8;
extern int g_8C3689AC;
extern int g_8C3689B0;
extern RECORD g_score_table[10];
extern RECORD2 g_wins_table[10];
extern int g_continue_count;
extern short g_select_time_full[];
extern short g_order_time_full[];
int digit_of(int n, int pos);

/* the frame a director sprite shows for value id (5-287): a digit of a counter, a record's
 * date, a player's team member...; def for anything else */
extern unsigned char game_language_as2;
extern int D_009B4158;
extern int D_009B415C;
extern int D_009B4160;
extern int D_009B4164;
extern int g_victory_total;
extern int D_009B416C;
/* the frame a director sprite shows for value id (5-287): a digit of a counter, a record's
 * date, a player's team member...; def for anything else */
unsigned short clip_value_frame(short id, unsigned short def)
{
    unsigned short res;
    unsigned char c;
    int t;

    res = def;
    switch (id) {
    case 5:
        res = teams[0].b9 % 10 + 37;
        break;
    case 6:
        res = teams[0].b9 / 10 % 10 + 37;
        break;
    case 7:
        res = teams[1].b9 % 10 + 37;
        break;
    case 8:
        res = teams[1].b9 / 10 % 10 + 37;
        break;
    case 9:
        res = g_round_timer[0] % 10 + 21;
        if (g_round_timer[1] < 0) {
            res = 177;
        }
        break;
    case 10:
        res = g_round_timer[0] / 10 % 10 + 21;
        if (g_round_timer[1] < 0) {
            res = 176;
        }
        break;
    case 11:
        c = teams[0].team[teams[0].sel[0]].b1;
        res = c + 80;
        if (c >= 41) {
            res = c + 121;
        }
        break;
    case 12:
        c = teams[0].team[teams[0].sel[1]].b1;
        res = c + 121;
        if (c >= 41) {
            res = c + 128;
        }
        break;
    case 13:
        c = teams[0].team[teams[0].sel[2]].b1;
        res = c + 121;
        if (c >= 41) {
            res = c + 128;
        }
        break;
    case 14:
        c = teams[1].team[teams[1].sel[0]].b1;
        res = c + 80;
        if (c >= 41) {
            res = c + 121;
        }
        break;
    case 15:
        c = teams[1].team[teams[1].sel[1]].b1;
        res = c + 121;
        if (c >= 41) {
            res = c + 128;
        }
        break;
    case 16:
        c = teams[1].team[teams[1].sel[2]].b1;
        res = c + 121;
        if (c >= 41) {
            res = c + 128;
        }
        break;
    case 17:
        c = g_victory_members[2];
        if (c == 14) {
            switch (game_language_as2) {
            case 0:
                res = c + 67;
                break;
            case 1:
            case 2:
            default:
                res = 107;
                break;
            }
        } else {
            res = c + 67;
            if (c >= 41) {
                res = c + 196;
            }
        }
        break;
    case 18:
        c = g_victory_members[1];
        if (c == 14) {
            switch (game_language_as2) {
            case 0:
                res = c + 67;
                break;
            case 1:
            case 2:
            default:
                res = 107;
                break;
            }
        } else {
            res = c + 67;
            if (c >= 41) {
                res = c + 196;
            }
        }
        break;
    case 19:
        c = g_victory_members[0];
        if (c == 14) {
            switch (game_language_as2) {
            case 0:
                res = c + 67;
                break;
            case 1:
            case 2:
            default:
                res = 107;
                break;
            }
        } else {
            res = c + 67;
            if (c >= 41) {
                res = c + 196;
            }
        }
        break;
    case 20:
        res = digit_of(D_009B4158, 0) + 15;
        break;
    case 21:
        res = digit_of(D_009B4158, 1) + 15;
        break;
    case 22:
        res = digit_of(D_009B4158, 2) + 15;
        break;
    case 23:
        res = digit_of(D_009B4158, 3) + 15;
        break;
    case 24:
        res = digit_of(D_009B4158, 4) + 15;
        break;
    case 25:
        res = digit_of(D_009B4158, 5) + 15;
        break;
    case 26:
        res = digit_of(D_009B415C, 0) + 15;
        break;
    case 27:
        res = digit_of(D_009B415C, 1) + 15;
        break;
    case 28:
        res = digit_of(D_009B415C, 2) + 15;
        break;
    case 29:
        res = digit_of(D_009B415C, 3) + 15;
        break;
    case 30:
        res = digit_of(D_009B415C, 4) + 15;
        break;
    case 31:
        res = digit_of(D_009B415C, 5) + 15;
        break;
    case 32:
        res = digit_of(D_009B4160, 0) + 15;
        break;
    case 33:
        res = digit_of(D_009B4160, 1) + 15;
        break;
    case 34:
        res = digit_of(D_009B4160, 2) + 15;
        break;
    case 35:
        res = digit_of(D_009B4160, 3) + 15;
        break;
    case 36:
        res = digit_of(D_009B4160, 4) + 15;
        break;
    case 37:
        res = digit_of(D_009B4160, 5) + 15;
        break;
    case 38:
        res = digit_of(D_009B4164, 0) + 15;
        break;
    case 39:
        res = digit_of(D_009B4164, 1) + 15;
        break;
    case 40:
        res = digit_of(D_009B4164, 2) + 15;
        break;
    case 41:
        res = digit_of(D_009B4164, 3) + 15;
        break;
    case 42:
        res = digit_of(D_009B4164, 4) + 15;
        break;
    case 43:
        res = digit_of(D_009B4164, 5) + 15;
        break;
    case 44:
        res = digit_of(g_victory_total, 0) + 15;
        break;
    case 45:
        res = digit_of(g_victory_total, 1) + 15;
        break;
    case 46:
        res = digit_of(g_victory_total, 2) + 15;
        break;
    case 47:
        res = digit_of(g_victory_total, 3) + 15;
        break;
    case 48:
        res = digit_of(g_victory_total, 4) + 15;
        break;
    case 49:
        res = digit_of(g_victory_total, 5) + 15;
        break;
    case 50:
        res = digit_of(g_victory_total, 6) + 15;
        break;
    case 51:
        res = digit_of(g_victory_total, 7) + 15;
        break;
    case 52:
        res = digit_of(D_009B416C, 0) + 25;
        break;
    case 53:
        res = digit_of(D_009B416C, 1) + 25;
        break;
    case 54:
        t = g_score_table[0].year;
        res = t >= 41 ? t + 495 : t + 1;
        break;
    case 55:
        t = g_score_table[0].month;
        res = t >= 41 ? t + 495 : t + 1;
        break;
    case 56:
        t = g_score_table[0].day;
        res = t >= 41 ? t + 495 : t + 1;
        break;
    case 57:
        t = g_score_table[1].year;
        res = t >= 41 ? t + 495 : t + 1;
        break;
    case 58:
        t = g_score_table[1].month;
        res = t >= 41 ? t + 495 : t + 1;
        break;
    case 59:
        t = g_score_table[1].day;
        res = t >= 41 ? t + 495 : t + 1;
        break;
    case 60:
        t = g_score_table[2].year;
        res = t >= 41 ? t + 495 : t + 1;
        break;
    case 61:
        t = g_score_table[2].month;
        res = t >= 41 ? t + 495 : t + 1;
        break;
    case 62:
        t = g_score_table[2].day;
        res = t >= 41 ? t + 495 : t + 1;
        break;
    case 63:
        t = g_score_table[3].year;
        res = t >= 41 ? t + 495 : t + 1;
        break;
    case 64:
        t = g_score_table[3].month;
        res = t >= 41 ? t + 495 : t + 1;
        break;
    case 65:
        t = g_score_table[3].day;
        res = t >= 41 ? t + 495 : t + 1;
        break;
    case 66:
        t = g_score_table[4].year;
        res = t >= 41 ? t + 495 : t + 1;
        break;
    case 67:
        t = g_score_table[4].month;
        res = t >= 41 ? t + 495 : t + 1;
        break;
    case 68:
        t = g_score_table[4].day;
        res = t >= 41 ? t + 495 : t + 1;
        break;
    case 69:
        t = g_score_table[5].year;
        res = t >= 41 ? t + 495 : t + 1;
        break;
    case 70:
        t = g_score_table[5].month;
        res = t >= 41 ? t + 495 : t + 1;
        break;
    case 71:
        t = g_score_table[5].day;
        res = t >= 41 ? t + 495 : t + 1;
        break;
    case 72:
        t = g_score_table[6].year;
        res = t >= 41 ? t + 495 : t + 1;
        break;
    case 73:
        t = g_score_table[6].month;
        res = t >= 41 ? t + 495 : t + 1;
        break;
    case 74:
        t = g_score_table[6].day;
        res = t >= 41 ? t + 495 : t + 1;
        break;
    case 75:
        t = g_score_table[7].year;
        res = t >= 41 ? t + 495 : t + 1;
        break;
    case 76:
        t = g_score_table[7].month;
        res = t >= 41 ? t + 495 : t + 1;
        break;
    case 77:
        t = g_score_table[7].day;
        res = t >= 41 ? t + 495 : t + 1;
        break;
    case 78:
        t = g_score_table[8].year;
        res = t >= 41 ? t + 495 : t + 1;
        break;
    case 79:
        t = g_score_table[8].month;
        res = t >= 41 ? t + 495 : t + 1;
        break;
    case 80:
        t = g_score_table[8].day;
        res = t >= 41 ? t + 495 : t + 1;
        break;
    case 81:
        t = g_score_table[9].year;
        res = t >= 41 ? t + 495 : t + 1;
        break;
    case 82:
        t = g_score_table[9].month;
        res = t >= 41 ? t + 495 : t + 1;
        break;
    case 83:
        t = g_score_table[9].day;
        res = t >= 41 ? t + 495 : t + 1;
        break;
    case 84:
        res = g_score_table[0].hour + 41;
        break;
    case 85:
        res = g_score_table[0].min + 41;
        break;
    case 86:
        res = g_score_table[0].sec + 41;
        break;
    case 87:
        res = g_score_table[1].hour + 41;
        break;
    case 88:
        res = g_score_table[1].min + 41;
        break;
    case 89:
        res = g_score_table[1].sec + 41;
        break;
    case 90:
        res = g_score_table[2].hour + 41;
        break;
    case 91:
        res = g_score_table[2].min + 41;
        break;
    case 92:
        res = g_score_table[2].sec + 41;
        break;
    case 93:
        res = g_score_table[3].hour + 41;
        break;
    case 94:
        res = g_score_table[3].min + 41;
        break;
    case 95:
        res = g_score_table[3].sec + 41;
        break;
    case 96:
        res = g_score_table[4].hour + 41;
        break;
    case 97:
        res = g_score_table[4].min + 41;
        break;
    case 98:
        res = g_score_table[4].sec + 41;
        break;
    case 99:
        res = g_score_table[5].hour + 41;
        break;
    case 100:
        res = g_score_table[5].min + 41;
        break;
    case 101:
        res = g_score_table[5].sec + 41;
        break;
    case 102:
        res = g_score_table[6].hour + 41;
        break;
    case 103:
        res = g_score_table[6].min + 41;
        break;
    case 104:
        res = g_score_table[6].sec + 41;
        break;
    case 105:
        res = g_score_table[7].hour + 41;
        break;
    case 106:
        res = g_score_table[7].min + 41;
        break;
    case 107:
        res = g_score_table[7].sec + 41;
        break;
    case 108:
        res = g_score_table[8].hour + 41;
        break;
    case 109:
        res = g_score_table[8].min + 41;
        break;
    case 110:
        res = g_score_table[8].sec + 41;
        break;
    case 111:
        res = g_score_table[9].hour + 41;
        break;
    case 112:
        res = g_score_table[9].min + 41;
        break;
    case 113:
        res = g_score_table[9].sec + 41;
        break;
    case 114:
        res = digit_of(g_score_table[0].score, 0) + 89;
        break;
    case 115:
        res = digit_of(g_score_table[0].score, 1) + 89;
        break;
    case 116:
        res = digit_of(g_score_table[0].score, 2) + 89;
        break;
    case 117:
        res = digit_of(g_score_table[0].score, 3) + 89;
        break;
    case 118:
        res = digit_of(g_score_table[0].score, 4) + 89;
        break;
    case 119:
        res = digit_of(g_score_table[0].score, 5) + 89;
        break;
    case 120:
        res = digit_of(g_score_table[0].score, 6) + 89;
        break;
    case 121:
        res = digit_of(g_score_table[0].score, 7) + 89;
        break;
    case 122:
        res = digit_of(g_score_table[1].score, 0) + 89;
        break;
    case 123:
        res = digit_of(g_score_table[1].score, 1) + 89;
        break;
    case 124:
        res = digit_of(g_score_table[1].score, 2) + 89;
        break;
    case 125:
        res = digit_of(g_score_table[1].score, 3) + 89;
        break;
    case 126:
        res = digit_of(g_score_table[1].score, 4) + 89;
        break;
    case 127:
        res = digit_of(g_score_table[1].score, 5) + 89;
        break;
    case 128:
        res = digit_of(g_score_table[1].score, 6) + 89;
        break;
    case 129:
        res = digit_of(g_score_table[1].score, 7) + 89;
        break;
    case 130:
        res = digit_of(g_score_table[2].score, 0) + 89;
        break;
    case 131:
        res = digit_of(g_score_table[2].score, 1) + 89;
        break;
    case 132:
        res = digit_of(g_score_table[2].score, 2) + 89;
        break;
    case 133:
        res = digit_of(g_score_table[2].score, 3) + 89;
        break;
    case 134:
        res = digit_of(g_score_table[2].score, 4) + 89;
        break;
    case 135:
        res = digit_of(g_score_table[2].score, 5) + 89;
        break;
    case 136:
        res = digit_of(g_score_table[2].score, 6) + 89;
        break;
    case 137:
        res = digit_of(g_score_table[2].score, 7) + 89;
        break;
    case 138:
        res = digit_of(g_score_table[3].score, 0) + 89;
        break;
    case 139:
        res = digit_of(g_score_table[3].score, 1) + 89;
        break;
    case 140:
        res = digit_of(g_score_table[3].score, 2) + 89;
        break;
    case 141:
        res = digit_of(g_score_table[3].score, 3) + 89;
        break;
    case 142:
        res = digit_of(g_score_table[3].score, 4) + 89;
        break;
    case 143:
        res = digit_of(g_score_table[3].score, 5) + 89;
        break;
    case 144:
        res = digit_of(g_score_table[3].score, 6) + 89;
        break;
    case 145:
        res = digit_of(g_score_table[3].score, 7) + 89;
        break;
    case 146:
        res = digit_of(g_score_table[4].score, 0) + 89;
        break;
    case 147:
        res = digit_of(g_score_table[4].score, 1) + 89;
        break;
    case 148:
        res = digit_of(g_score_table[4].score, 2) + 89;
        break;
    case 149:
        res = digit_of(g_score_table[4].score, 3) + 89;
        break;
    case 150:
        res = digit_of(g_score_table[4].score, 4) + 89;
        break;
    case 151:
        res = digit_of(g_score_table[4].score, 5) + 89;
        break;
    case 152:
        res = digit_of(g_score_table[4].score, 6) + 89;
        break;
    case 153:
        res = digit_of(g_score_table[4].score, 7) + 89;
        break;
    case 154:
        res = digit_of(g_score_table[5].score, 0) + 89;
        break;
    case 155:
        res = digit_of(g_score_table[5].score, 1) + 89;
        break;
    case 156:
        res = digit_of(g_score_table[5].score, 2) + 89;
        break;
    case 157:
        res = digit_of(g_score_table[5].score, 3) + 89;
        break;
    case 158:
        res = digit_of(g_score_table[5].score, 4) + 89;
        break;
    case 159:
        res = digit_of(g_score_table[5].score, 5) + 89;
        break;
    case 160:
        res = digit_of(g_score_table[5].score, 6) + 89;
        break;
    case 161:
        res = digit_of(g_score_table[5].score, 7) + 89;
        break;
    case 162:
        res = digit_of(g_score_table[6].score, 0) + 89;
        break;
    case 163:
        res = digit_of(g_score_table[6].score, 1) + 89;
        break;
    case 164:
        res = digit_of(g_score_table[6].score, 2) + 89;
        break;
    case 165:
        res = digit_of(g_score_table[6].score, 3) + 89;
        break;
    case 166:
        res = digit_of(g_score_table[6].score, 4) + 89;
        break;
    case 167:
        res = digit_of(g_score_table[6].score, 5) + 89;
        break;
    case 168:
        res = digit_of(g_score_table[6].score, 6) + 89;
        break;
    case 169:
        res = digit_of(g_score_table[6].score, 7) + 89;
        break;
    case 170:
        res = digit_of(g_score_table[7].score, 0) + 89;
        break;
    case 171:
        res = digit_of(g_score_table[7].score, 1) + 89;
        break;
    case 172:
        res = digit_of(g_score_table[7].score, 2) + 89;
        break;
    case 173:
        res = digit_of(g_score_table[7].score, 3) + 89;
        break;
    case 174:
        res = digit_of(g_score_table[7].score, 4) + 89;
        break;
    case 175:
        res = digit_of(g_score_table[7].score, 5) + 89;
        break;
    case 176:
        res = digit_of(g_score_table[7].score, 6) + 89;
        break;
    case 177:
        res = digit_of(g_score_table[7].score, 7) + 89;
        break;
    case 178:
        res = digit_of(g_score_table[8].score, 0) + 89;
        break;
    case 179:
        res = digit_of(g_score_table[8].score, 1) + 89;
        break;
    case 180:
        res = digit_of(g_score_table[8].score, 2) + 89;
        break;
    case 181:
        res = digit_of(g_score_table[8].score, 3) + 89;
        break;
    case 182:
        res = digit_of(g_score_table[8].score, 4) + 89;
        break;
    case 183:
        res = digit_of(g_score_table[8].score, 5) + 89;
        break;
    case 184:
        res = digit_of(g_score_table[8].score, 6) + 89;
        break;
    case 185:
        res = digit_of(g_score_table[8].score, 7) + 89;
        break;
    case 186:
        res = digit_of(g_score_table[9].score, 0) + 89;
        break;
    case 187:
        res = digit_of(g_score_table[9].score, 1) + 89;
        break;
    case 188:
        res = digit_of(g_score_table[9].score, 2) + 89;
        break;
    case 189:
        res = digit_of(g_score_table[9].score, 3) + 89;
        break;
    case 190:
        res = digit_of(g_score_table[9].score, 4) + 89;
        break;
    case 191:
        res = digit_of(g_score_table[9].score, 5) + 89;
        break;
    case 192:
        res = digit_of(g_score_table[9].score, 6) + 89;
        break;
    case 193:
        res = digit_of(g_score_table[9].score, 7) + 89;
        break;
    case 194:
        t = g_wins_table[0].year;
        res = t >= 41 ? t + 495 : t + 1;
        break;
    case 195:
        t = g_wins_table[0].month;
        res = t >= 41 ? t + 495 : t + 1;
        break;
    case 196:
        t = g_wins_table[0].day;
        res = t >= 41 ? t + 495 : t + 1;
        break;
    case 197:
        t = g_wins_table[1].year;
        res = t >= 41 ? t + 495 : t + 1;
        break;
    case 198:
        t = g_wins_table[1].month;
        res = t >= 41 ? t + 495 : t + 1;
        break;
    case 199:
        t = g_wins_table[1].day;
        res = t >= 41 ? t + 495 : t + 1;
        break;
    case 200:
        t = g_wins_table[2].year;
        res = t >= 41 ? t + 495 : t + 1;
        break;
    case 201:
        t = g_wins_table[2].month;
        res = t >= 41 ? t + 495 : t + 1;
        break;
    case 202:
        t = g_wins_table[2].day;
        res = t >= 41 ? t + 495 : t + 1;
        break;
    case 203:
        t = g_wins_table[3].year;
        res = t >= 41 ? t + 495 : t + 1;
        break;
    case 204:
        t = g_wins_table[3].month;
        res = t >= 41 ? t + 495 : t + 1;
        break;
    case 205:
        t = g_wins_table[3].day;
        res = t >= 41 ? t + 495 : t + 1;
        break;
    case 206:
        t = g_wins_table[4].year;
        res = t >= 41 ? t + 495 : t + 1;
        break;
    case 207:
        t = g_wins_table[4].month;
        res = t >= 41 ? t + 495 : t + 1;
        break;
    case 208:
        t = g_wins_table[4].day;
        res = t >= 41 ? t + 495 : t + 1;
        break;
    case 209:
        t = g_wins_table[5].year;
        res = t >= 41 ? t + 495 : t + 1;
        break;
    case 210:
        t = g_wins_table[5].month;
        res = t >= 41 ? t + 495 : t + 1;
        break;
    case 211:
        t = g_wins_table[5].day;
        res = t >= 41 ? t + 495 : t + 1;
        break;
    case 212:
        t = g_wins_table[6].year;
        res = t >= 41 ? t + 495 : t + 1;
        break;
    case 213:
        t = g_wins_table[6].month;
        res = t >= 41 ? t + 495 : t + 1;
        break;
    case 214:
        t = g_wins_table[6].day;
        res = t >= 41 ? t + 495 : t + 1;
        break;
    case 215:
        t = g_wins_table[7].year;
        res = t >= 41 ? t + 495 : t + 1;
        break;
    case 216:
        t = g_wins_table[7].month;
        res = t >= 41 ? t + 495 : t + 1;
        break;
    case 217:
        t = g_wins_table[7].day;
        res = t >= 41 ? t + 495 : t + 1;
        break;
    case 218:
        t = g_wins_table[8].year;
        res = t >= 41 ? t + 495 : t + 1;
        break;
    case 219:
        t = g_wins_table[8].month;
        res = t >= 41 ? t + 495 : t + 1;
        break;
    case 220:
        t = g_wins_table[8].day;
        res = t >= 41 ? t + 495 : t + 1;
        break;
    case 221:
        t = g_wins_table[9].year;
        res = t >= 41 ? t + 495 : t + 1;
        break;
    case 222:
        t = g_wins_table[9].month;
        res = t >= 41 ? t + 495 : t + 1;
        break;
    case 223:
        t = g_wins_table[9].day;
        res = t >= 41 ? t + 495 : t + 1;
        break;
    case 224:
        res = g_wins_table[0].hour + 41;
        break;
    case 225:
        res = g_wins_table[0].min + 41;
        break;
    case 226:
        res = g_wins_table[0].sec + 41;
        break;
    case 227:
        res = g_wins_table[1].hour + 41;
        break;
    case 228:
        res = g_wins_table[1].min + 41;
        break;
    case 229:
        res = g_wins_table[1].sec + 41;
        break;
    case 230:
        res = g_wins_table[2].hour + 41;
        break;
    case 231:
        res = g_wins_table[2].min + 41;
        break;
    case 232:
        res = g_wins_table[2].sec + 41;
        break;
    case 233:
        res = g_wins_table[3].hour + 41;
        break;
    case 234:
        res = g_wins_table[3].min + 41;
        break;
    case 235:
        res = g_wins_table[3].sec + 41;
        break;
    case 236:
        res = g_wins_table[4].hour + 41;
        break;
    case 237:
        res = g_wins_table[4].min + 41;
        break;
    case 238:
        res = g_wins_table[4].sec + 41;
        break;
    case 239:
        res = g_wins_table[5].hour + 41;
        break;
    case 240:
        res = g_wins_table[5].min + 41;
        break;
    case 241:
        res = g_wins_table[5].sec + 41;
        break;
    case 242:
        res = g_wins_table[6].hour + 41;
        break;
    case 243:
        res = g_wins_table[6].min + 41;
        break;
    case 244:
        res = g_wins_table[6].sec + 41;
        break;
    case 245:
        res = g_wins_table[7].hour + 41;
        break;
    case 246:
        res = g_wins_table[7].min + 41;
        break;
    case 247:
        res = g_wins_table[7].sec + 41;
        break;
    case 248:
        res = g_wins_table[8].hour + 41;
        break;
    case 249:
        res = g_wins_table[8].min + 41;
        break;
    case 250:
        res = g_wins_table[8].sec + 41;
        break;
    case 251:
        res = g_wins_table[9].hour + 41;
        break;
    case 252:
        res = g_wins_table[9].min + 41;
        break;
    case 253:
        res = g_wins_table[9].sec + 41;
        break;
    case 254:
        res = digit_of(g_wins_table[0].value, 0) + 89;
        break;
    case 255:
        res = digit_of(g_wins_table[0].value, 1) + 89;
        break;
    case 256:
        res = digit_of(g_wins_table[1].value, 0) + 89;
        break;
    case 257:
        res = digit_of(g_wins_table[1].value, 1) + 89;
        break;
    case 258:
        res = digit_of(g_wins_table[2].value, 0) + 89;
        break;
    case 259:
        res = digit_of(g_wins_table[2].value, 1) + 89;
        break;
    case 260:
        res = digit_of(g_wins_table[3].value, 0) + 89;
        break;
    case 261:
        res = digit_of(g_wins_table[3].value, 1) + 89;
        break;
    case 262:
        res = digit_of(g_wins_table[4].value, 0) + 89;
        break;
    case 263:
        res = digit_of(g_wins_table[4].value, 1) + 89;
        break;
    case 264:
        res = digit_of(g_wins_table[5].value, 0) + 89;
        break;
    case 265:
        res = digit_of(g_wins_table[5].value, 1) + 89;
        break;
    case 266:
        res = digit_of(g_wins_table[6].value, 0) + 89;
        break;
    case 267:
        res = digit_of(g_wins_table[6].value, 1) + 89;
        break;
    case 268:
        res = digit_of(g_wins_table[7].value, 0) + 89;
        break;
    case 269:
        res = digit_of(g_wins_table[7].value, 1) + 89;
        break;
    case 270:
        res = digit_of(g_wins_table[8].value, 0) + 89;
        break;
    case 271:
        res = digit_of(g_wins_table[8].value, 1) + 89;
        break;
    case 272:
        res = digit_of(g_wins_table[9].value, 0) + 89;
        break;
    case 273:
        res = digit_of(g_wins_table[9].value, 1) + 89;
        break;
    case 274:
        res = digit_of(g_continue_count, 0) + 4;
        break;
    case 275:
        res = digit_of(g_continue_count, 1) + 4;
        break;
    case 276:
        t = teams[0].gauge / 112;
        res = t + 31;
        break;
    case 277:
        t = teams[1].gauge / 112;
        res = t + 31;
        break;
    case 278:
        switch (teams[0].l60 / 112) {
        case 1:
        case 2:
            res = 12;
            break;
        default:
            res = 0xFFFF;
            break;
        }
        break;
    case 279:
        switch (teams[1].l60 / 112) {
        case 1:
        case 2:
            res = 12;
            break;
        default:
            res = 0xFFFF;
            break;
        }
        break;
    case 280:
        res = 0xFFFF;
        break;
    case 281:
        break;
    case 282:
        switch (teams[0].l60 / 112) {
        case 2:
            res = 13;
            break;
        default:
            res = 0xFFFF;
            break;
        }
        break;
    case 283:
        switch (teams[1].l60 / 112) {
        case 2:
            res = 13;
            break;
        default:
            res = 0xFFFF;
            break;
        }
        break;
    case 284:
        res = g_select_time_full[0] + 10;
        break;
    case 285:
        res = digit_of(g_order_time_full[0], 0) + 57;
        break;
    case 286:
        t = digit_of(g_order_time_full[0], 1);
        if (t) {
            res = t + 57;
        } else {
            res = 0xFFFF;
        }
        break;
    case 287:
        res = digit_of(g_continue_count, 0) + 17;
        break;
    }
    return res;
}
