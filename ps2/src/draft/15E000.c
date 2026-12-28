/* 0x15E000-0x15EFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s8 D_00360D70[];
extern s8 D_009B4108[];
extern s8 g_victory_files[];
extern s8 D_009B4114[];
extern s8 D_009B4118[];
extern s8 D_009B411C[];
extern s8 D_009B4120[];

extern s32 free_and_clear(s8 *);
extern s32 fonts_free();
extern s32 font_free();
extern s32 movies_free();
extern s32 njReleaseTexture(s8 *);
extern void victory_free(void);

/* 0x15E550 */
void victory_free(void) {
    njReleaseTexture(D_00360D70);
    movies_free();
    fonts_free();
    font_free();
    free_and_clear(D_009B4108);
    free_and_clear(g_victory_files);
    free_and_clear(D_009B4114);
    free_and_clear(D_009B4118);
    free_and_clear(D_009B411C);
    free_and_clear(D_009B4120);
}
