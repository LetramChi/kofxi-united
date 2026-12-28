/* 0x344000-0x344FFF, part 6: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 a[8];
    s8 name[0x100];
    s8 title[0x138];
} R_344D70;
typedef struct {
    s8 a[0x100];
    s8 b[0x1240];
} S2_344D70;

extern R_344D70 *D_003D3FC0;
extern R_344D70 *D_003D4000;
extern S2_344D70 *D_003D4040;
extern s16 g_task_count;
extern s32 D_01DE42E0[];
extern s32 D_01DE42F8;
extern s32 D_01DE42FC;
extern s32 D_01DE4300;

extern s32 strcmp(s8 *, s8 *);
extern void task_set_with_next(void (*)(void), void (*)(void));
extern void network_top_menu_open_slide(void);
extern void network_settings_link(void);
extern void network_settings_pick_message(void);
extern void network_format_ask(void);
extern void task_set_next(void (*)(void));

/* 0x344D70 */
void network_settings_link(void) {
    s32 j, i;
    for (i = 0; i < D_01DE42F8; i++) {
        D_01DE42E0[i] = 2;
        for (j = 0; j < D_01DE42FC; j++) {
            if (strcmp(D_003D3FC0[j].name, D_003D4040[i].a) == 0) {
                break;
            }
        }
        if (j < D_01DE42FC) {
            D_01DE42E0[i]--;
        }
        for (j = 0; j < D_01DE4300; j++) {
            if (strcmp(D_003D4000[j].name, D_003D4040[i].b) == 0) {
                break;
            }
        }
        if (j < D_01DE4300) {
            D_01DE42E0[i]--;
        }
    }
    for (i = 0; i < D_01DE42F8; i++) {
        if (D_01DE42E0[i] == 0) {
            task_set_next(network_settings_pick_message);
            return;
        }
    }
    g_task_count = 0x36;
    task_set_with_next(network_format_ask, network_top_menu_open_slide);
}
