/* 0x347000-0x347FFF, part 4: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s16 D_01DFBE90;
extern s16 D_01DFBE92;
extern s16 D_01DFBE94;
extern s32 D_01DDEAB8;
extern s8 *D_003D4060;
extern s8 D_003D4310[];
extern s8 D_01DEDDC0[];
extern u32 D_003D4410;

extern s32 func_0020FE58(s32, s32, s32, s32);
extern s32 func_00347260(s8 *);
extern s8 *strcpy(s8 *, s8 *);
extern u32 func_00156350(s8 *, s8 *);
extern void *memset(void *, s32, u32);
extern void func_002099E0(void (*)(void), s32);
extern void func_003433F0(void);
extern void func_00343460(void (*)(void));
extern void func_00347010(void);
extern void func_00347390(void);
extern void func_003473D0(void);
extern void func_00347410();
extern void func_00347550();
extern void func_003477D0(void);
extern void func_00347A30(void);
extern void func_00347AA0(void);
extern void func_00347DD0(void);
extern void func_00348550(void);

/* 0x347390 */
void func_00347390(void) {
    func_0020FE58(D_01DDEAB8, 0x4210, 0, 0);
    func_00347260((s8 *)func_00347410);
}

/* 0x3473D0 */
void func_003473D0(void) {
    func_0020FE58(D_01DDEAB8, 0x4210, 0, 0);
    func_00347260((s8 *)func_00347550);
}

/* 0x347A30 */
void func_00347A30(void) {
    func_002099E0(func_003433F0, 0);
    func_002099E0(func_003477D0, 1);
    D_01DFBE90 = 0;
    D_01DFBE92 = 0;
    D_01DFBE94 = 0;
    memset(D_003D4060 + 0x220, 0xFF, 32);
    func_00343460(func_00347AA0);
}

/* 0x347DD0 */
void func_00347DD0(void) {
    u8 k8191;
    strcpy(D_003D4310, ((s8 *)((s32)D_01DEDDC0)) + (k8191 = 0x40));
    D_003D4410 = *((s32 *)(((s32)D_01DEDDC0) + 0x80));
    func_00156350(func_00347010, func_00348550);
}
