/* 0x351000-0x351FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 p[4];
    u8 b4;
    u8 b5;
    u8 b6;
    s8 q[0x19];
} M2_351510;
typedef struct {
    s8 p[0x14C];
    M2_351510 m[7];
    s8 r[0x1C];
} TT_351510;

extern TT_351510 teams[];
extern s16 D_01DFBE90;
extern s32 D_003D40A0;
extern s32 D_003D40A8;
extern s32 D_003D41E0;
extern s32 D_01DFBDC0;
extern s32 D_01DFBE80;
extern s8 D_00405470[];
extern s8 D_009BDB51[];
extern u8 D_009E9488;
extern u8 D_009E9490;
extern u8 D_009E9498;

extern s32 func_0010F948(s8 *, u8);
extern s32 func_00224C60(s32, s32, s32);
extern s32 func_002ED2F0(u8 *, s32, s8 *, u8 *);
extern s32 func_002ED460(u8 *, s32);
extern s32 func_00350D80();
extern s32 func_00350DC0();
extern s32 func_00351290(void);
extern s32 func_00351C80(void);
extern s32 task_set_next(s8 *);
extern void func_00351510(void);
extern void func_00351940(s32);
extern void func_00351970();
extern void func_003519C0(void);
extern void func_00351A40();
extern void func_00351EE0(void);
extern void func_00351F20();
extern void func_00351F90(void);

/* 0x351290 */
s32 func_00351290(void) {
    u8 sp1C[4];

    func_00350DC0();
    sp1C[0] = *(u8 *)(D_009BDB51 + (D_009E9490 * 0x248));
    func_0010F948(D_00405470, D_009E9490);
    return func_002ED460(sp1C, 4) != 0;
}

/* 0x351510 */
void func_00351510(void) {
    s32 i;
    s32 j;
    TT_351510 *b = D_009E9490 + teams;
    TT_351510 *a = teams + D_009E9488;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (((a->m[i].b4 == b->m[j].b4) && (a->m[i].b5 < 12)) && (a->m[i].b5 == b->m[j].b5)) {
                a->m[i].b5 ^= 1;
                a->m[i].b6 ^= 1;
            }
        }
    }
}

/* 0x351940 */
void func_00351940(s32 arg0) {
    D_01DFBE80 = arg0;
    func_00350D80();
    task_set_next((s8 *)func_00351970);
}

/* 0x3519C0 */
void func_003519C0(void) {
    u8 sp1F;
    u8 sp18[4];
    s32 sp14;

    func_00350DC0();
    if ((func_002ED2F0(sp18, 4, &sp14, &sp1F) != 0) && (sp1F != D_009E9490)) {
        D_009E9498 = sp18[0];
        if ((s32)sp18[0] < 0x63) {
            D_009E9498 = (sp18[0] & 0xFF) + 1;
        }
        task_set_next((s8 *)func_00351A40);
    }
}

/* 0x351C80 */
s32 func_00351C80(void) {
    return D_01DFBDC0;
}

/* 0x351EE0 */
void func_00351EE0(void) {
    func_00224C60(D_003D40A0, D_003D40A8, D_003D41E0);
    task_set_next((s8 *)func_00351F20);
}

/* 0x351F90 */
void func_00351F90(void) {
    D_01DFBE90 = 0x1E;
}
