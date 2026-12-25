/* 0x342000-0x342FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 p[2];
    s32 a;
    s32 b;
    s32 c;
    s32 d;
} W_342680;
typedef struct {
    s8 p[16];
    W_342680 *w;
} K_342680;
typedef struct {
    u8 up;
    u8 down;
    u8 right;
    u8 left;
} W_342A40;

extern s32 D_01DDE7E8;
extern s32 D_01DDEA60;
extern s32 D_01DDEA64;
extern s32 D_01DDEA68;
extern s32 D_01DDEA78;
extern s32 D_01DE4350;
extern s32 D_01DE4358;
extern s32 D_01DE4360;
extern s32 D_01DE4378;
extern s32 D_01DEDD90;
extern s8 D_003D3F10[];
extern s8 D_00404F08[];
extern s8 D_009BDC9D[];
extern s8 D_009BECB8[];
extern s8 save_gallery[];
extern u16 D_009E9718;
extern u16 scene;
extern u8 D_009BDA08;
extern u8 D_009BDA50;
extern u8 D_009BDAE0;
extern u8 D_009BDB54;
extern u8 D_009BDB56;
extern u8 D_009BDD9C;
extern u8 D_009E9490;
extern u8 D_009E94F8;
extern u8 D_009E9500;
extern u8 D_01DDE818;
extern u8 D_01DDE820;
extern u8 D_01DE4308;
extern u8 game_mode;
extern u8 sides_in_play;

extern K_342680 *func_00155B50(void (*)(void), s8 *, s32, s32, s32);
extern s32 func_0020A360(u16 *);
extern s32 func_003429B0(u16 *, u16 *);
extern s32 func_00342D30(void);
extern s32 func_00342E50(void);
extern s32 func_00342E90(void);
extern s32 func_00342EB0(void);
extern s32 func_00342EE0(s32);
extern s32 func_00342F70(s32);
extern s32 rand(void);
extern u8 func_00342A40(W_342A40 *, u8, u16);
extern u8 func_00342AF0(u8, u8, u16);
extern u8 func_00342B80(u8, u8, u16);
extern u8 func_00342C10(u8, u8, u16);
extern u8 func_00342CA0(u8, u8, u16);
extern u8 func_00342E60(void);
extern void func_0014E3F0(s32, s32);
extern void func_00155A10(void);
extern void func_00156280(void (*)(void), s32, s32, s32, s32);
extern void func_0017B040(void);
extern void func_0017B290(void);
extern void func_0017B890(void);
extern void func_001A4B00(void);
extern void func_00301AE0(s32, s32);
extern void func_00301FD0(void);
extern void func_003291D0(void);
extern void func_00329420(void);
extern void func_0032C7D0(void);
extern void func_0032FCD0(void);
extern void func_00331180(void);
extern void func_0033F2C0(void);
extern void func_003424C0(void);
extern void func_00342680(void);
extern void func_00342770(void);
extern void func_00342800(s32, s32);
extern void func_00342D00(void);
extern void task_set(void (*)(void));

/* 0x3424C0 */
void func_003424C0(void) {
    s32 n = D_01DDEA68 + D_01DDEA64 * 9;
    D_009BDB54 = (s32)(21.0 * rand() / 2147483648.0);
    D_009BDD9C = (s32)(21.0 * rand() / 2147483648.0);
    sides_in_play = 3;
    switch (n) {
    case 0:
        D_009BDA08 = 10;
        task_set(func_00329420);
        break;
    case 1:
        D_009BDA08 = 11;
        task_set(func_003291D0);
        break;
    case 2:
        D_009BDA08 = 12;
        task_set(func_0017B290);
        break;
    case 3:
        task_set(func_0017B040);
        D_009BDA08 = 13;
        break;
    default:
        n -= 4;
        if (n == 11) {
            n = 13;
        }
        D_009BDB54 = n;
        D_009BDD9C = n;
        D_009BDA08 = 14;
        scene = 1;
        task_set(func_0017B890);
        break;
    }
    D_009BDB56 = 1;
    func_00301FD0();
}

/* 0x342680 */
void func_00342680(void) {
    W_342680 *w;
    func_001A4B00();
    func_0032C7D0();
    func_00301AE0(0, 6);
    func_00301AE0(2, 12);
    func_00156280(func_0033F2C0, 0, 0, 0, 0);
    func_00155A10();
    D_01DDE7E8 = 0xFF;
    D_01DDEA60 = 1;
    D_01DDE820 = 17;
    w = func_00155B50(func_00331180, D_00404F08, 0, 0x34, 0)->w;
    w->a = D_01DDEA78;
    w->c = 90;
    w->b = 1;
    w->c = 0;
    w->d = 0;
    D_01DDE818 = 0;
    func_0032FCD0();
    D_009BDAE0 |= 2;
}

/* 0x342770 */
void func_00342770(void) {
    s8 temp_a1;
    u8 *temp_a1_2;

    if (game_mode == 6) {
        temp_a1 = *(u8 *)(D_009BDC9D + ((D_009BDA50 ^ 1) * 0x248));
        if (temp_a1 < 0x28) {
            temp_a1_2 = (unsigned char *)(save_gallery + temp_a1);
            if (*temp_a1_2 != 0xFF) {
                *temp_a1_2 = 0xFF;
                D_009E9718 |= 0x4000;
            }
        }
    }
}

