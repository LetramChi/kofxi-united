/* 0x30D000-0x30DFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u8 b0;
    s8 p0[0xF];
    s8 p[0x14];
    s32 f;
    s8 q0[8];
    s8 m30[0x90];
    f32 rx[3];
    s8 q1[0x14];
    s8 vE0[0x10];
    f32 r[3];
    s8 q2[4];
    s8 v100[0x10];
    u32 k110;
    s32 k114;
    s32 k118;
    u32 n;
    s32 k120;
    s32 k124;
    s32 k128;
    s8 q3[0x14];
    s32 k140[3];
    s8 q4[4];
    s32 k150;
    s8 q5[4];
    s32 k158;
    s8 q6[0x20];
    s32 k17C;
    s32 k180;
    s32 k184;
} M_307C60;
typedef struct N_30D300 {
    struct N_30D300 *prev;
    struct N_30D300 *next;
    struct N_30D300 *child;
    struct N_30D300 *up;
    M_307C60 *m;
    s8 q[0xC];
    s8 mx[0x40];
    s8 m60[0x50];
    s32 kB0;
    s32 kB4;
    s32 kB8;
    s32 kBC;
} N_30D300;

extern f32 g_fade_level;
extern s32 D_01D11DF0;
extern s32 D_01D21E08;
extern s32 D_01D21E10;
extern s32 D_01D21E18;
extern s32 D_01D21E28;
extern s32 D_01D21E30;
extern s32 D_01D31E60;
extern s32 D_01D31E68;
extern s8 g_scene3d_lists;
extern u16 D_01D21E40;
extern u16 scene;
extern u8 g_fade_flags;
extern u8 D_009CB286;
extern u8 g_paused;
extern u8 D_01D21E38;
extern u8 game_mode;
extern void *D_01D34778;

extern s32 order_select_load(void);
extern void scene3d_textures_send_fixed(void);
extern void scene3d_scenes_draw(s8 *);
extern void scene3d_matrices(s8 *);
extern void scene3d_camera(void);
extern void scene3d_skins_frame(s32 *);
extern void scene3d_uv_move(s8 *);
extern void scene3d_uv_move_frame(s8 *);
extern void scene3d_tree_hide(s32, N_30D300 *, s32);
extern void scene3d_event_end(s32, s8 *);
extern void scene3d_animate(s32);
extern void scene3d_draw_ask(void);
extern void scene3d_frame(void);
extern void scene3d_moving_show(void);
extern void scene3d_moving_hide(void);
extern void gs_registers_default(f32 fp);

/* 0x30D2B0 */
void scene3d_uv_move_frame(s8 *arg0) {
    s8 *var_s0;

    var_s0 = FIELD(arg0, s8 *, 0x18);
    if (var_s0 != NULL) {
        do {
            scene3d_uv_move(FIELD(var_s0, s8 *, 8));
            var_s0 = FIELD(var_s0, s8 *, 4);
        } while (var_s0 != NULL);
    }
}

/* 0x30D300 */
void scene3d_tree_hide(s32 a, N_30D300 *o, s32 c) {
    o->m->f |= 0x10000000;
    if (o->child) {
        scene3d_tree_hide(a, o->child, c);
    }
    if (o->next) {
        scene3d_tree_hide(a, o->next, c);
    }
}

/* 0x30D3D0 */
void scene3d_event_end(s32 arg0, s8 *arg1) {
    FIELD(arg1, s32, 0xC) = (s32)(FIELD(arg1, s32, 0xC) | 0x10000000);
}

/* 0x30D4F0 */
void scene3d_draw_ask(void) {
    D_01D11DF0 = 1;
}

/* 0x30D500 */
void scene3d_frame(void) {
    if (D_01D21E40 == 0) {
        if (g_paused != 0) {
            if (D_01D21E38 == 0) {
                return;
            }
            goto block_6;
        }
        if (D_01D11DF0 == 0) {
            D_01D21E38 = 0;
            return;
        }
    block_6:
        D_01D21E30 = 0;
        D_01D21E18 = 0;
        D_01D21E10 = 0;
        D_01D21E08 = 0;
        D_01D31E60 = 0;
        D_01D21E28 = 0;
        D_01D31E68 = -1;
        if (g_paused == 0) {
            scene3d_animate((s32)&g_scene3d_lists);
        }
        scene3d_matrices(&g_scene3d_lists);
        scene3d_skins_frame((s32 *)&g_scene3d_lists);
        scene3d_camera();
        scene3d_textures_send_fixed();
        scene3d_scenes_draw(&g_scene3d_lists);
        if (g_fade_flags & 2) {
            gs_registers_default(g_fade_level);
        }
        D_01D21E38 |= 0xF0;
        D_01D11DF0 = 0;
    }
}

/* 0x30D630 */
void scene3d_moving_show(void) {
    void *temp_a1;
    void *temp_a1_2;
    void *var_a3;

    var_a3 = D_01D34778;
    if (var_a3 != NULL) {
        do {
            temp_a1 = FIELD(var_a3, void *, 0x10);
            FIELD(temp_a1, s32, 0x24) = (s32)(FIELD(temp_a1, s32, 0x24) & 0xEFFFFFFF);
            temp_a1_2 = FIELD(var_a3, void *, 0x10);
            FIELD(temp_a1_2, s32, 0x24) = (s32)(FIELD(temp_a1_2, s32, 0x24) | 0x20000000);
            var_a3 = FIELD(var_a3, void *, 0xC);
        } while (var_a3 != NULL);
    }
}

/* 0x30D680 */
void scene3d_moving_hide(void) {
    void *temp_a1;
    void *var_a2;

    var_a2 = D_01D34778;
    if (var_a2 != NULL) {
        do {
            temp_a1 = FIELD(var_a2, void *, 0x10);
            FIELD(temp_a1, s32, 0x24) = (s32)(FIELD(temp_a1, s32, 0x24) | 0x10000000);
            var_a2 = FIELD(var_a2, void *, 0xC);
        } while (var_a2 != NULL);
    }
}

/* 0x30D7D0 */
s32 order_select_load(void) {
    if (scene == 0x102) {
        return 0;
    }
    if (game_mode == 14) {
        return 0;
    }
    if (game_mode == 13) {
        return 0;
    }
    return D_009CB286 != 0;
}
