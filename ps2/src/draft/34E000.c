/* 0x34E000-0x34EFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u16 name[32];
    u8 st;
    u8 kind;
    u8 flags;
    u8 count;
    u8 icon;
    s8 q[7];
} E_34E2B0;

extern E_34E2B0 *D_003D4088;
extern s32 D_009E9478;
extern s32 D_01DE4368;
extern s32 D_01DE4370;
extern s32 D_01DE4378;
extern s32 D_01DEDD90;
extern s8 *D_003D40A0;
extern s8 *D_01DDEAB8;
extern s8 *D_01DDEAD0;
extern s8 D_003D4420[];
extern s8 D_003D9090[];
extern s8 D_003D93C0[];
extern s8 D_003D9480[];
extern s8 D_003D94E0[];
extern s8 D_003D9580[];
extern s8 D_003D9590[];
extern s8 D_003D95A0[];
extern s8 D_01DDFF88[];
extern s8 D_01DE21D0[];
extern u8 D_003D9568[];
extern u8 D_003D9570[];
extern u8 D_01DFBEA9;
extern u8 D_01DFBEAA;
extern u8 D_01DFBEAB;

extern s32 func_00156350(s8 *, s8 *);
extern void func_0020A460(void);
extern void func_0020A660(s32, s32);
extern void func_0020DB00(s32, s32, u16 *);
extern void func_0020DB80(s32, s32, s32, s32, s32, u16 *);
extern void func_0020E230(void *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_0020E310(void *, void *);
extern void func_0020E4C0(s32, void *, void *);
extern void func_0020E500(s32, s32, void *, void *);
extern void func_00346F30();
extern void func_0034E010(void);
extern void func_0034E060();
extern void func_0034E1E0(s32, s32, s32);
extern void func_0034E2B0(void);
extern void func_0034E790(void);

/* 0x34E010 */
void func_0034E010(void) {
    D_009E9478 = 0x100;
    D_01DDEAB8 = D_01DDFF88;
    D_01DDEAD0 = D_003D4420;
    D_003D40A0 = D_01DE21D0;
    func_00156350((s8 *)func_00346F30, (s8 *)func_0034E060);
}

/* 0x34E1E0 */
void func_0034E1E0(s32 u, s32 y, s32 on) {
    if (on) {
        func_0020E230(D_003D9090, 0x27, 0x38, y, 0x210, 0, u, 0, 0x80);
    } else {
        func_0020E230(D_003D9090, 0x24, 0x38, y, 0x210, 0, u, 0, 0x40);
    }
    func_0020E230(D_003D9090, 0x2A, 0x38, y, 0x210, 0, u, 0, 0x80);
}

/* 0x34E2B0 */
void func_0034E2B0(void) {
    s32 i;
    s32 c;
    s32 last = 7;
    func_0020A460();
    func_0020E310(D_003D9090, D_003D93C0);
    func_0020E4C0(D_01DEDD90, D_003D9090, D_003D9480);
    func_0020E500(D_01DE4370 + 1, last, D_003D9090, D_003D9580);
    func_0020E500(D_01DE4368 + 1, last, D_003D9090, D_003D9590);
    for (i = 0; i < 7; i++) {
        if (D_003D4088[i].st) {
            c = (i & 1) ? (4) : (3);
            func_0034E1E0(c, (i * 32) + 0x78, i == D_01DE4378);
            if ((D_003D4088[i].kind == 1) || (D_003D4088[i].kind == 2)) {
                func_0020E230(D_003D9090, 0x3C, 0x48, (i * 32) + 0x78, 0, 0, c, 0, 0x80);
            } else {
                func_0020A660(c, 0);
                if (D_01DFBEAA && (D_003D4088[i].flags & 1)) {
                    func_0020DB80(0x40, (i * 32) + 0x78, 0xFF, 0x40, 0x40, D_003D4088[i].name);
                } else if (D_01DFBEAB && (D_003D4088[i].flags & 2)) {
                    func_0020DB80(0x40, (i * 32) + 0x78, 0x40, 0xFF, 0x40, D_003D4088[i].name);
                } else {
                    func_0020DB00(0x40, (i * 32) + 0x78, D_003D4088[i].name);
                }
                func_0020E230(D_003D94E0, D_003D4088[i].count / 10, 0x148, (i * 32) + 0x78, 0, 0, c, 0, 0x80);
                func_0020E230(D_003D94E0, D_003D4088[i].count % 10, 0x168, (i * 32) + 0x78, 0, 0, c, 0, 0x80);
                if (D_003D4088[i].st == 1) {
                    func_0020E230(D_003D9090, D_003D9568[D_003D4088[i].icon], 0x188, (i * 32) + 0x78, 0, 0, c, 0, 0x80);
                    func_0020E230(D_003D9090, 0x3A, 0x1E8, (i * 32) + 0x78, 0, 0, c, 0, 0x80);
                    func_0020E230(D_003D9090, 0x3B, 0x1E8, (i * 32) + 0x78, 0, 0, 6, 0, 0x80);
                } else {
                    func_0020E230(D_003D9090, D_003D9570[D_003D4088[i].icon], 0x188, (i * 32) + 0x78, 0, 0, c, 0, 0x80);
                    func_0020E230(D_003D9090, 0x39, 0x1E8, (i * 32) + 0x78, 0, 0, c, 0, 0x80);
                }
            }
        } else if (i < last) {
            last = i;
        }
    }
    c = (last & 1) ? (4) : (3);
    i = (last * 32) + 0x78;
    func_0034E1E0(c, i, last == D_01DE4378);
    if (D_01DFBEA9) {
        func_0020E230(D_003D9090, 0x3E, 0x48, i, 0, 0, c, 0, 0x80);
    } else {
        func_0020E230(D_003D9090, 0x3D, 0x48, i, 0, 0, c, 0, 0x80);
    }
}

