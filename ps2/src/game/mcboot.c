/* The memory card check at boot (0x2FFF00-): is there a card, is it a PS2 card, is the save on it, is there room.
 * Working names. */

#include "game/mcard.h"

extern int printf(const char *fmt, ...);
extern void sound_drivers_start(void);
extern void task_after_current_set(TaskFn);
extern void task_logos(void);
extern char D_00403150[];         /* "checking mc %s" */

void card_check_type(void);
void card_find_save(void);
void boot_load_check(void);
void boot_load_do(void);
void menu_load_check(void);
void menu_load_find_save(void);
extern void card_load_do(void);

/* 0x2FFF00 */
void boot_card_check_start(void) {
    sound_drivers_start();
    screen_memory_layout(2);
    g_soft_reset_off = 1;
    task_after_current_set(task_logos);
    card_blank_then(card_check_type);
}

/* 0x2FFF50: the check at boot: the card screen, then card_check_type */
void task_card_check(void) {
    screen_memory_layout(2);
    g_soft_reset_off = 1;
    card_blank_then(card_check_type);
}

/* 0x2FFF90: a PS2 card in slot 1, formatted, goes on to card_find_save; no card or not formatted (after 5 tries), on
 * without the card; another kind of card, message 0 and again */
void card_check_type(void) {
    int type;
    int format;
    int result;
    int tries = 0;

    for (;;) {
        sceMcGetInfo(0, 0, &type, 0, &format);
        sceMcSync(0, 0, &result);
        if (type != 0) {
            D_01CB0C20 = 1;
        }
        if (type != 2) {
            card_ask_yes_first(0, 0, TASK(card_check_type));
            return;
        }
        switch (result) {
        case 0:
        case -1:
            if (type != 2) {
                card_ask_yes_first(0, 0, TASK(card_check_type));
                return;
            }
            if (format == 0) {
                if (++tries < 5) {
                    continue;
                }
                task_set_next(card_screen_end);
                return;
            }
            task_set_next(card_find_save);
            return;
        case -2:
            if (type == 2) {
                task_set_next(card_screen_end);
                return;
            }
            card_ask_yes_first(0, 0, TASK(card_check_type));
            return;
        default:
            card_ask_yes_first(0, 0, TASK(card_check_type));
            return;
        }
    }
}

/* 0x3000F0: is the save on the card? Yes, asks whether to load it (0x13); no, and less than 225 KB free, message 1;
 * a card changed asks again (0x23) */
void card_find_save(void) {
    int result;
    int free;
    int type;

    sceMcGetInfo(0, 0, &type, &free, 0);
    sceMcSync(0, 0, &result);
    if (type != 2) {
        card_ask_yes_first(0, 0, TASK(card_find_save));
        return;
    }
    switch (result) {
    case -1:
        card_ask(0x23, TASK(boot_load_check), 0);
        return;
    case 0:
        break;
    case -2:
        task_set_next(card_screen_end);
        return;
    default:
        card_ask_yes_first(0, 0, TASK(card_check_type));
        return;
    }
    printf(D_00403150, D_004030E0);
    sceMcGetDir(0, 0, D_004030E0, 0, -1, 0);
    sceMcSync(0, 0, &result);
    if (result > 0) {
#ifdef KOFXI_PORT                       /* the PC port: it is loaded, without a word. If it cannot be, the game says so, once, and goes on */
        if (card_save_read() > 0) {
            task_set_next(card_screen_end);
        } else {
            card_wait_button(0x11, 0);
        }
#else
        card_ask(0x13, TASK(boot_load_check), 0);
#endif
        return;
    }
    if (free < 0xE1) {
        card_ask_yes_first(1, 0, TASK(card_check_type));
        return;
    }
    task_set_next(card_screen_end);
}

