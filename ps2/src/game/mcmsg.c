/* The memory card's message tasks (0x2FDA10-): small tasks that wait for a button or a timer and go on to the task they
 * were given. Working names. */

#include "game/mcard.h"

extern TaskFn next_task;
extern unsigned char g_card_screen_parts;       /* what the card screen shows */
extern unsigned short D_009BEA22;      /* 1P buttons pressed this frame (pads + 2) */
extern unsigned short D_009BEA2E;      /* 2P buttons pressed this frame */
extern void network_settings_question_start(void);
extern void network_mode_start(void);
extern void network_settings_load_ask(void);
extern unsigned short pads_pressed(int, int, int);   /* buttons pressed on the pads */
extern void sound_play(int, int);                   /* a sound effect */
extern void card_message_picture_load(unsigned short);             /* shows a message of the card screen */
extern void njSetBackColor(int, int, int);
extern unsigned char game_mode;

#define PAD_LEFT_RIGHT 0x00A0
#define PAD_CIRCLE 0x2000
#define PAD_CROSS 0x4000

/* 0x2FDA10 */
void card_screen_end(void) {
    g_soft_reset_off = 0;
    task_set_next(next_task);
}

/* 0x2FDA30 */
void card_screen_end_to_network(void) {
    g_soft_reset_off = 0;
    task_set_next(network_mode_start);
}

/* 0x2FDA50 */
void card_screen_end_to_settings_pick(void) {
    g_soft_reset_off = 0;
    task_set_next(network_settings_question_start);
}

/* 0x2FDA70 */
void card_screen_end_to_settings_ask(void) {
    g_soft_reset_off = 0;
    task_set_next(network_settings_load_ask);
}

/* 0x2FDA90: counts down, and goes on while the count is not over (as the code does: the opposite of 0x2FDAE0) */
void card_blank_wait(void) {
    g_task_shared.timer--;
    if (g_task_shared.timer != 0) {
        task_set_next(g_task_shared.next);
    }
}

/* 0x2FDAE0: shows a message for so many frames */
void card_message_timed_wait(void) {
    g_card_screen_parts |= 1;
    g_task_shared.timer--;
    if (g_task_shared.timer == 0) {
        task_set_next(g_task_shared.next);
    }
}

/* 0x2FDB40: shows a message until Circle */
void card_message_button_wait_pad(void) {
    unsigned short pressed = pads_pressed(3, 0, 0);
    g_card_screen_parts |= 1;
    if (pressed & PAD_CIRCLE) {
        sound_play(0x126, 0);
        task_set_next(g_task_shared.next);
    }
}

/* 0x2FDBA0: a yes/no question: left or right moves the answer, Circle takes it */
void card_question_wait_pad(void) {
    unsigned short pressed = pads_pressed(3, 0, 0);
    if (g_task_shared.timer) {
        g_card_screen_parts |= 5;
    } else {
        g_card_screen_parts |= 3;
    }
    if (pressed & PAD_LEFT_RIGHT) {
        sound_play(0x125, 0);
        if (g_task_shared.timer) {
            g_task_shared.timer = 0;
        } else {
            g_task_shared.timer = 1;
        }
    }
    if (pressed & PAD_CIRCLE) {
        if (g_task_shared.timer) {
            sound_play(0x13E, 0);
            task_set_next(g_task_shared.other);
        } else {
            sound_play(0x126, 0);
            task_set_next(g_task_shared.next);
        }
    }
}

/* 0x2FDCA0: shows a message until Circle on either pad */
void card_message_button_wait(void) {
    unsigned short pressed;
    g_card_screen_parts |= 1;
    pressed = D_009BEA22 | D_009BEA2E;
    if (pressed & PAD_CIRCLE) {
        sound_play(0x126, 0);
        task_set_next(g_task_shared.next);
    }
}

/* 0x2FDD00: shows a message until Circle or Cross on either pad */
void card_message_any_button_wait(void) {
    unsigned short pressed;
    g_card_screen_parts |= 1;
    pressed = D_009BEA22 | D_009BEA2E;
    if (pressed & (PAD_CIRCLE | PAD_CROSS)) {
        sound_play(0x126, 0);
        task_set_next(g_task_shared.next);
    }
}

/* 0x2FDD60: the yes/no question, with either pad */
void card_question_wait(void) {
    unsigned short pressed = D_009BEA22 | D_009BEA2E;
    if (g_task_shared.timer) {
        g_card_screen_parts |= 5;
    } else {
        g_card_screen_parts |= 3;
    }
    if (pressed & PAD_LEFT_RIGHT) {
        sound_play(0x125, 0);
        if (g_task_shared.timer) {
            g_task_shared.timer = 0;
        } else {
            g_task_shared.timer = 1;
        }
    }
    if (pressed & PAD_CIRCLE) {
        if (g_task_shared.timer) {
            sound_play(0x13E, 0);
            task_set_next(g_task_shared.other);
        } else {
            sound_play(0x126, 0);
            task_set_next(g_task_shared.next);
        }
    }
}

