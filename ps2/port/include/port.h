/* port.h - what the port's files share */
#ifndef PORT_H
#define PORT_H
typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16; typedef unsigned u32; typedef int s32;
typedef unsigned long long u64; typedef long long s64;
extern unsigned port_last_frame;            /* tests: stop here; no questions then */
extern unsigned port_fast;
extern const void *port_caller;             /* who in the game waits for the frame */
extern unsigned port_frames;                /* frames shown since the start */
int port_playing(void);                     /* from the choice of the characters on: there is something to lose */
extern int port_to_menu;                    /* the console starts again and goes to its main menu, without being seen */
extern int port_elsewhere;                  /* the arcade version is on, and this one waits */
extern volatile unsigned port_waited;     /* pictures of the menu and of the pause */
void port_fail(const char *fmt, ...) __attribute__((noreturn, format(printf, 1, 2)));
void port_log(const char *fmt, ...) __attribute__((format(printf, 1, 2)));
const char *port_name(unsigned at);
const char *port_where(unsigned at);
void image_load(const unsigned char *elf, unsigned size);
void image_fill(const unsigned char *elf);
void port_restart(void) __attribute__((noreturn));      /* main.c: the game, from its start, in the same window */
int window_restart(void);                   /* what the options say of the card, if they have changed */
int disc_good(const char *path);            /* it is the disc, and nobody has touched its program */
int disc_near(char *path, int size);        /* there is one next to the program, with any name. -1: only others that will not do */
void folders_open(void);                    /* folders.c */
void port_folder(const char *path);         /* a new one, with those it is in */
typedef struct INI INI;                     /* ini.c: kofxi.ini, written without the game waiting */
INI *ini_new(void);
void ini_put(INI *t, const char *format, ...);
void ini_keep(INI *t);                      /* it is its from here on */
void ini_wait(void);                        /* before reading it */
int ini_save(const char *text);
void ini_before(const char *file, const char *prefix);
/* disc.c: the game's files */
int disc_folder(const char *path);
int disc_open(const char *path);
const char *disc_take(const char *path, int (*progress)(int percent));
int disc_find(const char *name, u32 *lsn, u32 *size);
int disc_read(u32 lsn, u32 count, void *to);
int disc_has(u32 lsn);
int disc_place(const char *name, unsigned long *lsn, unsigned long *size);     /* for the arcade version: as it was in the disc, */
int disc_as_it_was(unsigned long lsn, unsigned long n, void *to);             /* without the languages */
void disc_over(u32 lsn, u32 sectors, u8 *what);
const char *disc_path(const char *name);
void language_open(void);                   /* language.c */
void language_files(void);
void language_frame(void);
extern int port_international;
void port_graphic_setting(void);            /* unlock.c */
void port_sound_setting(void);
void port_save(void);                       /* saved.c: if there is something new */
void port_save_read(void);
void port_save_frame(void);
void port_save_closes(void);
/* gs.c: the drawing */
void gs_packet(const void *qw, u32 count);
void gs_store(u32 bp, u32 bw, u32 psm, u32 x, u32 y, u32 w, u32 h, void *to);
void cri_frame(void);
void port_frame(void);                      /* one more frame: the pads, the picture, the time */
extern int gs_view[4];                      /* the part of the picture that is for the screen: left, top, width and height */
void gs_show(u32 fbp, u32 fbw, u32 psm, u32 x, u32 y, u32 w, u32 h);
extern u8 gs_memory[8 << 20];
extern int gs_threads;                      /* how many draw; 0: as many as it is good to have */
/* card.c: the graphics card */
typedef struct { float x, y, z, u, v; u8 c[4]; } CARD_DOT;      /* in dots of the picture and of the texture; z from 1, the furthest, to 0: the game puts
 * things 1 or 2 apart next to the end of the console's 32 bits, and decimals are finest next to 0 */
