/* camera.c - the 2D camera: following the players, the edges it shows, and the 3D stage's view
 * From kofxi-atomiswave's src/game/camera.c, the same game on another board. */

#include "game/lib.h"

typedef struct {
    float x;
    float y;
    float z;
} NJS_POINT3;

/* a fighter, as far as the camera needs it */
typedef struct {
    short w0;                   /* 0: where it is */
    short w2;
    char unk4[14];
    short x18;                  /* 18: where the camera takes it to be */
    short y20;                  /* 20 */
    char unk22[118];
    unsigned char b140;         /* 140: 2 mirrored, 4 not followed up, 8 not followed */
    char unk141[1031];
    int l1172;                 /* 1172: 1 in the air */
} FTR;

/* a member of a side: what it asks of the camera, and where */
typedef struct {
    char unk0[24];
    unsigned char b24;          /* 24: sideways */
    unsigned char b25;          /* 25: up and down */
    short w26;                  /* 26 */
    short w28;                  /* 28 */
    char unk30[2];
} MEMB;

typedef struct {
    MEMB m[3];
    char unk60[488];
} PSLOT;                       /* 0x248 bytes; a field's name carries its place on the arcade */

/* the player's block, 0x248 bytes */
typedef struct {
    char unk0[0x14C];
    MEMB m[3];
    char unk1AC[0x248 - 0x1AC];
} PSIDE;

extern PSIDE teams[4];

/* the stage (stage.c's STAGE): its size and the places the camera starts from */
typedef struct {
    char unk0[2];
    unsigned short w;           /* 2 */
    unsigned short h;           /* 4 */
    unsigned short mid;                  /* 6: the middle */
    char unk8[10];
    short left;                 /* 18 */
    short right;                /* 20 */
} STAGE;
extern STAGE g_stage;

typedef struct {
    short top;
    short bottom;
    short left;
    short right;
} EDGES;
extern EDGES g_screen_limits;           /* the screen less a margin */

typedef struct {
    short x;                    /* 0 */
    short y;                    /* 2 */
    float zoom;                 /* 4 */
    short dx;                   /* 8: its shaking */
    short dy;                   /* 10 */
    short top;                  /* 12: what it shows */
    short bottom;               /* 14 */
    short left;                 /* 16 */
    short right;                /* 18 */
} CAMERA;
extern CAMERA camera_ptr;

/* an entrance's camera */
typedef struct {
    short x;                    /* 0: where it goes */
    short dx;                   /* 2: how far from there it is */
    short w4;
    char b6;                    /* 6: which side it shows */
} VIEW;
extern VIEW g_8C27CAD0;

void njSetPerspective(int ang);
void njSetCameraExPosition(NJS_POINT3 *p);
FTR *side_fighter(int side);
FTR *rival_side_fighter(int side);
FTR *member_fighter(int side, int n);

float D_003D0998 = 320.0f;         /* the 3D camera */
float D_003D09A0 = 240.0f;
float D_003D09A8 = 510.0f;
int D_003D09B0 = 60;

/* the edges, from the camera and its zoom */
void camera_edges(void)
{
    NJS_POINT3 p;

    camera_ptr.top = camera_ptr.y + camera_ptr.dy;
    camera_ptr.bottom = camera_ptr.top + 480.0f * camera_ptr.zoom;
    camera_ptr.left = camera_ptr.x + camera_ptr.dx;
    camera_ptr.right = camera_ptr.left + 640.0f * camera_ptr.zoom;
    g_screen_limits.top = camera_ptr.top;
    g_screen_limits.bottom = camera_ptr.bottom - 32;
    g_screen_limits.left = camera_ptr.left + 32;
    g_screen_limits.right = camera_ptr.right - 32;
    p.x = D_003D0998;
    p.y = D_003D09A0;
    p.z = D_003D09A8;
    njSetPerspective(D_003D09B0 * 182.04445f);
    njSetCameraExPosition(&p);
}

/* back to the middle of the stage */
void camera_center(void)
{
    camera_ptr.x = g_stage.mid - 320;
    camera_ptr.y = g_stage.h - 480;
    camera_ptr.zoom = 1.0f;
    camera_ptr.dx = 0;
    camera_ptr.dy = 0;
    camera_edges();
}

