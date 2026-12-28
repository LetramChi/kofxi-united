/* The memory card's tasks for saving, second part (0x2FEE10-): format the card, check there is room. Working names. */

#include "game/mcard.h"

extern void card_save_check_space(void);

void card_save_ask(void);
void card_save_check(void);
void card_format_start(void);
void card_format(void);
void card_save_overwrite_ask(void);

/* 0x2FEE10: "format" was chosen: checks the card is still the same PS2 card, then shows message 3 and formats it */
void card_format_start(void) {
    int type;
    int result = 0;

    sceMcGetInfo(0, 0, &type, 0, 0);
    sceMcSync(0, 0, &result);
    if (type != 2) {
        card_wait_button(0x21, TASK(card_save_ask));
        return;
    }
    if (result == -1) {
        card_ask_yes_first(0x20, TASK(card_save_check), 0);
    } else if (result == -2) {
        card_ask_yes_first(0x20, TASK(card_save_check), 0);
    } else {
        card_message(3, TASK(card_format));
    }
}

/* 0x2FEEE0: formats the card; done, message 4 for a while and on to saving (0x2FF050), failed, message 0x16 */
void card_format(void) {
    int result;

    sceMcFormat(0, 0);
    sceMcSync(0, 0, &result);
    if (result == 0) {
        card_message_timed(4, TASK(card_save_check_space));
    } else {
        card_wait_button(0x16, TASK(card_save_ask));
    }
}

/* 0x2FEF50: a save already on the card asks whether to write over it (message 6); otherwise a card that cannot be used
 * (-5, or below -10) gives message 0x15, one with less than 225 KB free message 0xA, and the rest saves (0x2FF050) */
void card_save_overwrite_ask(void) {
    int type;
    int result;
    int free;

    sceMcGetDir(0, 0, D_004030E0, 0, -1, 0);
    sceMcSync(0, 0, &result);
    if (result > 0) {
        card_ask_yes_first(6, TASK(card_save_check_space), TASK(card_save_ask));
        return;
    }
    sceMcGetInfo(0, 0, &type, &free, 0);
    sceMcSync(0, 0, &result);
    if (result == -5 || result < -10) {
        card_wait_button(0x15, TASK(card_save_ask));
    } else if (free < 0xE1) {
        card_wait_button(0xA, TASK(card_save_ask));
    } else {
        card_save_check_space();
    }
}
