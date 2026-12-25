/* 0x14C000-0x14CFFF, part 4: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 p0[0xEC];
    u16 hEC;
    s8 pEE[0x198];
    u8 b286;
    s8 p287[0x20D];
    s32 w494;
} OB_14C760;
typedef struct {
    u8 b0;
    s8 p1[3];
    s32 h;
    s8 p8[0x4138];
    OB_14C760 *o;
    s32 f4144;
    u16 h4148;
    s8 p414A[2];
    s32 rate;
    s8 p4150[5];
    u8 cnt;
    u8 b4156;
    s8 p4157;
    s32 f4158;
    s32 src;
    s8 p4160[0x20];
} SN_14C760;

extern SN_14C760 D_00415DC0[];
extern s32 D_008FE4C0;
extern s8 D_003DCF40[];
extern s8 D_005072C0[];
extern u8 D_00415D18;
extern u8 D_00419F04;
extern u8 D_0042A504;

extern f32 func_0014D660(s32);
extern f32 func_0014D7D0(f32);
extern s32 ADXT_GetStat(s32);
extern s32 func_0014C0C0();
extern s32 func_001B4A30(s32, s32);
extern s32 func_001BB010(s32, s32);
extern s32 func_001BC0E0(s32, s8 *);
extern s32 printf(s8 *, ...);
extern u8 func_0014C760(void);
extern void func_0014CA70(u8);
extern void func_0014CB20(void);
extern void func_0014D700(u8, f32);
extern void func_001BA088(s32, s32);
extern void sdShotStop(s32);

/* 0x14C760 */
u8 func_0014C760(void) {
    u8 i;
    SN_14C760 *p;
    OB_14C760 *o;
    s32 *hp;
    f32 d;
    f32 v;
    s32 *fp;
    s32 m;
    s32 hit;
    s32 j;
    u8 *cp;
    if ((D_00419F04 != 0x2F) && (D_0042A504 != 0x2F)) {
        D_00415D18 = 0;
    }
    for (i = 0; i < 14; i++) {
        p = &D_00415DC0[i];
        if (p->b0 == 0xAB) {
            cp = &p->cnt;
            if ((*cp) != 0xFF) {
                (*cp)++;
            }
            hp = &p->h;
            j = ADXT_GetStat(*hp);
            if (j == 6) {
                printf(D_003DCF40);
            }
            if ((j == 5) || (j == 0)) {
                func_0014CA70(i);
            } else {
                o = p->o;
                if (o) {
                    switch (p->b4156) {
                    case 1:
                        if (p->src) {
                            d = func_0014D660(p->src);
                            fp = &p->f4158;
                            if ((*fp) & 0x40000000) {
                                func_0014D700(i, d);
                            }
                            if ((*fp) & 0x20000000) {
                                v = func_0014D7D0(d);
                                if (v) {
                                    j = p->rate;
                                    j += ((u16)(v * 128.0f)) - 128;
                                    func_001BA088(*hp, j);
                                }
                            }
                        }
                        break;
                    }
                }
            }
            hit = 0;
            fp = &p->f4144;
            m = ((u32)((*fp) & 0xF0000)) >> 16;
            if (m) {
                for (j = 0; j < 4; j++) {
                    if ((m & (1 << j)) && (o->b286 & (1 << j))) {
                        hit = 1;
                    }
                }
                if (hit) {
                    sdShotStop(*hp);
                    func_0014CA70(i);
                }
            }
            if (((*fp) & 0x40000000) && (o->w494 & 1)) {
                sdShotStop(*hp);
                func_0014CA70(i);
            }
            if (((*fp) & 0x20000000) && (o->hEC != p->h4148)) {
                sdShotStop(*hp);
                func_0014CA70(i);
            }
        }
    }
    return i;
}

/* 0x14CB20 */
void func_0014CB20(void) {
    func_0014C0C0();
    func_001BB010(D_008FE4C0, 1);
    func_001B4A30(D_008FE4C0, 0);
    func_001BC0E0(D_008FE4C0, D_005072C0);
    func_001BB010(D_008FE4C0, 0);
}
