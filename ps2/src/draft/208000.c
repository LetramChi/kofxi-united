/* 0x208000-0x208FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 p[0x110];
    s32 a;
    void (*f)(void);
} E_208100;

extern E_208100 D_01DA4DF0[];
extern s32 D_01DA29E0;
extern s8 *D_01C09BF8;
extern s8 D_009BEA26[];
extern u8 D_009E9480;

extern s32 func_00208220(void);
extern u8 func_00208BD0(u8, u8, u16);
extern u8 func_00208C60(u8, u8, u16);
extern void func_0014E3F0(s32, s32);
extern void func_002041D0(s32);
extern void func_00207F10(void);
extern void func_00208100(void);
extern void func_00208150(void);
extern void func_00208190(void);
extern void func_002081D0(void);

/* 0x208100 */
void func_00208100(void) {
    E_208100 *e = &D_01DA4DF0[D_01DA29E0++];
    e->a = 0;
    e->f = func_00207F10;
}

/* 0x208150 */
void func_00208150(void) {
    FIELD(D_01C09BF8, s32, 0x14) = 0;
    if (FIELD(D_01C09BF8, s32, 0x18) == 0) {
        FIELD(D_01C09BF8, s8, 0x4F1) = 1;
    }
    FIELD(D_01C09BF8, s8, 0x4F6) = 6;
}

/* 0x208190 */
void func_00208190(void) {
    func_002041D0(1);
    if (FIELD(D_01C09BF8, s32, 0x18) != 0) {
        FIELD(D_01C09BF8, s8, 0x4F1) = 0;
    }
}

/* 0x2081D0 */
void func_002081D0(void) {
    FIELD(D_01C09BF8, s32, 0x1C) = 0;
    FIELD(D_01C09BF8, s32, 0x18) = 0;
    FIELD(D_01C09BF8, s8, 0x4F7) = 9;
    if (FIELD(D_01C09BF8, s32, 0x14) == 0) {
        FIELD(D_01C09BF8, s8, 0x4F1) = 1;
    }
}

/* 0x208220 */
s32 func_00208220(void) {
    u16 temp_v1;

    temp_v1 = *(u16 *)(D_009BEA26 + (D_009E9480 * 0xC));
    if (temp_v1 & 0x10) {
        return 0;
    }
    if (temp_v1 & 0x40) {
        return 1;
    }
    if (temp_v1 & 0x80) {
        return 2;
    }
    if (!(temp_v1 & 0x20)) {
        return -1;
    }
    return 3;
}

/* 0x208BD0 */
u8 func_00208BD0(u8 n, u8 i, u16 k) {
    u8 old = i;
    if (k & 0x10) {
        if (i != 0) {
            i--;
        }
    } else if (k & 0x40) {
        if (i != n - 1) {
            i++;
        }
    }
    if (i != old) {
        func_0014E3F0(0x125, 0);
    }
    return i;
}

/* 0x208C60 */
u8 func_00208C60(u8 n, u8 i, u16 k) {
    u8 old = i;
    if (k & 0x80) {
        if (i != 0) {
            i--;
        }
    } else if (k & 0x20) {
        if (i != n - 1) {
            i++;
        }
    }
    if (i != old) {
        func_0014E3F0(0x125, 0);
    }
    return i;
}
