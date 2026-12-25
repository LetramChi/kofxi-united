/* 0x15E000-0x15EFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s8 D_00360D70[];
extern s8 D_009B4108[];
extern s8 D_009B4110[];
extern s8 D_009B4114[];
extern s8 D_009B4118[];
extern s8 D_009B411C[];
extern s8 D_009B4120[];

extern s32 func_0018F420(s8 *);
extern s32 func_0019ACB0();
extern s32 func_0019ADB0();
extern s32 func_00322A70();
extern s32 njReleaseTexture(s8 *);
extern void func_0015E550(void);

/* 0x15E550 */
void func_0015E550(void) {
    njReleaseTexture(D_00360D70);
    func_00322A70();
    func_0019ACB0();
    func_0019ADB0();
    func_0018F420(D_009B4108);
    func_0018F420(D_009B4110);
    func_0018F420(D_009B4114);
    func_0018F420(D_009B4118);
    func_0018F420(D_009B411C);
    func_0018F420(D_009B4120);
}
