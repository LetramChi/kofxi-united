/* 0x209000-0x209FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 p[0x54];
    s32 on;
    s32 n;
} G_2097A0;

extern G_2097A0 *D_01C09BF8;
extern s32 main_menu_column;
extern s32 main_menu_row;
extern s8 D_003EF820;
extern s8 D_01DDE818;
extern s8 D_01DDE820;

extern s32 task_set(s32);
extern s8 *func_00155B50(s8 *, s8 *, s32, s32, s8 *);
extern void func_00155A10(void);
extern void func_00209730(void);
extern void func_002097A0(void);
extern void func_00331180();
extern void func_00331760();
extern void task_set_next(s32);

/* 0x209730 */
void func_00209730(void) {
    func_00155A10();
    D_01DDE818 = 0;
    main_menu_row = 4;
    main_menu_column = 0;
    D_01DDE820 = 1;
    task_set((s32)func_00331760);
    func_00155B50((s8 *)func_00331180, &D_003EF820, 0, 0x34, 0);
}

/* 0x2097A0 */
void func_002097A0(void) {
    switch (D_01C09BF8->on) {
    case 0:
        D_01C09BF8->n = 0;
        D_01C09BF8->on = 1;
        break;
    case 1:
        D_01C09BF8->n++;
        if (D_01C09BF8->n > 16) {
            func_00209730();
        }
        break;
    default:
        func_00209730();
        break;
    }
}

/* 0x2099D0 */
void task_set_next(s32 arg0) {
    task_set(arg0);
}
