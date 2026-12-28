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

extern F_1A3F30 g_disc_files[];
extern M_1A36F0 D_003669E0[];
extern M_1A36F0 D_00366BE0[];
extern PD_1A3420 pads[];
extern s16 D_009BE8DC;
extern s16 D_009BE8E4;
extern s16 D_009BE97C;
extern s16 D_009BE984;
extern s32 g_network_state;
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
extern u8 sides_in_play;
extern u8 g_active_pad;
extern u8 g_player_side;
extern u8 game_mode;

extern s16 sprintf(s8 *, s8 *, ...);
extern s32 ps2_CreateThread(A2_1A3D10 *);
extern s32 ps2_GetThreadId(void);
extern s32 ps2_CreateSema(A_1A3D10 *);
extern s32 scePrintf(s8 *, ...);
extern s32 func_001159B8(s32, s32, s32, s32 *);
extern s32 func_00115BC0(s32);
extern s32 func_00115C50(s8 *);
extern s32 func_00115FE8(s8 *, s32, s8 *);
extern s32 sceCdRead(s32, s32, void *, M_1A3F30 *);
extern s32 scePadSetActDirect(s32, s32, s8 *);
extern s32 disc_file_read_unpack(s32, u8 *, u32);
extern s32 unpack(u8 *, u8 *);
extern s32 memset(s8 *, s32, s32);
extern s32 netcnf_bind(void);
extern s32 strcmp(s8 *, s8 *);
extern s8 printf(s8 *, ...);
extern u16 pads_pressed(s32, s32, u16);
extern u8 sceCdGetError(void);
extern void ps2_ChangeThreadPriority(s32, s32);
extern void ps2_StartThread(s32, s32);
extern void func_0011B310(void (*)(void), s32);
extern void sceCdSync(s32);
extern void sceCdDiskReady(u32);
extern void vibration_stop(void);
extern void network_modules_unload(void);
extern void power_off_thread(void);
extern void power_off_handler(void);
extern void power_off_setup(void);

/* 0x1A3180 */
void vibration_stop(void) {
    D_009BE8E4 = 0;
    D_009BE8DC = 0;
    memset(D_009BE8CB, 0, 6);
    scePadSetActDirect(0, 0, D_009BE8CB);
    D_009BE984 = 0;
    D_009BE97C = 0;
    memset(D_009BE96B, 0, 6);
    scePadSetActDirect(1, 0, D_009BE96B);
}

/* 0x1A3420 */
u16 pads_pressed(s32 port, s32 kind, u16 mask) {
    u16 r;
    if (game_mode == 14) {
        port = g_active_pad;
    }
    if (g_network_state & 0xFF000000) {
        port = g_active_pad;
    }
    if (port == 3) {
        if (g_network_state) {
            port = g_active_pad;
        } else {
            port = 0;
            if (sides_in_play & 1) {
                port += 1;
            }
            if (sides_in_play & 2) {
                port += 2;
            }
            if (!port) {
                return 0;
            }
            port--;
        }
    } else if (port == 4) {
        if (g_network_state) {
            port = !g_active_pad;
        } else {
            port = 0;
            if (!(sides_in_play & 1)) {
                port += 1;
            }
            if (!(sides_in_play & 2)) {
                port += 2;
            }
            if (!port) {
                return 0;
            }
            port--;
        }
    } else if (port == 5) {
        port = g_player_side;
    }
    if (port == 2) {
        if (kind == 0) {
            r = pads[0].k1 | pads[1].k1;
        } else if (kind == 1) {
            r = pads[0].k0 | pads[1].k0;
        } else if (kind == 2) {
            r = pads[0].k1;
            r |= pads[0].k3 & 0xF0;
            r |= pads[1].k1;
            r |= pads[1].k3 & 0xF0;
        } else {
            r = pads[0].k1;
            r |= pads[0].k3;
            r |= pads[1].k1;
            r |= pads[1].k3;
        }
    } else {
        if (kind == 0) {
            r = pads[port].k1;
        } else if (kind == 1) {
            r = pads[port].k0;
        } else if (kind == 2) {
            r = pads[port].k1;
            r |= pads[port].k3 & 0xF0;
        } else {
            r = pads[port].k1;
            r |= pads[port].k3;
        }
    }
    if (mask) {
        r &= mask;
    }
    return r;
}

/* 0x1A39A0 */
void network_modules_unload(void) {
    s32 i;
    s32 id;
    s32 r;
    scePrintf(D_003DF520);
    i = 0;
    while (D_00366BE0[i].n[0]) {
        id = func_00115C50(D_003669E0[i].n);
        if (id < 0) {
            scePrintf(D_003DF540, ((s8 *)D_003669E0) + (i * 84));
            i++;
        } else if ((func_001159B8(id, 0, 0, &r) < 0) && (id < 0)) {
            scePrintf(D_003DF560, ((s8 *)D_003669E0) + (i * 84));
            i++;
        } else if ((func_00115BC0(id) < 0) && (id < 0)) {
            scePrintf(D_003DF580, ((s8 *)D_003669E0) + (i * 84));
            i++;
        } else {
            scePrintf(D_003DF5A0, ((s8 *)D_003669E0) + (i * 84));
            i++;
        }
    }
    scePrintf(D_003DF5B0);
    for (i = 0; D_00366BE0[i].n[0]; i++) {
        if (D_00366BE0[i].k == 1) {
            if (func_00115FE8(((s8 *)D_00366BE0) + (i * 84), 0, 0) > 0) {
                power_off_setup();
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
    scePrintf(D_003DF5D0);
}

/* 0x1A3D10 */
void power_off_setup(void) {
    A2_1A3D10 t;
    A_1A3D10 s;
    s32 id;
    s.b = 1;
    s.c = 0;
    s.f = 0;
    id = ps2_CreateSema(&s);
    ps2_ChangeThreadPriority(ps2_GetThreadId(), 2);
    t.d = 0x2000;
    t.e = (s32)D_0040D6F0;
    t.b = (s32)power_off_thread;
    t.c = (s32)D_009E97C0;
    t.f = 1;
    ps2_StartThread(ps2_CreateThread(&t), id);
    func_0011B310(power_off_handler, id);
}

/* 0x1A3F30 */
s32 disc_file_read_unpack(s32 id, u8 *d, u32 n) {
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
        if (!strcmp(nm, g_disc_files[w3274].n)) {
            goto found;
        }
    }
    printf(D_003E6880, nm);
    *((s32 *)c) = 1;
    return 0;
found:
    printf(D_003E68A0);
    e = (n + d) - (g_disc_files[(u32)w3274].cnt * 2048);
    do {
        sceCdDiskReady(0);
        while (sceCdRead((u32)(*(w3274 + g_disc_files)).lsn, g_disc_files[w3274].cnt, e, &m) == 0) {
        }
        sceCdSync(0);
    } while (sceCdGetError());
    return unpack(e, d);
}
