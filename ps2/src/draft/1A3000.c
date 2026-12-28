/* 0x1A3000-0x1A3FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 a[2];
    u16 x;
    s8 b[8];
    u16 y;
    s8 c[6];
    u16 z;
    s8 d[0x8A];
} R_1A3130;
typedef struct {
    s8 p[18];
    s16 b;
    s16 c;
    s8 q[6];
    s16 e;
    s8 r[0x82];
} R_1A3240;
typedef struct {
    u8 on;
    s8 p[8];
} Q_1A3240;
typedef struct {
    s8 p[10];
    u8 k;
    s8 q[0x23D];
} T_1A3240;
typedef struct {
    s8 n[0x50];
    s32 k;
} M_1A36F0;
typedef struct {
    s8 *n;
    s32 b;
    s64 lsn;
    s64 q;
    s64 cnt;
} F_1A3DB0;
typedef struct {
    u8 a;
    u8 b;
    u8 c;
    u8 d;
} M_1A3DB0;

extern F_1A3DB0 g_disc_files[];
extern M_1A36F0 iop_module_table[];
extern Q_1A3240 D_009CB258[];
extern R_1A3130 D_009BE8D0[];
extern R_1A3240 D_009BE8C0[];
extern T_1A3240 teams[];
extern s16 D_00366408[];
extern s16 D_00366418[];
extern s16 D_00366428[];
extern s32 D_009BEA38;
extern s32 D_009BEA3C;
extern s32 g_network_state;
extern s32 D_009E97B0;
extern s8 D_003DF440[];
extern s8 D_003DF460[];
extern s8 D_003DF480[];
extern s8 D_003DF4E0[];
extern s8 D_003DF500[];
extern s8 D_003DF518[];
extern s8 D_003DF5F0[];
extern s8 D_003DF610[];
extern s8 D_003E6860[];
extern s8 D_003E6870[];
extern s8 D_003E6880[];
extern s8 D_003E68A0[];
extern s8 D_009BE8E0[];
extern s8 D_009BE8E4[];
extern s8 g_active_pad;
extern u16 scene;
extern u8 g_practice_control;
extern u8 g_network_side;
extern u8 g_practice_side;
extern u8 game_mode;

extern s32 ps2_iSignalSema();
extern s32 func_0010FEC8(void);
extern s32 sceDevctl(s8 *, s32, s32, s32, s32, s32);
extern s32 func_00115FE8(s8 *, s32, void *);
extern s32 func_001164C8(void);
extern s32 func_00116518(s8 *);
extern s32 sceCdRead(s32, s32, void *, M_1A3DB0 *);
extern s32 sceCdGetError(void);
extern s32 sceCdTrayReq(s32 *);
extern s32 pad_missing(void);
extern s32 disc_file_read(s8 *, u8 *);
extern s32 netcnf_bind(void);
extern s32 printf(s8 *, ...);
extern s32 sprintf(s8 *, s8 *, ...);
extern s32 strcmp(s8 *, s8 *);
extern void ps2_WaitSema(s32);
extern void scePrintf(s8 *, ...);
extern void func_001103A8(s32);
extern void func_00111F08(void);
extern void func_00115098(void);
extern void func_00115778(void);
extern void sceCdSync(s32);
extern void func_0011BC88(s32);
extern void sceCdDiskReady(s32);
extern void func_0011C918(s32);
extern void sound_main_frame(void);
extern void vibration_start(s32, s32);
extern void pad_state_clear(u8);
extern void vibration_of_hit(s16, s8);
extern void power_off_thread(s32);
extern void power_off_handler(void);
extern void power_off_setup(void);
extern void func_0021EDA0(void);
extern void func_002ECCB0(void);
extern void iop_load_modules(void);

/* 0x1A30F0 */
void vibration_start(s32 arg0, s32 arg1) {
    s32 temp_a3;

    temp_a3 = (arg0 & 0xFF) * 0xA0;
    *(s32 *)(D_009BE8E0 + temp_a3) = 1;
    *(s16 *)(D_009BE8E4 + temp_a3) = arg1 & 0xFF;
}

/* 0x1A3130 */
void pad_state_clear(u8 i) {
    D_009BE8D0[i].y = D_009BE8D0[i].z = D_009BE8D0[i].x = 0;
}

/* 0x1A3210 */
s32 pad_missing(void) {
    if (D_009BEA38 == 0) {
        return 1;
    }
    return D_009BEA3C == 0;
}

