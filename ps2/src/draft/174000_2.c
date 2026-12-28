/* 0x174000-0x174FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
    u8 b4;
    u8 b5;
    u8 b6;
    u8 b7;
    u8 b8;
    u8 b9;
    u8 b10;
    u8 b11;
    u8 b12;
    u8 b13;
    u8 b14;
    u8 b15;
    u8 b16;
} SET_174750;
typedef struct {
    s16 x;
    s16 y;
    u16 w4;
    u8 b6;
    u8 b7;
} SLOT_174750;
typedef struct {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
    u8 b4;
    u8 b5;
    u8 b6;
    u8 b7;
    u8 b8;
    u16 wA;
    u16 wC;
    u8 bE;
    u8 bF;
    SLOT_174750 q[4];
} CRE_174750;

extern CRE_174750 D_009B9E10;
extern SET_174750 D_009B9E40;
extern s32 g_network_state;
extern u16 scene;
extern u8 g_credit_error;
extern u8 g_name_entry_wanted[];
extern u8 g_sides_count;
extern u8 g_credits_new;
extern u8 g_credits_new_now;
extern u8 g_join_forbidden;
extern u8 game_mode;

extern s32 func_0019F6C0(void);
extern u8 func_0019F710(void);
extern void sound_confirm(void);
extern void backup_save(s32);
extern void credits_and_start_draw(void);
extern void credits_display(SET_174750 *, CRE_174750 *);
extern void credits_draw_for_scene(SET_174750 *, CRE_174750 *);
extern void coin_error(void);
extern void name_entry_input(void);
extern void func_0019F6F0(SET_174750 *);
extern void func_0019F700(CRE_174750 *);

/* 0x174750 */
void credits_and_start_draw(void) {
    SET_174750 set;
    CRE_174750 cr;
    u8 i;
    u8 n;
    s32 k = 0;
    if (((((((game_mode != 1) && (game_mode != 3)) && (game_mode != 5)) && (game_mode != 8)) &&
          (game_mode != 7)) &&
         (game_mode != 10)) &&
        (!g_network_state)) {
        if (game_mode == 6) {
            k = 1;
        }
        if (!k) {
            func_0019F6F0(&set);
            func_0019F700(&cr);
            g_credits_new_now = 0;
            g_credit_error = func_0019F710();
            if (g_credit_error == 1) {
                sound_confirm();
            } else if (g_credit_error == 2) {
                sound_confirm();
            }
            if ((g_credit_error == 1) || (g_credit_error == 2)) {
                if (set.b1 == 0) {
                    g_credits_new_now |= 3;
                } else {
                    for (i = 0; i < g_sides_count; i++) {
                        if (cr.q[i].w4 != D_009B9E10.q[i].w4) {
                            g_credits_new_now |= 1 << i;
                        }
                    }
                }
            }
            if ((g_join_forbidden & 3) && g_credits_new_now) {
                if ((scene & 0xFF00) != 0x300) {
                    g_credits_new = g_credits_new_now;
                } else {
                    g_credits_new = 0;
                }
            }
            D_009B9E40 = set;
            D_009B9E10 = cr;
        }
        if (func_0019F6C0() == 0) {
            n = 0;
            for (i = 0; i < g_sides_count; i++) {
                if (g_name_entry_wanted[i] & 3) {
                    n++;
                }
            }
            for (i = 0; i < g_sides_count; i++) {
                if (g_name_entry_wanted[i] & 4) {
                    backup_save(3);
                    g_name_entry_wanted[i] &= ~4;
                }
                if (g_name_entry_wanted[i] & 8) {
                    backup_save(4);
                    g_name_entry_wanted[i] &= ~8;
                }
            }
            if (n) {
                name_entry_input();
            } else if (!k) {
                credits_display(&set, &cr);
            }
            credits_draw_for_scene(&set, &cr);
        } else {
            coin_error();
        }
    }
}
