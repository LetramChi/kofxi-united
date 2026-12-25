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

extern PSLOT g_8C27CCA0[4];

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
extern STAGE g_8C2179A0;

typedef struct {
    short top;
    short bottom;
    short left;
    short right;
} EDGES;
extern EDGES g_8C27CA80;           /* the screen less a margin */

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
extern CAMERA g_8C27CAA8;

/* an entrance's camera */
typedef struct {
    short x;                    /* 0: where it goes */
    short dx;                   /* 2: how far from there it is */
    short w4;
    char b6;                    /* 6: which side it shows */
} VIEW;
extern VIEW g_8C27CAD0;

void njSetPerspective(long ang);
void njSetCameraExPosition(NJS_POINT3 *p);
FTR *f_8C0A3866(long side);
FTR *f_8C0A3894(long side);
FTR *f_8C0A38CA(long side, long n);

float g_8C131A98 = 320.0f;         /* the 3D camera */
float g_8C131A9C = 240.0f;
float g_8C131AA0 = 510.0f;
long g_8C131AA4 = 60;

/* the edges, from the camera and its zoom */
void f_8C0DB580(void)
{
    NJS_POINT3 p;

    g_8C27CAA8.top = g_8C27CAA8.y + g_8C27CAA8.dy;
    g_8C27CAA8.bottom = g_8C27CAA8.top + 480.0f * g_8C27CAA8.zoom;
    g_8C27CAA8.left = g_8C27CAA8.x + g_8C27CAA8.dx;
    g_8C27CAA8.right = g_8C27CAA8.left + 640.0f * g_8C27CAA8.zoom;
    g_8C27CA80.top = g_8C27CAA8.top;
    g_8C27CA80.bottom = g_8C27CAA8.bottom - 32;
    g_8C27CA80.left = g_8C27CAA8.left + 32;
    g_8C27CA80.right = g_8C27CAA8.right - 32;
    p.x = g_8C131A98;
    p.y = g_8C131A9C;
    p.z = g_8C131AA0;
    njSetPerspective(g_8C131AA4 * 182.04445f);
    njSetCameraExPosition(&p);
}

/* back to the middle of the stage */
void f_8C0DB690(void)
{
    g_8C27CAA8.x = g_8C2179A0.mid - 320;
    g_8C27CAA8.y = g_8C2179A0.h - 480;
    g_8C27CAA8.zoom = 1.0f;
    g_8C27CAA8.dx = 0;
    g_8C27CAA8.dy = 0;
    f_8C0DB580();
}

/* how far to go sideways to keep everybody in */
long f_8C0DB6E8(void)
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
            o = f_8C0A38CA(i, j);
            if (o) {
                if (!(o->b140 & 8)) {
                    if (o->x18 < g_8C27CAA8.left + 32) {
                        f |= 1;
                        t = o->x18 - g_8C27CAA8.left - 32;
                        if (t < dl) {
                            dl = t;
                        }
                    } else if (o->x18 <= g_8C27CAA8.left + 160) {
                        f |= 4;
                        t = o->x18 - g_8C27CAA8.left - 160;
                        if (t < dl) {
                            dl = t;
                        }
                    }
                    if (o->x18 > g_8C27CAA8.right - 32) {
                        f |= 2;
                        t = o->x18 - g_8C27CAA8.right + 32;
                        if (t > dr) {
                            dr = t;
                        }
                    } else if (o->x18 >= g_8C27CAA8.right - 160) {
                        f |= 8;
                        t = o->x18 - g_8C27CAA8.right + 160;
                        if (t > dr) {
                            dr = t;
                        }
                    }
                    if (o->x18 <= g_8C27CAA8.left + 160) {
                        f |= 16;
                    }
                    if (o->x18 >= g_8C27CAA8.right - 160) {
                        f |= 32;
                    }
                    u = o->x18 - g_8C27CAA8.left - 32;
                    if (u < a) {
                        a = u;
                    }
                    u = o->x18 - g_8C27CAA8.right + 32;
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
long f_8C0DB9E0(void)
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
            o = f_8C0A38CA(i, j);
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
        v = g_8C2179A0.h - (672 - y) / 4 - 480;
        d = v - g_8C27CAA8.y;
        if (d > 16) {
            d = 16;
        } else if (d < -16) {
            d = -16;
        }
    } else {
        d = -g_8C27CAA8.y + 672;
        if (d > 16) {
            d = 16;
        } else if (d < -16) {
            d = -16;
        }
    }
    return d;
}

