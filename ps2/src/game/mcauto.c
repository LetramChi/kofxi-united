/* The memory card's tasks for the save made at the end of a game (0x2FF690-): only when saving is on. Working names. */

#include "game/mcard.h"

#ifdef KOFXI_PORT
extern void port_save(void);
#endif

void autosave_check(void);
void autosave_turn_off(void);
void autosave_format_start(void);
void autosave_format(void);
void autosave_overwrite_ask(void);
void autosave_check_space(void);
void autosave_message(void);
void autosave_do(void);
void autosave_refused(void);
void autosave_without_saving_ask(void);

/* 0x2FF690: with saving on, the card screen and the checks (0x2FF700); off, straight on */
void autosave_start(void) {
#ifdef KOFXI_PORT                       /* the PC port: always, and nothing is seen (port/src/saved.c) */
    port_save();
    task_set_next(card_screen_end);
    return;
#endif
    if (g_autosave == 0) {
        task_set_next(card_screen_end);
        return;
    }
    screen_memory_layout(2);
    g_soft_reset_off = 1;
    D_01CB0C28 = 0;
    card_buffer_set();
    card_blank_then(autosave_check);
}

/* 0x2FF700: builds the save and checks the card, as 0x2FEC70 does: a card changed asks (0xC) and writes without asking
 * again (0x2FFAB0); an old save asks whether to write over it (6, 0x2FFB30); not formatted, asks to format (2) */
void autosave_check(void) {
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
            card_wait_button(9, TASK(autosave_refused));
            return;
        }
        switch (result) {
        case -1:
            D_01CB0C28 = 1;
            if (D_01CB0C20) {
                card_ask_yes_first(0xC, TASK(autosave_overwrite_ask), TASK(autosave_refused));
                return;
            }
            sceMcGetDir(0, 0, D_004030E0, 0, -1, 0);
            sceMcSync(0, 0, &result);
            if (result > 0) {
                card_ask_yes_first(6, TASK(autosave_check_space), TASK(autosave_refused));
                return;
            }
            D_01CB0C20 = 1;
        case 0:
            if (format == 0) {
                if (++tries < 5) {
                    continue;
                }
                card_ask_yes_first(2, TASK(autosave_format_start), TASK(autosave_refused));
                return;
            }
            if (D_01CB0C28) {
                task_set_next(autosave_overwrite_ask);
                return;
            }
            task_set_next(autosave_check_space);
            return;
        case -2:
            if (type == 2) {
                if (D_01CB0C20) {
                    D_01CB0C28 = 1;
                    card_ask_yes_first(0xC, TASK(autosave_check), TASK(autosave_refused));
                } else {
                    D_01CB0C20 = 1;
                    continue;
                }
                return;
            }
            card_wait_button(9, TASK(autosave_refused));
            return;
        default:
            card_wait_button(9, TASK(autosave_refused));
            return;
        }
    }
}

/* 0x2FF940: "no" to formatting: saving goes off, and on */
void autosave_turn_off(void) {
    g_autosave = 0;
    task_set_next(card_screen_end);
}

/* 0x2FF960: "format" was chosen: the same PS2 card still, then message 3 and the format (0x2FFA40); a card changed asks
 * again (0xC) and writes without asking about an old save */
void autosave_format_start(void) {
    int type;
    int result;

    sceMcGetInfo(0, 0, &type, 0, 0);
    sceMcSync(0, 0, &result);
    if (type != 2) {
        card_wait_button(0x21, TASK(autosave_refused));
        return;
    }
    if (result == -1) {
        D_01CB0C28 = 1;
        card_ask_yes_first(0xC, TASK(autosave_overwrite_ask), TASK(autosave_turn_off));
    } else if (result == -2) {
        D_01CB0C28 = 1;
        card_ask_yes_first(0xC, TASK(autosave_overwrite_ask), TASK(autosave_turn_off));
    } else {
        card_message(3, TASK(autosave_format));
    }
}

/* 0x2FFA40: formats the card; done, message 4 for a while and on (0x2FFD60), failed, message 0x16 */
void autosave_format(void) {
    int result;

    sceMcFormat(0, 0);
    sceMcSync(0, 0, &result);
    if (result == 0) {
        card_message_timed(4, TASK(autosave_message));
    } else {
        card_wait_button(0x16, TASK(autosave_refused));
    }
}

