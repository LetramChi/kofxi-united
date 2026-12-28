/* 0x337000-0x337FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s16 x;
    s16 y;
    s8 a[0x18];
    s32 vy;
    s8 b[0xBC];
    u32 id;
    s8 c[0x128];
    s32 cpu_script;
    s8 d[8];
    s32 cpu_new;
    s8 e[0x10];
    s16 cpu_since;
    s8 f[0x12];
    s32 cpu_reacted;
    s8 g[0xC];
    s16 cpu_move;
    s8 h[0x23E];
    s32 flags0;
    s32 flags1;
    s32 flags2;
    s8 i[0x66];
    s16 h4FE;
    s8 j[0x38];
    u32 v538;
} O_337230;
typedef struct {
    s8 q[0x10];
    O_337230 *o;
} TK_337230;
typedef struct {
    TK_337230 *t[0x92];
} TT_337230;
typedef struct {
    s8 id;
    s8 st;
    s16 x;
    s16 y;
    s8 q[2];
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 v18;
    s32 v1C;
} W_331CA0;
typedef struct {
    s8 a[16];
    W_331CA0 *w;
} K_331CA0;

extern TT_337230 g_team_member_tasks[];
extern s32 g_frame_count;
extern s32 g_menu_items_in;
extern s32 g_menu_frames;
extern s32 g_menu_fade;
extern s32 D_01DDE8D8;
extern s8 D_00404B90[];
extern u8 D_009BDB53[][0x248];
extern u8 g_practice_control;
extern u8 g_practice_dummy_action;
extern u8 D_009CB242;
extern u8 g_practice_life;
extern u8 D_009CB24A;
extern u8 g_practice_side;
extern u8 g_menu_flags;
extern u8 g_menu_step;

extern K_331CA0 *task_start(void (*)(void), s8 *, s32, s32, s32);
extern O_337230 *side_fighter(s32);
extern s32 motion_feed(s32, s32, s32, s32);
extern s32 pad_of(u32);
extern s32 practice_setting_apply(void);
extern s32 practice_stage_changed(void);
extern s32 rand(void);
extern u16 pads_pressed(s32, s32, s32);
extern void cpu_step_normal(s32, O_337230 *);
extern void sounds_cut_but_menu(void);
extern void menu_page_load(s32, s32);
extern void pause_function_set(void (*)(void));
extern void menu_curtain_task(void);
extern void menu_state_clear(void);
extern void pause_shade_start(void);
extern void menu_ribbon_task(void);
extern void key_setting_menu_from_pause(void);
extern void pause_item_slide_in(void (*)(void), s32, s8, s32, s32, s32);
extern void pause_item_slide_in_last(void (*)(void), s32, s32, s32, s32, s32);
extern void practice_dummy_move(O_337230 *);
extern void practice_dummy_repeat_attack(s32, O_337230 *);
extern void pause_menu_practice(void);
extern void practice_setting_input_task(void);
extern void practice_setting_item_task(void);
extern void practice_quit_to_menu(void);
extern void practice_to_select(void);
extern void command_play_clear(void);
extern void command_edit_menu(void);
extern void command_edit_texts_task(void);
extern void command_edit_do(s32);

/* 0x337230 */
void practice_dummy_move(O_337230 *o) {
    s32 k = pad_of(o->id);
    O_337230 *p;
    switch (g_practice_dummy_action) {
    case 0:
        break;
    case 9:
        if (D_009CB242 == 2 || D_009CB242 == 4) {
            u32 c = (u8)g_frame_count;
            if ((!(c >= 0x84) && !(c < 0x7D)) || c >= 0xFD || c == 0) {
                motion_feed(k, 0, 0, 1);
            } else {
                motion_feed(k, 4, 0, 1);
            }
        } else {
            motion_feed(k, 4, 0, 1);
        }
        break;
    case 10:
        motion_feed(k, 8, 0, 1);
        break;
    case 1:
        if (g_practice_control == 0 && g_practice_dummy_action < 2u && (g_practice_life == 1 || g_practice_life == 3) && D_009CB242 != 7) {
            motion_feed(k, 7, 0, 1);
        } else if (g_practice_control == 0 && g_practice_dummy_action < 2u && g_practice_life == 2 && D_009CB242 != 7) {
            if (D_01DDE8D8 > 0) {
                motion_feed(k, 7, 0, 1);
            } else {
                motion_feed(k, 6, 0, 1);
            }
        } else {
            motion_feed(k, 6, 0, 1);
        }
        break;
    case 2:
        motion_feed(k, 2, 0, 1);
        break;
    case 3:
        if ((g_frame_count & 0x7F) == 0) {
            o->cpu_new = 1;
            practice_dummy_repeat_attack(1, o);
        }
        break;
    case 4:
        if ((g_frame_count & 0x7F) == 0) {
            o->cpu_new = 1;
        }
        practice_dummy_repeat_attack(7, o);
        break;
    case 5:
        if ((g_frame_count & 0x7F) == 0 && (o->flags1 & 0x2000) == 0) {
            o->cpu_new = 1;
        }
        practice_dummy_repeat_attack(10, o);
        break;
    case 6:
        motion_feed(k, 9, 0, 1);
        break;
    case 8:
        motion_feed(k, 0x24, 0, 1);
        break;
    case 7:
        if ((o->flags0 & 0x80000) == 0 && (o->flags0 & 0x100000) == 0 && (o->flags0 & 0x200000) == 0) {
            motion_feed(k, 0x23, 0, 1);
        } else {
            motion_feed(k, 4, 0, 1);
        }
        break;
    }
    p = g_team_member_tasks[g_practice_side].t[D_009BDB53[g_practice_side][0]]->o;
    if (g_practice_dummy_action == 0 && p->h4FE) {
        motion_feed(k, 4, 0, 1);
    }
    if (D_009CB24A == 0 && g_practice_dummy_action == 0 && pads_pressed(g_practice_side, 1, 1)) {
        motion_feed(k, 4, 0, 1);
    }
    if (g_practice_life == 4) {
        switch (g_practice_dummy_action) {
        case 7:
        case 8:
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 9:
        case 10:
            if (o->flags2 & 1 && (o->v538 & 0xF0000) >> 16 != 8) {
                side_fighter(g_practice_side ^ 1);
                if (o->flags1 & 0x2000 && o->vy < 0 && o->y >= 0x220) {
                    if ((o->cpu_reacted & 1) == 0) {
                        if (o->vy < 0) {
                            o->cpu_reacted |= 1;
                            motion_feed(k, 0, 0x300, 1);
                        }
                    }
                    o->cpu_script = 0;
                    if ((g_frame_count & 3) == 0) {
                        o->cpu_reacted &= ~1;
                    }
                }
            }
            break;
        }
    } else if (g_practice_life == 5) {
        if (o->flags2 & 0x400) {
            o->cpu_new = 1;
            cpu_step_normal(6, o);
        }
        o->cpu_script = 0;
    } else if (g_practice_life == 6) {
        if (o->flags2 & 0x400) {
            o->cpu_new = 1;
            cpu_step_normal(7, o);
        }
        o->cpu_script = 0;
    }
    if (g_practice_dummy_action == 6 || g_practice_dummy_action == 5 || g_practice_dummy_action == 4 || g_practice_dummy_action == 3 || g_practice_dummy_action == 2 ||
        (g_frame_count & 0x7F) == 0) {
        switch (D_009CB242) {
        case 0:
        case 7:
            break;
        case 1:
            switch (g_practice_dummy_action) {
            case 2:
            case 3:
            case 4:
            case 6:
                if (o->flags1 & 0x2000 && o->vy < 0 && o->y >= 0x220) {
                    motion_feed(k, 0, 0x100, 1);
                }
                break;
            case 5:
                if (o->flags1 & 0x2000 && o->cpu_new == 1) {
                    motion_feed(k, 0, 0x100, 1);
                }
                break;
            default:
                motion_feed(k, 0, 0x100, 1);
                break;
            }
            break;
        case 2:
            switch (g_practice_dummy_action) {
            case 2:
            case 3:
            case 4:
            case 6:
                if (o->flags1 & 0x2000 && o->vy < 0 && o->y >= 0x20C) {
                    motion_feed(k, 0, 0x400, 1);
                }
                break;
            case 5:
                if (o->flags1 & 0x2000 && o->cpu_new == 1) {
                    motion_feed(k, 0, 0x400, 1);
                }
                break;
            default:
                motion_feed(k, 0, 0x400, 1);
                break;
            }
            break;
        case 3:
            switch (g_practice_dummy_action) {
            case 2:
            case 3:
            case 4:
            case 6:
                if (o->flags1 & 0x2000 && o->vy < 0 && o->y >= 0x220) {
                    motion_feed(k, 0, 0x200, 1);
                }
                break;
            case 5:
                if (o->flags1 & 0x2000 && o->cpu_new == 1) {
                    motion_feed(k, 0, 0x200, 1);
                }
                break;
            default:
                motion_feed(k, 0, 0x200, 1);
                break;
            }
            break;
        case 4:
            switch (g_practice_dummy_action) {
            case 2:
            case 3:
            case 4:
            case 6:
                if (o->flags1 & 0x2000 && o->vy < 0 && o->y >= 0x220) {
                    motion_feed(k, 0, 0x800, 1);
                }
                break;
            case 5:
                if (o->flags1 & 0x2000 && o->cpu_new == 1) {
                    motion_feed(k, 0, 0x800, 1);
                }
                break;
            default:
                motion_feed(k, 0, 0x800, 1);
                break;
            }
            break;
        case 5:
            o->cpu_reacted |= 0x20000;
            o->cpu_move = 0;
            o->cpu_since = 0;
            if ((s32)(2.0 * rand() / 2147483648.0)) {
                motion_feed(k, 4, 0x400, 1);
            } else {
                motion_feed(k, 4, 0x800, 1);
            }
            break;
        case 6:
            if ((s32)(2.0 * rand() / 2147483648.0)) {
                motion_feed(k, 0, 0xA00, 1);
            } else {
                motion_feed(k, 0, 0x500, 1);
            }
            break;
        }
    }
}

