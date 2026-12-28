/* credit.c - the credits once a frame: who may join or continue, the "FREE PLAY" and credit
 * displays
 * @base 8C0D4784 */
#include "kofxi.h"

typedef struct {
    long unk[4];
    void *work;                 /* 16 */
} TASK;

/* the board's credit setting (17 bytes) */
typedef struct {
    char b0;                    /* 0: free play */
    char b1;                    /* 1: each player has its own credits */
    char unk2[15];
} SX_SETTING;

/* a player's coins and credits (8 bytes) */
typedef struct {
    char unk0[4];
    unsigned short w4;          /* 4: the credits */
    unsigned char b6;           /* 6: */
    char unk7;
} SX_CREDITSLOT;

/* the shared credits as the board counts them (3 bytes) */
typedef struct {
    unsigned char b0;           /* 0: the credits */
    unsigned char b1;           /* 1: the coins a credit takes */
    unsigned char b2;           /* 2: the coins put in towards the next */
} SX_CREDITINFO;

/* the credits (48 bytes) */
typedef struct {
    char unk0[7];
    unsigned char b7;           /* 7: */
    char unk8[2];
    unsigned short w10;         /* 10: the shared credits */
    char unk12[2];
    unsigned char b14;
    char unk15;
    SX_CREDITSLOT e[4];         /* 16: each player's */
} SX_CREDIT;

/* a place on the screen */
typedef struct {
    float x;
    float y;
} POSF;

extern POSF g_8C1306C4[];              /* where each side's notice goes: with a credit */
extern POSF g_8C1306D4[];              /* to insert coins */
extern POSF g_8C1306E4[];
extern POSF g_8C1306F4[];
extern char g_8C12EE4C[];              /* the notices' sprites: "INSERT COIN" */
extern char g_cell_free_play[];              /* "FREE PLAY" */
extern char g_8C12EE5C[];
extern char g_8C12EF24[];              /* "PRESS START" */
extern char g_fixed_font[];
extern POSF g_8C130704[];              /* where each side's notice goes in versus mode */
extern float g_8C130714[];
extern long g_8C13071C[];
extern float g_8C13072C[];
extern float g_8C130734[];
extern float g_8C13073C[];
extern float g_8C130764[];
/* where a side's countdown digits go */
typedef struct {
    POSF tens;
    POSF ones;
} DIGPOS;

extern DIGPOS g_8C130744[];
extern char g_font_cells[][8];           /* the digits' sprites from [20] */
extern char g_8C12EE64[];
extern char g_8C12EF2C[];
extern short g_join_countdown[2];            /* the join countdown: seconds, frames */
extern short g_continue_countdown[2];            /* the continue countdown */
extern unsigned char g_sides_playing;
extern unsigned char g_join_notices;
extern unsigned char g_player_states[];

extern unsigned char g_credits_new_now;
extern unsigned char g_credits_new;
extern unsigned short g_scene_number;
extern unsigned char g_sides_count;
extern unsigned char g_credits_hidden;
extern unsigned char g_join_forbidden;
extern long g_frame_count;
extern unsigned char g_name_entry_wanted[];
extern unsigned char g_board_area;

void sxCreditGetSetting(SX_SETTING *s);
void sxCreditGet(SX_CREDIT *c);
unsigned char sxCreditGetEvent(void);
long sxCoinGetError(void);
void sound_confirm(void);
long backup_save(long n);
void name_entry_input(void);
void coin_error(void);
void scene_go(void (*func)(void));
void coin_error_start(void);
void sxCreditGetInfo(unsigned char port, SX_CREDITINFO *info);
extern char g_8C12EEBC[];
extern char g_cell_credit_digits[];
void fixed_font_color(unsigned long col);
void fixed_font_print(long x, ...);
void draw_shared_credits(SX_CREDIT *cr);
void draw_each_credits(SX_CREDIT *cr);
void player_state3(long side);
void player_state0(long side);
long sxCreditIsReady(unsigned char port);
unsigned short pad_read_board(long pad, long kind);
void draw_cell(void *spr, void *tex, float x, float y, long a, long b, float z, float w,
                long c, long d);

