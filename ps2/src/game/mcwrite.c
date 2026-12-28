/* The memory card's tasks for saving, last part (0x2FF050-): the last check before writing, the write, and the start of
 * loading. Working names. */

#include "game/mcard.h"

extern void card_save_ask(void);
extern void card_save_check(void);
extern void card_format_start(void);

void card_save_do(void);
void card_load_ask(void);
void card_load_check(void);
void card_load_find_save(void);
void card_load_check_again(void);
void card_load_do(void);

/* 0x2FF050: the last check before writing: the same PS2 card, formatted, and room for the save (225 KB, counting what an
 * old save already takes); then message 7 and the write (0x2FF1B0) */
void card_save_check_space(void) {
    int type;
    int format;
    int result;
    int free;
    int kb;

    sceMcGetInfo(0, 0, &type, &free, &format);
    sceMcSync(0, 0, &result);
    if (type != 2) {
        card_wait_button(9, TASK(card_save_ask));
        return;
    }
    if (result == -2 || result == -1) {
        card_ask_yes_first(0x20, TASK(card_save_check), 0);
        return;
    }
    if (format == 0) {
        card_ask_yes_first(2, TASK(card_format_start), 0);
        return;
    }
    if (free < 0xE1) {
        sceMcGetDir(0, 0, D_004030E0, 0, -1, 0);
        sceMcSync(0, 0, &result);
        if (result <= 0) {
            card_wait_button(0xA, TASK(card_save_ask));
            return;
        }
        kb = card_save_space_needed();
        if (kb >= 0 && kb + free < 0xE1) {
            card_wait_button(0xA, TASK(card_save_ask));
            return;
        }
    }
    card_message(7, TASK(card_save_do));
}

/* 0x2FF1B0: writes the save: message 8 for a while if it went well, message 0xB until a button if not */
void card_save_do(void) {
    if (card_save_write()) {
        card_message_timed(8, 0);
    } else {
        card_wait_button(0xB, 0);
    }
}

/* 0x2FF1F0: starts loading: the card screen, then asks (0x2FF230) */
void card_load_start(void) {
    screen_memory_layout(2);
    g_soft_reset_off = 1;
    card_buffer_set();
    card_blank_then(card_load_ask);
}

/* 0x2FF230: asks (message 0x22) whether to load */
void card_load_ask(void) {
    card_ask_yes_first(0x22, TASK(card_load_check), 0);
}

/* 0x2FF250: checks the card in slot 1 for loading, as 0x2FEC70 does for saving: a formatted PS2 card goes on to
 * 0x2FF3D0; not formatted after 5 tries, message 0xF; a card changed since the last check asks again (0x23) */
void card_load_check(void) {
    int type;
    int format;
    int result;
    int tries = 0;

    for (;;) {
        sceMcGetInfo(0, 0, &type, 0, &format);
        sceMcSync(0, 0, &result);
        if (type != 2) {
            D_01CB0C20 = 1;
            card_wait_button(0x10, TASK(card_load_ask));
            return;
        }
        switch (result) {
        case -1:
            if (D_01CB0C20) {
                card_ask_yes_first(0x23, TASK(card_load_check), 0);
                return;
            }
            D_01CB0C20 = 1;
        case 0:
            if (format == 0) {
                if (++tries < 5) {
                    continue;
                }
                card_wait_button(0xF, TASK(card_load_ask));
                return;
            }
            task_set_next(card_load_find_save);
            return;
        case -2:
            if (D_01CB0C20) {
                card_ask_yes_first(0x23, TASK(card_load_check), 0);
            } else {
                D_01CB0C20 = 1;
                continue;
            }
            return;
        default:
            card_wait_button(0x10, TASK(card_load_ask));
            return;
        }
        return;
    }
}

/* 0x2FF3D0: is there a save on the card? None, message 0xF; the card cannot be read, 0x11; one, on to 0x2FF470 */
void card_load_find_save(void) {
    int result;

    sceMcGetDir(0, 0, D_004030E0, 0, -1, 0);
    sceMcSync(0, 0, &result);
    if (result < -10) {
        card_wait_button(0x11, TASK(card_load_ask));
    } else if (result <= 0) {
        card_wait_button(0xF, TASK(card_load_ask));
    } else {
        task_set_next(card_load_check_again);
    }
}

/* 0x2FF470: the same checks again just before loading, then message 0xD and the load (0x2FF640) */
void card_load_check_again(void) {
    int type;
    int format;
    int result;
    int tries = 0;

    for (;;) {
        sceMcGetInfo(0, 0, &type, 0, &format);
        sceMcSync(0, 0, &result);
        if (type != 2) {
            card_wait_button(0x10, TASK(card_load_ask));
            return;
        }
        switch (result) {
        case -1:
            card_ask_yes_first(0x23, TASK(card_load_check), 0);
            return;
        case 0:
            if (format == 0) {
                if (++tries < 5) {
                    continue;
                }
                card_wait_button(0xF, TASK(card_load_ask));
                return;
            }
            sceMcGetDir(0, 0, D_004030E0, 0, -1, 0);
            sceMcSync(0, 0, &result);
            if (result < -10) {
                card_wait_button(0x11, TASK(card_load_ask));
                return;
            }
            if (result <= 0) {
                card_wait_button(0xF, TASK(card_load_ask));
                return;
            }
            card_message(0xD, TASK(card_load_do));
            return;
        case -2:
            if (D_01CB0C20) {
                card_ask_yes_first(0x23, TASK(card_load_check), 0);
            } else {
                D_01CB0C20 = 1;
                continue;
            }
            return;
        default:
            card_wait_button(0x10, TASK(card_load_ask));
            return;
        }
        return;
    }
}

/* 0x2FF640: loads the save: message 0xE for a while if it went well, message 0x11 until a button if not */
void card_load_do(void) {
    if (card_save_read() > 0) {
        card_message_timed(0xE, 0);
    } else {
        card_wait_button(0x11, TASK(card_load_ask));
    }
}