/* how far to go sideways to keep everybody in */
int camera_way_to_all(void)
{
    int i;
    int j;
    FTR *o;
    int d = 0;
    short y = 672;
    short unk24;
    short unk22;
    unsigned char f = 0;
    unsigned char g = 255;
    short dl = 0;
    short dr = 0;
    short t;
    short a = 640;
    short b = -640;
    short u;
    int unk4;
    int unk0;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            o = member_fighter(i, j);
            if (o) {
                if (!(o->b140 & 8)) {
                    if (o->x18 < camera_ptr.left + 32) {
                        f |= 1;
                        t = o->x18 - (camera_ptr.left + 32);
                        if (t < dl) {
                            dl = t;
                        }
                    } else if (o->x18 <= camera_ptr.left + 160) {
                        f |= 4;
                        t = o->x18 - (camera_ptr.left + 160);
                        if (t < dl) {
                            dl = t;
                        }
                    }
                    if (o->x18 > camera_ptr.right - 32) {
                        f |= 2;
                        t = o->x18 - (camera_ptr.right - 32);
                        if (t > dr) {
                            dr = t;
                        }
                    } else if (o->x18 >= camera_ptr.right - 160) {
                        f |= 8;
                        t = o->x18 - (camera_ptr.right - 160);
                        if (t > dr) {
                            dr = t;
                        }
                    }
                    if (o->x18 <= camera_ptr.left + 160) {
                        f |= 16;
                    }
                    if (o->x18 >= camera_ptr.right - 160) {
                        f |= 32;
                    }
                    u = o->x18 - (camera_ptr.left + 32);
                    if (u < a) {
                        a = u;
                    }
                    u = o->x18 - (camera_ptr.right - 32);
                    if (u > b) {
                        b = u;
                    }
                }
            }
        }
    }
    if (f & 15) {
        if (a <= 0) {
            g &= ~10;
        }
        if (b >= 0) {
            g &= ~5;
        }
        switch (f & 48) {
        case 48:
            u = a + (b - a) / 2;
            if (u < 0 && (g & 5)) {
                d = u;
            } else if (u > 0 && (g & 10)) {
                d = u;
            }
            break;
        case 16:
            if (b > dl) {
                d = b;
            } else {
                d = dl;
            }
            break;
        case 32:
            if (a < dr) {
                d = a;
            } else {
                d = dr;
            }
            break;
        default:
            d = 0;
            break;
        }
    }
    if (d <= -16) {
        d = -16;
    } else if (d >= 16) {
        d = 16;
    }
    return d;
}

/* how far to go up for whoever has jumped */
int camera_up_for_jumps(void)
{
    int i;
    int j;
    FTR *o;
    int d = 0;
    short y = 672;
    short unk4;
    int v;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            o = member_fighter(i, j);
            if (o) {
                if (!(o->b140 & 4)) {
                    if (!(o->l1172 & 1)) {
                        if (y > o->w2) {
                            y = o->w2;
                        }
                    }
                }
            }
        }
    }
    if (y < 672) {
        v = g_stage.h - 480 - (672 - y) / 4;
        d = v - camera_ptr.y;
        if (d > 16) {
            d = 16;
        } else if (d < -16) {
            d = -16;
        }
    } else {
        d = -camera_ptr.y + 672;
        if (d > 16) {
            d = 16;
        } else if (d < -16) {
            d = -16;
        }
    }
    return d;
}

/* how far to go up or down to a height */
int camera_way_to_height(int y)
{
    int d = 0;

    d = y - camera_ptr.y;
    if (d > 16) {
        d = 16;
    } else if (d < -16) {
        d = -16;
    }
    return d;
}