void credits_display(SX_SETTING *set, SX_CREDIT *cr);
void draw_side_notices(SX_SETTING *set, SX_CREDIT *cr);
void draw_versus_notices(SX_SETTING *set, SX_CREDIT *cr);
void draw_credits_line(SX_SETTING *set, SX_CREDIT *cr);
void draw_versus_notice_shared(SX_SETTING *set, SX_CREDIT *cr, float x, float y, long side);
void draw_versus_notice_each(SX_SETTING *set, SX_CREDIT *cr, float x, float y, long side);
void draw_join_countdown(long side, float x, float y);
void draw_joined_countdown(long side, float x, float y);

/* the file's variables, in the order they have in RAM (8C369644-8C369688) */
unsigned char g_credit_error;
SX_SETTING g_8C369645;
SX_CREDIT g_8C369656;

/* once a frame: the credits put in since the last frame, the errors, the displays */
void credits_frame(void)
{
    unsigned char i;
    unsigned char n;
    char u65;
    SX_SETTING set;
    SX_CREDIT cr;

#ifdef KOFXI_PORT             /* the bytes between their fields are kept too, and were what the stack had: two PCs have to have the same */
    memset(&set, 0, sizeof set);
    memset(&cr, 0, sizeof cr);
#endif
    sxCreditGetSetting(&set);
    sxCreditGet(&cr);
    g_credits_new_now = 0;
    g_credit_error = sxCreditGetEvent();
    if (g_credit_error == 1) {
        sound_confirm();
    } else if (g_credit_error == 2) {
        sound_confirm();
    } else {
    }
    if (g_credit_error == 1 || g_credit_error == 2) {
        if (!set.b1) {
            g_credits_new_now |= 3;
        } else {
            for (i = 0; i < g_sides_count; i++) {
                if (cr.e[i].w4 != g_8C369656.e[i].w4) {
                    g_credits_new_now |= 1 << i;
                }
            }
        }
    }
    if (g_join_forbidden & 3) {
        if (g_credits_new_now) {
            if ((g_scene_number & 0xFF00) != 0x300) {
                g_credits_new = g_credits_new_now;
            } else {
                g_credits_new = 0;
            }
        }
    }
    g_8C369645 = set;
    g_8C369656 = cr;
    if (!sxCoinGetError()) {
        n = 0;
        for (i = 0; i < g_sides_count; i++) {
            if (g_name_entry_wanted[i] & 3) {
                n++;
            }
        }
        for (i = 0; i < g_sides_count; i++) {
            if (g_name_entry_wanted[i] & 4) {
                backup_save(3);
                g_name_entry_wanted[i] &= 0xFB;
            }
            if (g_name_entry_wanted[i] & 8) {
                backup_save(4);
                g_name_entry_wanted[i] &= 0xF7;
            }
        }
        if (n) {
            name_entry_input();
        } else {
            credits_display(&set, &cr);
        }
        draw_credits_line(&set, &cr);
    } else {
        coin_error();
    }
}

/* whether a credit is in: 0 none or free play, 1 one, 2 not yet */
char credit_status(void)
{
    long i;
    char f[4];
    SX_SETTING set;
    SX_CREDIT cr;

    sxCreditGetSetting(&set);
    sxCreditGet(&cr);
    if (set.b0) {
        return 0;
    }
    if (!set.b1) {
        if (cr.b14 == 1) {
            return 0;
        }
        if (cr.w10 > 0) {
            return 1;
        } else {
            return 2;
        }
    } else {
        for (i = 0; i < g_sides_count; i++) {
            f[i] = 0;
            if (cr.e[i].b6 == 1) {
                return 0;
            } else if (cr.e[i].w4 > 0) {
                f[i] = 1;
            }
        }
        for (i = 0; i < g_sides_count; i++) {
            if (f[i]) {
                return 1;
            }
        }
    }
    return 2;
}

/* the credit display, when the game shows one */
void credits_display(SX_SETTING *set, SX_CREDIT *cr)
{
    char u0[28];

    if (g_credits_hidden & 2) {
        return;
    }
    if (!(g_scene_number & 0xFF00)) {
        return;
    }
    if ((g_scene_number & 0xFF00) != 0x300) {
        if (!(g_frame_count & 64)) {
            return;
        }
        draw_side_notices(set, cr);
    } else {
        draw_versus_notices(set, cr);
    }
}

