/* 0x307000-0x307FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 p[32];
    s8 name[32];
} O_307A00;
typedef struct N_307A00 {
    s32 a;
    struct N_307A00 *next;
    O_307A00 *o;
} N_307A00;
typedef struct {
    s32 a;
    s32 b;
    N_307A00 *first;
} L_307A00;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} V_307B90;

extern int *g_picture_packet_at;
extern s32 g_soft_reset_off;
extern s32 D_01D34720;
extern s32 D_01D34728;
extern s32 D_01D34730;
extern s32 D_01D34738;
extern s32 D_01D34740;
extern s32 D_01D34748;
extern s32 D_01D34750;
extern s32 D_01D34758;
extern s32 D_01D34760;
extern s32 D_01D34768;
extern s32 D_01D34770;
extern s32 D_01D34778;
extern s32 D_01D34780;
extern s32 D_01D34788;
extern s32 D_01D34790;
extern s32 g_scene3d_lists;
extern s32 D_01D347A4;
extern s32 D_01D347A8;
extern s32 D_01D347AC;
extern s32 D_01D347B0;
extern s32 D_01D347B4;
extern s32 D_01D347B8;
extern s32 D_01D347BC;
extern s8 D_004035B0[];
extern s8 D_009BDB53[];
extern s8 D_009BDC9D[];
extern s8 D_01D31E70[];
extern s8 D_01D347C0[];
extern s8 D_01D349C0[];
extern s8 D_01D34CC0[];
extern s8 D_01D34F40[];
extern s8 D_01D351C0[];
extern s8 D_01D35990[];
extern s8 D_01D36280[];
extern s8 g_scene3d_nodes[];
extern u8 g_game_settings;
extern u8 g_command_play_mode;
extern u8 g_pause_side;
extern u8 g_menu_step;
extern u8 game_mode;
extern unsigned char D_01D11D48;
extern unsigned short g_full_picture_tiles;
extern void *g_full_picture;

extern /* a square of 128 by 128 of the picture: the GIF packet, its registers and the two corners (texture, colour and
          place) */
    void
    full_picture_tile_draw(int, int);
extern O_307A00 *scene3d_motion_find(L_307A00 *, s8 *, s32);
extern s32 object_set_function(s8 *, s32);
extern s32 command_list_character(s32);
extern s32 full_picture_draw();
extern s32 menu_button_alone_of(s32, s8);
extern s32 logos_show();
extern s32 memset(s8 *, s32, s32);
extern s32 sprintf(s8 *, s8 *, ...);
extern s32 strcmp(s8 *, s8 *);
extern u16 pads_pressed(s32, s32, s32);
extern void sceVu0TransMatrix(s8 *, s8 *, V_307B90 *);
extern void sceVu0UnitMatrix(s8 *);
extern void sound_play(s32, s32);
extern void disc_file_read(s8 *, void *);
extern void pause_command_list_back(void);
extern void pause_end(void);
extern void pause_function_set(void (*)(void));
extern void pause_menu_reopen(void);
extern void command_list_run(void);
extern void full_picture_draw_task(void);
extern void scene3d_lists_clear(void);
extern void scene3d_scene_clear(void);
extern void command_list_page_next(void);
extern void command_list_page_previous(void);
extern void command_list_draw_ask(void);
extern void logo_load(s32);
extern void scene_next();
extern void task_logos(s32);

/* 0x307040 */
s32 command_list_character(s32 arg0) {
    s32 temp_a2;
    u32 var_v0;

    temp_a2 = 0x248 * arg0;
    var_v0 = *(u8 *)((temp_a2 + D_009BDC9D) + (*(u8 *)(D_009BDB53 + temp_a2) << 5));
    if ((u8)g_game_settings == 1) {
        var_v0 += 0x30;
    }
    return var_v0;
}

/* 0x307170 */
void command_list_run(void) {
    u16 k = pads_pressed(g_pause_side, 0, 0);
    if (k & 0x20) {
        sound_play(0x125, 0);
        command_list_page_next();
    } else if (k & 0x80) {
        sound_play(0x125, 0);
        command_list_page_previous();
    }
    command_list_draw_ask();
    if (game_mode == 8) {
        if (k & 1) {
            sound_play(0x13E, 0);
            pause_command_list_back();
            return;
        }
        if (menu_button_alone_of(0x4000, g_pause_side + 1)) {
            sound_play(0x13E, 0);
            pause_command_list_back();
        }
    } else if (g_command_play_mode == 1 || g_command_play_mode == 2) {
        if (k & 1) {
            sound_play(0x13E, 0);
            pause_command_list_back();
        } else if (menu_button_alone_of(0x4000, g_pause_side + 1)) {
            sound_play(0x13E, 0);
            pause_command_list_back();
        }
    } else {
        if (k & 8) {
            pause_end();
        } else if (menu_button_alone_of(0x4000, g_pause_side + 1)) {
            sound_play(0x13E, 0);
            g_menu_step = 0;
            pause_function_set(pause_menu_reopen);
        }
    }
}