/* 0x2FFAB0: an old save on the card asks whether to write over it (6); none, on to the write (0x2FFB30) */
void autosave_overwrite_ask(void) {
    int result;

    sceMcGetDir(0, 0, D_004030E0, 0, -1, 0);
    sceMcSync(0, 0, &result);
    if (result > 0) {
        card_ask_yes_first(6, TASK(autosave_check_space), TASK(autosave_refused));
    } else {
        card_blank_then(autosave_check_space);
    }
}

/* 0x2FFB30: the checks before writing: the same formatted PS2 card with room for the save (225 KB, counting what an old
 * save already takes); then the write (0x2FFD60). A card changed asks again (0xC) */
void autosave_check_space(void) {
    McDirEntry entry;
    int result;
    int type;
    int free;
    int format;
    int tries = 0;
    int kb;

    for (;;) {
        sceMcGetInfo(0, 0, &type, &free, &format);
        sceMcSync(0, 0, &result);
        switch (result) {
        case -1:
        case -2:
            if (type != 2) {
                card_wait_button(9, TASK(autosave_refused));
                return;
            }
            if (format == 0) {
                if (++tries < 5) {
                    continue;
                }
                card_ask_yes_first(2, TASK(autosave_format_start), TASK(autosave_refused));
                return;
            }
            D_01CB0C28 = 1;
            card_ask_yes_first(0xC, TASK(autosave_overwrite_ask), TASK(autosave_refused));
            return;
        case 0:
            if (type != 2) {
                card_wait_button(9, TASK(autosave_refused));
                return;
            }
            if (format == 0) {
                if (++tries < 5) {
                    continue;
                }
                card_ask_yes_first(2, TASK(autosave_format_start), TASK(autosave_refused));
                return;
            }
            if (free < 0xE1) {
                sceMcGetDir(0, 0, D_004030E0, 0, 1, &entry);
                sceMcSync(0, 0, &result);
                if (result > 0) {
                    kb = card_save_space_needed();
                    if (kb >= 0 && kb + free < 0xE1) {
                        card_wait_button(0xA, TASK(autosave_refused));
                        return;
                    }
                    task_set_next(autosave_message);
                    return;
                }
                card_wait_button(0xA, TASK(autosave_refused));
                return;
            }
            task_set_next(autosave_message);
            return;
        default:
            card_wait_button(9, TASK(autosave_refused));
            return;
        }
    }
}

/* 0x2FFD60: message 7, then the write (0x2FFD70) */
void autosave_message(void) {
    card_message(7, TASK(autosave_do));
}

/* 0x2FFD70: the same checks once more, then writes the save: message 8 for a while, or 0xB if it failed */
void autosave_do(void) {
    McDirEntry entry;
    int type;
    int format;
    int result;
    int free;
    int kb;

    sceMcGetInfo(0, 0, &type, &free, &format);
    sceMcSync(0, 0, &result);
    if (type != 2) {
        card_wait_button(9, TASK(autosave_refused));
        return;
    }
    if (format == 0) {
        card_ask_yes_first(2, TASK(autosave_format_start), TASK(autosave_refused));
        return;
    }
    if (free < 0xE1) {
        sceMcGetDir(0, 0, D_004030E0, 0, 1, &entry);
        sceMcSync(0, 0, &result);
        if (result <= 0) {
            card_wait_button(0xA, TASK(autosave_refused));
            return;
        }
        kb = card_save_space_needed();
        if (kb >= 0 && kb + free < 0xE1) {
            card_wait_button(0xA, TASK(autosave_refused));
            return;
        }
    }
    if (card_save_write()) {
        card_message_timed(8, 0);
    } else {
        card_wait_button(0xB, TASK(autosave_refused));
    }
}

/* 0x2FFED0: "no" to a question: asks (0x2FFEE0) whether to go on without saving */
void autosave_refused(void) {
    card_blank_then(autosave_without_saving_ask);
}

/* 0x2FFEE0: message 0x12: back to the checks (0x2FF700), or saving off (0x2FF940) */
void autosave_without_saving_ask(void) {
    card_ask(0x12, TASK(autosave_check), TASK(autosave_turn_off));
}
