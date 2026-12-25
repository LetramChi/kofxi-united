/* The KDDI network settings on the memory card (0x300A60-): read from "/BIPSCD-00008 KDDI", the folder KDDI's
 * network setup disc writes. Working names. */

#include "game/mcard.h"

extern int sceMcChdir(int port, int slot, const char *newDir, char *curDir);
extern int sceMcOpen(int port, int slot, const char *name, int mode);
extern int sceMcRead(int fd, void *buf, int size);
extern int sceMcClose(int fd);
extern char *mc_buffer;
extern char D_00403160[];         /* "/BIPSCD-00008 KDDI" */
extern char D_00403180[];         /* "BIPSCD-00008 KDDI" */
extern char D_004030D8[];         /* "/" */
extern char D_01C09C20[];         /* the network settings, 0x400 bytes */
extern void func_00271CC8(char *src, char *dst, int size);   /* KDDI's library: takes the settings file in */

#define SCE_RDONLY 0x0001

/* 0x300A60: reads the settings file into D_01C09C20 through mc_buffer; 0 if any step fails */
int func_00300A60(void) {
    int fd;
    int result;

    sceMcChdir(0, 0, D_00403160, 0);
    sceMcSync(0, 0, &result);
    if (result < 0) {
        return 0;
    }
    sceMcOpen(0, 0, D_00403180, SCE_RDONLY);
    sceMcSync(0, 0, &result);
    fd = result;
    if (fd < 0) {
        return 0;
    }
    sceMcRead(fd, mc_buffer, 0x400);
    sceMcSync(0, 0, &result);
    if (result < 0) {
        return 0;
    }
    sceMcClose(fd);
    sceMcSync(0, 0, &result);
    if (result < 0) {
        return 0;
    }
    sceMcChdir(0, 0, D_004030D8, 0);
    sceMcSync(0, 0, &result);
    if (result < 0) {
        return 0;
    }
    func_00271CC8(mc_buffer, D_01C09C20, 0x400);
    return 1;
}

extern char D_004031A0[];         /* "/BIPSCD-00008 KDDI/BIPSCD-00008 KDDI" */
extern void func_002FDA70(void);
extern void func_003008E0(int msg, int next);
extern void func_00300960(int msg, int next);
extern void func_003009E0(int msg, int next);

void func_00300BB0(void);
void func_00300D40(void);
void func_00300DE0(void);

/* 0x300BB0: the card screen, and a formatted PS2 card in slot 1 (on to 0x300D40); not formatted after 5 tries, message
 * 0x18; a card changed asks (0x24) */
void func_00300BB0(void) {
    int type;
    int format;
    int result;
    int tries = 0;

    func_001A4610(2);
    D_009E9728 = 1;
    for (;;) {
        sceMcGetInfo(0, 0, &type, 0, &format);
        sceMcSync(0, 0, &result);
        if (type != 2) {
            D_01CB0C20 = 1;
            card_wait_button(0x10, TASK(func_002FDA70));
            return;
        }
        switch (result) {
        case -1:
            if (D_01CB0C20) {
                card_ask(0x24, TASK(func_00300BB0), TASK(func_002FDA70));
                return;
            }
            D_01CB0C20 = 1;
        case 0:
            if (format == 0) {
                if (++tries < 5) {
                    continue;
                }
                func_003008E0(0x18, TASK(func_002FDA70));
                return;
            }
            task_set_next(func_00300D40);
            return;
        case -2:
            if (D_01CB0C20) {
                card_ask(0x24, TASK(func_00300BB0), TASK(func_002FDA70));
            } else {
                D_01CB0C20 = 1;
                continue;
            }
            return;
        default:
            func_003008E0(0x10, TASK(func_002FDA70));
            return;
        }
    }
}

/* 0x300D40: are the settings on the card? Yes, message 0x26 and the read (0x300DE0); none, 0x18; unreadable, 0x11 */
void func_00300D40(void) {
    int result;

    sceMcGetDir(0, 0, D_004031A0, 0, -1, 0);
    sceMcSync(0, 0, &result);
    if (result < -10) {
        func_003008E0(0x11, TASK(func_002FDA70));
    } else if (result <= 0) {
        func_003008E0(0x18, TASK(func_002FDA70));
    } else {
        func_00300960(0x26, TASK(func_00300DE0));
    }
}

/* 0x300DE0: reads the settings: message 0xE for a while, or 0x11 */
void func_00300DE0(void) {
    int result;

    sceMcGetInfo(0, 0, 0, 0, 0);
    sceMcSync(0, 0, &result);
    if (func_00300A60()) {
        func_003009E0(0xE, 1);
    } else {
        func_003008E0(0x11, TASK(func_002FDA70));
    }
}
