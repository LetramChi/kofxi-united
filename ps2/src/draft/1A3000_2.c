/* 0x1A3000-0x1A3FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u16 k0;
    u16 k1;
    u16 k2;
    u16 k3;
    u16 k4;
    u16 k5;
} PD_1A3420;
typedef struct {
    s8 n[0x50];
    s32 k;
} M_1A36F0;
typedef struct {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    s32 f;
    s32 g;
    s32 h;
} A_1A3D10;
typedef struct {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    s32 f;
    s32 g[6];
} A2_1A3D10;
typedef struct {
    s8 *n;
    s32 b;
    s32 lsn;
    s8 q[12];
    s32 cnt;
    u32 c;
} F_1A3F30;
typedef struct {
    u8 a;
    s8 b;
    u8 c;
    s8 d;
} M_1A3F30;

extern F_1A3F30 D_00366DE0[];
extern M_1A36F0 D_003669E0[];
extern M_1A36F0 D_00366BE0[];
extern PD_1A3420 D_009BEA20[];
extern s16 D_009BE8DC;
extern s16 D_009BE8E4;
extern s16 D_009BE97C;
extern s16 D_009BE984;
extern s32 D_009E9478;
extern s8 D_003DF480[];
extern s8 D_003DF4E0[];
extern s8 D_003DF520[];
extern s8 D_003DF540[];
extern s8 D_003DF560[];
extern s8 D_003DF580[];
extern s8 D_003DF5A0[];
extern s8 D_003DF5B0[];
extern s8 D_003DF5D0[];
extern s8 D_003E6860[];
extern s8 D_003E6880[];
extern s8 D_003E68A0[];
extern s8 D_0040D6F0[];
extern s8 D_009BE8CB[];
extern s8 D_009BE96B[];
extern s8 D_009E97C0[];
extern u8 D_003E6870[];
extern u8 D_009BDB10;
extern u8 D_009E9480;
extern u8 D_009E9720;
extern u8 D_009E9780;

extern s16 sprintf(s8 *, s8 *, ...);
extern s32 func_0010CA60(A2_1A3D10 *);
extern s32 func_0010CB50(void);
extern s32 func_0010CC60(A_1A3D10 *);
extern s32 func_0010F948(s8 *, ...);
extern s32 func_001159B8(s32, s32, s32, s32 *);
extern s32 func_00115BC0(s32);
extern s32 func_00115C50(s8 *);
extern s32 func_00115FE8(s8 *, s32, s8 *);
extern s32 func_0011C3A8(s32, s32, void *, M_1A3F30 *);
extern s32 func_0011DA08(s32, s32, s8 *);
extern s32 func_001A3F30(s32, u8 *, u32);
extern s32 func_001A43F0(u8 *, u8 *);
extern s32 memset(s8 *, s32, s32);
extern s32 netcnf_bind(void);
extern s32 strcmp(s8 *, s8 *);
extern s8 printf(s8 *, ...);
extern u16 func_001A3420(s32, s32, u16);
extern u8 func_0011C658(void);
extern void func_0010CAF0(s32, s32);
extern void func_0010DDA0(s32, s32);
extern void func_0011B310(void (*)(void), s32);
extern void func_0011B970(s32);
extern void func_0011C188(u32);
extern void func_001A3180(void);
extern void func_001A39A0(void);
extern void func_001A3C40(void);
extern void func_001A3D00(void);
extern void func_001A3D10(void);

/* 0x1A3180 */
void func_001A3180(void) {
    D_009BE8E4 = 0;
    D_009BE8DC = 0;
    memset(D_009BE8CB, 0, 6);
    func_0011DA08(0, 0, D_009BE8CB);
    D_009BE984 = 0;
    D_009BE97C = 0;
    memset(D_009BE96B, 0, 6);
    func_0011DA08(1, 0, D_009BE96B);
}