/* 0x34E790 */
void func_0034E790(void) {
    s32 i;
    s32 c;
    s32 last = 7;
    func_0020A460();
    func_0020E310(D_003D9090, D_003D95A0);
    func_0020E4C0(D_01DEDD90, D_003D9090, D_003D9480);
    func_0020E500(D_01DE4370 + 1, last, D_003D9090, D_003D9580);
    func_0020E500(D_01DE4368 + 1, last, D_003D9090, D_003D9590);
    for (i = 0; i < 7; i++) {
        if (D_003D4088[i].st) {
            c = (i & 1) ? (4) : (3);
            func_0034E1E0(c, (i * 32) + 0x78, i == D_01DE4378);
            if ((D_003D4088[i].kind == 1) || (D_003D4088[i].kind == 2)) {
                func_0020E230(D_003D9090, 0x3C, 0x48, (i * 32) + 0x78, 0, 0, c, 0, 0x80);
            } else {
                func_0020A660(c, 0);
                if (D_003D4088[i].flags & 1) {
                    func_0020DB80(0x40, (i * 32) + 0x78, 0xFF, 0x40, 0x40, D_003D4088[i].name);
                } else if (D_003D4088[i].flags & 2) {
                    func_0020DB80(0x40, (i * 32) + 0x78, 0x40, 0xFF, 0x40, D_003D4088[i].name);
                } else {
                    func_0020DB00(0x40, (i * 32) + 0x78, D_003D4088[i].name);
                }
                if ((D_003D4088[i].count == 0) || (D_003D4088[i].count > 100)) {
                    func_0020E230(D_003D94E0, 0xA, 0x160, (i * 32) + 0x78, 0, 0, c, 0, 0x80);
                    func_0020E230(D_003D94E0, 0xA, 0x180, (i * 32) + 0x78, 0, 0, c, 0, 0x80);
                    func_0020E230(D_003D94E0, 0xA, 0x1A0, (i * 32) + 0x78, 0, 0, c, 0, 0x80);
                } else {
                    func_0020E230(D_003D94E0, D_003D4088[i].count / 100, 0x160, (i * 32) + 0x78, 0, 0, c, 0, 0x80);
                    func_0020E230(D_003D94E0, (D_003D4088[i].count % 100) / 10, 0x180, (i * 32) + 0x78, 0, 0, c, 0,
                                  0x80);
                    func_0020E230(D_003D94E0, D_003D4088[i].count % 10, 0x1A0, (i * 32) + 0x78, 0, 0, c, 0, 0x80);
                }
                if (D_003D4088[i].st == 1) {
                    func_0020E230(D_003D9090, 0x3A, 0x1E8, (i * 32) + 0x78, 0, 0, c, 0, 0x80);
                    func_0020E230(D_003D9090, 0x3B, 0x1E8, (i * 32) + 0x78, 0, 0, 6, 0, 0x80);
                } else {
                    func_0020E230(D_003D9090, 0x39, 0x1E8, (i * 32) + 0x78, 0, 0, c, 0, 0x80);
                }
            }
        } else if (i < last) {
            last = i;
        }
    }
    c = (last & 1) ? (4) : (3);
    i = (last * 32) + 0x78;
    func_0034E1E0(c, i, last == D_01DE4378);
    func_0020E230(D_003D9090, 0x3F, 0x90, i, 0, 0, c, 0, 0x80);
    func_0020E230(D_003D9090, 0x3D, 0x138, i, 0, 0, c, 0, 0x80);
}
