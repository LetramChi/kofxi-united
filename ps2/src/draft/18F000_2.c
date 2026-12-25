/* 0x18F000-0x18FFFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 D_009BCEE0;
extern s32 D_009BCEE4;
extern s32 D_009BCEE8;
extern s32 D_009BCEEC;
extern s8 D_00364290[];

extern s32 func_00322A70();
extern s32 njReleaseTexture(s8 *);
extern void func_0018F880(void);

/* 0x18F880 */
void func_0018F880(void) {
    D_009BCEE0 = 0;
    D_009BCEE4 = 0;
    D_009BCEE8 = 0;
    D_009BCEEC = 0;
    njReleaseTexture(D_00364290);
    func_00322A70();
}