typedef struct { u32 fbp; int slot, look, modulate, own_alpha, blend, test, against, ztest, zwrite; } CARD_HOW;
typedef struct { CARD_HOW how; int first, n; } CARD_BATCH;
#define CARD_OWN 75                         /* the last ones: the pictures of hd.c */
#define CARD_SLOTS (1024 + CARD_OWN)
#define CARD_AIMS 2                         /* the two pictures the game draws on in turn */
typedef struct {                            /* each one that knows how to draw */
    int (*size)(int times);
    void (*texture)(int slot, int w, int h, int y, int rows, const u32 *dots);     /* those rows of it; dots 0: nobody wants it */
    void (*draw)(const CARD_BATCH *b, int n, const CARD_DOT *d, int dots);
    void (*read)(u32 *to);
} CARD;
extern u32 card_count[3];                   /* batches, textures made and their dots, since somebody last looked */
extern int gs_card;                         /* it draws */
int card_open(const CARD *who, int times);
int card_size(int times);
int card_times(void);
void card_texture(int slot, int w, int h, const u32 *dots);
void card_texture_rows(int slot, int w, int h, int y, int rows, const u32 *what);      /* a large one, piece by piece */
CARD_DOT *card_add(const CARD_HOW *how, int n);
void card_flush(void);
int card_clears(const CARD_BATCH *b, int n, const CARD_DOT *d, float colour[4], float *deep);
void card_show(u32 fbp);
int card_aim(u32 fbp);
int card_seen(void);
void card_read(u32 *to);
/* card_gl.c, show_gl.c */
int gl_open(int times);
unsigned gl_picture(void);
void show_picture(int w, int h, int wide, int high, const float at[4], int times);      /* with the filter of the options */
/* card_sdl.c */
int sdl_open(void *window, int d3d12, int any, int times);
int sdl_show(int sw, int sh, int x, int y, int w, int h);     /* the picture there in the window, with what goes over it. 0: the card has stopped */
void *sdl_device(void);                             /* for the arcade version, that draws with them too */
void *sdl_window(void);
void sdl_sized(int w, int h);                       /* the window's size, before each picture */
int sdl_dots(const u32 *dots, int w, int h);        /* this and nothing else, in all the window */
void sdl_present(void);
void sdl_none(void);
extern char sdl_name[160];
extern int sdl_took;                        /* it has had the window, even if it did not work */
void arcade_ahead(void);                    /* ahead.c: the first files of the arcade version, before they are needed; once */
int gs_hd_waits(void);                      /* some of the texts in HD, of what was seen a moment ago, are not in the card yet */
extern double gs_hd_ms, port_files_ms;      /* what they have taken, and reading files: for the log. window_*.c puts them back to 0 */
void gs_card_new(void);                     /* it has just been opened */
/* sound.c: one voice for each player of cri.c */
#define SOUND_RATE 48000
#define SOUND_MOST 1024
void sound_start(int i, const u8 *adx, u32 size);
void sound_echo(int i, int steps);      /* that voice goes to the board's echo too: how much, in steps of 3 decibels from its own level */
void sound_start_plain(int i, const short *pcm, u32 n, u32 rate, float gain);    /* one channel of plain samples, that are kept */
void sound_stop(int i);
void sound_effects_end(void);
void sound_pause(int i, int on);
void sound_level(int i, int vol, const int pan[2]);
void sound_music(int i, int is);
void sound_louder(int i, int character);
void sound_volumes(void);
int sound_frame(const short **data, int extra);
void sound_record(const char *file);
/* window_*.c */
int window_sound(const short *data, int n);  /* what to give; how many samples more or fewer it wants next */
int window_open(void);                      /* 0: this build has none */
void window_took(const char *what);
void buttons_set(int player, int type);
void port_buttons_loaded(void);
void port_card_picture(int which, u8 *page);    /* what a challenge asks for, in the language of the options, in the place of the game's picture */
extern u64 port_card_sum;                   /* what gs.c knows it by */
void port_titles_picture(u8 *page);             /* and so the titles of GALLERY's ENDING pictures */
extern u64 port_titles_sum;                 /* 0: they are the game's */
unsigned port_keyboard(unsigned pad, int enter, int esc);     /* 1P's pad, as the game has it, with those two keys: START, yes, no or a blow, as each place asks */
int port_xbox(void);                                /* BUTTON ICONS: those of an Xbox gamepad */
unsigned port_confirm(int player, unsigned pad);    /* the pad with cross and circle as CONFIRM BUTTON says */
void window_frame(void);                    /* shows gs_picture, waits for the next frame's time and fills port_pad */
void window_error(const char *text);
void window_crashed(const char *text);     /* the game is over: its windows go, and only this is seen */
void window_text(const char *text);         /* the help: where it was asked, or in a box */
int window_arcade_first(void);              /* before the game starts, when its files are not there. 0: there is no arcade version */
int window_ask(const char *text);           /* yes or no */
void window_quit(void);                     /* the program ends */
void window_arcade(void);                   /* the arcade version, in the same place. It comes back when the player does */
extern int window_alone;                    /* --arcade: there is no going back */
extern int port_full;
#ifdef _WIN32
extern unsigned short port_from[];          /* the folder it was started from */
#endif
int window_progress(int percent);           /* taking the files from the disc; 0: the player closed it */
int window_pick(char *path, int size);      /* the player's disc image; 0: none */
/* what the console has further up, here after its memory: the scratchpad (0x70000000) and the registers (0x10000000) */
#define SCRATCHPAD 0x2000000u
#define REGISTERS  0x2010000u
#endif
