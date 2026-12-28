/* camera.c - the 2D camera: following the players, the edges it shows, and the 3D stage's view
 * @base 8C0DB580 */

#include <mathf.h>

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
    long l1172;                 /* 1172: 1 in the air */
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
    char unk96[408];
} PSLOT;

extern PSLOT g_team_camera[4];

/* the stage (stage.c's STAGE): its size and the places the camera starts from */
typedef struct {
    char unk0[2];
    unsigned short w;           /* 2 */
    unsigned short h;           /* 4 */
    short mid;                  /* 6: the middle */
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
extern CAMERA g_camera;

/* an entrance's camera */
typedef struct {
    short x;                    /* 0: where it goes */
    short dx;                   /* 2: how far from there it is */
    short w4;
    char b6;                    /* 6: which side it shows */
} VIEW;
extern VIEW g_camera_entrance;

void njSetPerspective(long ang);
void njSetCameraExPosition(NJS_POINT3 *p);
FTR *side_fighter(long side);
FTR *rival_side_fighter(long side);
FTR *member_fighter(long side, long n);

float g_8C131A98 = 320.0f;         /* the 3D camera */
float g_8C131A9C = 240.0f;
float g_8C131AA0 = 510.0f;
long g_8C131AA4 = 60;

/* the edges, from the camera and its zoom */
void camera_edges(void)
{
    NJS_POINT3 p;

    g_camera.top = g_camera.y + g_camera.dy;
    g_camera.bottom = g_camera.top + 480.0f * g_camera.zoom;
    g_camera.left = g_camera.x + g_camera.dx;
    g_camera.right = g_camera.left + 640.0f * g_camera.zoom;
    g_screen_limits.top = g_camera.top;
    g_screen_limits.bottom = g_camera.bottom - 32;
    g_screen_limits.left = g_camera.left + 32;
    g_screen_limits.right = g_camera.right - 32;
    p.x = g_8C131A98;
    p.y = g_8C131A9C;
    p.z = g_8C131AA0;
    njSetPerspective(g_8C131AA4 * 182.04445f);
    njSetCameraExPosition(&p);
}

/* back to the middle of the stage */
void camera_center(void)
{
    g_camera.x = g_stage.mid - 320;
    g_camera.y = g_stage.h - 480;
    g_camera.zoom = 1.0f;
    g_camera.dx = 0;
    g_camera.dy = 0;
    camera_edges();
}

/* how far to go sideways to keep everybody in */
long camera_way_to_all(void)
{
    long i;
    long j;
    FTR *o;
    long d = 0;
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
    long unk4;
    long unk0;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            o = member_fighter(i, j);
            if (o) {
                if (!(o->b140 & 8)) {
                    if (o->x18 < g_camera.left + 32) {
                        f |= 1;
                        t = o->x18 - g_camera.left - 32;
                        if (t < dl) {
                            dl = t;
                        }
                    } else if (o->x18 <= g_camera.left + 160) {
                        f |= 4;
                        t = o->x18 - g_camera.left - 160;
                        if (t < dl) {
                            dl = t;
                        }
                    }
                    if (o->x18 > g_camera.right - 32) {
                        f |= 2;
                        t = o->x18 - g_camera.right + 32;
                        if (t > dr) {
                            dr = t;
                        }
                    } else if (o->x18 >= g_camera.right - 160) {
                        f |= 8;
                        t = o->x18 - g_camera.right + 160;
                        if (t > dr) {
                            dr = t;
                        }
                    }
                    if (o->x18 <= g_camera.left + 160) {
                        f |= 16;
                    }
                    if (o->x18 >= g_camera.right - 160) {
                        f |= 32;
                    }
                    u = o->x18 - g_camera.left - 32;
                    if (u < a) {
                        a = u;
                    }
                    u = o->x18 - g_camera.right + 32;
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
long camera_up_for_jumps(void)
{
    long i;
    long j;
    FTR *o;
    long d = 0;
    short y = 672;
    short unk4;
    long v;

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
        v = g_stage.h - (672 - y) / 4 - 480;
        d = v - g_camera.y;
        if (d > 16) {
            d = 16;
        } else if (d < -16) {
            d = -16;
        }
    } else {
        d = -g_camera.y + 672;
        if (d > 16) {
            d = 16;
        } else if (d < -16) {
            d = -16;
        }
    }
    return d;
}

/* how far to go up or down to a height */
long camera_way_to_height(long y)
{
    long d = 0;

    d = y - g_camera.y;
    if (d > 16) {
        d = 16;
    } else if (d < -16) {
        d = -16;
    }
    return d;
}

/* how far to go sideways to a place, without losing anybody */
long camera_way_to(long x)
{
    long d = 0;
    long i;
    long j;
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
    long unk4;
    long unk0;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            o = member_fighter(i, j);
            if (o && !(o->b140 & 8)) {
                u = o->x18 - g_camera.left - 32;
                if (u < a) {
                    a = u;
                }
                u = o->x18 - g_camera.right + 32;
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
    u = x - g_camera.x;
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
long camera_way_between(void)
{
    FTR *o0;
    FTR *o1;
    long v;
    long d = 0;
    short x;

    o0 = side_fighter(0);
    o1 = side_fighter(1);
    v = fabsf((float)(o0->w0 - o1->w0)) / 2.0f;
    if (o0->w0 < o1->w0) {
        x = o0->w0 + (short)v;
    } else {
        x = o1->w0 + (short)v;
    }
    return camera_way_to(x);
}

/* not past the stage's ends */
void camera_clamp_x(void)
{
    if (g_camera.x <= 0) {
        g_camera.x = 0;
    }
    if (g_camera.x >= g_stage.w - 640) {
        g_camera.x = g_stage.w - 640;
    }
}

void camera_clamp_y(void)
{
    if (g_camera.y <= 0) {
        g_camera.y = 0;
    }
    if (g_camera.y >= g_stage.h - 480) {
        g_camera.y = g_stage.h - 480;
    }
}

/* where a fighter's entrance has the camera, and how far that is */
void camera_entrance(FTR *o)
{
    switch (g_camera_entrance.b6) {
    case 1:
        if (o->b140 & 2) {
            g_camera_entrance.dx = g_camera.x - g_stage.left;
            g_camera_entrance.x = g_stage.left;
        } else {
            g_camera_entrance.dx = g_camera.x - g_stage.right + 640;
            g_camera_entrance.x = g_stage.right - 640;
        }
        break;
    case 2:
        g_camera_entrance.dx = g_camera.x - g_stage.mid + 320;
        g_camera_entrance.x = g_stage.mid - 320;
        break;
    case 3:
        if (o->b140 & 2) {
            g_camera_entrance.dx = g_camera.x - g_stage.right + 640;
            g_camera_entrance.x = g_stage.right - 640;
        } else {
            g_camera_entrance.dx = g_camera.x - g_stage.left;
            g_camera_entrance.x = g_stage.left;
        }
        break;
    default:
        g_camera_entrance.dx = g_camera.x - g_stage.mid + 320;
        g_camera_entrance.x = g_stage.mid - 320;
        break;
    }
}

/* which of two requests wins: the later in the list */
long camera_request_wins(unsigned long n)
{
    long i;
    long r = 0;
    unsigned long t[16] = { 0, 9, 8, 7, 6, 2, 1, 15, 14, 13, 12, 11, 10, 4, 3, 5 };

    for (i = 0; i < 16; i++) {
        if (t[i] == n) {
            r = i;
            break;
        }
    }
    return r;
}

long camera_request_rank(unsigned long n)
{
    long i;
    long r = 0;
    unsigned long t[5] = { 0, 2, 1, 4, 3 };

    for (i = 0; i < 5; i++) {
        if (t[i] == n) {
            r = i;
            break;
        }
    }
    return r;
}

/* once a frame: what the fighters' moves ask for, or following them */
long camera_frame(void)
{
    long i = 0;
    long j = 0;
    long unk80;
    long unk76;
    long unk72;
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
    long unk44;
    long unk40;
    unsigned char unk39;
    unsigned char kx = 0;
    unsigned char ky = 0;
    long dx = 0;
    long dy = 0;
    FTR *ox = 0;
    FTR *oy = 0;
    short px;
    short py;
    long n[2];
    long q[2];

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            o = member_fighter(i, j);
            if (o) {
                if (!(o->b140 & 8)) {
                    n[0] = camera_request_wins(kx);
                    n[1] = camera_request_wins(g_team_camera[i].m[j].b24);
                    if (n[0] < n[1]) {
                        kx = g_team_camera[i].m[j].b24;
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
                            px = g_team_camera[i].m[j].w26;
                            break;
                        }
                    }
                }
                if (!(o->b140 & 4)) {
                    q[0] = camera_request_rank(ky);
                    q[1] = camera_request_rank(g_team_camera[i].m[j].b25);
                    if (q[0] < q[1]) {
                        ky = g_team_camera[i].m[j].b25;
                        switch (ky) {
                        case 1:
                            oy = member_fighter(i, j);
                            break;
                        case 2:
                            oy = rival_side_fighter(i);
                            break;
                        case 4:
                            py = g_team_camera[i].m[j].w28;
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
        g_camera.x += dx;
        camera_clamp_x();
        break;
    case 1:
        dx = camera_way_to(ox->x18);
        g_camera.x += dx;
        camera_clamp_x();
        break;
    case 2:
        dx = camera_way_to(ox->x18);
        g_camera.x += dx;
        camera_clamp_x();
        break;
    case 3:
        camera_clamp_x();
        break;
    case 4:
        dx = camera_way_to(px);
        g_camera.x += dx;
        camera_clamp_x();
        break;
    case 5:
        dx = camera_way_between();
        g_camera.x += dx;
        camera_clamp_x();
        break;
    case 6:
        if (ox->b140 & 2) {
            dx = camera_way_to(ox->x18 - 288);
        } else {
            dx = camera_way_to(ox->x18 + 288);
        }
        g_camera.x += dx;
        camera_clamp_x();
        break;
    case 7:
        if (ox->b140 & 2) {
            dx = camera_way_to(ox->x18 - 288);
        } else {
            dx = camera_way_to(ox->x18 + 288);
        }
        g_camera.x += dx;
        camera_clamp_x();
        break;
    case 8:
        if (ox->b140 & 2) {
            dx = camera_way_to(ox->x18 + 288);
        } else {
            dx = camera_way_to(ox->x18 - 288);
        }
        g_camera.x += dx;
        camera_clamp_x();
        break;
    case 9:
        if (ox->b140 & 2) {
            dx = camera_way_to(ox->x18 + 288);
        } else {
            dx = camera_way_to(ox->x18 - 288);
        }
        g_camera.x += dx;
        camera_clamp_x();
        break;
    case 10:
        dx = camera_way_to(ox->x18);
        g_camera.x += dx;
        break;
    case 11:
        dx = camera_way_to(ox->x18);
        g_camera.x += dx;
        break;
    case 12:
        if (ox->b140 & 2) {
            dx = camera_way_to(ox->x18 - 288);
        } else {
            dx = camera_way_to(ox->x18 + 288);
        }
        g_camera.x += dx;
        break;
    case 13:
        if (ox->b140 & 2) {
            dx = camera_way_to(ox->x18 - 288);
        } else {
            dx = camera_way_to(ox->x18 + 288);
        }
        g_camera.x += dx;
        break;
    case 14:
        if (ox->b140 & 2) {
            dx = camera_way_to(ox->x18 + 288);
        } else {
            dx = camera_way_to(ox->x18 - 288);
        }
        g_camera.x += dx;
        break;
    case 15:
        if (ox->b140 & 2) {
            dx = camera_way_to(ox->x18 + 288);
        } else {
            dx = camera_way_to(ox->x18 - 288);
        }
        g_camera.x += dx;
        break;
    default:
        dx = camera_way_to_all();
        g_camera.x += dx;
        camera_clamp_x();
        break;
    }
    switch (ky) {
    case 0:
        dy = camera_up_for_jumps();
        g_camera.y += dy;
        camera_clamp_y();
        break;
    case 1:
        g_camera.y = oy->y20 - 240;
        camera_clamp_y();
        break;
    case 2:
        g_camera.y = oy->y20 - 240;
        camera_clamp_y();
        break;
    case 3:
        camera_clamp_y();
        break;
    case 4:
        dy = camera_way_to_height(py);
        g_camera.y += dy;
        camera_clamp_y();
        break;
    default:
        dy = camera_up_for_jumps();
        g_camera.y += dy;
        camera_clamp_y();
        break;
    }
    camera_edges();
    return 0;
}
