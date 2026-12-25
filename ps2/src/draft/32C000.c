/* 0x32C000-0x32CFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 k0;
    s8 name[0x20];
    s32 *p24;
    s32 *p28;
    u8 b2C;
    s32 k30;
    s32 k34;
    u16 h38;
    s32 k3C;
    s32 k40;
    s32 k44;
    s8 k48;
} F_32C930;
typedef struct {
    s8 a[16];
    F_32C930 *w;
} K_32C930;
typedef struct {
    u8 a;
    u8 b;
    u8 c;
    u8 d;
} M_1A3DB0;

extern s32 D_00411D10;
extern s32 D_009BB840;
extern s32 D_009BB848;
extern s32 D_009BB850;
extern s32 D_009BBBF0;
extern s32 D_009BBBF8;
extern s32 D_009BBC00;
extern s32 D_009BD4D8;
extern s32 D_009BD4E0;
extern s32 D_01DCF380;
extern s32 D_01DCF384;
extern s32 D_01DCF388;
extern s32 D_01DCF38C;
extern s32 D_01DCF390;
extern s32 D_01DCF394;
extern s8 D_00404590[];
extern s8 D_004045B0[];
extern s8 D_004045D0[];
extern s8 D_00415D28;
extern u32 D_009BD3A0;

extern s32 func_0011B970(s32);
extern s32 func_0011C188(s32);
extern s32 func_0011C3A8(s32, s32, s32, M_1A3DB0 *);
extern s32 func_0011C658(void);
extern s32 func_0018D430();
extern s32 func_0018D5A0(s32);
extern s32 func_0018F460();
extern s32 func_001A3F30(s32, s32, s32);
extern s32 func_001A4270(s8 *, s32 *, s32 *, s32 *);
extern s32 func_001A44B0(s32, s32, s32, s8 *);
extern s32 func_001A4C80(s32);
extern s32 func_0032CF10(s32, s32);
extern s32 func_0032D1E0();
extern s32 printf(s8 *, ...);
extern s32 syMalloc(s32);
extern void func_00155CA0(K_32C930 *);
extern void func_00155DA0(void (*)(K_32C930 *), K_32C930 *);
extern void func_001A4F20(s32, s32);
extern void func_0032C790(void);
extern void func_0032C7D0(void);
extern void func_0032C930(K_32C930 *);
extern void func_0032CBA0(K_32C930 *);
extern void func_0032CC50(K_32C930 *);
extern void func_0032CDD0(K_32C930 *);
extern void syFree(s32);

/* 0x32C790 */
void func_0032C790(void) {
    D_01DCF380 = 0;
    D_01DCF384 = 0;
    D_01DCF388 = 0;
    D_01DCF38C = 0;
    D_01DCF390 = 0;
    D_01DCF394 = 0;
}

/* 0x32C7D0 */
void func_0032C7D0(void) {
    D_01DCF380 = 0;
    D_01DCF384 = 0;
    D_01DCF388 = 0;
    D_01DCF38C = 0;
    D_01DCF390 = 0;
    D_01DCF394 = 0;
    D_009BB840 = 0;
    D_009BB850 = 0;
    D_009BB848 = 0;
    D_009BBBF8 = 0;
    D_009BBBF0 = 0;
    D_009BBC00 = 0;
    D_00411D10 = 0;
    func_0018D430();
    D_009BD4D8 = 0;
    D_009BD4E0 = 0;
    D_00415D28 = 0;
    func_0032D1E0();
    func_0018F460();
    func_0018D5A0(0);
    func_0018D5A0(1);
    func_0018D5A0(2);
}

/* 0x32C930 */
void func_0032C930(K_32C930 *t) {
    F_32C930 *w = t->w;
    s32 a, b, c;
    M_1A3DB0 m;
    w->h38++;
    if (func_0011B970(1) == 0) {
        if (func_0011C658()) {
            printf(D_00404590, w->name);
            func_001A4270(w->name, &a, &b, &c);
            m.c = 0;
            m.a = 30;
            m.b = 1;
            while (func_0011C3A8(a, c, *w->p24, &m) == 0)
                ;
        } else {
            if (w->p28) {
                *w->p28 = w->k30;
            }
            func_00155CA0(t);
            if (D_009BD3A0) {
                D_009BD3A0--;
            }
            printf(D_004045B0, w->name, w->h38);
        }
    }
}

/* 0x32CBA0 */
void func_0032CBA0(K_32C930 *t) {
    F_32C930 *w = t->w;
    s32 r;
    w->h38++;
    r = func_001A44B0(w->k40, w->k44, 0x40000, &w->k48);
    if (r < 0) {
        r = -r;
        w->k40 += 0x40000;
        w->k44 += r;
    } else {
        if (w->p28) {
            *w->p28 = w->k30;
        }
        printf(D_004045D0, w->name, w->h38);
        syFree(w->k3C);
        func_00155CA0(t);
    }
}

/* 0x32CDD0 */
void func_0032CDD0(K_32C930 *t) {
    F_32C930 *w;
    s32 a, b, c;
    M_1A3DB0 m;
    if (D_009BD3A0) {
        return;
    }
    if (func_0011C188(1) == 6) {
        return;
    }
    w = t->w;
    if (func_001A4270(w->name, &a, &b, &c) < 0) {
        *(s32 *)1 = 1;
    }
    w->k30 = c;
    w->k34 = 0;
    switch (w->b2C) {
    case 0:
        if (*w->p24) {
            syFree(*w->p24);
            *w->p24 = 0;
        }
        if ((w->k3C = func_001A4C80(0x180000)) == 0) {
            return;
        }
        break;
    case 1:
        if ((w->k3C = func_001A4C80(0x180000)) == 0) {
            return;
        }
        break;
    }
    D_009BD3A0++;
    m.c = 0;
    m.a = 30;
    m.b = 1;
    w->h38 = 0;
    while (func_0011C3A8(a, c, w->k3C, &m) == 0)
        ;
    func_00155DA0(func_0032CC50, t);
}

/* 0x32CF10 */
s32 func_0032CF10(s32 a, s32 n) {
    s32 at = syMalloc(n);
    if (at == 0) {
        *(s32 *)1 = 1;
    }
    func_001A4F20(at, func_001A3F30(a, at, n));
    return at;
}