/* 0x337E70 */
void pause_menu_practice(void) {
    W_331CA0 *w;
    s32 n;
    switch (g_menu_step) {
    case 0:
        sounds_cut_but_menu();
        menu_page_load(0, 3);
        menu_state_clear();
        w = task_start(menu_ribbon_task, D_00404B90, 0, 0x34, 0)->w;
        w->x = 0;
        w->y = -0x40;
        w->st = 0;
        pause_shade_start();
        g_menu_step++;
        break;
    case 1:
        if ((g_menu_frames & 1) == 0 && g_menu_items_in < 0x1A) {
            switch (g_menu_items_in) {
            case 0:
                pause_item_slide_in(practice_setting_item_task, 1, 0, 0x280, 0x40, 0x1A0);
                g_menu_items_in++;
                break;
            case 1:
            case 3:
            case 5:
            case 7:
            case 9:
            case 11:
            case 13:
            case 15:
            case 17:
            case 19:
                n = (g_menu_items_in - 1) / 2 * 24 + 0x60;
                pause_item_slide_in(practice_setting_item_task, 0, g_menu_items_in, -0x120, n, 0x40);
                g_menu_items_in++;
                pause_item_slide_in(practice_setting_item_task, 1, g_menu_items_in, 0x2E0, n, 0x200);
                g_menu_items_in++;
                break;
            case 21:
            case 22:
            case 23:
                pause_item_slide_in(practice_setting_item_task, 0, g_menu_items_in, -0x120, (g_menu_items_in - 21) * 24 + 0x150, 0x40);
                g_menu_items_in++;
                break;
            case 24:
                pause_item_slide_in(practice_setting_item_task, 1, 24, 0x280, 0x1A0, 0x1A0);
                g_menu_items_in++;
                break;
            case 25:
                pause_item_slide_in_last(practice_setting_item_task, 0, 25, -0x120, 0x130, 0xA8);
                g_menu_items_in++;
                break;
            }
        }
        if (g_menu_frames > 0x2B) {
            task_start(practice_setting_input_task, D_00404B90, 0, 0, 0);
            g_menu_flags = 0;
            g_menu_step++;
        }
        g_menu_frames++;
        break;
    case 2:
        menu_state_clear();
        break;
    case 3:
        if (practice_stage_changed()) {
            g_menu_fade = 0;
            task_start(menu_curtain_task, D_00404B90, 0, 0, 0);
            g_menu_step = 8;
            g_menu_flags = 0;
        } else if (g_menu_flags & 1) {
            if (g_menu_flags & 2) {
                g_menu_flags = 0;
                if (practice_setting_apply()) {
                    return;
                }
            }
        }
        break;
    case 4:
        if (g_menu_flags & 8) {
            practice_to_select();
            g_menu_step = 0;
        }
        break;
    case 5:
        if (g_menu_flags & 8) {
            practice_quit_to_menu();
            g_menu_step = 0;
        }
        break;
    case 6:
        if (g_menu_frames++ > 0x1E) {
            pause_function_set(key_setting_menu_from_pause);
            menu_state_clear();
            g_menu_step = 0;
        }
        break;
    case 7:
        if (g_menu_frames++ > 0x1E) {
            task_start(command_edit_texts_task, D_00404B90, 0, 0, 0);
            pause_function_set(command_edit_menu);
            menu_state_clear();
            command_play_clear();
            menu_page_load(0, 7);
            command_edit_do(10);
            g_menu_step = 1;
        }
        break;
    case 8:
        if (g_menu_flags & 8) {
            practice_setting_apply();
        }
        break;
    case 9:
    case 10:
        break;
    }
}
