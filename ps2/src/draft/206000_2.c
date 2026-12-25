/* 0x206000-0x206FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 id[3];
    s8 col[3][9];
} SET_2062F0;

extern SET_2062F0 *D_0039A2A0[];
extern s8 *D_01C09BF8;
extern s8 D_0039A240[];
extern s8 D_0039A248[][3];
extern s8 D_009BEA22[];
extern u16 D_009BF240[][512];
extern u8 D_009E9480;
extern u8 D_01DDE820;

extern s32 func_002062C0(s32);
extern void func_00206190(u16 *, u16 *, s32, s32, s32);
extern void func_002062F0(s32);
extern void func_00206490(void);
extern void func_002064E0(void);

/* 0x2062F0 */
void func_002062F0(s32 n) {
    s8 *id;
    u16 *q2;
    s32 i;
    u16 *r2;
    u16 *r;
    SET_2062F0 *p;
    s32 k;
    s8 *c;
    u16 *q;
    if (func_002062C0(n)) {
        p = D_0039A2A0[n];
        if (p) {
            q = D_009BF240[n];
            r = q + 256;
            for (i = 0; i < 3; i++) {
                if (p->id[i] != 0xFF) {
                    c = p->col[i];
                    func_00206190(q, &q[p->id[i] * 16], c[0], c[0] + 1, c[0] + 2);
                    func_00206190(r, &q[(p->id[i] * 16) + 256], c[0], c[0] + 1, c[0] + 2);
                }
            }
        }
        q2 = D_009BF240[n];
        r2 = q2 + 256;
        id = D_0039A240;
        c = D_0039A248[0];
        for (i = 0; i < 4; i++, id++, c += 3) {
            func_00206190(q2, &q2[(*id) * 16], k = c[0], k + 1, k + 2);
            func_00206190(r2, &q2[((*id) * 16) + 256], c[0], c[0] + 1, c[0] + 2);
        }
    }
}

/* 0x206490 */
void func_00206490(void) {
    s32 temp_a0;

    if (D_01DDE820 == 6) {
        temp_a0 = FIELD(D_01C09BF8, s32, 0x5C);
        if (temp_a0 < 0x30) {
            func_002062F0(temp_a0);
        }
        D_01DDE820 = 0;
    }
}

/* 0x2064E0 */
void func_002064E0(void) {
    if (*(u16 *)(D_009BEA22 + (D_009E9480 * 0xC)) & 0x200) {
        FIELD(D_01C09BF8, s32, 0x30) = (s32)(!(FIELD(D_01C09BF8, s32, 0x30)));
    }
}