/* how far to go sideways to a place, without losing anybody */
int camera_way_to(int x)
{
    int d = 0;
    int i;
    int j;
    FTR *o;
    short y = 672;
    short unk24;
    short unk22;
    unsigned char f = 0;
    unsigned char g = 255;
    short dl = 0;
    short dr = 0;
    short t;
    short a = 640;
    short b = -640;
    short u;
    int unk4;
    int unk0;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            o = member_fighter(i, j);
            if (o && !(o->b140 & 8)) {
                u = o->x18 - (camera_ptr.left + 32);
                if (u < a) {
                    a = u;
                }
                u = o->x18 - (camera_ptr.right - 32);
                if (u > b) {
                    b = u;
                }
            }
        }
    }
    f |= 15;
    if (a <= 0) {
        g &= ~10;
    }
    if (b >= 0) {
        g &= ~5;
    }
    x -= 320;
    u = x - camera_ptr.x;
    if (u < 0 && (g & 5)) {
        if (b > u) {
            d = b;
        } else {
            d = u;
        }
    } else if (u > 0 && (g & 10)) {
        if (a < u) {
            d = a;
        } else {
            d = u;
        }
    }
    if (d <= -32) {
        d = -32;
    } else if (d >= 32) {
        d = 32;
    }
    return d;
}

/* the same, to between the two sides' fighters */
int camera_way_between(void)
{
    FTR *o0;
    FTR *o1;
    int v;
    int d = 0;
    short x;

    o0 = side_fighter(0);
    o1 = side_fighter(1);
    v = game_fabsf((float)(o0->w0 - o1->w0)) / 2.0f;
    if (o0->w0 < o1->w0) {
        x = o0->w0 + v;
    } else {
        x = o1->w0 + v;
    }
    return camera_way_to(x);
}

/* not past the stage's ends */
void camera_clamp_x(void)
{
    if (camera_ptr.x <= 0) {
        camera_ptr.x = 0;
    }
    if (camera_ptr.x >= g_stage.w - 640) {
        camera_ptr.x = g_stage.w - 640;
    }
}

void camera_clamp_y(void)
{
    if (camera_ptr.y <= 0) {
        camera_ptr.y = 0;
    }
    if (camera_ptr.y >= g_stage.h - 480) {
        camera_ptr.y = g_stage.h - 480;
    }
}

/* which of two requests wins: the later in the list */
int camera_request_wins(unsigned int n)
{
    int i;
    int r = 0;
    unsigned int t[16] = { 0, 9, 8, 7, 6, 2, 1, 15, 14, 13, 12, 11, 10, 4, 3, 5 };

    for (i = 0; i < 16; i++) {
        if (t[i] == n) {
            r = i;
            break;
        }
    }
    return r;
}

int camera_request_rank(unsigned int n)
{
    int i;
    int r = 0;
    unsigned int t[5] = { 0, 2, 1, 4, 3 };

    for (i = 0; i < 5; i++) {
        if (t[i] == n) {
            r = i;
            break;
        }
    }
    return r;
}

