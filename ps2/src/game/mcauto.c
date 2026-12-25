/* The memory card's tasks for the save made at the end of a game (0x2FF690-): only when saving is on. Working names. */

#include "game/mcard.h"

void func_002FF700(void);
void func_002FF940(void);
void func_002FF960(void);
void func_002FFA40(void);
void func_002FFAB0(void);
void func_002FFB30(void);
void func_002FFD60(void);
void func_002FFD70(void);
void func_002FFED0(void);
void func_002FFEE0(void);

/* 0x2FF690: with saving on, the card screen and the checks (0x2FF700); off, straight on */
void func_002FF690(void) {
    if (D_009CB288 == 0) {
        task_set_next(func_002FDA10);
        return;
    }
    func_001A4610(2);
    D_009E9728 = 1;
    D_01CB0C28 = 0;
    func_002FD030();
    func_002FDFA0(func_002FF700);
}

/* 0x2FF700: builds the save and checks the card, as 0x2FEC70 does: a card changed asks (0xC) and writes without asking
 * again (0x2FFAB0); an old save asks whether to write over it (6, 0x2FFB30); not formatted, asks to format (2) */
void func_002FF700(void) {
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
            card_wait_button(9, TASK(func_002FFED0));
            return;
        }
        switch (result) {
        case -1:
            D_01CB0C28 = 1;
            if (D_01CB0C20) {
                func_002FE270(0xC, TASK(func_002FFAB0), TASK(func_002FFED0));
                return;
            }
            sceMcGetDir(0, 0, D_004030E0, 0, -1, 0);
            sceMcSync(0, 0, &result);
            if (result > 0) {
                func_002FE270(6, TASK(func_002FFB30), TASK(func_002FFED0));
                return;
            }
            D_01CB0C20 = 1;
        case 0:
            if (format == 0) {
                if (++tries < 5) {
                    continue;
                }
                func_002FE270(2, TASK(func_002FF960), TASK(func_002FFED0));
                return;
            }
            if (D_01CB0C28) {
                task_set_next(func_002FFAB0);
                return;
            }
            task_set_next(func_002FFB30);
            return;
        case -2:
            if (type == 2) {
                if (D_01CB0C20) {
                    D_01CB0C28 = 1;
                    func_002FE270(0xC, TASK(func_002FF700), TASK(func_002FFED0));
                } else {
                    D_01CB0C20 = 1;
                    continue;
                }
                return;
            }
            card_wait_button(9, TASK(func_002FFED0));
            return;
        default:
            card_wait_button(9, TASK(func_002FFED0));
            return;
        }
    }
}

/* 0x2FF940: "no" to formatting: saving goes off, and on */
void func_002FF940(void) {
    D_009CB288 = 0;
    task_set_next(func_002FDA10);
}

/* 0x2FF960: "format" was chosen: the same PS2 card still, then message 3 and the format (0x2FFA40); a card changed asks
 * again (0xC) and writes without asking about an old save */
void func_002FF960(void) {
    int type;
    int result;

    sceMcGetInfo(0, 0, &type, 0, 0);
    sceMcSync(0, 0, &result);
    if (type != 2) {
        card_wait_button(0x21, TASK(func_002FFED0));
        return;
    }
    if (result == -1) {
        D_01CB0C28 = 1;
        func_002FE270(0xC, TASK(func_002FFAB0), TASK(func_002FF940));
    } else if (result == -2) {
        D_01CB0C28 = 1;
        func_002FE270(0xC, TASK(func_002FFAB0), TASK(func_002FF940));
    } else {
        card_message(3, TASK(func_002FFA40));
    }
}

/* 0x2FFA40: formats the card; done, message 4 for a while and on (0x2FFD60), failed, message 0x16 */
void func_002FFA40(void) {
    int result;

    sceMcFormat(0, 0);
    sceMcSync(0, 0, &result);
    if (result == 0) {
        card_message_timed(4, TASK(func_002FFD60));
    } else {
        card_wait_button(0x16, TASK(func_002FFED0));
    }
}

