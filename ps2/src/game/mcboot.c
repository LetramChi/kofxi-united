/* The memory card check at boot (0x2FFF00-): is there a card, is it a PS2 card, is the save on it, is there room.
 * Working names. */

#include "game/mcard.h"

extern int printf(const char *fmt, ...);
extern void func_0014C2E0(void);
extern void func_00156340(TaskFn);
extern void task_logos(void);
extern char D_00403150[];         /* "checking mc %s" */

void card_check_type(void);
void card_find_save(void);
void func_00300270(void);
void func_003003A0(void);
void func_00300490(void);
void func_003005F0(void);
extern void func_002FF640(void);

/* 0x2FFF00 */
void func_002FFF00(void) {
    func_0014C2E0();
    func_001A4610(2);
    D_009E9728 = 1;
    func_00156340(task_logos);
    func_002FDFA0(card_check_type);
}

/* 0x2FFF50: the check at boot: the card screen, then card_check_type */
void task_card_check(void) {
    func_001A4610(2);
    D_009E9728 = 1;
    func_002FDFA0(card_check_type);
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
            func_002FE270(0, 0, TASK(card_check_type));
            return;
        }
        switch (result) {
        case 0:
        case -1:
            if (type != 2) {
                func_002FE270(0, 0, TASK(card_check_type));
                return;
            }
            if (format == 0) {
                if (++tries < 5) {
                    continue;
                }
                task_set_next(func_002FDA10);
                return;
            }
            task_set_next(card_find_save);
            return;
        case -2:
            if (type == 2) {
                task_set_next(func_002FDA10);
                return;
            }
            func_002FE270(0, 0, TASK(card_check_type));
            return;
        default:
            func_002FE270(0, 0, TASK(card_check_type));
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
        func_002FE270(0, 0, TASK(card_find_save));
        return;
    }
    switch (result) {
    case -1:
        card_ask(0x23, TASK(func_00300270), 0);
        return;
    case 0:
        break;
    case -2:
        task_set_next(func_002FDA10);
        return;
    default:
        func_002FE270(0, 0, TASK(card_check_type));
        return;
    }
    printf(D_00403150, D_004030E0);
    sceMcGetDir(0, 0, D_004030E0, 0, -1, 0);
    sceMcSync(0, 0, &result);
    if (result > 0) {
#ifdef KOFXI_PORT                       /* the PC port: it is loaded, without a word. If it cannot be, the game says so, once, and goes on */
        if (func_002FE770() > 0) {
            task_set_next(func_002FDA10);
        } else {
            card_wait_button(0x11, 0);
        }
#else
        card_ask(0x13, TASK(func_00300270), 0);
#endif
        return;
    }
    if (free < 0xE1) {
        func_002FE270(1, 0, TASK(card_check_type));
        return;
    }
    task_set_next(func_002FDA10);
}

/* 0x300270: "load" was chosen: the same formatted PS2 card still, then message 0xD and the load (0x3003A0) */
void func_00300270(void) {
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
            card_ask(0x23, TASK(func_00300270), 0);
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
            card_message(0xD, TASK(func_003003A0));
            return;
        default:
            card_wait_button(0x10, TASK(card_check_type));
            return;
        }
    }
}

/* 0x3003A0: loads the save: message 0xE for a while; failed, message 0x11 (or 0xF when the save is gone) */
void func_003003A0(void) {
    int result;

    result = func_002FE770();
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
void func_00300450(void) {
    func_001A4610(2);
    D_009E9728 = 1;
    func_002FDFA0(func_00300490);
}

/* 0x300490: as card_check_type, for loading from the menu: on to 0x3005F0 */
void func_00300490(void) {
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
            func_002FE270(0, 0, TASK(func_00300450));
            return;
        }
        switch (result) {
        case 0:
        case -1:
            if (type != 2) {
                func_002FE270(0, 0, TASK(func_00300490));
                return;
            }
            if (format == 0) {
                if (++tries < 5) {
                    continue;
                }
                task_set_next(func_002FDA10);
                return;
            }
            task_set_next(func_003005F0);
            return;
        case -2:
            if (type == 2) {
                task_set_next(func_002FDA10);
                return;
            }
            func_002FE270(0, 0, TASK(func_00300490));
            return;
        default:
            func_002FE270(0, 0, TASK(func_00300490));
            return;
        }
    }
}

/* 0x3005F0: as card_find_save, for loading from the menu: a save on the card, message 0xD and the load (0x2FF640); none
 * and less than 225 KB free, message 0x1A */
void func_003005F0(void) {
    int result;
    int free;
    int type;

    sceMcGetInfo(0, 0, &type, &free, 0);
    sceMcSync(0, 0, &result);
    if (type != 2) {
        func_002FE270(0, 0, TASK(func_003005F0));
        return;
    }
    switch (result) {
    case -1:
        card_ask(0x23, TASK(func_00300270), 0);
        return;
    case 0:
        if (type != 2) {
            card_ask(0, 0, TASK(func_00300450));
            return;
        }
        break;
    case -2:
        card_ask(0, 0, TASK(func_00300450));
        return;
    default:
        card_ask(0, 0, TASK(func_00300450));
        return;
    }
    sceMcGetDir(0, 0, D_004030E0, 0, -1, 0);
    sceMcSync(0, 0, &result);
    if (result > 0) {
        card_message(0xD, TASK(func_002FF640));
        return;
    }
    if (free < 0xE1) {
        func_002FE270(0x1A, 0, TASK(func_00300450));
        return;
    }
    task_set_next(func_002FDA10);
}
