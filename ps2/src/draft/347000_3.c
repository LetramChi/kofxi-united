/* 0x347000-0x347FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 r[0x220];
    s8 n[4];
} Q_3477D0;

extern Q_3477D0 *D_003D4060;
extern s8 *D_003D40A0;
extern s8 *D_01DDEAB8;
extern s8 *D_01DDEAD0;
extern s8 D_003D4200[];
extern s8 D_003D4C60[];
extern s8 D_003D4E10[];
extern s8 D_003D51C0[];
extern s8 D_003D5250[];
extern s8 D_003D5310[];
extern s8 D_01DDFE80[];
extern s8 D_01DE00E0[];
extern u16 D_01DFBE90;
extern u16 D_01DFBE92;
extern u16 D_01DFBE94;

extern s32 func_00156350(s8 *, s8 *);
extern s32 func_001A48C0(s32);
extern s32 func_002099E0(s8 *, s32);
extern s32 task_set_next(s8 *);
extern void func_0020A460(void);
extern void func_0020A660(s32, s32);
extern void func_0020DB00(s32, s32, s8 *);
extern void func_0020E230(void *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_0020E310(void *, void *);
extern void func_0020E910(s32, void *, void *);
extern void func_003433F0();
extern void func_00343FF0();
extern void func_00346F30();
extern void func_003472A0(void);
extern void func_003472F0();
extern void func_00347640(void);
extern void func_00347690();
extern void func_003476E0(s32);
extern void func_003477D0(void);

/* 0x3472A0 */
void func_003472A0(void) {
    D_01DDEAB8 = D_01DDFE80;
    D_01DDEAD0 = D_003D4200;
    D_003D40A0 = D_01DE00E0;
    func_00156350((s8 *)func_00346F30, (s8 *)func_003472F0);
}

/* 0x347640 */
void func_00347640(void) {
    func_001A48C0(0x1C);
    func_002099E0((s8 *)func_003433F0, 0);
    func_002099E0((s8 *)func_00343FF0, 1);
    task_set_next((s8 *)func_00347690);
}

/* 0x3477D0 */
void func_003477D0(void) {
    u16 a = D_01DFBE90;
    u16 c = D_01DFBE92;
    u16 d = D_01DFBE94;
    u16 x, y;
    func_0020A460();
    func_0020E310(D_003D4C60, D_003D4E10);
    func_0020E230(D_003D4C60, 0x1B, d * 32 + 0x128, 0x40, 0, 0, 4, 0, 0x80);
    func_0020E230(D_003D4C60, 0x1C, d * 32 + 0x128, 0x40, 0, 0, 4, 0, 0x80);
    if (c < 90) {
        if (c < 45) {
            x = c % 5 * 32 + 0xC8;
            y = c / 5 * 32 + 0x80;
        } else {
            x = c % 5 * 32 + 0x188;
            y = (c - 45) / 5 * 32 + 0x80;
        }
        func_0020E230(D_003D4C60, 0x1D, x, y, 0, 0, 5, 0, 0x80);
        func_0020E230(D_003D4C60, 0x1E, x, y, 0, 0, 5, 0, 0x80);
    } else {
        func_0020E910(c - 90, D_003D4C60, D_003D5250);
        func_0020E910(c - 90, D_003D4C60, D_003D5310);
    }
    func_0020A660(4, 0);
    func_0020DB00(0x130, 0x40, D_003D4060->n);
    func_0020A660(5, 0);
    func_003476E0(a);
    func_0020E310(D_003D4C60, D_003D51C0);
}
