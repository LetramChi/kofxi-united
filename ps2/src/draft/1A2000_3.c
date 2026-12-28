/* 0x1A2000-0x1A2FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 a;
    u8 id;
    u8 k[6];
    u8 m[6];
    s16 b;
    s16 c;
    s16 pad;
    s32 d;
    s16 e;
    s32 f;
    s16 g;
} C_1A2E80;
typedef struct {
    C_1A2E80 c[4];
} R_1A2E80;

extern R_1A2E80 D_009BE8C0[];
extern s32 D_009BE680;
extern s8 progressive_asked;
extern u16 D_009BEA2C;
extern u16 pads;
extern u8 D_009BEA10;
extern u8 D_009BEA14;

extern s32 soft_reset_buttons(void);
extern s32 progressive_buttons(void);
extern void pads_poll(void);
extern void vibration_clear(void);

/* 0x1A2CA0 */
s32 soft_reset_buttons(void) {
    if (((s16)(pads & 0xF09) ^ 0xF09) == 0) {
        return 1;
    }
    if (((s16)(D_009BEA2C & 0xF09) ^ 0xF09) != 0) {
        return 0;
    }
    return 2;
}

/* 0x1A2D00 */
s32 progressive_buttons(void) {
    s32 temp_v1;

    pads_poll();
    if (D_009BEA10 == 3) {
        pads_poll();
        if (((s16)(pads & 0x5000) ^ 0x5000) == 0) {
            progressive_asked = 1;
            return 0;
        }
    }
    if (D_009BEA14 == 3) {
        pads_poll();
        if (((s16)(D_009BEA2C & 0x5000) ^ 0x5000) == 0) {
            progressive_asked = 1;
            return 0;
        }
    }
    if ((D_009BEA10 == 3) && (D_009BEA14 == 3)) {
        progressive_asked = 0;
        return 0;
    }
    temp_v1 = D_009BE680 + 1;
    D_009BE680 = temp_v1;
    if (temp_v1 > 120) {
        progressive_asked = 0;
        return 0;
    }
    return 1;
}

/* 0x1A2E80 */
void vibration_clear(void) {
    u8 i, n;
    for (i = 0; i < 2; i++) {
        for (n = 0; n < 4; n++) {
            C_1A2E80 *c = &D_009BE8C0[i].c[n];
            c->id = i;
            c->a = 0;
            c->k[0] = 0xFF;
            c->m[0] = 0;
            c->k[1] = 0xFF;
            c->m[1] = 0;
            c->k[2] = 0xFF;
            c->m[2] = 0;
            c->k[3] = 0xFF;
            c->m[3] = 0;
            c->k[4] = 0xFF;
            c->m[4] = 0;
            c->k[5] = 0xFF;
            c->m[5] = 0;
            c->b = 0;
            c->c = 0;
            c->d = 0;
            c->e = 0;
            c->f = 0;
            c->g = 0;
            c->k[0] = 0;
            c->k[1] = 1;
        }
    }
}
