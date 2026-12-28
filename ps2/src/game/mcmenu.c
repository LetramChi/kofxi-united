/* The memory card code, last part (0x300780-): the card screen's drawing each frame, the questions of the menu, and
 * messages whose answers go back to the menu. Working names. */

#include "game/mcard.h"

extern int g_tile_packet;
extern int g_tile_packet_at;
extern unsigned char D_00415CF0;
extern void card_message_part_draw(int);
extern void gs_set_mode(void);
extern void gs_screen_buffers_make(void);
extern void card_message_picture_load(unsigned short);

void progressive_ask(void);
void progressive_try(void);
void progressive_keep_ask(void);
void progressive_undo(void);

/* 0x300780: draws the parts of the card screen asked for this frame (g_card_screen_parts, one bit each), then clears them */
void card_screen_draw(void) {
    int i;

    g_tile_packet_at = g_tile_packet + 0x10;
    for (i = 0; i < 3; i++) {
        if (g_card_screen_parts & (1 << i)) {
            card_message_part_draw(i);
        }
    }
    g_card_screen_parts = 0;
}

/* 0x3007F0 */
void progressive_ask_start(void) {
    screen_memory_layout(2);
    g_soft_reset_off = 1;
    card_blank_then(progressive_ask);
}

/* 0x300830: asks message 1000 */
void progressive_ask(void) {
    card_ask(1000, TASK(progressive_try), 0);
}

/* 0x300850 */
void progressive_try(void) {
    card_blank_then(progressive_keep_ask);
}

/* 0x300860: unless D_00415CF0, the display mode again, and message 1001 */
void progressive_keep_ask(void) {
    if (D_00415CF0 == 0) {
        gs_set_mode();
        card_ask_timed(1001, 0, TASK(progressive_undo));
    }
}

/* 0x3008A0 */
void progressive_undo(void) {
    if (D_00415CF0 == 0) {
        gs_screen_buffers_make();
        task_set_next(progressive_ask);
    }
}

/* 0x3008E0: a message until Circle; next 0 goes on to 0x2FDA30, 1 to 0x2FDA50, anything else is the task itself */
void card_message_then_network(int msg, int next) {
    card_message_picture_load(msg);
    if (next == 0) {
        g_task_shared.next = card_screen_end_to_network;
    } else if (next == 1) {
        g_task_shared.next = card_screen_end_to_settings_pick;
    } else {
        g_task_shared.next = (TaskFn)next;
    }
    task_set_next(card_message_button_wait_pad);
}

/* 0x300960: the same for 2 frames */
void card_message_2_frames(int msg, int next) {
    card_message_picture_load(msg);
    if (next == 0) {
        g_task_shared.next = card_screen_end_to_network;
    } else if (next == 1) {
        g_task_shared.next = card_screen_end_to_settings_pick;
    } else {
        g_task_shared.next = (TaskFn)next;
    }
    g_task_shared.timer = 2;
    task_set_next(card_message_timed_wait);
}

/* 0x3009E0: the same for 60 frames */
void card_message_60_frames(int msg, int next) {
    card_message_picture_load(msg);
    if (next == 0) {
        g_task_shared.next = card_screen_end_to_network;
    } else if (next == 1) {
        g_task_shared.next = card_screen_end_to_settings_pick;
    } else {
        g_task_shared.next = (TaskFn)next;
    }
    g_task_shared.timer = 60;
    task_set_next(card_message_timed_wait);
}