/* 0x1A3420 */
u16 func_001A3420(s32 port, s32 kind, u16 mask) {
    u16 r;
    if (D_009E9780 == 14) {
        port = D_009E9480;
    }
    if (D_009E9478 & 0xFF000000) {
        port = D_009E9480;
    }
    if (port == 3) {
        if (D_009E9478) {
            port = D_009E9480;
        } else {
            port = 0;
            if (D_009BDB10 & 1) {
                port += 1;
            }
            if (D_009BDB10 & 2) {
                port += 2;
            }
            if (!port) {
                return 0;
            }
            port--;
        }
    } else if (port == 4) {
        if (D_009E9478) {
            port = !D_009E9480;
        } else {
            port = 0;
            if (!(D_009BDB10 & 1)) {
                port += 1;
            }
            if (!(D_009BDB10 & 2)) {
                port += 2;
            }
            if (!port) {
                return 0;
            }
            port--;
        }
    } else if (port == 5) {
        port = D_009E9720;
    }
    if (port == 2) {
        if (kind == 0) {
            r = D_009BEA20[0].k1 | D_009BEA20[1].k1;
        } else if (kind == 1) {
            r = D_009BEA20[0].k0 | D_009BEA20[1].k0;
        } else if (kind == 2) {
            r = D_009BEA20[0].k1;
            r |= D_009BEA20[0].k3 & 0xF0;
            r |= D_009BEA20[1].k1;
            r |= D_009BEA20[1].k3 & 0xF0;
        } else {
            r = D_009BEA20[0].k1;
            r |= D_009BEA20[0].k3;
            r |= D_009BEA20[1].k1;
            r |= D_009BEA20[1].k3;
        }
    } else {
        if (kind == 0) {
            r = D_009BEA20[port].k1;
        } else if (kind == 1) {
            r = D_009BEA20[port].k0;
        } else if (kind == 2) {
            r = D_009BEA20[port].k1;
            r |= D_009BEA20[port].k3 & 0xF0;
        } else {
            r = D_009BEA20[port].k1;
            r |= D_009BEA20[port].k3;
        }
    }
    if (mask) {
        r &= mask;
    }
    return r;
}

/* 0x1A39A0 */
void func_001A39A0(void) {
    s32 i;
    s32 id;
    s32 r;
    func_0010F948(D_003DF520);
    i = 0;
    while (D_00366BE0[i].n[0]) {
        id = func_00115C50(D_003669E0[i].n);
        if (id < 0) {
            func_0010F948(D_003DF540, ((s8 *)D_003669E0) + (i * 84));
            i++;
        } else if ((func_001159B8(id, 0, 0, &r) < 0) && (id < 0)) {
            func_0010F948(D_003DF560, ((s8 *)D_003669E0) + (i * 84));
            i++;
        } else if ((func_00115BC0(id) < 0) && (id < 0)) {
            func_0010F948(D_003DF580, ((s8 *)D_003669E0) + (i * 84));
            i++;
        } else {
            func_0010F948(D_003DF5A0, ((s8 *)D_003669E0) + (i * 84));
            i++;
        }
    }
    func_0010F948(D_003DF5B0);
    for (i = 0; D_00366BE0[i].n[0]; i++) {
        if (D_00366BE0[i].k == 1) {
            if (func_00115FE8(((s8 *)D_00366BE0) + (i * 84), 0, 0) > 0) {
                func_001A3D10();
            }
        } else if (D_00366BE0[i].k == 2) {
            while (func_00115FE8(((s8 *)D_00366BE0) + (i * 84), 0x5A, D_003DF480) < 0)
                ;
        } else if (D_00366BE0[i].k == 3) {
            while (func_00115FE8(((s8 *)D_00366BE0) + (i * 84), 0x16, D_003DF4E0) < 0)
                ;
        } else {
            while (func_00115FE8(((s8 *)D_00366BE0) + (i * 84), 0, 0) < 0)
                ;
        }
    }
    while (netcnf_bind() < 0)
        ;
    func_0010F948(D_003DF5D0);
}

/* 0x1A3D10 */
void func_001A3D10(void) {
    A2_1A3D10 t;
    A_1A3D10 s;
    s32 id;
    s.b = 1;
    s.c = 0;
    s.f = 0;
    id = func_0010CC60(&s);
    func_0010CAF0(func_0010CB50(), 2);
    t.d = 0x2000;
    t.e = (s32)D_0040D6F0;
    t.b = (s32)func_001A3C40;
    t.c = (s32)D_009E97C0;
    t.f = 1;
    func_0010DDA0(func_0010CA60(&t), id);
    func_0011B310(func_001A3D00, id);
}

/* 0x1A3F30 */
s32 func_001A3F30(s32 id, u8 *d, u32 n) {
    u8 *e;
    s8 nm[0x10C];
    s8 c;
    M_1A3F30 m;
    s8 *p;
    s32 w3274;
    sprintf(nm, D_003E6860, id);
    {
        u32 t;
        for (p = nm; !(t = *p); ++p) {
            c = t;
            if (c == '/') {
                *p = 0x5C;
            }
        }
    }
    printf(D_003E6870, nm);
    for (m.a = 0x1E, (c = 1, (m.c = 0, (m.b = 1, w3274 = 0))); w3274 < 920; w3274 = c + w3274) {
        if (!strcmp(nm, D_00366DE0[w3274].n)) {
            goto found;
        }
    }
    printf(D_003E6880, nm);
    *((s32 *)c) = 1;
    return 0;
found:
    printf(D_003E68A0);
    e = (n + d) - (D_00366DE0[(u32)w3274].cnt * 2048);
    do {
        func_0011C188(0);
        while (func_0011C3A8((u32)(*(w3274 + D_00366DE0)).lsn, D_00366DE0[w3274].cnt, e, &m) == 0) {
        }
        func_0011B970(0);
    } while (func_0011C658());
    return func_001A43F0(e, d);
}