/* 0x1A3240 */
void vibration_of_hit(s16 lv, s8 p) {
    R_1A3240 *r;
    if (lv >= 0) {
        switch (scene & 0xFF00) {
        case 0x100:
            return;
        }
        if (game_mode == 8) {
            if (g_practice_control == 0) {
                if (p != g_practice_side) {
                    return;
                }
            } else if (g_practice_control == 2) {
                return;
            }
        } else {
            if (game_mode == 14) {
                if (p) {
                    return;
                }
                p = g_active_pad;
            } else if (teams[p].k == 2) {
                return;
            }
            if (g_network_state & 0xFF000000) {
                if (p != g_network_side) {
                    return;
                }
                p = g_active_pad;
            }
        }
        r = &D_009BE8C0[p];
        if (D_009CB258[p].on == 0) {
            return;
        }
        if (lv <= 1) {
            return;
        }
        lv = lv / 4;
        if (lv > 4) {
            lv = 4;
        }
        if (r->b < D_00366408[lv]) {
            r->b = D_00366408[lv];
            r->c = D_00366418[lv];
            r->e = D_00366428[lv];
        }
    }
}

/* 0x1A36F0 */
void iop_load_modules(void) {
    s8 m;
    scePrintf(D_003DF440);
    func_001103A8(0);
    func_0011BC88(0);
    while (!func_00116518(D_003DF460))
        ;
    while (!func_001164C8()) {
    }
    func_001103A8(0);
    func_00115778();
    func_00111F08();
    func_0011BC88(0);
    func_0011C918(2);
    func_00115098();
    sceCdDiskReady(0);
    for (m = 0; iop_module_table[m].n[0]; m++) {
        if (iop_module_table[m].k == 1) {
            if (func_00115FE8(((s8 *)iop_module_table) + (m * 0x54), 0, 0) > 0) {
                power_off_setup();
            }
        } else if (iop_module_table[m].k == 2) {
            while (func_00115FE8(((s8 *)iop_module_table) + (m * 0x54), 0x5A, D_003DF480) < 0)
                ;
        } else if (iop_module_table[m].k == 3) {
            while (func_00115FE8(((s8 *)iop_module_table) + (m * 0x54), 0x16, D_003DF4E0) < 0)
                ;
        } else if (iop_module_table[m].k == 4) {
            if (func_00115FE8(((s8 *)iop_module_table) + (m * 0x54), 0, 0) > 0) {
                D_009E97B0 = 1;
            }
        } else if (iop_module_table[m].k == 5) {
            while (func_00115FE8(((s8 *)iop_module_table) + (m * 0x54), 0x14, D_003DF500) < 0)
                ;
        } else if (iop_module_table[m].k == 6) {
            if (D_009E97B0) {
                while (func_00115FE8(((s8 *)iop_module_table) + (m * 0x54), 0, 0) < 0) {
                }
            } else {
                func_00115FE8(((s8 *)iop_module_table) + (m * 0x54), 0, 0);
            }
        } else {
            while (func_00115FE8(((s8 *)iop_module_table) + (m * 0x54), 0, 0) < 0)
                ;
        }
    }
    while (netcnf_bind() < 0)
        ;
    scePrintf(D_003DF518);
}

/* 0x1A3C40 */
void power_off_thread(s32 a) {
    s32 e;
    while (1) {
        ps2_WaitSema(a);
        if (!!(g_network_state & 0xFF000000)) {
            func_002ECCB0();
        }
        func_0021EDA0();
        printf(D_003DF5F0);
        while (sceDevctl(D_003DF610, 0x4402, 0, 0, 0, 0) < 0) {
        }
        func_0010FEC8();
        do {
            while (!sceCdTrayReq(&e)) {
            }
        } while (e != 0);
    }
}

/* 0x1A3D00 */
void power_off_handler(void) {
    ps2_iSignalSema();
}

/* 0x1A3DB0 */
s32 disc_file_read(s8 *id, u8 *d) {
    s8 nm[0x10C];
    M_1A3DB0 m;
    s32 i;
    s8 *p;
    sound_main_frame();
    sprintf(nm, D_003E6860, id);
    for (p = nm; *p; p++) {
        if ((*p) == '/') {
            *p = 0x5C;
        }
    }
    printf(D_003E6870, nm);
    m.a = 0x1E;
    m.c = 0;
    for (m.b = 1;;) {
        for (i = 0; i < 920; i++) {
            if (strcmp(nm, g_disc_files[i].n) == 0) {
                goto found;
            }
        }
        printf(D_003E6880, nm);
    }
found:
    printf(D_003E68A0);
    do {
        sceCdDiskReady(0);
        while (sceCdRead(g_disc_files[i].lsn, g_disc_files[i].cnt, d, &m) == 0)
            ;
        sceCdSync(0);
    } while (sceCdGetError());
    return g_disc_files[i].cnt * 2048;
}
