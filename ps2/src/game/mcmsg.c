/* The memory card's message tasks (0x2FDA10-): small tasks that wait for a button or a timer and go on to the task they
 * were given. Working names. */

#include "game/mcard.h"

extern TaskFn next_task;
extern unsigned char D_01CB0C40;       /* what the card screen shows */
extern unsigned short D_009BEA22;      /* 1P buttons pressed this frame (pads + 2) */
extern unsigned short D_009BEA2E;      /* 2P buttons pressed this frame */
extern void func_00344840(void);
extern void func_003441F0(void);
extern void func_00300EB0(void);
extern unsigned short func_001A3420(int, int, int);   /* buttons pressed on the pads */
extern void func_0014E3F0(int, int);                   /* a sound effect */
extern void func_001A4740(unsigned short);             /* shows a message of the card screen */
extern void func_0031E7F0(int, int, int);
extern unsigned char game_mode;

#define PAD_LEFT_RIGHT 0x00A0
#define PAD_CIRCLE 0x2000
#define PAD_CROSS 0x4000

/* 0x2FDA10 */
void func_002FDA10(void) {
    D_009E9728 = 0;
    task_set_next(next_task);
}

/* 0x2FDA30 */
void func_002FDA30(void) {
    D_009E9728 = 0;
    task_set_next(func_003441F0);
}

/* 0x2FDA50 */
void func_002FDA50(void) {
    D_009E9728 = 0;
    task_set_next(func_00344840);
}

/* 0x2FDA70 */
void func_002FDA70(void) {
    D_009E9728 = 0;
    task_set_next(func_00300EB0);
}

/* 0x2FDA90: counts down, and goes on while the count is not over (as the code does: the opposite of 0x2FDAE0) */
void func_002FDA90(void) {
    D_01DFBE80.timer--;
    if (D_01DFBE80.timer != 0) {
        task_set_next(D_01DFBE80.next);
    }
}

/* 0x2FDAE0: shows a message for so many frames */
void func_002FDAE0(void) {
    D_01CB0C40 |= 1;
    D_01DFBE80.timer--;
    if (D_01DFBE80.timer == 0) {
        task_set_next(D_01DFBE80.next);
    }
}

/* 0x2FDB40: shows a message until Circle */
void func_002FDB40(void) {
    unsigned short pressed = func_001A3420(3, 0, 0);
    D_01CB0C40 |= 1;
    if (pressed & PAD_CIRCLE) {
        func_0014E3F0(0x126, 0);
        task_set_next(D_01DFBE80.next);
    }
}

/* 0x2FDBA0: a yes/no question: left or right moves the answer, Circle takes it */
void func_002FDBA0(void) {
    unsigned short pressed = func_001A3420(3, 0, 0);
    if (D_01DFBE80.timer) {
        D_01CB0C40 |= 5;
    } else {
        D_01CB0C40 |= 3;
    }
    if (pressed & PAD_LEFT_RIGHT) {
        func_0014E3F0(0x125, 0);
        if (D_01DFBE80.timer) {
            D_01DFBE80.timer = 0;
        } else {
            D_01DFBE80.timer = 1;
        }
    }
    if (pressed & PAD_CIRCLE) {
        if (D_01DFBE80.timer) {
            func_0014E3F0(0x13E, 0);
            task_set_next(D_01DFBE80.other);
        } else {
            func_0014E3F0(0x126, 0);
            task_set_next(D_01DFBE80.next);
        }
    }
}

/* 0x2FDCA0: shows a message until Circle on either pad */
void func_002FDCA0(void) {
    unsigned short pressed;
    D_01CB0C40 |= 1;
    pressed = D_009BEA22 | D_009BEA2E;
    if (pressed & PAD_CIRCLE) {
        func_0014E3F0(0x126, 0);
        task_set_next(D_01DFBE80.next);
    }
}

/* 0x2FDD00: shows a message until Circle or Cross on either pad */
void func_002FDD00(void) {
    unsigned short pressed;
    D_01CB0C40 |= 1;
    pressed = D_009BEA22 | D_009BEA2E;
    if (pressed & (PAD_CIRCLE | PAD_CROSS)) {
        func_0014E3F0(0x126, 0);
        task_set_next(D_01DFBE80.next);
    }
}

/* 0x2FDD60: the yes/no question, with either pad */
void func_002FDD60(void) {
    unsigned short pressed = D_009BEA22 | D_009BEA2E;
    if (D_01DFBE80.timer) {
        D_01CB0C40 |= 5;
    } else {
        D_01CB0C40 |= 3;
    }
    if (pressed & PAD_LEFT_RIGHT) {
        func_0014E3F0(0x125, 0);
        if (D_01DFBE80.timer) {
            D_01DFBE80.timer = 0;
        } else {
            D_01DFBE80.timer = 1;
        }
    }
    if (pressed & PAD_CIRCLE) {
        if (D_01DFBE80.timer) {
            func_0014E3F0(0x13E, 0);
            task_set_next(D_01DFBE80.other);
        } else {
            func_0014E3F0(0x126, 0);
            task_set_next(D_01DFBE80.next);
        }
    }
}

