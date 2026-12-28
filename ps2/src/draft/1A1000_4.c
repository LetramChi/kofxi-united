/* 0x1A1000-0x1A1FFF, part 4: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

#ifdef KOFXI_PORT
extern void port_buttons_loaded(void);
#endif
extern s16 D_009E95E0[][4];
extern s16 D_009E95F0[][4];
extern s8 D_009BEA40[];
extern s8 D_009BEB40[];
extern s8 g_pad_data[];
extern u8 D_009BEA00[][4];
extern u8 D_009BEA08[][4];
extern u8 D_009BEA10[][4];
extern u8 D_009BEA18[][4];

extern s32 sceGsSyncPath(s32, s32);
extern s32 scePadPortOpen(s32, s32, void *);
extern s32 scePadGetState(s32, s32);
extern s32 scePadInfoMode(s32, s32, s32, s32);
extern s32 scePadSetMainMode(s32, s32, s32, s32);
extern void *memset(void *, s32, u32);
extern void scePadInit(s32);
extern void pads_ports_open(void);
extern void key_setting_default(u8);
extern void vibration_clear(void);

/* 0x1A1F40 */
void pads_ports_open(void) {
    s32 i, n, busy;
    scePadInit(0);
    while (scePadPortOpen(0, 0, D_009BEB40) != 1) {
    }
    while (scePadPortOpen(1, 0, D_009BEA40) != 1) {
    }
    do {
        busy = 0;
        switch (scePadGetState(0, 0)) {
        case 1:
        case 5:
        case 7:
            busy = 1;
            break;
        }
        switch (scePadGetState(1, 0)) {
        case 1:
        case 5:
        case 7:
            busy = 1;
            break;
        }
    } while (busy);
    if (scePadInfoMode(0, 0, 4, -1)) {
        while (scePadSetMainMode(0, 0, 1, 3) != 1) {
        }
    }
    if (scePadInfoMode(1, 0, 4, -1)) {
        while (scePadSetMainMode(1, 0, 1, 3) != 1) {
        }
    }
    memset(g_pad_data, 0, 0x100);
    for (i = 0; i < 2; i++) {
        for (n = 0; n < 4; n++) {
            D_009E95F0[i][n] = 0;
            D_009E95E0[i][n] = 0;
            D_009BEA18[i][n] = 0;
            D_009BEA10[i][n] = 0;
            D_009BEA08[i][n] = 0;
            D_009BEA00[i][n] = 0;
        }
        key_setting_default(i);
    }
#ifdef KOFXI_PORT
    port_buttons_loaded();      /* port/src/main.c: BUTTON LAYOUT */
#endif
    vibration_clear();
    sceGsSyncPath(0, 0);
}
