/* The memory card's tasks for saving (0x2FEC10-): check the card, ask, format, write. Working names. */

#include "game/mcard.h"

extern void card_save_check_space(void);

void card_save_ask(void);
void card_save_check(void);
void card_format_start(void);
void card_format(void);
void card_save_overwrite_ask(void);

/* 0x2FEC10 */
void card_save_start(void) {
    screen_memory_layout(2);
    g_soft_reset_off = 1;
    card_buffer_set();
    card_blank_then(card_save_ask);
}

/* 0x2FEC50: asks again (message 0x14) whether to save */
void card_save_ask(void) {
    card_ask_yes_first(0x14, TASK(card_save_check), 0);
}

/* 0x2FEC70: builds the save and checks the card in slot 1: a PS2 card that is formatted goes on to 0x2FEF50; one not
 * formatted after 5 tries asks to format it (0x2FEE10); a card changed since the last check asks again */
void card_save_check(void) {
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
            card_wait_button(9, TASK(card_save_ask));
            return;
        }
        switch (result) {
        case -1:
            if (D_01CB0C20) {
                card_ask_yes_first(0x20, TASK(card_save_check), 0);
                return;
            }
            D_01CB0C20 = 1;
        case 0:
            if (format == 0) {
                if (++tries < 5) {
                    continue;
                }
                card_ask_yes_first(2, TASK(card_format_start), TASK(card_save_ask));
                return;
            }
            task_set_next(card_save_overwrite_ask);
            return;
        case -2:
            if (type == 2) {
                if (D_01CB0C20) {
                    card_ask_yes_first(0x20, TASK(card_save_check), 0);
                } else {
                    D_01CB0C20 = 1;
                    continue;
                }
            } else {
                card_wait_button(9, TASK(card_save_ask));
            }
            D_01CB0C20 = 1;
            return;
        default:
            card_wait_button(9, TASK(card_save_ask));
            return;
        }
    }
}
