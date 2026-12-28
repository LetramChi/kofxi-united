/* The memory card code (0x2FD030-0x300xxx): what its files share. Working names. */
#ifndef GAME_MCARD_H
#define GAME_MCARD_H

typedef void (*TaskFn)(void);

/* SNK's tasks */
extern void task_set_next(TaskFn);

/* 0x1DFBE80: what a message task does next (one structure: written as separate variables, the counter is not reloaded
 * after it is stored, as the original does) */
typedef struct {
    TaskFn next;            /* +0x00 the task to go on to */
    TaskFn other;           /* +0x04 the task for the other answer */
    int unk08[2];
    unsigned short timer;   /* +0x10 frames left, or the answer chosen (1 the other, 0 next) */
    unsigned short timer2;  /* +0x12 frames left to answer (0x2FDE60) */
} McMsg;
extern McMsg g_task_shared;

/* the card screen's messages (mcmsg.c). The task to go on to is passed as an int, as SNK's calls do: written as a
 * pointer, the compiler sets the arguments in another order */
#define TASK(f) ((int)(f))
extern void card_message(int msg, int next);
extern void card_message_timed(int msg, int next);
extern void card_wait_button(int msg, int next);
extern void card_wait_any_button(int msg, int next);
extern void card_ask(int msg, int no, int yes);
extern void card_ask_yes_first(int msg, int no, int yes);
extern void card_ask_timed(int msg, int no, int yes);
extern void card_ask_pad1(int msg, int no, int yes);

/* Sony's libmc */
extern int sceMcGetInfo(int port, int slot, int *type, int *free, int *format);
extern int sceMcGetDir(int port, int slot, const char *name, unsigned mode, int maxent, void *table);
extern int sceMcSync(int mode, int *cmd, int *result);
extern int sceMcFormat(int port, int slot);

typedef struct {
    unsigned char created[8];
    unsigned char modified[8];
    unsigned int size;          /* +0x10 FileSizeByte */
    unsigned short attr;
    unsigned short reserved1;
    unsigned int reserved2;
    unsigned int pda_app;
    unsigned char name[32];
} McDirEntry __attribute__((aligned(64)));   /* sceMcTblGetDir, 0x40 bytes, aligned on 64 as Sony declares it */

extern char D_004030E0[];         /* "/BISLPS-25660SYS/BISLPS-25660SYS" */
extern int g_soft_reset_off;
extern unsigned char g_autosave;   /* saving to the card is on (the save keeps it, offset 0xC556) */
extern unsigned char D_01CB0C20;   /* a card was already seen: a new one now means it was changed */
extern unsigned char D_01CB0C28;   /* the card was changed: write without asking about the old save */

extern void save_build(void);
extern int card_save_write(void);    /* writes the save: 1 when it went well */
extern int card_save_read(void);    /* reads the save */
extern int card_save_space_needed(void);    /* KB the save needs on the card, -1 when it is all there */
extern void screen_memory_layout(int);
extern void card_buffer_set(void);
extern void card_screen_end(void);
extern void card_blank_then(TaskFn);
extern void card_screen_end_to_network(void);
extern void card_screen_end_to_settings_pick(void);
extern void card_message_timed_wait(void);
extern void card_message_button_wait_pad(void);
extern unsigned char g_card_screen_parts;   /* what the card screen shows */

#endif
