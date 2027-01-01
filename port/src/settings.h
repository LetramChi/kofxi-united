/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* settings.h - the options, the same for the two versions of the game: what they are now, kofxi.ini and the menu. Each version's options.h has this inside. A new option is a
 * line in the table of settings.c, and what one of them only has is there between #ifdef OF_ARCADE. */
#ifndef PORT_SETTINGS_H
#define PORT_SETTINGS_H

#ifdef OF_ARCADE
#define EACH(arcade, console) arcade        /* what is called in one way in one version and in another way in the other */
#ifndef KOFXI_UNITED
#define ARCADE_ALONE                               /* the arcade version in a program of its own */
#endif
#else
#define EACH(arcade, console) console
#endif

/* what each control does, in the order of the menu */
enum { DO_UP, DO_DOWN, DO_LEFT, DO_RIGHT, DO_A, DO_B, DO_C, DO_D, DO_E, DO_START, DO_SELECT, DO_L1, DO_L2, DO_R2, DO_POINT, DO_TAPE, DO_PLACE, DO_COUNT };
#define DO_COIN DO_SELECT                   /* the arcade's */

typedef struct {
    /* of the two versions */
    int window_w, window_h, maximized;      /* as it was left; 0: the size it comes with */
    int fullscreen, show_fps;
    int wide, art, labels, teams, inputs;   /* wide: 16:9, with the sides; inputs: 1 only at the sides, 2 over the game too (over.c) */
    int resolution;                         /* of the picture the card draws: times the game's; 0: as the window asks */
    int auto_most;                          /* graphics.c: what AUTO has found out that the card can do; 0: nothing yet */
    int renderer, card, sprites, filter, present;   /* BY_...; auto, integrated or dedicated; none to CRT; v-sync: 0 on, 1 with less lag, 2 off */
    int music, effects;                     /* 0 to 10 */
    int music_version;                      /* 0 the arcade's tunes, 1 the arranged ones: in the arcade version, when the PS2's files are there */
    int reverb;                             /* the arcade board's echo */
    int boxes, meter, combo, speed, swap, time_stop, dummy, dummy_guard, tape, plays, react[3], react_delay, chance[8], dummy_counter, ukemi, throws, record_delay, play_rest, gaps, records_shown;
    int life, life_of[2], guard_gauge, power, skill, no_stun, all_lead;     /* training.c */
    int same, select_time, stage, hidden, bosses, language, how_to_play, loads;
    int updates;                            /* UPDATES_*: off, ask, automatic */
    int confirm;                            /* 0 circle, as in Japan; 1 cross */
    int menu_button;                        /* what opens the menu besides F1 */
    int only_xinput;                        /* the gamepads: 0 of any kind, 1 only those of XInput */
    int socd, dead_zone;
    int key[2][DO_COUNT];                   /* the system's codes; 0: none */
    int pad[2][DO_COUNT];                   /* PAD_* */
    int does[2][8];                         /* shots.h: what each button does in the fight */
    int layout[2];                          /* 0 TYPE A: A C E over B D; 1 TYPE B: A B E over C D; 2 any other */
    int device[2];                          /* which gamepad: 0 none, 1 to 4 */
#ifdef OF_ARCADE
    int scale, console;                     /* which height, when the window has no size of its own; the port's messages */
    int ps2;                                /* the PS2 version's characters */
    int language_said;                      /* kofxi.ini says the language */
    int demo_sound, play_time, difficulty, versus_limit, cont, cont_service, blood, flash, vs_mode, free_play;
    int board_music, board_effects;         /* the operator's volumes, 0 to 3: on the board's own page */
    int event, set, event_time, replays, net_replays;   /* the event mode; tens of seconds to choose; the fights are kept */
#else
    char disc[1024], data[600];             /* the image to take the files from; where they are */
    int stun_recovery;
    int gallery, challenges, scenes;        /* unlock.c, language.c */
    int skipped;                            /* update.c: the version that is not wanted */
    int icons;                              /* the buttons drawn: 0 those of the gamepad, 1 PlayStation, 2 Xbox */
#endif
} OPTIONS;
extern OPTIONS options;

/* the options, as the file and the menu see them. Those of a page go together */
enum { TRAINING, DUMMY, PRACTICE, GAME, BOARD, REPLAYS, CONTROLS, VIDEO, SOUND, UPDATES, SYSTEM, KEYS1, KEYS2, PAD1, PAD2, BUTTONS1, BUTTONS2, PAGES };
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

void options_load(void);                    /* kofxi.ini, or as they come */
void options_save(void);
void options_defaults(int page);            /* -1: all of them */
int options_read(int *value, const char *s);    /* the value with that name; 0: it has none */
void options_once(int *value, int v);       /* this time only: the file keeps its own */
void options_say(const OPTION *o, char *s, int size);   /* its value */

/* what each version does of its own (its options.c) */
struct SHOTS_OWN;                           /* shots.h */
int options_kept(void);                     /* 0: now they are not saved */
void options_put(const char *all);          /* all of kofxi.ini that is of this version, to its place */
void options_ready(void);                   /* before kofxi.ini is read: what is on its way is there */
int options_line(const char *name, const char *value);      /* a line that is not of the table. 1: it was this one's */
void options_first(int buttons, const struct SHOTS_OWN *own);      /* they are read. buttons: the file has those of the fight; own: those the arcade version had before 0.4.1 */
int options_shots(void);                    /* 0: what each button does is not known yet: kofxi.ini stays as it is */
void buttons_set(int player, int type);     /* BUTTON LAYOUT */
void buttons_changed(void);                 /* options.does may be another */
const char *options_head(void);             /* what goes at the beginning */
#endif
