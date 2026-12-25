/* The memory card code, last part (0x300780-): the card screen's drawing each frame, the questions of the menu, and
 * messages whose answers go back to the menu. Working names. */

#include "game/mcard.h"

extern int D_01C0A490;
extern int D_01C0A458;
extern unsigned char D_00415CF0;
extern void func_003013A0(int);
extern void gs_set_mode(void);
extern void func_001A1450(void);
extern void func_001A4740(unsigned short);

void func_00300830(void);
void func_00300850(void);
void func_00300860(void);
void func_003008A0(void);

/* 0x300780: draws the parts of the card screen asked for this frame (D_01CB0C40, one bit each), then clears them */
void func_00300780(void) {
    int i;

    D_01C0A458 = D_01C0A490 + 0x10;
    for (i = 0; i < 3; i++) {
        if (D_01CB0C40 & (1 << i)) {
            func_003013A0(i);
        }
    }
    D_01CB0C40 = 0;
}

/* 0x3007F0 */
void func_003007F0(void) {
    func_001A4610(2);
    D_009E9728 = 1;
    func_002FDFA0(func_00300830);
}

/* 0x300830: asks message 1000 */
void func_00300830(void) {
    card_ask(1000, TASK(func_00300850), 0);
}

/* 0x300850 */
void func_00300850(void) {
    func_002FDFA0(func_00300860);
}

/* 0x300860: unless D_00415CF0, the display mode again, and message 1001 */
void func_00300860(void) {
    if (D_00415CF0 == 0) {
        gs_set_mode();
        func_002FE330(1001, 0, TASK(func_003008A0));
    }
}

/* 0x3008A0 */
void func_003008A0(void) {
    if (D_00415CF0 == 0) {
        func_001A1450();
        task_set_next(func_00300830);
    }
}

/* 0x3008E0: a message until Circle; next 0 goes on to 0x2FDA30, 1 to 0x2FDA50, anything else is the task itself */
void func_003008E0(int msg, int next) {
    func_001A4740(msg);
    if (next == 0) {
        D_01DFBE80.next = func_002FDA30;
    } else if (next == 1) {
        D_01DFBE80.next = func_002FDA50;
    } else {
        D_01DFBE80.next = (TaskFn)next;
    }
    task_set_next(func_002FDB40);
}

/* 0x300960: the same for 2 frames */
void func_00300960(int msg, int next) {
    func_001A4740(msg);
    if (next == 0) {
        D_01DFBE80.next = func_002FDA30;
    } else if (next == 1) {
        D_01DFBE80.next = func_002FDA50;
    } else {
        D_01DFBE80.next = (TaskFn)next;
    }
    D_01DFBE80.timer = 2;
    task_set_next(func_002FDAE0);
}

/* 0x3009E0: the same for 60 frames */
void func_003009E0(int msg, int next) {
    func_001A4740(msg);
    if (next == 0) {
        D_01DFBE80.next = func_002FDA30;
    } else if (next == 1) {
        D_01DFBE80.next = func_002FDA50;
    } else {
        D_01DFBE80.next = (TaskFn)next;
    }
    D_01DFBE80.timer = 60;
    task_set_next(func_002FDAE0);
}