/* 0x2FDE60: the yes/no question with a time limit: when it runs out, the other answer */
void func_002FDE60(void) {
    unsigned short pressed = D_009BEA22 | D_009BEA2E;
    if (D_01DFBE80.timer) {
        D_01CB0C40 |= 5;
    } else {
        D_01CB0C40 |= 3;
    }
    if (pressed & PAD_LEFT_RIGHT) {
        func_0014E3F0(0x125, 0);
        if (D_01DFBE80.timer) {
            D_01DFBE80.timer = 0;
        } else {
            D_01DFBE80.timer = 1;
        }
    }
    if (pressed & PAD_CIRCLE) {
        if (D_01DFBE80.timer) {
            func_0014E3F0(0x13E, 0);
            task_set_next(D_01DFBE80.other);
        } else {
            func_0014E3F0(0x126, 0);
            task_set_next(D_01DFBE80.next);
        }
        return;
    }
    {
        D_01DFBE80.timer2--;
        if (D_01DFBE80.timer2 == 0) {
            task_set_next(D_01DFBE80.other);
        }
    }
}

/* 0x2FDFA0 */
void func_002FDFA0(TaskFn next) {
    func_0031E7F0(0, 0, 0);
    D_01DFBE80.next = (TaskFn)next;
    D_01DFBE80.timer = 2;
    task_set_next(func_002FDA90);
}

/* ---- Starting a message: the text, then the task that waits; with no task given, back to the one before (0x2FDA10) ---- */

/* 0x2FDFF0: a message for two frames */
void card_message(int msg, int next) {
    func_001A4740(msg);
    if (next) {
        D_01DFBE80.next = (TaskFn)next;
    } else {
        D_01DFBE80.next = func_002FDA10;
    }
    D_01DFBE80.timer = 2;
    task_set_next(func_002FDAE0);
}

/* 0x2FE060: a message for 60 frames */
void card_message_timed(int msg, int next) {
    func_001A4740(msg);
    if (next) {
        D_01DFBE80.next = (TaskFn)next;
    } else {
        D_01DFBE80.next = func_002FDA10;
    }
    D_01DFBE80.timer = 60;
    task_set_next(func_002FDAE0);
}

/* 0x2FE0D0: a message until Circle (1P only in game mode 15) */
void card_wait_button(int msg, int next) {
    func_001A4740(msg);
    if (next) {
        D_01DFBE80.next = (TaskFn)next;
    } else {
        D_01DFBE80.next = func_002FDA10;
    }
    if (game_mode == 15) {
        task_set_next(func_002FDB40);
    } else {
        task_set_next(func_002FDCA0);
    }
}

/* 0x2FE150: a message until Circle or Cross */
void func_002FE150(int msg, int next) {
    func_001A4740(msg);
    if (next) {
        D_01DFBE80.next = (TaskFn)next;
    } else {
        D_01DFBE80.next = func_002FDA10;
    }
    task_set_next(func_002FDD00);
}

/* 0x2FE1B0: a yes/no question, "no" chosen at first */
void card_ask(int msg, int no, int yes) {
    func_001A4740(msg);
    if (no) {
        D_01DFBE80.next = (TaskFn)no;
    } else {
        D_01DFBE80.next = func_002FDA10;
    }
    if (yes) {
        D_01DFBE80.other = (TaskFn)yes;
    } else {
        D_01DFBE80.other = func_002FDA10;
    }
    D_01DFBE80.timer = 0;
    if (game_mode == 15) {
        task_set_next(func_002FDBA0);
    } else {
        task_set_next(func_002FDD60);
    }
}

/* 0x2FE270: the same question, "yes" chosen at first */
void func_002FE270(int msg, int no, int yes) {
    func_001A4740(msg);
    if (no) {
        D_01DFBE80.next = (TaskFn)no;
    } else {
        D_01DFBE80.next = func_002FDA10;
    }
    if (yes) {
        D_01DFBE80.other = (TaskFn)yes;
    } else {
        D_01DFBE80.other = func_002FDA10;
    }
    D_01DFBE80.timer = 1;
    if (game_mode == 15) {
        task_set_next(func_002FDBA0);
    } else {
        task_set_next(func_002FDD60);
    }
}

/* 0x2FE330: the question with a time limit (900 frames, 15 seconds), "yes" chosen at first */
void func_002FE330(int msg, int no, int yes) {
    func_001A4740(msg);
    if (no) {
        D_01DFBE80.next = (TaskFn)no;
    } else {
        D_01DFBE80.next = func_002FDA10;
    }
    if (yes) {
        D_01DFBE80.other = (TaskFn)yes;
    } else {
        D_01DFBE80.other = func_002FDA10;
    }
    D_01DFBE80.timer = 1;
    D_01DFBE80.timer2 = 900;
    task_set_next(func_002FDE60);
}

/* 0x2FE3D0: the question with 1P's pad only, "no" chosen at first */
void func_002FE3D0(int msg, int no, int yes) {
    func_001A4740(msg);
    if (no) {
        D_01DFBE80.next = (TaskFn)no;
    } else {
        D_01DFBE80.next = func_002FDA10;
    }
    if (yes) {
        D_01DFBE80.other = (TaskFn)yes;
    } else {
        D_01DFBE80.other = func_002FDA10;
    }
    D_01DFBE80.timer = 0;
    task_set_next(func_002FDBA0);
}