/* 0x2FFAB0: an old save on the card asks whether to write over it (6); none, on to the write (0x2FFB30) */
void func_002FFAB0(void) {
    int result;

    sceMcGetDir(0, 0, D_004030E0, 0, -1, 0);
    sceMcSync(0, 0, &result);
    if (result > 0) {
        func_002FE270(6, TASK(func_002FFB30), TASK(func_002FFED0));
    } else {
        func_002FDFA0(func_002FFB30);
    }
}

/* 0x2FFB30: the checks before writing: the same formatted PS2 card with room for the save (225 KB, counting what an old
 * save already takes); then the write (0x2FFD60). A card changed asks again (0xC) */
void func_002FFB30(void) {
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
                card_wait_button(9, TASK(func_002FFED0));
                return;
            }
            if (format == 0) {
                if (++tries < 5) {
                    continue;
                }
                func_002FE270(2, TASK(func_002FF960), TASK(func_002FFED0));
                return;
            }
            D_01CB0C28 = 1;
            func_002FE270(0xC, TASK(func_002FFAB0), TASK(func_002FFED0));
            return;
        case 0:
            if (type != 2) {
                card_wait_button(9, TASK(func_002FFED0));
                return;
            }
            if (format == 0) {
                if (++tries < 5) {
                    continue;
                }
                func_002FE270(2, TASK(func_002FF960), TASK(func_002FFED0));
                return;
            }
            if (free < 0xE1) {
                sceMcGetDir(0, 0, D_004030E0, 0, 1, &entry);
                sceMcSync(0, 0, &result);
                if (result > 0) {
                    kb = func_002FEA80();
                    if (kb >= 0 && kb + free < 0xE1) {
                        card_wait_button(0xA, TASK(func_002FFED0));
                        return;
                    }
                    task_set_next(func_002FFD60);
                    return;
                }
                card_wait_button(0xA, TASK(func_002FFED0));
                return;
            }
            task_set_next(func_002FFD60);
            return;
        default:
            card_wait_button(9, TASK(func_002FFED0));
            return;
        }
    }
}

/* 0x2FFD60: message 7, then the write (0x2FFD70) */
void func_002FFD60(void) {
    card_message(7, TASK(func_002FFD70));
}

/* 0x2FFD70: the same checks once more, then writes the save: message 8 for a while, or 0xB if it failed */
void func_002FFD70(void) {
    McDirEntry entry;
    int type;
    int format;
    int result;
    int free;
    int kb;

    sceMcGetInfo(0, 0, &type, &free, &format);
    sceMcSync(0, 0, &result);
    if (type != 2) {
        card_wait_button(9, TASK(func_002FFED0));
        return;
    }
    if (format == 0) {
        func_002FE270(2, TASK(func_002FF960), TASK(func_002FFED0));
        return;
    }
    if (free < 0xE1) {
        sceMcGetDir(0, 0, D_004030E0, 0, 1, &entry);
        sceMcSync(0, 0, &result);
        if (result <= 0) {
            card_wait_button(0xA, TASK(func_002FFED0));
            return;
        }
        kb = func_002FEA80();
        if (kb >= 0 && kb + free < 0xE1) {
            card_wait_button(0xA, TASK(func_002FFED0));
            return;
        }
    }
    if (func_002FE460()) {
        card_message_timed(8, 0);
    } else {
        card_wait_button(0xB, TASK(func_002FFED0));
    }
}

/* 0x2FFED0: "no" to a question: asks (0x2FFEE0) whether to go on without saving */
void func_002FFED0(void) {
    func_002FDFA0(func_002FFEE0);
}

/* 0x2FFEE0: message 0x12: back to the checks (0x2FF700), or saving off (0x2FF940) */
void func_002FFEE0(void) {
    card_ask(0x12, TASK(func_002FF700), TASK(func_002FF940));
}