/* 0x300270: "load" was chosen: the same formatted PS2 card still, then message 0xD and the load (0x3003A0) */
void boot_load_check(void) {
    int type;
    int format;
    int result;
    int tries = 0;

    for (;;) {
        sceMcGetInfo(0, 0, &type, 0, &format);
        sceMcSync(0, 0, &result);
        if (type != 2) {
            card_wait_button(0x10, TASK(card_check_type));
            return;
        }
        switch (result) {
        case -1:
        case -2:
            card_ask(0x23, TASK(boot_load_check), 0);
            return;
        case 0:
            if (type != 2) {
                card_wait_button(0x10, TASK(card_check_type));
                return;
            }
            if (format == 0) {
                if (++tries < 5) {
                    continue;
                }
                card_wait_button(0xF, TASK(card_check_type));
                return;
            }
            card_message(0xD, TASK(boot_load_do));
            return;
        default:
            card_wait_button(0x10, TASK(card_check_type));
            return;
        }
    }
}

/* 0x3003A0: loads the save: message 0xE for a while; failed, message 0x11 (or 0xF when the save is gone) */
void boot_load_do(void) {
    int result;

    result = card_save_read();
    if (result > 0) {
        card_message_timed(0xE, 0);
        return;
    }
    sceMcGetDir(0, 0, D_004030E0, 0, -1, 0);
    sceMcSync(0, 0, &result);
    if (result >= -10 && result <= 0) {
        card_wait_button(0xF, TASK(card_check_type));
    } else {
        card_wait_button(0x11, TASK(card_check_type));
    }
}

/* 0x300450 */
void menu_load_start(void) {
    screen_memory_layout(2);
    g_soft_reset_off = 1;
    card_blank_then(menu_load_check);
}

/* 0x300490: as card_check_type, for loading from the menu: on to 0x3005F0 */
void menu_load_check(void) {
    int type;
    int format;
    int result;
    int tries = 0;

    for (;;) {
        sceMcGetInfo(0, 0, &type, 0, &format);
        sceMcSync(0, 0, &result);
        if (type != 0) {
            D_01CB0C20 = 1;
        }
        if (type != 2) {
            card_ask_yes_first(0, 0, TASK(menu_load_start));
            return;
        }
        switch (result) {
        case 0:
        case -1:
            if (type != 2) {
                card_ask_yes_first(0, 0, TASK(menu_load_check));
                return;
            }
            if (format == 0) {
                if (++tries < 5) {
                    continue;
                }
                task_set_next(card_screen_end);
                return;
            }
            task_set_next(menu_load_find_save);
            return;
        case -2:
            if (type == 2) {
                task_set_next(card_screen_end);
                return;
            }
            card_ask_yes_first(0, 0, TASK(menu_load_check));
            return;
        default:
            card_ask_yes_first(0, 0, TASK(menu_load_check));
            return;
        }
    }
}

/* 0x3005F0: as card_find_save, for loading from the menu: a save on the card, message 0xD and the load (0x2FF640); none
 * and less than 225 KB free, message 0x1A */
void menu_load_find_save(void) {
    int result;
    int free;
    int type;

    sceMcGetInfo(0, 0, &type, &free, 0);
    sceMcSync(0, 0, &result);
    if (type != 2) {
        card_ask_yes_first(0, 0, TASK(menu_load_find_save));
        return;
    }
    switch (result) {
    case -1:
        card_ask(0x23, TASK(boot_load_check), 0);
        return;
    case 0:
        if (type != 2) {
            card_ask(0, 0, TASK(menu_load_start));
            return;
        }
        break;
    case -2:
        card_ask(0, 0, TASK(menu_load_start));
        return;
    default:
        card_ask(0, 0, TASK(menu_load_start));
        return;
    }
    sceMcGetDir(0, 0, D_004030E0, 0, -1, 0);
    sceMcSync(0, 0, &result);
    if (result > 0) {
        card_message(0xD, TASK(card_load_do));
        return;
    }
    if (free < 0xE1) {
        card_ask_yes_first(0x1A, 0, TASK(menu_load_start));
        return;
    }
    task_set_next(card_screen_end);
}
