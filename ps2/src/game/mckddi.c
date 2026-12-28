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
int network_settings_file_read(void) {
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
extern void card_screen_end_to_settings_ask(void);
extern void card_message_then_network(int msg, int next);
extern void card_message_2_frames(int msg, int next);
extern void card_message_60_frames(int msg, int next);

void network_settings_card_check(void);
void network_settings_find(void);
void network_settings_read(void);

/* 0x300BB0: the card screen, and a formatted PS2 card in slot 1 (on to 0x300D40); not formatted after 5 tries, message
 * 0x18; a card changed asks (0x24) */
void network_settings_card_check(void) {
    int type;
    int format;
    int result;
    int tries = 0;

    screen_memory_layout(2);
    g_soft_reset_off = 1;
    for (;;) {
        sceMcGetInfo(0, 0, &type, 0, &format);
        sceMcSync(0, 0, &result);
        if (type != 2) {
            D_01CB0C20 = 1;
            card_wait_button(0x10, TASK(card_screen_end_to_settings_ask));
            return;
        }
        switch (result) {
        case -1:
            if (D_01CB0C20) {
                card_ask(0x24, TASK(network_settings_card_check), TASK(card_screen_end_to_settings_ask));
                return;
            }
            D_01CB0C20 = 1;
        case 0:
            if (format == 0) {
                if (++tries < 5) {
                    continue;
                }
                card_message_then_network(0x18, TASK(card_screen_end_to_settings_ask));
                return;
            }
            task_set_next(network_settings_find);
            return;
        case -2:
            if (D_01CB0C20) {
                card_ask(0x24, TASK(network_settings_card_check), TASK(card_screen_end_to_settings_ask));
            } else {
                D_01CB0C20 = 1;
                continue;
            }
            return;
        default:
            card_message_then_network(0x10, TASK(card_screen_end_to_settings_ask));
            return;
        }
    }
}

/* 0x300D40: are the settings on the card? Yes, message 0x26 and the read (0x300DE0); none, 0x18; unreadable, 0x11 */
void network_settings_find(void) {
    int result;

    sceMcGetDir(0, 0, D_004031A0, 0, -1, 0);
    sceMcSync(0, 0, &result);
    if (result < -10) {
        card_message_then_network(0x11, TASK(card_screen_end_to_settings_ask));
    } else if (result <= 0) {
        card_message_then_network(0x18, TASK(card_screen_end_to_settings_ask));
    } else {
        card_message_2_frames(0x26, TASK(network_settings_read));
    }
}

/* 0x300DE0: reads the settings: message 0xE for a while, or 0x11 */
void network_settings_read(void) {
    int result;

    sceMcGetInfo(0, 0, 0, 0, 0);
    sceMcSync(0, 0, &result);
    if (network_settings_file_read()) {
        card_message_60_frames(0xE, 1);
    } else {
        card_message_then_network(0x11, TASK(card_screen_end_to_settings_ask));
    }
}