/* 0x307350 */
void logo_load(s32 n) {
    s8 b[0x100];
    sprintf(b, D_004035B0, n);
    disc_file_read(b, g_full_picture);
}

/* 0x307390 */
/* a square of 128 by 128 of the picture: the GIF packet, its registers and the two corners (texture coordinates, colour
 * and place) */
void full_picture_tile_draw(int a, int b) {
    ((long *)g_picture_packet_at)[0] = 0x1000000000000004;
    ((long *)g_picture_packet_at)[1] = 0xE;
    ((long *)g_picture_packet_at)[2] = 0;
    ((long *)g_picture_packet_at)[3] = 0x3F;
    ((long *)g_picture_packet_at)[4] = 0x20000005DC010000 | ((long)((g_full_picture_tiles * 512) + 0x3480));
    ((long *)g_picture_packet_at)[5] = 6;
    ((long *)g_picture_packet_at)[6] = 0;
    ((long *)g_picture_packet_at)[7] = 0x14;
    ((long *)g_picture_packet_at)[8] = 5;
    ((long *)g_picture_packet_at)[9] = 8;
    ((long *)g_picture_packet_at)[10] = 0x60AB400000008001;
    ((long *)g_picture_packet_at)[11] = 0x413413;
    g_picture_packet_at[24] = 0;
    g_picture_packet_at[25] = 0;
    g_picture_packet_at[26] = 0;
    *(((int *)g_picture_packet_at) + 27) = 0;
    g_picture_packet_at[28] = 0x80;
    g_picture_packet_at[29] = 0x80;
    g_picture_packet_at[30] = 0x80;
    g_picture_packet_at[31] = D_01D11D48;
    g_picture_packet_at[32] = (a << 11) + 0x6C00;
    g_picture_packet_at[33] = (b << 11) + 0x7200;
    g_picture_packet_at[34] = 0x100;
    g_picture_packet_at[35] = 0;
    ((int *)g_picture_packet_at)[36] = 0x800;
    g_picture_packet_at[37] = 0x800;
    g_picture_packet_at[38] = 0;
    g_picture_packet_at[39] = 0;
    g_picture_packet_at[40] = 0x80;
    g_picture_packet_at[41] = 0x80;
    g_picture_packet_at[42] = 0x80;
    ((int *)g_picture_packet_at)[43] = D_01D11D48;
    g_picture_packet_at[44] = ((a + 1) << 11) + 0x6C00;
    g_picture_packet_at[45] = ((b + 1) << 11) + 0x7200;
    g_picture_packet_at[46] = 0x100;
    g_picture_packet_at[47] = 0;
    g_picture_packet_at += 48;
}

/* 0x3079B0 */
void full_picture_draw_task(void) {
    full_picture_draw();
}

/* 0x3079C0 */
void task_logos(s32 arg0) {
    logos_show();
    g_soft_reset_off = 0;
    object_set_function((s8 *)scene_next, arg0);
}

/* 0x307A00 */
O_307A00 *scene3d_motion_find(L_307A00 *l, s8 *s, s32 k) {
    N_307A00 *n;
    for (n = l->first; n; n = n->next) {
        if (strcmp(n->o->name, s) == 0) {
            if (k) {
                k--;
            } else {
                return n->o;
            }
        }
    }
    return 0;
}

/* 0x307A90 */
void scene3d_lists_clear(void) {
    g_scene3d_lists = 0;
    D_01D347A4 = 0;
    D_01D347A8 = 0;
    D_01D347AC = 0;
    D_01D347B0 = 0;
    D_01D347B4 = 0;
    D_01D347B8 = 0;
    D_01D347BC = 0;
    memset(g_scene3d_nodes, 0, 0x16080);
    memset(D_01D36280, 0, 0x1608);
    memset(D_01D35990, 0, 0x8E8);
    memset(D_01D351C0, 0, 0x7D0);
    memset(D_01D34F40, 0, 0x280);
    memset(D_01D34CC0, 0, 0x280);
    memset(D_01D349C0, 0, 0x300);
    memset(D_01D347C0, 0, 0x200);
}

/* 0x307B90 */
void scene3d_scene_clear(void) {
    V_307B90 v;
    D_01D34790 = 0;
    D_01D34788 = -1;
    D_01D34780 = -1;
    D_01D34748 = 0;
    D_01D34740 = -1;
    D_01D34738 = -1;
    D_01D34778 = 0;
    D_01D34770 = 0;
    D_01D34768 = 0;
    D_01D34760 = 0;
    D_01D34758 = 0;
    D_01D34750 = 0;
    D_01D34730 = 0;
    D_01D34728 = 0;
    D_01D34720 = 0;
    sceVu0UnitMatrix(D_01D31E70);
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 1.0f;
    v.w = 1.0f;
    sceVu0TransMatrix(D_01D31E70, D_01D31E70, &v);
}
