/* The memory card code before the network modes (0x300E50-): questions and a check of the card. Working names. */

#include "game/mcard.h"

extern int D_009E97B0;
extern unsigned char D_009E9738;
extern int D_01DFBEB0[3];
extern void func_0032FBA0(void);
extern void func_003433F0(void);
extern void func_003441F0(void);
extern void func_00155A10(void);
extern void func_00155CA0(int);
extern void func_0031E7F0(int, int, int);
extern void func_002099E0(TaskFn, int);

void func_00300F30(void);
void func_00300F90(void);

/* 0x300E50: message 0x1F until a button, or with D_009E97B0 message 0x17 asked; then 0x32FBA0 */
void func_00300E50(void) {
    func_001A4610(2);
    if (D_009E97B0 == 0) {
        func_002FE150(0x1F, TASK(func_0032FBA0));
    } else {
        func_002FE270(0x17, 0, TASK(func_0032FBA0));
    }
}

/* 0x300EB0 */
void func_00300EB0(void) {
    func_00300F30();
    D_009E9738 = 0;
    func_00155A10();
    D_01DFBEB0[0] = 0;
    D_01DFBEB0[1] = 0;
    D_01DFBEB0[2] = 0;
    func_0031E7F0(0, 0, 0);
    func_001A4610(2);
    func_002099E0(func_003433F0, 0);
    func_002FE3D0(0x19, 0, TASK(func_003441F0));
}

/* 0x300F30: frees what the three entries of D_01DFBEB0 hold */
void func_00300F30(void) {
    int i;

    for (i = 0; i < 3; i++) {
        if (D_01DFBEB0[i]) {
            func_00155CA0(D_01DFBEB0[i]);
            D_01DFBEB0[i] = 0;
        }
    }
}

/* 0x300F90: the card screen and a check of the card in slot 1; a card changed asks (0x25) */
void func_00300F90(void) {
    int type;
    int format;
    int result;
    int tries = 0;

    func_001A4610(2);
    D_009E9728 = 1;
    for (;;) {
        sceMcGetInfo(0, 0, &type, 0, &format);
        sceMcSync(0, 0, &result);
        if (type != 2) {
            D_01CB0C20 = 1;
            card_wait_button(0x10, TASK(func_002FDA50));
            return;
        }
        switch (result) {
        case -1:
            if (D_01CB0C20) {
                card_ask(0x25, TASK(func_00300F90), TASK(func_002FDA30));
                return;
            }
            D_01CB0C20 = 1;
        case 0:
            if (format == 0) {
                if (++tries < 5) {
                    continue;
                }
                task_set_next(func_002FDA10);
                return;
            }
            task_set_next(func_002FDA10);
            return;
        case -2:
            if (D_01CB0C20) {
                card_ask(0x25, TASK(func_002FDA10), TASK(func_002FDA30));
            } else {
                D_01CB0C20 = 1;
                continue;
            }
            return;
        default:
            task_set_next(func_002FDA10);
            return;
        }
    }
}
