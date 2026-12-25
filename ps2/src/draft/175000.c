/* 0x175000-0x175FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern u16 scene;
extern u8 D_0092F360;
extern u8 D_009BDAE0;

extern void func_001755E0(u8 *, void *);
extern void func_001756A0(void *);
extern void func_001756B0(void *);

/* 0x1755E0 */
void func_001755E0(u8 *a, void *b) {
    if (D_009BDAE0 & 1) {
        return;
    }
    if (scene & 0xFF00) {
        if (a[0] == 0) {
            if (a[1] == 0) {
                func_001756A0(b);
            } else {
                func_001756B0(b);
            }
        }
    } else if (scene == 8 && D_0092F360 != 1) {
        if (a[0] == 0) {
            if (a[1] == 0) {
                func_001756A0(b);
            } else {
                func_001756B0(b);
            }
        }
    }
}
