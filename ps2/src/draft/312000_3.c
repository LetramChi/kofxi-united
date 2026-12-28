/* 0x312000-0x312FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
} N_312490;

extern N_312490 D_01DA29C0;
extern N_312490 D_01DA29D0;
extern s32 g_command_list_page;
extern s32 g_command_list_chosen;
extern s8 D_00403780[];

extern s32 scePrintf(s8 *, ...);
extern s32 game_memcmp(N_312490 *, N_312490 *, u32);
extern s32 func_00273E90(N_312490 *);
extern s32 network_cable_check(void);
extern void *memcpy(void *, void *, u32);
extern void command_list_set(u8, u32);
extern void patch_check_poll(void);
extern void patch_check_done(void);
extern void patch_progress_set(s32, s32);
extern void task_set_next(void (*)(void));

/* 0x312250 */
void command_list_set(u8 arg0, u32 arg1) {
    s32 var_a1;

    var_a1 = arg1;
    if (0xFF == ((u16)var_a1 & 0xFF)) {
        if ((s32)g_command_list_chosen == (s16)arg0) {
            var_a1 = (u8)g_command_list_page;
        } else {
            var_a1 = 0;
        }
    }
    g_command_list_chosen = 0xFF & (u16)arg0;
    g_command_list_page = ((u16)var_a1 & 0xFF);
}

/* 0x312490 */
void patch_check_poll(void) {
    D_01DA29D0.d = 0;
    if (func_00273E90(&D_01DA29D0)) {
        *(s32 *)1 = 1;
    }
    if (game_memcmp(&D_01DA29C0, &D_01DA29D0, 16)) {
        scePrintf(D_00403780, D_01DA29D0.a, D_01DA29D0.b, D_01DA29D0.c);
        memcpy(&D_01DA29C0, &D_01DA29D0, 16);
    }
    switch (D_01DA29D0.a) {
    case 5:
        task_set_next(patch_check_done);
        break;
    case 6:
    case 7:
        patch_progress_set(10, D_01DA29D0.b);
        break;
    }
    if (network_cable_check() < 0) {
        patch_progress_set(16, 0);
    }
}