/* the notice under each side: insert coin, press start or free play */
void draw_side_notices(SX_SETTING *set, SX_CREDIT *cr)
{
    long i;
    long j;
    long n;
    long u12;
    unsigned char c;
    float x;
    float y;

    if (g_join_forbidden & 3) {
        if (set->b0 == 0) {
            if (set->b1 != 0) {
                for (i = 0; i < g_sides_count; i++) {
                    x = g_8C1306D4[i].x;
                    y = g_8C1306D4[i].y;
                    n = 0;
                    for (j = 0; j < g_sides_count; j++) {
                        if (cr->e[j].b6 != 1 && cr->e[j].w4 <= 0) {
                            n++;
                        }
                    }
                    if (n >= 2) {
                        draw_cell(g_8C12EE5C, g_fixed_font, 272.0f, 328.0f, 0, 1, 17.0f, 512.0f, -1, 0);
                    } else {
                        draw_cell(g_8C12EE5C, g_fixed_font, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
                    }
                }
            } else {
                draw_cell(g_8C12EE5C, g_fixed_font, 278.0f, 328.0f, 0, 1, 17.0f, 512.0f, -1, 0);
            }
        } else {
            draw_cell(g_8C12EE5C, g_fixed_font, 278.0f, 328.0f, 0, 1, 17.0f, 512.0f, -1, 0);
        }
    } else {
        if (set->b0 == 0) {
            if (set->b1 == 0) {
                if (cr->b14 == 1) {
                    draw_cell(g_cell_free_play, g_fixed_font, 278.0f, 328.0f, 0, 1, 17.0f, 512.0f, -1, 0);
                } else if (cr->w10 > 0) {
                    draw_cell(g_8C12EF24, g_fixed_font, 278.0f, 328.0f, 0, 1, 17.0f, 512.0f, -1, 0);
                } else {
                    draw_cell(g_8C12EE4C, g_fixed_font, 272.0f, 328.0f, 0, 1, 17.0f, 512.0f, -1, 0);
                }
            } else {
                for (i = 0; i < g_sides_count; i++) {
                    x = g_8C1306E4[i].x;
                    y = g_8C1306E4[i].y;
                    c = 0;
                    if (cr->e[i].b6 == 1) {
                        c = 1;
                        x = g_8C1306C4[i].x;
                        y = g_8C1306C4[i].y;
                    } else if (cr->e[i].w4 > 0) {
                        c = 2;
                        x = g_8C1306F4[i].x;
                        y = g_8C1306F4[i].y;
                    }
                    if (c == 0) {
                        n = 0;
                        for (j = 0; j < g_sides_count; j++) {
                            if (cr->e[j].b6 != 1 && cr->e[j].w4 <= 0) {
                                n++;
                            }
                        }
                        if (n >= 2) {
                            draw_cell(g_8C12EE4C, g_fixed_font, 272.0f, 328.0f, 0, 1, 17.0f, 512.0f, -1, 0);
                        } else {
                            draw_cell(g_8C12EE4C, g_fixed_font, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
                        }
                    } else if (c == 1) {
                        draw_cell(g_cell_free_play, g_fixed_font, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
                    } else {
                        draw_cell(g_8C12EF24, g_fixed_font, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
                    }
                }
            }
        } else {
            draw_cell(g_cell_free_play, g_fixed_font, 278.0f, 328.0f, 0, 1, 17.0f, 512.0f, -1, 0);
        }
    }
}

/* the notices in versus mode, one for each side */
void draw_versus_notices(SX_SETTING *set, SX_CREDIT *cr)
{
    long i;
    long n;
    long u12;
    long u8;
    float x;
    float y;

    for (i = 0; i < g_sides_count; i++) {
        if ((1 << i) & g_join_forbidden) {
            if (!((1 << i) & g_sides_playing)) {
                if (!(g_frame_count & 64)) {
                    return;
                }
                x = g_8C130704[i].x;
                y = g_8C130704[i].y;
                draw_cell(g_8C12EE5C, g_fixed_font, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
            }
        } else {
            n = g_player_states[i];
            if (g_8C13071C[n] != 255) {
                if (!g_join_notices) {
                    if (set->b0 != 0) {
                        if (g_frame_count & 64) {
                            x = g_8C130714[i];
                            y = -4.0f;
                            draw_cell(g_cell_free_play, g_fixed_font, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
                        }
                    } else if (!set->b1) {
                        draw_versus_notice_shared(set, cr, x, y, i);
                    } else {
                        draw_versus_notice_each(set, cr, x, y, i);
                    }
                }
                if ((1 << i) & g_join_notices) {
                    draw_join_countdown(i, x, y);
                } else if ((1 << (i + 2)) & g_join_notices) {
                    draw_joined_countdown(i, x, y);
                }
            }
        }
    }
}

/* a side's notice in versus mode, with shared credits */
void draw_versus_notice_shared(SX_SETTING *set, SX_CREDIT *cr, float x, float y, long side)
{
    if (!(g_frame_count & 64)) {
        return;
    }
    if (cr->b14 == 1) {
        x = g_8C130714[side];
        y = -4.0f;
        draw_cell(g_cell_free_play, g_fixed_font, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
    } else if (cr->w10 > 0) {
        x = g_8C13072C[side];
        y = -4.0f;
        draw_cell(g_8C12EF24, g_fixed_font, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
    } else {
        x = g_8C130734[side];
        y = -4.0f;
        draw_cell(g_8C12EE4C, g_fixed_font, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
    }
}

/* a side's notice in versus mode, with credits for each player */
void draw_versus_notice_each(SX_SETTING *set, SX_CREDIT *cr, float x, float y, long side)
{
    unsigned char c;

    c = 0;
    if (cr->e[side].b6 == 1) {
        c = 1;
    } else if (cr->e[side].w4 > 0) {
        c = 2;
    }
    if (!(g_frame_count & 64)) {
        return;
    }
    if (c == 0) {
        x = g_8C130734[side];
        y = -4.0f;
        draw_cell(g_8C12EE4C, g_fixed_font, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
    } else if (c == 1) {
        x = g_8C130714[side];
        y = -4.0f;
        draw_cell(g_cell_free_play, g_fixed_font, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
    } else {
        x = g_8C13072C[side];
        y = -4.0f;
        draw_cell(g_8C12EF24, g_fixed_font, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
    }
}

/* a side's countdown to join: the seconds left, counted down a frame at a time, and start
 * cuts it short */
void draw_join_countdown(long side, float x, float y)
{
    long tens;
    long ones;
    unsigned short key;

    key = 0;
    x = g_8C13073C[side];
    y = -4.0f;
    draw_cell(g_8C12EE64, g_fixed_font, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
    if (g_credit_error == 1) {
        if (sxCreditIsReady(side) == 1) {
            g_join_countdown[0] = 20;
            g_join_countdown[1] = 60;
        }
    } else if (g_credit_error == 2) {
        if (sxCreditIsReady(side) == 1) {
            g_join_countdown[0] = 20;
            g_join_countdown[1] = 60;
        }
    }
    tens = g_join_countdown[0] / 10;
    ones = g_join_countdown[0] % 10;
    x = g_8C130744[side].tens.x;
    y = g_8C130744[side].tens.y;
    if (tens) {
        draw_cell(g_font_cells[tens + 20], g_fixed_font, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
    }
    x = g_8C130744[side].ones.x;
    y = g_8C130744[side].ones.y;
    draw_cell(g_font_cells[ones + 20], g_fixed_font, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
    if (--g_join_countdown[1] < 0) {
        g_join_countdown[1] = 59;
        if (--g_join_countdown[0] < 0) {
            g_join_countdown[0] = 0;
            g_join_notices &= ~(1 << side);
            g_join_notices |= 1 << (side + 2);
            player_state3(side);
            g_continue_countdown[0] = 0;
            g_continue_countdown[1] = 59;
        }
    }
    key = pad_read_board(side, 2);
    key &= 0x1F00;
    if (g_join_countdown[0] <= 17) {
        if (key) {
            if (--g_join_countdown[0] < 0) {
                g_join_countdown[0] = 0;
                g_join_countdown[1] = 0;
                g_join_notices &= ~(1 << side);
                g_join_notices |= 1 << (side + 2);
                player_state3(side);
                g_continue_countdown[0] = 0;
                g_continue_countdown[1] = 59;
            } else {
                g_join_countdown[1] = 59;
            }
        }
    }
}

/* a side's countdown after joining */
void draw_joined_countdown(long side, float x, float y)
{
    x = g_8C130764[side];
    y = -4.0f;
    draw_cell(g_8C12EF2C, g_fixed_font, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
    if (--g_continue_countdown[1] < 0) {
        g_continue_countdown[1] = 59;
        if (--g_continue_countdown[0] < 0) {
            g_continue_countdown[0] = 0;
            g_join_notices &= ~(1 << (side + 2));
            player_state0(side);
        }
    }
}

/* the credits line at the bottom of the screen, or "FREE PLAY" */
void draw_credits_line(SX_SETTING *set, SX_CREDIT *cr)
{
    long u0;

    if (g_credits_hidden & 1) {
        return;
    }
#ifdef SIGNATURE            /* tools/modrom.py: not SNK's; the font only has capitals */
    fixed_font_color(-1);
    fixed_font_print(15, 1, "LETRAM CHI");
#endif
    if (g_scene_number & 0xFF00) {
        if (set->b0 == 0) {
            if (set->b1 == 0) {
                draw_shared_credits(cr);
            } else {
                draw_each_credits(cr);
            }
        } else {
            fixed_font_color(-1);
            fixed_font_print(15, 29, "FREE PLAY");
        }
    } else {
        if (g_scene_number == 8) {
            if (g_board_area != 1) {
                if (set->b0 == 0) {
                    if (set->b1 == 0) {
                        draw_shared_credits(cr);
                    } else {
                        draw_each_credits(cr);
                    }
                } else {
                    fixed_font_color(-1);
                    fixed_font_print(15, 29, "FREE PLAY");
                }
            }
        }
    }
}

/* "CREDIT" and the shared credits, with the coins towards the next one */
void draw_shared_credits(SX_CREDIT *cr)
{
    unsigned char tens;
    unsigned char ones;
    float x;
    float y;
    SX_CREDITINFO info;

    sxCreditGetInfo(0, &info);
    x = 256.0f;
    y = 464.0f;
    draw_cell(g_8C12EEBC, g_fixed_font, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
    if (cr->b7 != 1) {
        if (info.b2) {
            x = 356.0f;
            y = 464.0f;
            draw_cell(g_font_cells[info.b2 + 32], g_fixed_font, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
            x = 364.0f;
            y = 464.0f;
            draw_cell(g_cell_credit_digits, g_fixed_font, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
            x = 372.0f;
            y = 464.0f;
            draw_cell(g_font_cells[info.b1 + 32], g_fixed_font, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
        } else if (!info.b0) {
            x = 356.0f;
            y = 464.0f;
            draw_cell(g_font_cells[info.b2 + 32], g_fixed_font, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
            x = 364.0f;
            y = 464.0f;
            draw_cell(g_cell_credit_digits, g_fixed_font, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
            x = 372.0f;
            y = 464.0f;
            draw_cell(g_font_cells[info.b1 + 32], g_fixed_font, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
        }
    }
    tens = info.b0 / 10;
    ones = info.b0 % 10;
    if (tens) {
        x = 330.0f;
        y = 464.0f;
        draw_cell(g_font_cells[tens + 32], g_fixed_font, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
    }
    if (cr->b7 != 1 && !info.b0) {
        return;
    }
    x = 340.0f;
    y = 464.0f;
    draw_cell(g_font_cells[ones + 32], g_fixed_font, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
}

/* "CREDIT" for each player and each one's credits and coins */
void draw_each_credits(SX_CREDIT *cr)
{
    unsigned char tens;
    unsigned char ones;
    float x;
    float y;
    SX_CREDITINFO info[2];

    sxCreditGetInfo(0, &info[0]);
    sxCreditGetInfo(1, &info[1]);
    x = 44.0f;
    y = 464.0f;
    draw_cell(g_8C12EEBC, g_fixed_font, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
    x = 492.0f;
    if (cr->b7 != 1) {
        x = 444.0f;
    }
    y = 464.0f;
    draw_cell(g_8C12EEBC, g_fixed_font, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
    if (cr->b7 != 1) {
        if (info[0].b2) {
            x = 152.0f;
            y = 464.0f;
            draw_cell(g_font_cells[info[0].b2 + 32], g_fixed_font, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
            x = 164.0f;
            y = 464.0f;
            draw_cell(g_cell_credit_digits, g_fixed_font, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
            x = 176.0f;
            y = 464.0f;
            draw_cell(g_font_cells[info[0].b1 + 32], g_fixed_font, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
        } else if (!info[0].b0) {
            x = 152.0f;
            y = 464.0f;
            draw_cell(g_font_cells[info[0].b2 + 32], g_fixed_font, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
            x = 164.0f;
            y = 464.0f;
            draw_cell(g_cell_credit_digits, g_fixed_font, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
            x = 176.0f;
            y = 464.0f;
            draw_cell(g_font_cells[info[0].b1 + 32], g_fixed_font, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
        }
        if (info[1].b2) {
            x = 552.0f;
            y = 464.0f;
            draw_cell(g_font_cells[info[1].b2 + 32], g_fixed_font, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
            x = 564.0f;
            y = 464.0f;
            draw_cell(g_cell_credit_digits, g_fixed_font, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
            x = 576.0f;
            y = 464.0f;
            draw_cell(g_font_cells[info[1].b1 + 32], g_fixed_font, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
        } else if (!info[1].b0) {
            x = 552.0f;
            y = 464.0f;
            draw_cell(g_font_cells[info[1].b2 + 32], g_fixed_font, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
            x = 564.0f;
            y = 464.0f;
            draw_cell(g_cell_credit_digits, g_fixed_font, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
            x = 576.0f;
            y = 464.0f;
            draw_cell(g_font_cells[info[1].b1 + 32], g_fixed_font, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
        }
    }
    tens = info[0].b0 / 10;
    ones = info[0].b0 % 10;
    if (tens) {
        x = 116.0f;
        y = 464.0f;
        draw_cell(g_font_cells[tens + 32], g_fixed_font, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
    }
    if (cr->b7 != 1) {
        if (info[0].b0) {
            x = 128.0f;
            y = 464.0f;
            draw_cell(g_font_cells[ones + 32], g_fixed_font, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
        }
    } else {
        x = 128.0f;
        y = 464.0f;
        draw_cell(g_font_cells[ones + 32], g_fixed_font, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
    }
    tens = info[1].b0 / 10;
    ones = info[1].b0 % 10;
    if (cr->b7 != 1) {
        if (tens) {
            x = 516.0f;
            y = 464.0f;
            draw_cell(g_font_cells[tens + 32], g_fixed_font, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
        }
        if (info[1].b0) {
            x = 528.0f;
            y = 464.0f;
            draw_cell(g_font_cells[ones + 32], g_fixed_font, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
        }
    } else {
        if (tens) {
            x = 564.0f;
            y = 464.0f;
            draw_cell(g_font_cells[tens + 32], g_fixed_font, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
        }
        x = 576.0f;
        y = 464.0f;
        draw_cell(g_font_cells[ones + 32], g_fixed_font, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
    }
}

/* two that do nothing */
void credit_nothing1(long a)
{
}

void credit_nothing2(void)
{
}

/* a coin error: back to the attract mode, unless already there */
void coin_error(void)
{
    if (g_scene_number != 6) {
        scene_go(coin_error_start);
    }
}

/* the data */
POSF g_8C1306C4[] = { { 64.0f, -4.0f }, { 488.0f, -4.0f } };
POSF g_8C1306D4[] = { { 64.0f, -4.0f }, { 488.0f, -4.0f } };
POSF g_8C1306E4[] = { { 64.0f, -4.0f }, { 480.0f, -4.0f } };
POSF g_8C1306F4[] = { { 64.0f, -4.0f }, { 464.0f, -4.0f } };
POSF g_8C130704[] = { { 64.0f, -4.0f }, { 488.0f, -4.0f } };
float g_8C130714[] = { 64.0f, 488.0f };
long g_8C13071C[] = { 254, 255, 254, 254 };
float g_8C13072C[] = { 64.0f, 464.0f };
float g_8C130734[] = { 64.0f, 480.0f };
float g_8C13073C[] = { 14.0f, 508.0f };
DIGPOS g_8C130744[] = { { { 100.0f, 26.0f }, { 113.0f, 26.0f } }, { { 594.0f, 26.0f }, { 607.0f, 26.0f } } };
float g_8C130764[] = { 64.0f, 504.0f };
