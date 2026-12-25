/* 0x1A4000-0x1A4FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 *name;
    s32 p;
    s32 a;
    s32 q;
    s32 b;
    s32 r;
    s32 c;
    s32 s;
} F_1A4270;

extern F_1A4270 D_00366DE0[];
extern s32 D_009EB7E8;
extern s8 D_003E6860[];
extern s8 D_003E68B8[];
extern s8 D_003E68C8[];
extern s8 D_003E68D8[];
extern s8 D_003E68F0[];
extern s8 D_003E6910[];
extern s8 D_003E6930[];
extern s8 D_003E6960[];
extern s8 D_003E6980[];
extern s8 D_003E6990[];
extern s8 D_009EB8A0[];
extern s8 D_009EB900[];
extern s8 D_009ED840[];
extern void *D_009EB7D8;
extern void *D_009EB8F0;

extern s32 func_0011B970(s32);
extern s32 func_0011C658();
extern s32 func_0011C7A8();
extern s32 func_00154310(s8 *);
extern s32 func_001A3F30(s8 *, s32, s32);
extern s32 func_001A4270(s8 *, s32 *, s32 *, s32 *);
extern s32 func_001A5870(s32, s8 *);
extern s32 memset(s8 *, s32, s32);
extern s32 sprintf(s8 *, s8 *, ...);
extern s32 strcmp(s8 *, s8 *);
extern void *func_001A49D0();
extern void func_001A3DB0(s8 *, void *);
extern void func_001A4330(void);
extern void func_001A4740(s32);
extern void func_001A47C0(s32);
extern void func_001A4810(s32);
extern void func_001A48C0(s32);
extern void func_001A4910(void);
extern void func_001A4B00(void);

/* 0x1A4270 */
s32 func_001A4270(s8 *n, s32 *a, s32 *b, s32 *c) {
    s8 s[256];
    s32 i;
    F_1A4270 *f;
    sprintf(s, D_003E6860, n);
    for (i = 0, f = D_00366DE0; i < 0x398; i++, f++) {
        if (strcmp(s, f->name) == 0) {
            *a = f->a;
            *b = f->b;
            *c = f->c;
            return i;
        }
    }
    *a = 0;
    *b = 0;
    *c = 0;
    return -1;
}

/* 0x1A4330 */
void func_001A4330(void) {
    do {
    loop_1:
        if (func_0011C7A8() == 0) {
            goto loop_1;
        }
        func_0011B970(0);
    } while (func_0011C658() != 1);
}

/* 0x1A4740 */
void func_001A4740(s32 n) {
    s8 b[0x100];
    if (n == 1000) {
        sprintf(b, D_003E68B8);
    } else if (n == 1001) {
        sprintf(b, D_003E68C8);
    } else {
        sprintf(b, D_003E68D8, n);
    }
    func_001A3DB0(b, D_009EB7D8);
}

/* 0x1A47C0 */
void func_001A47C0(s32 n) {
    s8 b[0x40];
    if (n >= 16) {
        n = 16;
    }
    sprintf(b, D_003E68F0, n);
    func_001A3DB0(b, D_009EB7D8);
}

/* 0x1A4810 */
void func_001A4810(s32 n) {
    s8 b[0x40];
    if (n > 0x320) {
        n = 0x320;
    }
    if (n == 0) {
        sprintf(b, D_003E6910, 3);
    } else if (n <= 0x264) {
        sprintf(b, D_003E6910, n);
    } else {
        sprintf(b, D_003E6930, n);
    }
    func_001A3DB0(b, D_009EB7D8);
}

/* 0x1A48C0 */
void func_001A48C0(s32 n) {
    s8 b[0x20];
    sprintf(b, D_003E6960, n / 32, n);
    func_001A3DB0(b, D_009EB7D8);
}

/* 0x1A4910 */
void func_001A4910(void) {
    func_001A3F30(D_003E6980, D_009EB7E8, 0x300000);
    func_00154310(D_003E6990);
}

/* 0x1A4B00 */
void func_001A4B00(void) {
    void *temp_v0;

    memset(D_009EB900, 0, 0x1F40);
    memset(D_009EB8A0, 0, 0x50);
    temp_v0 = func_001A49D0();
    D_009EB8F0 = temp_v0;
    FIELD(temp_v0, s32, 0) = 0;
    FIELD(temp_v0, s32, 4) = 0;
    FIELD(temp_v0, s8 *, 8) = D_009ED840;
    FIELD(temp_v0, s32, 0xC) = 1;
    FIELD(temp_v0, s32, 0x10) = 0x01200000;
    func_001A5870(1, D_009ED840);
}