/* how far to go up or down to a height */
long f_8C0DBAF0(long y)
{
    long d = 0;

    d = y - g_8C27CAA8.y;
    if (d > 16) {
        d = 16;
    } else if (d < -16) {
        d = -16;
    }
    return d;
}

/* how far to go sideways to a place, without losing anybody */
long f_8C0DBB2C(long x)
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
            o = f_8C0A38CA(i, j);
            if (o && !(o->b140 & 8)) {
                u = o->x18 - g_8C27CAA8.left - 32;
                if (u < a) {
                    a = u;
                }
                u = o->x18 - g_8C27CAA8.right + 32;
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
    u = x - g_8C27CAA8.x;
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
long f_8C0DBCB4(void)
{
    FTR *o0;
    FTR *o1;
    long v;
    long d = 0;
    short x;

    o0 = f_8C0A3866(0);
    o1 = f_8C0A3866(1);
    v = fabsf((float)(o0->w0 - o1->w0)) / 2.0f;
    if (o0->w0 < o1->w0) {
        x = o0->w0 + (short)v;
    } else {
        x = o1->w0 + (short)v;
    }
    return f_8C0DBB2C(x);
}

/* not past the stage's ends */
void f_8C0DBD2C(void)
{
    if (g_8C27CAA8.x <= 0) {
        g_8C27CAA8.x = 0;
    }
    if (g_8C27CAA8.x >= g_8C2179A0.w - 640) {
        g_8C27CAA8.x = g_8C2179A0.w - 640;
    }
}

void f_8C0DBD64(void)
{
    if (g_8C27CAA8.y <= 0) {
        g_8C27CAA8.y = 0;
    }
    if (g_8C27CAA8.y >= g_8C2179A0.h - 480) {
        g_8C27CAA8.y = g_8C2179A0.h - 480;
    }
}

/* where a fighter's entrance has the camera, and how far that is */
void f_8C0DBD92(FTR *o)
{
    switch (g_8C27CAD0.b6) {
    case 1:
        if (o->b140 & 2) {
            g_8C27CAD0.dx = g_8C27CAA8.x - g_8C2179A0.left;
            g_8C27CAD0.x = g_8C2179A0.left;
        } else {
            g_8C27CAD0.dx = g_8C27CAA8.x - g_8C2179A0.right + 640;
            g_8C27CAD0.x = g_8C2179A0.right - 640;
        }
        break;
    case 2:
        g_8C27CAD0.dx = g_8C27CAA8.x - g_8C2179A0.mid + 320;
        g_8C27CAD0.x = g_8C2179A0.mid - 320;
        break;
    case 3:
        if (o->b140 & 2) {
            g_8C27CAD0.dx = g_8C27CAA8.x - g_8C2179A0.right + 640;
            g_8C27CAD0.x = g_8C2179A0.right - 640;
        } else {
            g_8C27CAD0.dx = g_8C27CAA8.x - g_8C2179A0.left;
            g_8C27CAD0.x = g_8C2179A0.left;
        }
        break;
    default:
        g_8C27CAD0.dx = g_8C27CAA8.x - g_8C2179A0.mid + 320;
        g_8C27CAD0.x = g_8C2179A0.mid - 320;
        break;
    }
}

/* which of two requests wins: the later in the list */
long f_8C0DBEB6(unsigned long n)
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

long f_8C0DBF2C(unsigned long n)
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
long f_8C0DBF8C(void)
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
            o = f_8C0A38CA(i, j);
            if (o) {
                if (!(o->b140 & 8)) {
                    n[0] = f_8C0DBEB6(kx);
                    n[1] = f_8C0DBEB6(g_8C27CCA0[i].m[j].b24);
                    if (n[0] < n[1]) {
                        kx = g_8C27CCA0[i].m[j].b24;
                        switch (kx) {
                        case 1:
                        case 6:
                        case 8:
                        case 10:
                        case 12:
                        case 14:
                            ox = f_8C0A38CA(i, j);
                            break;
                        case 2:
                        case 7:
                        case 9:
                        case 11:
                        case 13:
                        case 15:
                            ox = f_8C0A3894(i);
                            break;
                        case 4:
                            px = g_8C27CCA0[i].m[j].w26;
                            break;
                        }
                    }
                }
                if (!(o->b140 & 4)) {
                    q[0] = f_8C0DBF2C(ky);
                    q[1] = f_8C0DBF2C(g_8C27CCA0[i].m[j].b25);
                    if (q[0] < q[1]) {
                        ky = g_8C27CCA0[i].m[j].b25;
                        switch (ky) {
                        case 1:
                            oy = f_8C0A38CA(i, j);
                            break;
                        case 2:
                            oy = f_8C0A3894(i);
                            break;
                        case 4:
                            py = g_8C27CCA0[i].m[j].w28;
                            break;
                        }
                    }
                }
            }
        }
    }
    switch (kx) {
    case 0:
        dx = f_8C0DB6E8();
        g_8C27CAA8.x += dx;
        f_8C0DBD2C();
        break;
    case 1:
        dx = f_8C0DBB2C(ox->x18);
        g_8C27CAA8.x += dx;
        f_8C0DBD2C();
        break;
    case 2:
        dx = f_8C0DBB2C(ox->x18);
        g_8C27CAA8.x += dx;
        f_8C0DBD2C();
        break;
    case 3:
        f_8C0DBD2C();
        break;
    case 4:
        dx = f_8C0DBB2C(px);
        g_8C27CAA8.x += dx;
        f_8C0DBD2C();
        break;
    case 5:
        dx = f_8C0DBCB4();
        g_8C27CAA8.x += dx;
        f_8C0DBD2C();
        break;
    case 6:
        if (ox->b140 & 2) {
            dx = f_8C0DBB2C(ox->x18 - 288);
        } else {
            dx = f_8C0DBB2C(ox->x18 + 288);
        }
        g_8C27CAA8.x += dx;
        f_8C0DBD2C();
        break;
    case 7:
        if (ox->b140 & 2) {
            dx = f_8C0DBB2C(ox->x18 - 288);
        } else {
            dx = f_8C0DBB2C(ox->x18 + 288);
        }
        g_8C27CAA8.x += dx;
        f_8C0DBD2C();
        break;
    case 8:
        if (ox->b140 & 2) {
            dx = f_8C0DBB2C(ox->x18 + 288);
        } else {
            dx = f_8C0DBB2C(ox->x18 - 288);
        }
        g_8C27CAA8.x += dx;
        f_8C0DBD2C();
        break;
    case 9:
        if (ox->b140 & 2) {
            dx = f_8C0DBB2C(ox->x18 + 288);
        } else {
            dx = f_8C0DBB2C(ox->x18 - 288);
        }
        g_8C27CAA8.x += dx;
        f_8C0DBD2C();
        break;
    case 10:
        dx = f_8C0DBB2C(ox->x18);
        g_8C27CAA8.x += dx;
        break;
    case 11:
        dx = f_8C0DBB2C(ox->x18);
        g_8C27CAA8.x += dx;
        break;
    case 12:
        if (ox->b140 & 2) {
            dx = f_8C0DBB2C(ox->x18 - 288);
        } else {
            dx = f_8C0DBB2C(ox->x18 + 288);
        }
        g_8C27CAA8.x += dx;
        break;
    case 13:
        if (ox->b140 & 2) {
            dx = f_8C0DBB2C(ox->x18 - 288);
        } else {
            dx = f_8C0DBB2C(ox->x18 + 288);
        }
        g_8C27CAA8.x += dx;
        break;
    case 14:
        if (ox->b140 & 2) {
            dx = f_8C0DBB2C(ox->x18 + 288);
        } else {
            dx = f_8C0DBB2C(ox->x18 - 288);
        }
        g_8C27CAA8.x += dx;
        break;
    case 15:
        if (ox->b140 & 2) {
            dx = f_8C0DBB2C(ox->x18 + 288);
        } else {
            dx = f_8C0DBB2C(ox->x18 - 288);
        }
        g_8C27CAA8.x += dx;
        break;
    default:
        dx = f_8C0DB6E8();
        g_8C27CAA8.x += dx;
        f_8C0DBD2C();
        break;
    }
    switch (ky) {
    case 0:
        dy = f_8C0DB9E0();
        g_8C27CAA8.y += dy;
        f_8C0DBD64();
        break;
    case 1:
        g_8C27CAA8.y = oy->y20 - 240;
        f_8C0DBD64();
        break;
    case 2:
        g_8C27CAA8.y = oy->y20 - 240;
        f_8C0DBD64();
        break;
    case 3:
        f_8C0DBD64();
        break;
    case 4:
        dy = f_8C0DBAF0(py);
        g_8C27CAA8.y += dy;
        f_8C0DBD64();
        break;
    default:
        dy = f_8C0DB9E0();
        g_8C27CAA8.y += dy;
        f_8C0DBD64();
        break;
    }
    f_8C0DB580();
    return 0;
}
