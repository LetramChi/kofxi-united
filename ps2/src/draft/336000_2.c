/* 0x336000-0x336FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 a[0x214];
    s32 v214;
    s8 b[0x27C];
    s32 v494;
} O_336FE0;

extern s16 save_unlock_mask;
extern s32 D_009BD590;
extern s32 D_009BDA70;
extern s32 D_01D4D918;
extern s32 D_01DDE8D8;
extern s32 main_menu_column;
extern s32 main_menu_row;
extern s8 D_004049E8[];
extern s8 D_009BEC40[];
extern s8 D_009CB290[];
extern s8 D_01DDE818;
extern s8 save_challenges[];
extern s8 save_gallery[];
extern u8 D_009CB240;
extern u8 D_009CB241;
extern u8 D_009CB242;
extern u8 D_009CB244;
extern u8 D_009E9738;
extern u8 game_mode;

extern s32 func_0013E7F0(O_336FE0 *, s32);
extern s32 func_001A3DB0(s8 *, s32);
extern s32 func_00336C10();
extern s32 func_00336CA0();
extern s32 func_00336D00();
extern s32 func_00336E10();
extern s32 func_00336FE0(O_336FE0 *);
extern s32 memcpy(s8 *, s32, s32);
extern s32 memset(s8 *, s32, s32);
extern s32 syFree(s32);
extern s32 syMalloc(s32);
extern u8 func_0018A9F0(O_336FE0 *, s32);
extern void func_0013C3F0(O_336FE0 *);
extern void func_00140740(s32, O_336FE0 *);
extern void func_00208290(s32);
extern void func_00336500(s32);
extern void func_00336D50(void);
extern void func_00337230(O_336FE0 *);

/* 0x336500 */
void func_00336500(s32 arg0) {
    D_01DDE818 = 0;
    main_menu_row = 0;
    main_menu_column = 0;
    func_00208290(arg0);
}

/* 0x336D50 */
void func_00336D50(void) {
    s32 temp_v0;

    func_00336C10();
    func_00336CA0();
    func_00336D00();
    func_00336E10();
    memset(save_gallery, 0, 0x4A);
    memset(D_009BEC40, 0, 6);
    memset(save_challenges, 0, 0x2A);
    save_unlock_mask = 0;
    temp_v0 = syMalloc(0x20000);
    func_001A3DB0(D_004049E8, temp_v0);
    memcpy(D_009CB290, temp_v0, 0x1CC24);
    syFree(temp_v0);
}

/* 0x336FE0 */
s32 func_00336FE0(O_336FE0 *o) {
    if (game_mode != 8) {
        return 1;
    }
    if (D_009E9738 || D_009BD590) {
        return 0;
    }
    if (D_009CB240 == 0) {
        if (D_009CB241 == 11) {
            return 1;
        }
    } else {
        return 1;
    }
    func_00337230(o);
    if (D_009CB242 == 7) {
        return 1;
    }
    switch (D_009CB244) {
    case 1:
        switch (D_009CB241) {
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            break;
        default:
            if (D_01D4D918 & 4) {
                func_0013C3F0(o);
            }
            break;
        }
        break;
    case 3:
        func_0013C3F0(o);
        break;
    case 5:
    case 6:
        if (!(o->v494 & 0x400)) {
            func_0013C3F0(o);
        }
        break;
    case 2:
        if (D_01DDE8D8 > 0) {
            D_01DDE8D8--;
            func_0013C3F0(o);
        }
        break;
    case 7:
        if (o->v494 & 1) {
            if (D_009BDA70 & 1) {
                if (func_0018A9F0(o, 0) != 0xFF && func_0013E7F0(o, 0)) {
                    o->v214 = 1;
                    func_00140740(9, o);
                }
            } else {
                if (func_0018A9F0(o, 1) != 0xFF && func_0013E7F0(o, 1)) {
                    o->v214 = 1;
                    func_00140740(10, o);
                }
            }
        }
        break;
    case 0:
    case 4:
        break;
    }
    return 0;
}
