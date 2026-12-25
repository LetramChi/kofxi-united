/* 0x136000-0x136FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 a[18];
} T18_1369A0;
typedef struct {
    s32 a[6];
} T6_1369A0;
typedef struct {
    s8 p0[5];
    u8 n;
    s8 p6[0x242];
} TM_1369A0;
typedef struct {
    s8 p[0x10];
    void *w;
} TASK_1369A0;
typedef struct {
    s8 side;
    s8 b1;
    s8 p2[2];
    s16 x;
    s16 y;
    f32 z;
} WP_1369A0;
typedef struct {
    s8 side;
    s8 b1;
    s8 p2[2];
    s16 x;
    s16 y;
    f32 z;
    s8 pC[0x84];
    s16 h90;
    s8 b92;
} WB_1369A0;
typedef struct {
    s32 side;
    s32 i;
    s32 w8;
    s32 wC;
    s32 w10;
    s32 w14;
    s32 p18;
    s32 w1C;
    s32 w20;
    s32 p24;
    s16 x;
    s16 y;
    f32 z;
} WC_1369A0;

extern TASK_1369A0 *D_00415C00[];
extern TASK_1369A0 *D_00415C08[];
extern TASK_1369A0 *D_00415C30[][3];
extern TASK_1369A0 *D_00415C48[];
extern TM_1369A0 teams[];
extern s8 D_003DC640[];
extern s8 D_003DC650[];
extern s8 D_003DC678[];
extern s8 D_003DC688[];
extern s8 D_004158A0[];
extern s8 D_004158B8;
extern s8 D_00415D28;
extern s8 D_01DCF360;
extern u8 D_004158C0;
extern u8 D_009BDB51;
extern u8 D_009BDD99;

extern TASK_1369A0 *func_00155B50(void *, s8 *, s32, s32, s32);
extern s32 func_00323B40(s32, s32);
extern void func_001369A0(void);
extern void func_00137BA0(void);
extern void func_00137FC0(void);
extern void func_001380F0(void);
extern void func_00138C50(void);
extern void func_001A0C00(void);
extern void func_00322B60(void);
extern void func_003236D0(void);
extern void func_00323890(s32, s32, s32);
extern void func_0032D410(void);
extern void njSetBackColor(s32, s32, s32);

/* 0x1369A0 */
void func_001369A0(void) {
    s32 ax[6][3] = {52, 0, 0, 150, 150, 0, 150, 52, 150, 444, 0, 0, 346, 346, 0, 346, 444, 346};
    s32 ay[6][3] = {137, 0, 0, 32, 241, 0, 32, 137, 241, 137, 0, 0, 32, 241, 0, 32, 137, 241};
    s32 c[2][3] = {2, 3, 4, 31, 32, 33};
    s32 d[2][3] = {69, 73, 73, 75, 79, 79};
    s32 e[2][3][3] = {1, 1, 1, 0, 2, 0, 0, 1, 2, 4, 4, 4, 3, 5, 3, 3, 4, 5};
    s32 i;
    s32 j;
    TM_1369A0 *p;
    s32 m;
    s32 n;
    s32 k;
    s32(*ep)[3][3];
    TASK_1369A0 *t;
    WP_1369A0 *w;
    WB_1369A0 *b;
    WC_1369A0 *q;
    switch (D_004158C0) {
    case 0:
        func_001A0C00();
        njSetBackColor(0xFFFFFF, 0xFFFFFF, 0xFFFFFF);
        func_00322B60();
        func_00323890(0, 1, 0);
        func_00323890(0x3C, 1, 0);
        func_00323890(0x51, 1, 0);
        func_00323890(c[0][teams[0].n - 1], 1, 0);
        func_00323890(c[1][teams[1].n - 1], 1, 0);
        n = D_004158A0[0];
        if (n == 0) {
            func_00323890(d[0][teams[0].n - 1], 1, 0);
        }
        if (D_004158A0[1] == 0) {
            func_00323890(d[1][teams[1].n - 1], 1, 0);
        }
        D_004158C0 = 1;
        break;
    case 1:
        if (func_00323B40(c[0][teams[0].n - 1], 0) && func_00323B40(c[1][teams[1].n - 1], 0)) {
            D_004158C0++;
        } else {
            break;
        }
    case 2:
        func_003236D0();
        D_004158C0 = 0x10;
        D_00415D28 = 1;
        D_01DCF360 = 0;
        func_00155B50(func_0032D410, D_003DC640, 13, 0, 0);
    case 0x10:
        func_00323890(1, 1, 0);
        func_00323890(0x3D, 1, 0);
        func_00323890(0x52, 1, 0);
        t = func_00155B50(func_00138C50, D_003DC640, 12, 0x90, 0);
        w = t->w;
        w->side = 0;
        w->b1 = -1;
        w->x = 0;
        w->y = 0;
        w->z = 10.0f;
        D_00415C00[(u8)w->side] = t;
        t = func_00155B50(func_00138C50, D_003DC678, 12, 0x90, 0);
        w = t->w;
        w->side = 1;
        w->b1 = -1;
        w->x = 0;
        w->y = 0;
        w->z = 10.0f;
        D_00415C00[(u8)w->side] = t;
        for (i = 0, p = teams, m = 0, ep = e; i < 2; i++, p++, m += 3, ep++) {
            for (j = 0; j < (n = p->n); j++) {
                t = func_00155B50(func_001380F0, D_003DC650, 13, 0xB4, 0);
                q = t->w;
                k = m + (n - 1);
                q->side = i;
                q->i = j;
                q->w8 = i + 1;
                q->wC = -1;
                q->w10 = -1;
                q->w14 = (*ep)[p->n - 1][j];
                q->x = ax[k][j];
                q->y = ay[k][j];
                q->z = 1.2f;
                q->w1C = 0xFF;
                q->w20 = -1;
                D_00415C30[q->side][q->i] = t;
            }
        }
        t = func_00155B50(func_00137BA0, D_003DC688, 14, 0x94, 0);
        b = t->w;
        b->side = 0;
        b->b1 = -1;
        b->x = 3;
        b->y = 0x18F;
        b->z = 15.0f;
        b->b92 = 0;
        b->h90 = 0xF8;
        D_00415C48[0] = t;
        t = func_00155B50(func_00137BA0, D_003DC688, 14, 0x94, 0);
        b = t->w;
        b->side = 1;
        b->b1 = -1;
        b->x = 0x185;
        b->y = 0x18F;
        b->z = 15.0f;
        b->b92 = 2;
        b->h90 = 0xF8;
        D_00415C48[1] = t;
        t = func_00155B50(func_00137FC0, D_003DC688, 15, 0x90, 0);
        w = t->w;
        w->side = 0;
        w->b1 = 0;
        w->x = 0xE0;
        w->y = 0x199;
        w->z = 15.0f;
        D_00415C08[(u8)w->side] = t;
        t = func_00155B50(func_00137FC0, D_003DC688, 15, 0x90, 0);
        w = t->w;
        w->side = 1;
        w->b1 = 0;
        w->x = 0x156;
        w->y = 0x199;
        w->z = 15.0f;
        D_00415C08[(u8)w->side] = t;
        D_009BDB51 = 0xFF;
        D_009BDD99 = 0xFF;
        D_004158C0 = 0x20;
    case 0x20:
        D_004158B8 = 1;
        break;
    }
}