/* 0x342800 */
void func_00342800(s32 arg0, s32 arg1) {
    s32 var_t1;
    s32 var_t0;
    s8 *var_a3;
    u8 *temp_a1;
    u8 temp_v1;

    var_t0 = -1;
    var_t1 = 0;
    var_a3 = D_003D3F10;
loop_1:
    if (arg0 == FIELD(var_a3, u8, 0)) {
        temp_v1 = FIELD(var_a3, u8, 1);
        if (temp_v1 == 0xFF) {
            var_t0 = var_t1;
        } else if (arg1 == temp_v1) {
            var_t0 = var_t1;
        } else {
            goto block_6;
        }
    } else {
    block_6:
        var_t1 += 1;
        var_a3 += 2;
        if (var_t1 >= 0x22) {

        } else {
            goto loop_1;
        }
    }
    if (var_t0 >= 0) {
        temp_a1 = D_009BECB8 + var_t0;
        if (*temp_a1 != 0xFF) {
            *temp_a1 = 0xFF;
            D_009E9718 |= 0x8000;
        }
    }
}

/* 0x3429B0 */
s32 func_003429B0(u16 *a, u16 *b) {
    if (func_0020A360(a) != func_0020A360(b)) {
        return 1;
    }
    while (*a != 0xFFFF) {
        if (*a++ != *b++) {
            return 1;
        }
    }
    return 0;
}

/* 0x342A40 */
u8 func_00342A40(W_342A40 *w, u8 i, u16 k) {
    u8 old = i;
    if (k & 0x10) {
        i = w[i].up;
    } else if (k & 0x40) {
        i = w[i].down;
    }
    if (k & 0x20) {
        i = w[i].right;
    } else if (k & 0x80) {
        i = w[i].left;
    }
    if (i != old) {
        func_0014E3F0(0x125, 0);
    }
    return i;
}

/* 0x342AF0 */
u8 func_00342AF0(u8 n, u8 i, u16 k) {
    u8 old = i;
    if (k & 0x10) {
        i = i == 0 ? n - 1 : i - 1;
    } else if (k & 0x40) {
        i = i == n - 1 ? 0 : i + 1;
    }
    if (i != old) {
        func_0014E3F0(0x125, 0);
    }
    return i;
}

/* 0x342B80 */
u8 func_00342B80(u8 n, u8 i, u16 k) {
    u8 old = i;
    if (k & 0x80) {
        i = i == 0 ? n - 1 : i - 1;
    } else if (k & 0x20) {
        i = i == n - 1 ? 0 : i + 1;
    }
    if (i != old) {
        func_0014E3F0(0x125, 0);
    }
    return i;
}

/* 0x342C10 */
u8 func_00342C10(u8 n, u8 i, u16 k) {
    u8 old = i;
    if (k & 0x80) {
        i = i == 0 ? 0 : i - 1;
    } else if (k & 0x20) {
        i = i == n - 1 ? n - 1 : i + 1;
    }
    if (i != old) {
        func_0014E3F0(0x125, 0);
    }
    return i;
}

/* 0x342CA0 */
u8 func_00342CA0(u8 n, u8 i, u16 k) {
    if (k & 0x80) {
        i = i == 0 ? 0 : i - 1;
    } else if (k & 0x20) {
        i = i == n - 1 ? n - 1 : i + 1;
    }
    return i;
}

/* 0x342D00 */
void func_00342D00(void) {
    D_01DE4360 = 0;
    D_01DE4358 = 0x10E;
    D_01DE4350 = D_01DE4378;
}

/* 0x342D30 */
s32 func_00342D30(void) {
    s32 to;
    if (D_01DE4360 < 0x1F) {
        to = D_01DE4360 * 6 + 0x10E;
    } else {
        to = 0x1C2 - (D_01DE4360 - 0x1E) * 6;
    }
    if (D_01DE4350 != D_01DE4378) {
        if (to < D_01DE4358 + 6 && to > D_01DE4358 - 6) {
            D_01DE4360 = D_01DE4360 == 0x3B ? 0 : D_01DE4360 + 1;
            if (D_01DE4360 < 0x1F) {
                to = D_01DE4360 * 6 + 0x10E;
            } else {
                to = 0x1C2 - (D_01DE4360 - 0x1E) * 6;
            }
        }
        D_01DE4350 = D_01DE4378;
    }
    if (to > D_01DE4358) {
        D_01DE4358++;
    } else if (to < D_01DE4358) {
        D_01DE4358--;
    }
    return D_01DE4358;
}

/* 0x342E50 */
s32 func_00342E50(void) {
    return D_01DEDD90;
}

/* 0x342E60 */
u8 func_00342E60(void) {
    if (D_01DEDD90 == 0) {
        return 1U;
    }
    return D_01DE4308;
}

/* 0x342E90 */
s32 func_00342E90(void) {
    return D_01DEDD90 == 0;
}

/* 0x342EB0 */
s32 func_00342EB0(void) {
    if (D_01DEDD90 == 0) {
        return 0;
    }
    return D_01DEDD90 != 5;
}

/* 0x342EE0 */
s32 func_00342EE0(s32 a) {
    s32 v;
    if (D_01DEDD90 != 4) {
        return 0;
    }
    v = (D_009E94F8 - D_009E9500) / 5;
    if (v > 9) {
        v = 9;
    } else if (v < -9) {
        v = -9;
    }
    return a == D_009E9490 ? v : -v;
}

/* 0x342F70 */
s32 func_00342F70(s32 a) {
    if (D_01DEDD90 != 4) {
        return 3;
    }
    switch (func_00342EE0(a)) {
    case 7:
    case 8:
        return 2;
    case 9:
        return 1;
    case -8:
    case -9:
        return 4;
    }
    return 3;
}
