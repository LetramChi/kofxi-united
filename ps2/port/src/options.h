/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* options.h - the port's options: what they are now, kofxi-ps2.ini and the menu. The same as the arcade port's (kofxi-atomiswave), with
 * the same names for what both have. */
#ifndef PORT_OPTIONS_H
#define PORT_OPTIONS_H
enum { BY_AUTO, BY_VULKAN, BY_DIRECT3D, BY_OPENGL, BY_SOFTWARE };        /* options.renderer: who draws */

/* what each control does, in the order of the menu */
enum { DO_UP, DO_DOWN, DO_LEFT, DO_RIGHT, DO_A, DO_B, DO_C, DO_D, DO_E, DO_START, DO_SELECT, DO_L1, DO_L2, DO_R2, DO_POINT, DO_TAPE, DO_PLACE, DO_COUNT };

typedef struct {
    char disc[1024], data[600];             /* the image to take the files from; where they are */
    int window_w, window_h, maximized;      /* as it was left; 0: the size it comes with */
    int fullscreen, show_fps;
    int wide, art, labels, teams, inputs;   /* over.c: the sides of a 16:9 window */
    int resolution;                         /* of the picture the card draws: times the console's; 0: as the window asks */
    int renderer, card, sprites, filter, present;    /* BY_...; auto, integrated or dedicated; none to CRT; v-sync: 0 on, 1 with less lag, 2 off */
    int music, effects;                     /* 0 to 10 */
    int reverb;                             /* the arcade board's echo, when its files are there */
    int boxes, meter, speed, time_stop, dummy, dummy_guard, tape, plays, react[3], react_delay, chance[8], dummy_counter, ukemi, stun_recovery, throws, record_delay, play_rest, gaps, records_shown, swap;
    int life, life_of[2], guard_gauge, power, skill, no_stun, combo;    /* training.c */
    int same, select_time, stage;
    int hidden, bosses, gallery, challenges;        /* unlock.c */
    int all_lead;                           /* training.c */
    int language, how_to_play, scenes;              /* language.c */
    int updates, skipped;                   /* update.c: UPDATES_*, and the version that is not wanted */
    int confirm;                            /* 0 circle, as in Japan; 1 cross */
    int icons;                              /* the buttons drawn: 0 those of the gamepad, 1 PlayStation, 2 Xbox */
    int menu_button;              /* what opens the menu besides F1 */
    int only_xinput;                        /* the gamepads: 0 of any kind, 1 only those of XInput */
    int socd, dead_zone;
    int key[2][DO_COUNT];                   /* the system's codes; 0: none */
    int pad[2][DO_COUNT];                   /* PAD_* */
    int layout[2];                          /* 0 TYPE A: A C E over B D; 1 TYPE B: A B E over C D; 2 any other. Of both versions */
    int device[2];                          /* which gamepad: 0 none, 1 to 4 */
} OPTIONS;
extern OPTIONS options;

/* the options, as the file and the menu see them. Those of a page go together */
enum { TRAINING, DUMMY, PRACTICE, GAME, CONTROLS, VIDEO, SOUND, UPDATES, KEYS1, KEYS2, PAD1, PAD2, PAGES };
enum { BY_NONE, BY_BOTH, BY_GUIDE };        /* options.menu_button */
typedef struct {
    int page;
    const char *name, *label;               /* in the file and in the menu (0: only in the file) */
    int *value;
    int min, max, def;                      /* def, for a key: a key of a US keyboard, as Windows numbers it */
    const char *const *names;               /* its values' names, or 0: a number */
    char kind;                              /* 0 a value, K a key, P a button of the gamepad */
    const char *help;
    const char *title;                      /* a group begins with it, in the menu */
} OPTION;
extern const OPTION option_table[];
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

void options_load(void);                    /* kofxi-ps2.ini, or as it comes */
void options_save(void);
int options_read(int *value, const char *s);    /* the value with that name; 0: it has none */
void options_once(int *value, int v);       /* this time only: the file keeps its own */
void options_say(const OPTION *o, char *s, int size);   /* its value */
#endif
