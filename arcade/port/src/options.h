/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* options.h - the port's options: what they are now, kofxi.ini and the menu. */
#ifndef PORT_OPTIONS_H
#define PORT_OPTIONS_H

/* what each control does, in the order of the menu */
enum { DO_UP, DO_DOWN, DO_LEFT, DO_RIGHT, DO_A, DO_B, DO_C, DO_D, DO_E, DO_START, DO_COIN, DO_POINT, DO_TAPE, DO_PLACE, DO_COUNT };

typedef struct {
    int window_w, window_h, maximized;  /* as it was left; 0: as `scale` says */
    int fullscreen, wide, scale, art, console;  /* wide: 16:9, with the sides; scale: which height; over.h */
    int labels, teams, inputs, show_fps;        /* inputs: 1 only at the sides, 2 over the game too */
    int boxes, meter, speed, socd, dead_zone, time_stop, dummy, dummy_guard, tape, plays, react[3], react_delay, chance[8], dummy_counter, ukemi, throws, record_delay, play_rest, gaps, records_shown, life, life_of[2], guard_gauge, power, skill, no_stun, all_lead, same, ps2, stage;   /* training.c */
    int combo;                          /* what they take: 1 of the combos, 2 of every hit */
    int select_time, swap;              /* no time to choose; the players change sides */
    int resolution;                     /* of the picture the card draws: times 640 x 480; 0: as the window asks (gpu_times) */
    int confirm;                        /* of the port's menus: 0 circle says yes, 1 cross. Of both versions */
    int updates;                            /* of the whole program (united.h): off, ask, automatic */
    int renderer, card, present, sprites, filter;        /* gpu.h; auto, integrated or dedicated; vsync, mailbox or immediate;
                                                 * off, pixel (off, but for what the game asks to smooth) and those of show.src */
    int menu_button;          /* what opens the menu besides F1 */
    int only_xinput;                    /* the gamepads: 0 of any kind, 1 only those of XInput */
    int music, effects;                 /* 0 to 10 */
    int music_version;                  /* 0 the original tunes, 1 the arranged ones: the PS2 version's, when its files are there */
    int reverb;                         /* the sound chip's, for the one-shots that ask for it */
    int language, language_said;            /* 0 Japanese, 1 English, 2 Spanish, as the board has them; whether kofxi.ini says it */
    int demo_sound, play_time, how_to_play, difficulty, versus_limit, cont, cont_service, blood, flash, vs_mode;
    int board_music, board_effects;     /* the operator's volumes, 0 to 3: on the board's own page */
    int free_play;
    int event, set, event_time, replays, net_replays;           /* the event mode; tens of seconds to choose; the fights are kept */
    int hidden, bosses;                 /* 1: they can be chosen from the start */
    int key[2][DO_COUNT];               /* the system's codes; 0: none */
    int pad[2][DO_COUNT];               /* PAD_* */
    int layout[2];                      /* 0 TYPE A: A C E over B D; 1 TYPE B: A B E over C D; 2 any other. Of both versions */
    int device[2];                      /* which gamepad: 0 none, 1 to 4 */
} OPTIONS;
extern OPTIONS options;

/* the options, as the file and the menu see them. Those of a page go together */
enum { TRAINING, DUMMY, PRACTICE, GAME, BOARD, REPLAYS, CONTROLS, VIDEO, SOUND, UPDATES, SYSTEM, KEYS1, KEYS2, PAD1, PAD2, PAGES };
enum { BY_NONE, BY_BOTH, BY_GUIDE };    /* options.menu_button */
typedef struct {
    int page;
    const char *name, *label;           /* in the file and in the menu (0: only in the file) */
    int *value;
    int min, max, def;                  /* def, for a key: a key of a US keyboard, as Windows numbers it */
    const char *const *names;           /* its values' names, or 0: a number */
    char kind;                          /* 0 a value, K a key, P a button of the gamepad */
    const char *help;
    const char *title;                  /* a group begins with it, in the menu */
} OPTION;
extern const OPTION table[];
extern const int options_count;
typedef struct { int bit; const char *name; } BUTTON;
extern const BUTTON buttons[];
extern const int buttons_count;

/* the buttons of a gamepad, a bit each, as XInput has them; the stick counts as the D-pad */
#define PAD_UP    0x0001
#define PAD_DOWN  0x0002
#define PAD_LEFT  0x0004
#define PAD_RIGHT 0x0008
#define PAD_START 0x0010
#define PAD_BACK  0x0020
#define PAD_L3    0x0040
#define PAD_R3    0x0080
#define PAD_LB    0x0100
#define PAD_RB    0x0200
#define PAD_GUIDE 0x0400
#define PAD_A     0x1000
#define PAD_B     0x2000
#define PAD_X     0x4000
#define PAD_Y     0x8000
#define PAD_LT    0x10000
#define PAD_RT    0x20000

void options_load(void);                /* kofxi.ini, or the defaults */
int buttons_type(int player);           /* BUTTON LAYOUT: 0 TYPE A, 1 TYPE B, 2 CUSTOM */
int buttons_place(int player, int shot);
void buttons_set(int player, int type);
void buttons_changed(int by_hand);      /* they may be another type now */
void options_save(void);
void options_progress(const char *what, int percent);  /* a screen of its own, before the game starts */
void options_say(const OPTION *o, char *s, int size);   /* its value */
void options_defaults(int page);        /* -1: all of them */

/* from board.c */
void board_open(void);                  /* before the game starts */
void board_test(void);                  /* opens the operator's test menu */
int board_testing(void);                /* it is open */
void board_again(void);                 /* as if it were turned off and on */
void board_frame(void);                 /* after each frame: coins, credits, the time it has been on */
void board_apply(void);                 /* the game takes the board's settings again */

/* from event.c */
void event_frame(void);                 /* after each frame */
void event_draw(void);                  /* what is behind its screen */
void event_over(int gx, int gy, int gw, int gh);        /* its screen, and in a fight the set's score */
int event_set(int won[2], int *number); /* to how many wins it is, or 0 */
int event_shows(void);                  /* it is up */
int event_looks(void);                  /* it needs the next frame drawn */

#endif
