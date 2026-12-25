/* 0x137000-0x137FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 D_00415930;
extern s32 D_00415934;
extern s32 D_00415938;
extern s32 D_0041593C;
extern s32 D_00415940;
extern s32 D_00415944;
extern s32 D_00415948;
extern s8 D_0035D838[];

extern s32 func_0014CC60();
extern s32 func_0014D1F0();
extern s32 func_00155A10();
extern s32 func_0018F5A0();
extern s32 func_0032C8E0(s32);
extern s32 njReleaseTexture(s8 *);
extern void func_001370B0(void);

/* 0x1370B0 */
void func_001370B0(void) {
    func_00155A10();
    func_0014D1F0();
    func_0014CC60();
    njReleaseTexture(D_0035D838);
    func_0032C8E0(2);
    D_00415930 = 0;
    D_00415934 = 0;
    D_00415938 = 0;
    D_0041593C = 0;
    D_00415940 = 0;
    D_00415944 = 0;
    D_00415948 = 0;
    func_0018F5A0();
}
