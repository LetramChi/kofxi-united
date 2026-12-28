/* 0x1A2000-0x1A2FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 a[5];
    s8 b[0x9B];
} P_1A21D0;
typedef struct {
    u16 k[6];
} K_1A21D0;

extern K_1A21D0 pads[];
extern P_1A21D0 D_009BE8C0[];
extern s32 D_009BEA38[];
extern s8 D_00366400;
extern s8 D_009CB258[];
extern s8 key_setting_1p[];
extern u8 D_009BEA00[][4];
extern u8 D_009BEA08[][4];
extern u8 D_009BEA10[][4];
extern u8 D_009BEA18[][4];

extern s32 scePadGetState(s32, s32);
extern s32 scePadGetReqState(s32, s32);
extern s32 scePadInfoAct(s32, s32, s32, s32);
extern s32 scePadInfoMode(s32, s32, s32, s32);
extern s32 scePadSetMainMode(s32, s32, s32, s32);
extern s32 scePadSetActAlign(s32, s32, void *);
extern s32 pad_read_buttons(u8, u8);
extern s8 *memcpy(s8 *, s8 *, s32);
extern void pads_poll(void);
extern void key_setting_default(s32);
extern void vibration_frame(void *);
extern void pad_state_clear(u8);

/* 0x1A21D0 */
void pads_poll(void) {
    u8 *v;
    u8 *ok;
    u8 i;
    s32 n;
    s32 t;
    u8 *ty;
    s32 *st;
    u8 *m;
    P_1A21D0 *a;
    s32 s;
    for (i = 0; i < 2; i++) {
        n = i;
        st = &D_009BEA38[i];
        m = D_009BEA10[i];
        ok = D_009BEA18[i];
        ty = D_009BEA08[i];
        v = D_009BEA00[i];
        a = &D_009BE8C0[i];
        s = scePadGetState(n, 0);
        *st = s;
        if ((*st) == 0) {
            *m = 0;
            *ok = 0;
            pad_state_clear(i);
        }
        switch (*m) {
        case 0:
            if ((s != 6) && (s != 2)) {
                break;
            }
            s = scePadInfoMode(n, 0, 1, 0);
            if (s == 0) {
                break;
            }
            t = scePadInfoMode(n, 0, 2, 0);
            if (t > 0) {
                s = t;
            }
            *ty = s;
            *v = 0;
            switch (t) {
            default:
                *m = 3;
                break;
            case 4:
            case 7:
                if (scePadInfoMode(n, 0, 4, -1)) {
                    if (scePadSetMainMode(n, 0, 1, 3) != 1) {
                        goto out;
                    }
                    *ty = 7;
                }
                *m = 1;
                break;
            }
        out:
            break;
        case 1:
            if ((s != 6) && (s != 2)) {
                break;
            }
            if (scePadInfoAct(n, 0, -1, 0) == 0) {
                *m = 3;
            }
            if (scePadSetActAlign(n, 0, a->b)) {
                *m = 2;
            }
            break;
        case 2:
            if ((s != 6) && (s != 2)) {
                break;
            }
            if (scePadGetReqState(n, 0) == 1) {
                *m = 1;
            }
            if (scePadGetReqState(n, 0) == 0) {
                *m = 3;
                *v = 1;
            }
            break;
        case 3:
        default:
            if ((s != 6) && (s != 2)) {
                break;
            }
            if (pad_read_buttons(i, 0) == 0) {
                *m = 0;
                *ok = 0;
            } else {
                *ok = 1;
            }
            break;
        }
    }
    if (D_009BEA10[0][0] != 3) {
        pads[0].k[0] = 0;
        pads[0].k[1] = 0;
        pads[0].k[2] = 0;
        pads[0].k[3] = 0;
    }
    if (D_009BEA10[1][0] != 3) {
        pads[1].k[0] = 0;
        pads[1].k[1] = 0;
        pads[1].k[2] = 0;
        pads[1].k[3] = 0;
    }
    vibration_frame(&D_009BE8C0[0]);
    vibration_frame(&D_009BE8C0[1]);
}

/* 0x1A2E20 */
void key_setting_default(s32 arg0) {
    s32 temp_s0;

    temp_s0 = (arg0 & 0xFF) * 9;
    memcpy(key_setting_1p + temp_s0, &D_00366400, 8);
    *(s8 *)(D_009CB258 + temp_s0) = 0;
}