/* 0x2FDE60: the yes/no question with a time limit: when it runs out, the other answer */
void card_question_timed_wait(void) {
    unsigned short pressed = D_009BEA22 | D_009BEA2E;
    if (g_task_shared.timer) {
        g_card_screen_parts |= 5;
    } else {
        g_card_screen_parts |= 3;
    }
    if (pressed & PAD_LEFT_RIGHT) {
        sound_play(0x125, 0);
        if (g_task_shared.timer) {
            g_task_shared.timer = 0;
        } else {
            g_task_shared.timer = 1;
        }
    }
    if (pressed & PAD_CIRCLE) {
        if (g_task_shared.timer) {
            sound_play(0x13E, 0);
            task_set_next(g_task_shared.other);
        } else {
            sound_play(0x126, 0);
            task_set_next(g_task_shared.next);
        }
        return;
    }
    {
        g_task_shared.timer2--;
        if (g_task_shared.timer2 == 0) {
            task_set_next(g_task_shared.other);
        }
    }
}

/* 0x2FDFA0 */
void card_blank_then(TaskFn next) {
    njSetBackColor(0, 0, 0);
    g_task_shared.next = (TaskFn)next;
    g_task_shared.timer = 2;
    task_set_next(card_blank_wait);
}

/* ---- Starting a message: the text, then the task that waits; with no task given, back to the one before (0x2FDA10) ---- */

/* 0x2FDFF0: a message for two frames */
void card_message(int msg, int next) {
    card_message_picture_load(msg);
    if (next) {
        g_task_shared.next = (TaskFn)next;
    } else {
        g_task_shared.next = card_screen_end;
    }
    g_task_shared.timer = 2;
    task_set_next(card_message_timed_wait);
}

/* 0x2FE060: a message for 60 frames */
void card_message_timed(int msg, int next) {
    card_message_picture_load(msg);
    if (next) {
        g_task_shared.next = (TaskFn)next;
    } else {
        g_task_shared.next = card_screen_end;
    }
    g_task_shared.timer = 60;
    task_set_next(card_message_timed_wait);
}

/* 0x2FE0D0: a message until Circle (1P only in game mode 15) */
void card_wait_button(int msg, int next) {
    card_message_picture_load(msg);
    if (next) {
        g_task_shared.next = (TaskFn)next;
    } else {
        g_task_shared.next = card_screen_end;
    }
    if (game_mode == 15) {
        task_set_next(card_message_button_wait_pad);
    } else {
        task_set_next(card_message_button_wait);
    }
}

/* 0x2FE150: a message until Circle or Cross */
void card_wait_any_button(int msg, int next) {
    card_message_picture_load(msg);
    if (next) {
        g_task_shared.next = (TaskFn)next;
    } else {
        g_task_shared.next = card_screen_end;
    }
    task_set_next(card_message_any_button_wait);
}

/* 0x2FE1B0: a yes/no question, "no" chosen at first */
void card_ask(int msg, int no, int yes) {
    card_message_picture_load(msg);
    if (no) {
        g_task_shared.next = (TaskFn)no;
    } else {
        g_task_shared.next = card_screen_end;
    }
    if (yes) {
        g_task_shared.other = (TaskFn)yes;
    } else {
        g_task_shared.other = card_screen_end;
    }
    g_task_shared.timer = 0;
    if (game_mode == 15) {
        task_set_next(card_question_wait_pad);
    } else {
        task_set_next(card_question_wait);
    }
}

/* 0x2FE270: the same question, "yes" chosen at first */
void card_ask_yes_first(int msg, int no, int yes) {
    card_message_picture_load(msg);
    if (no) {
        g_task_shared.next = (TaskFn)no;
    } else {
        g_task_shared.next = card_screen_end;
    }
    if (yes) {
        g_task_shared.other = (TaskFn)yes;
    } else {
        g_task_shared.other = card_screen_end;
    }
    g_task_shared.timer = 1;
    if (game_mode == 15) {
        task_set_next(card_question_wait_pad);
    } else {
        task_set_next(card_question_wait);
    }
}

/* 0x2FE330: the question with a time limit (900 frames, 15 seconds), "yes" chosen at first */
void card_ask_timed(int msg, int no, int yes) {
    card_message_picture_load(msg);
    if (no) {
        g_task_shared.next = (TaskFn)no;
    } else {
        g_task_shared.next = card_screen_end;
    }
    if (yes) {
        g_task_shared.other = (TaskFn)yes;
    } else {
        g_task_shared.other = card_screen_end;
    }
    g_task_shared.timer = 1;
    g_task_shared.timer2 = 900;
    task_set_next(card_question_timed_wait);
}

/* 0x2FE3D0: the question with 1P's pad only, "no" chosen at first */
void card_ask_pad1(int msg, int no, int yes) {
    card_message_picture_load(msg);
    if (no) {
        g_task_shared.next = (TaskFn)no;
    } else {
        g_task_shared.next = card_screen_end;
    }
    if (yes) {
        g_task_shared.other = (TaskFn)yes;
    } else {
        g_task_shared.other = card_screen_end;
    }
    g_task_shared.timer = 0;
    task_set_next(card_question_wait_pad);
}
