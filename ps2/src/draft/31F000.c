/* 0x31F000-0x31FFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef int __attribute__((mode(TI))) s128_1A0F90;

extern s32 D_009BE470;
extern s32 D_009BE688;
extern s32 D_009E9728;
extern s32 D_01DA2A20[];
extern s32 D_01DA2A40[];
extern s32 D_01DA2A80[];
extern u64 D_01DA2A30[];
extern u8 D_009BDAE0;
extern u8 D_009E9738;
extern u8 progressive_asked;

extern s32 func_0012EE10();
extern s32 func_0014C6E0();
extern s32 func_001522E0();
extern s32 func_00154AB0();
extern s32 func_00155DD0();
extern s32 func_00155FE0();
extern s32 func_001721E0();
extern s32 func_001726B0();
extern s32 func_001739C0();
extern s32 func_00174750();
extern s32 func_00303750();
extern s32 func_00303830();
extern s32 func_003059F0();
extern void func_00102810(s32, void *);
extern void func_0010CEE0(s32);
extern void func_001503A0(void);
extern void func_001507A0(void);
extern void func_00154700(void);
extern void func_00155A10(void);
extern void func_00156280(void (*)(void), s32, s32, s32, s32);
extern void func_00156350(void (*)(void), void (*)(void));
extern void func_00163C50(void);
extern void func_001717D0(void);
extern void func_001738A0(void);
extern void func_00175EB0(void);
extern void func_001762F0(void);
extern void func_0017B6B0(void);
extern void func_0018D430(void);
extern void func_00193D60(void);
extern void func_002FFF00(void);
extern void func_00300450(void);
extern void func_003007F0(void);
extern void func_00303670(void);
extern void func_0031F0A0(f32);
extern void func_0031F300(void);
extern void func_0031F390(void);
extern void func_003441F0(void);
extern void game_options_default(void);
extern void progressive_check(void);
extern void task_card_check(void);
extern void task_logos(void);
#ifdef KOFXI_PORT
extern int port_to_menu;
extern void func_0032FAF0(void);
#endif

/* 0x31F0A0 */
void func_0031F0A0(f32 f) {
    *(s128_1A0F90 *)D_01DA2A20 = 0;
    D_01DA2A20[0] = 0x10000005;
    D_01DA2A30[0] = (u64)0x8001 | (u64)0x40234000 << 32;
    D_01DA2A30[1] = 0x5151;
    D_01DA2A40[0] = 0;
    D_01DA2A40[1] = 0;
    D_01DA2A40[2] = 0;
    D_01DA2A40[3] = 128.0f * f;
    D_01DA2A40[4] = 0x6C00;
    D_01DA2A40[5] = 0x7200;
    D_01DA2A40[6] = -1;
    D_01DA2A40[7] = 0;
    D_01DA2A40[8] = 0;
    D_01DA2A40[9] = 0;
    D_01DA2A40[10] = 0;
    D_01DA2A40[11] = 128.0f * f;
    D_01DA2A40[12] = 0x9400;
    D_01DA2A40[13] = 0x8E00;
    D_01DA2A40[14] = -1;
    D_01DA2A40[15] = 0;
    *(s128_1A0F90 *)D_01DA2A80 = 0;
    D_01DA2A80[0] = 0x70000000;
    func_0010CEE0(0);
    func_00102810(D_009BE688, D_01DA2A20);
    while (*(volatile s32 *)0x1000A000 & 0x100)
        ;
}

/* 0x31F1F0 */
void progressive_check(void) {
    func_001503A0();
    func_001507A0();
    func_00303670();
    game_options_default();
    func_00154700();
    func_001762F0();
    func_00175EB0();
    func_0018D430();
    if (D_009BE470) {
        D_009BDAE0 |= 2;
        func_00156350(func_00300450, func_003441F0);
    } else {
        D_009E9728 = 1;
        if (progressive_asked) {
            func_00156350(func_003007F0, func_002FFF00);
        } else {
#ifdef KOFXI_PORT       /* back from the arcade version: the main menu, as from the title */
            if (port_to_menu) {
                D_009BDAE0 |= 2;
                D_009E9728 = 0;
                func_00156350(task_card_check, func_0032FAF0);
            } else
#endif
            func_00156350(task_card_check, task_logos);
        }
    }
    func_00155A10();
    func_00193D60();
    func_001738A0();
    func_001717D0();
    func_00163C50();
}

/* 0x31F300 */
void func_0031F300(void) {
    func_001507A0();
    func_00303670();
    func_00154700();
    func_001762F0();
    func_00175EB0();
    func_0018D430();
    func_00156280(func_0017B6B0, 0, 0, 0, 0);
    func_00155A10();
    func_00193D60();
    func_001738A0();
    func_001717D0();
    func_00163C50();
}

/* 0x31F390 */
void func_0031F390(void) {
    if (D_009E9738 != 0) {
        func_003059F0();
    }
    if (D_009E9738 == 0) {
        func_001721E0();
        func_00154AB0();
    }
    if (D_009E9738 == 0) {
        func_00174750();
    }
    func_0014C6E0();
    func_00303750();
    func_00155FE0();
    func_00155DD0();
    if (D_009E9738 == 0) {
        func_00303830();
        func_001522E0();
        func_0012EE10();
        func_001739C0();
    }
    if (D_009E9738 == 0) {
        func_001726B0();
    }
}
