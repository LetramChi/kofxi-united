/* 0x153000-0x153FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 D_0092EF60;
extern s32 D_0092EF68;
extern s32 D_0092EF70;
extern s32 D_0092EF78;
extern s32 D_0092EF80;
extern s32 D_0092EF88;
extern s32 D_0092EF90[4];
extern s8 D_0035E7B8[];
extern s8 D_0035E7C0[];
extern s8 D_0092F340;
extern void *D_01D31E50;

extern s32 func_00153640();
extern s32 func_001537D0();
extern void func_00153830(void);
extern void func_00153870(void);
extern void func_0018F2B0(s32);
extern void func_00309730(void);
extern void func_0032C8E0(s32);
extern void njReleaseTexture(void *);
extern void syFree(void *);

/* 0x153830 */
void func_00153830(void) {
    if (D_0092F340 < 9) {
        func_00153640();
        return;
    }
    func_001537D0();
}

/* 0x153870 */
void func_00153870(void) {
    s32 i;
    func_0032C8E0(4);
    for (i = 0; i < ((sizeof(D_0092EF90)) / 4); i++) {
        D_0092EF90[i] = 0;
    }
    D_0092EF68 = 0;
    D_0092EF60 = 0;
    D_0092EF70 = 0;
    D_0092EF88 = 0;
    D_0092EF80 = 0;
    D_0092EF78 = 0;
    func_0018F2B0(2);
    njReleaseTexture(D_0035E7B8);
    njReleaseTexture(D_0035E7C0);
    if (D_01D31E50) {
        syFree(D_01D31E50);
    }
    D_01D31E50 = 0;
    func_00309730();
}