/* once a frame: what the fighters' moves ask for, or following them */
int camera_frame(void)
{
    int i = 0;
    int j = 0;
    int unk80;
    int unk76;
    int unk72;
    FTR *o;
    short y = 672;
    short unk64;
    short unk62;
    unsigned char f = 0;
    unsigned char g = 255;
    short dl;
    short dr;
    short t;
    short a;
    short b;
    short u;
    int unk44;
    int unk40;
    unsigned char unk39;
    unsigned char kx = 0;
    unsigned char ky = 0;
    int dx = 0;
    int dy = 0;
    FTR *ox = 0;
    FTR *oy = 0;
    short px;
    short py;
    int n[2];
    int q[2];

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            o = member_fighter(i, j);
            if (o) {
                if (!(o->b140 & 8)) {
                    n[0] = camera_request_wins(kx);
                    n[1] = camera_request_wins(teams[i].m[j].b24);
                    if (n[0] < n[1]) {
                        kx = teams[i].m[j].b24;
                        switch (kx) {
                        case 1:
                        case 6:
                        case 8:
                        case 10:
                        case 12:
                        case 14:
                            ox = member_fighter(i, j);
                            break;
                        case 2:
                        case 7:
                        case 9:
                        case 11:
                        case 13:
                        case 15:
                            ox = rival_side_fighter(i);
                            break;
                        case 4:
                            px = teams[i].m[j].w26;
                            break;
                        }
                    }
                }
                if (!(o->b140 & 4)) {
                    q[0] = camera_request_rank(ky);
                    q[1] = camera_request_rank(teams[i].m[j].b25);
                    if (q[0] < q[1]) {
                        ky = teams[i].m[j].b25;
                        switch (ky) {
                        case 1:
                            oy = member_fighter(i, j);
                            break;
                        case 2:
                            oy = rival_side_fighter(i);
                            break;
                        case 4:
                            py = teams[i].m[j].w28;
                            break;
                        }
                    }
                }
            }
        }
    }
    switch (kx) {
    case 0:
        dx = camera_way_to_all();
        camera_ptr.x += dx;
        camera_clamp_x();
        break;
    case 1:
        dx = camera_way_to(ox->x18);
        camera_ptr.x += dx;
        camera_clamp_x();
        break;
    case 2:
        dx = camera_way_to(ox->x18);
        camera_ptr.x += dx;
        camera_clamp_x();
        break;
    case 3:
        camera_clamp_x();
        break;
    case 4:
        dx = camera_way_to(px);
        camera_ptr.x += dx;
        camera_clamp_x();
        break;
    case 5:
        dx = camera_way_between();
        camera_ptr.x += dx;
        camera_clamp_x();
        break;
    case 6:
        if (ox->b140 & 2) {
            dx = camera_way_to(ox->x18 - 288);
        } else {
            dx = camera_way_to(ox->x18 + 288);
        }
        camera_ptr.x += dx;
        camera_clamp_x();
        break;
    case 7:
        if (ox->b140 & 2) {
            dx = camera_way_to(ox->x18 - 288);
        } else {
            dx = camera_way_to(ox->x18 + 288);
        }
        camera_ptr.x += dx;
        camera_clamp_x();
        break;
    case 8:
        if (ox->b140 & 2) {
            dx = camera_way_to(ox->x18 + 288);
        } else {
            dx = camera_way_to(ox->x18 - 288);
        }
        camera_ptr.x += dx;
        camera_clamp_x();
        break;
    case 9:
        if (ox->b140 & 2) {
            dx = camera_way_to(ox->x18 + 288);
        } else {
            dx = camera_way_to(ox->x18 - 288);
        }
        camera_ptr.x += dx;
        camera_clamp_x();
        break;
    case 10:
        dx = camera_way_to(ox->x18);
        camera_ptr.x += dx;
        break;
    case 11:
        dx = camera_way_to(ox->x18);
        camera_ptr.x += dx;
        break;
    case 12:
        if (ox->b140 & 2) {
            dx = camera_way_to(ox->x18 - 288);
        } else {
            dx = camera_way_to(ox->x18 + 288);
        }
        camera_ptr.x += dx;
        break;
    case 13:
        if (ox->b140 & 2) {
            dx = camera_way_to(ox->x18 - 288);
        } else {
            dx = camera_way_to(ox->x18 + 288);
        }
        camera_ptr.x += dx;
        break;
    case 14:
        if (ox->b140 & 2) {
            dx = camera_way_to(ox->x18 + 288);
        } else {
            dx = camera_way_to(ox->x18 - 288);
        }
        camera_ptr.x += dx;
        break;
    case 15:
        if (ox->b140 & 2) {
            dx = camera_way_to(ox->x18 + 288);
        } else {
            dx = camera_way_to(ox->x18 - 288);
        }
        camera_ptr.x += dx;
        break;
    default:
        dx = camera_way_to_all();
        camera_ptr.x += dx;
        camera_clamp_x();
        break;
    }
    switch (ky) {
    case 0:
        dy = camera_up_for_jumps();
        camera_ptr.y += dy;
        camera_clamp_y();
        break;
    case 1:
        camera_ptr.y = oy->y20 - 240;
        camera_clamp_y();
        break;
    case 2:
        camera_ptr.y = oy->y20 - 240;
        camera_clamp_y();
        break;
    case 3:
        camera_clamp_y();
        break;
    case 4:
        dy = camera_way_to_height(py);
        camera_ptr.y += dy;
        camera_clamp_y();
        break;
    default:
        dy = camera_up_for_jumps();
        camera_ptr.y += dy;
        camera_clamp_y();
        break;
    }
    camera_edges();
    return 0;
}
