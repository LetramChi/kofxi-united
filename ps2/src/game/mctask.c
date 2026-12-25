/* The memory card's tasks for saving (0x2FEC10-): check the card, ask, format, write. Working names. */

#include "game/mcard.h"

extern void func_002FF050(void);

void func_002FEC50(void);
void func_002FEC70(void);
void func_002FEE10(void);
void func_002FEEE0(void);
void func_002FEF50(void);

/* 0x2FEC10 */
void func_002FEC10(void) {
    func_001A4610(2);
    D_009E9728 = 1;
    func_002FD030();
    func_002FDFA0(func_002FEC50);
}

/* 0x2FEC50: asks again (message 0x14) whether to save */
void func_002FEC50(void) {
    func_002FE270(0x14, TASK(func_002FEC70), 0);
}

/* 0x2FEC70: builds the save and checks the card in slot 1: a PS2 card that is formatted goes on to 0x2FEF50; one not
 * formatted after 5 tries asks to format it (0x2FEE10); a card changed since the last check asks again */
void func_002FEC70(void) {
    int type;
    int format;
    int result;
    int tries = 0;

    save_build();
    for (;;) {
        sceMcGetInfo(0, 0, &type, 0, &format);
        sceMcSync(0, 0, &result);
        if (type != 2) {
            D_01CB0C20 = 1;
            card_wait_button(9, TASK(func_002FEC50));
            return;
        }
        switch (result) {
        case -1:
            if (D_01CB0C20) {
                func_002FE270(0x20, TASK(func_002FEC70), 0);
                return;
            }
            D_01CB0C20 = 1;
        case 0:
            if (format == 0) {
                if (++tries < 5) {
                    continue;
                }
                func_002FE270(2, TASK(func_002FEE10), TASK(func_002FEC50));
                return;
            }
            task_set_next(func_002FEF50);
            return;
        case -2:
            if (type == 2) {
                if (D_01CB0C20) {
                    func_002FE270(0x20, TASK(func_002FEC70), 0);
                } else {
                    D_01CB0C20 = 1;
                    continue;
                }
            } else {
                card_wait_button(9, TASK(func_002FEC50));
            }
            D_01CB0C20 = 1;
            return;
        default:
            card_wait_button(9, TASK(func_002FEC50));
            return;
        }
    }
}
