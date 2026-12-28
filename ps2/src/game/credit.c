/* credit.c - the credits once a frame: who may join or continue, the "FREE PLAY" and credit
 * displays
 * From kofxi-atomiswave's src/game/credit.c, the same game on another board. */
#include "game/kofxi.h"

typedef struct {
    int unk[4];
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

void func_0019F6F0(SX_SETTING *s);
void func_0019F700(SX_CREDIT *c);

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
extern char D_00366150[];
extern char g_8C12EF24[];              /* "PRESS START" */
extern char g_fixed_font[];
extern POSF D_00363730[];              /* where each side's notice goes in versus mode */
extern float D_00363740[];
extern int D_00363750[];
extern float g_8C13072C[];
extern float g_8C130734[];
extern float D_00363760[];
extern float D_00363790[];
/* where a side's countdown digits go */
typedef struct {
    POSF tens;
    POSF ones;
} DIGPOS;

extern DIGPOS D_00363770[];
extern char g_font_cells[][8];           /* the digits' sprites from [20] */
extern char D_00366158[];
extern char D_00366220[];
extern short g_join_countdown[2];            /* the join countdown: seconds, frames */
extern short g_continue_countdown[2];            /* the continue countdown */
extern unsigned char sides_in_play;
extern unsigned char g_join_notices;
extern unsigned char g_player_states[];

extern unsigned char g_credits_new_now;
extern unsigned char g_credits_new;
extern unsigned short scene;
extern unsigned char g_sides_count;
extern unsigned char g_credits_hidden;
extern unsigned char g_join_forbidden_as2;
extern int g_frame_count;
extern unsigned char g_name_entry_wanted[];
extern unsigned char g_board_area;

void sxCreditGetSetting(SX_SETTING *s);
void sxCreditGet(SX_CREDIT *c);
unsigned char sxCreditGetEvent(void);
int sxCoinGetError(void);
void sound_confirm(void);
int backup_save(int n);
void name_entry_input(void);
void coin_error(void);
void task_set(void (*func)(void));
void coin_error_start(void);
void sxCreditGetInfo(unsigned char port, SX_CREDITINFO *info);
extern char D_003661B0[];
extern char g_cell_credit_digits[];
void fixed_font_color(unsigned int col);
void fixed_font_print(int x, ...);
void draw_shared_credits(SX_CREDIT *cr);
void draw_each_credits(SX_CREDIT *cr);
void player_state3(unsigned char side);
void player_state0(unsigned char side);
int sxCreditIsReady(int port);
unsigned short pad_read_board(int pad, int kind);
void draw_cell(void *spr, void *tex, float x, float y, int a, int b, float z, float w,
                int c, int d);

void credits_display(SX_SETTING *set, SX_CREDIT *cr);
void draw_side_notices(SX_SETTING *set, SX_CREDIT *cr);
void draw_versus_notices(SX_SETTING *set, SX_CREDIT *cr);
void draw_credits_line(SX_SETTING *set, SX_CREDIT *cr);
void draw_versus_notice_shared(SX_SETTING *set, SX_CREDIT *cr, float x, float y, int side);
void draw_versus_notice_each(SX_SETTING *set, SX_CREDIT *cr, float x, float y, int side);
void draw_join_countdown(int side, float x, float y);
void draw_joined_countdown(int side, float x, float y);

/* the file's variables, in the order they have in RAM (8C369644-8C369688) */
unsigned char g_credit_error;

/* whether a credit is in: 0 none or free play, 1 one, 2 not yet */
/* whether a credit is in: none is needed here */
unsigned short credit_is_in(void)
{
    SX_SETTING set;
    SX_CREDIT cr;

    func_0019F6F0(&set);
    func_0019F700(&cr);
    return 0;
}

/* the credit display, when the game shows one */
void credits_display(SX_SETTING *set, SX_CREDIT *cr)
{
    char u0[28];

    if (g_credits_hidden & 2) {
        return;
    }
    if (!(scene & 0xFF00)) {
        return;
    }
    if ((scene & 0xFF00) != 0x300) {
        if (!(g_frame_count & 64)) {
            return;
        }
        draw_side_notices(set, cr);
    } else {
        draw_versus_notices(set, cr);
    }
}

/* the notice under each side: insert coin, press start or free play */
extern POSF D_003636F0[];
#ifdef KOFXI_PORT
/* the port shows the opening without its black frame, 640/592 larger: the notice is drawn that much smaller, to be where it is in the title */
void port_cell_scaled(void *spr, void *tex, float x, float y, float z, int col, float times);     /* picture.c */
static void notice_draw(void *spr, void *tex, float x, float y, int a, int b, float z, float w, int col, int back)
{
    if (scene == 0x100) {
        port_cell_scaled(spr, tex, 25.0f + x * 0.925f, 18.0f + y * 0.925f, z, col, 0.915f);   /* measured: the pieces go to whole dots */
    } else {
        draw_cell(spr, tex, x, y, a, b, z, w, col, back);
    }
}
#define draw_cell notice_draw
#endif
void draw_side_notices(SX_SETTING *set, SX_CREDIT *cr)
{
    int i;
    int j;
    int n;
    float x;
    float y;

    if (g_join_forbidden_as2 & 3) {
        if ((unsigned char)set->b0 == 0) {
            if ((unsigned char)set->b1 != 0) {
                for (i = 0; i < g_sides_count; i++) {
                    x = D_003636F0[i + 2].x;
                    y = D_003636F0[i + 2].y;
                    n = 0;
                    for (j = 0; j < g_sides_count; j++) {
                        if (cr->e[j].b6 != 1 && cr->e[j].w4 <= 0) {
                            n++;
                        }
                    }
                    if (n >= 2) {
                        draw_cell(D_00366150, g_fixed_font, 272.0f, 328.0f, 0, 1, 17.0f, 512.0f, -1, 0);
                    } else {
                        draw_cell(D_00366150, g_fixed_font, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
                    }
                }
            } else {
                draw_cell(D_00366150, g_fixed_font, 278.0f, 328.0f, 0, 1, 17.0f, 512.0f, -1, 0);
            }
        } else {
            draw_cell(D_00366150, g_fixed_font, 278.0f, 328.0f, 0, 1, 17.0f, 512.0f, -1, 0);
        }
    } else {
        draw_cell(g_cell_free_play, g_fixed_font, 250.0f, 328.0f, 0, 1, 17.0f, 512.0f, -1, 0);
    }
}
#ifdef KOFXI_PORT
#undef draw_cell
#endif

/* the notices in versus mode, one for each side */
void draw_versus_notices(SX_SETTING *set, SX_CREDIT *cr)
{
    int i;
    float x;
    float y;

    for (i = 0; i < g_sides_count; i++) {
        if (g_join_forbidden_as2 & (1 << i)) {
            if (!(sides_in_play & (1 << i))) {
                if (!(g_frame_count & 64)) {
                    return;
                }
                x = D_00363730[i].x;
                y = D_00363730[i].y;
                y += 20.0f;
                draw_cell(D_00366150, g_fixed_font, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
            }
        } else {
            if (D_00363750[g_player_states[i]] != 255) {
                if (!g_join_notices) {
                    if (g_frame_count & 64) {
                        x = D_00363740[i];
                        y = -4.0f;
                        y += 20.0f;
                        draw_cell(g_cell_free_play, g_fixed_font, x - 28.0f, y, 0, 1, 17.0f, 512.0f, -1, 0);
                    }
                }
                if (g_join_notices & (1 << i)) {
                    draw_join_countdown(i, x, y);
                } else if (g_join_notices & ((1 << i) << 2)) {
                    draw_joined_countdown(i, x, y);
                }
            }
        }
    }
}

/* a side's countdown to join: the seconds left, counted down a frame at a time, and start
 * cuts it short */
void draw_join_countdown(int side, float x, float y)
{
    int tens;
    int ones;
    unsigned short key;

    key = 0;
    x = D_00363760[side];
    y = -4.0f;
    draw_cell(D_00366158, g_fixed_font, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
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
    x = D_00363770[side].tens.x;
    y = D_00363770[side].tens.y;
    if (tens) {
        draw_cell(g_font_cells[tens + 20], g_fixed_font, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
    }
    x = D_00363770[side].ones.x;
    y = D_00363770[side].ones.y;
    draw_cell(g_font_cells[ones + 20], g_fixed_font, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
    if (--g_join_countdown[1] < 0) {
        g_join_countdown[1] = 59;
        if (--g_join_countdown[0] < 0) {
            g_join_countdown[0] = 0;
            g_join_notices &= ~(1 << side);
            g_join_notices |= (1 << side) << 2;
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
                g_join_notices |= (1 << side) << 2;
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
void draw_joined_countdown(int side, float x, float y)
{
    x = D_00363790[side];
    y = -4.0f;
    draw_cell(D_00366220, g_fixed_font, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
    if (--g_continue_countdown[1] < 0) {
        g_continue_countdown[1] = 59;
        if (--g_continue_countdown[0] < 0) {
            g_continue_countdown[0] = 0;
            g_join_notices &= ~((1 << side) << 2);
            player_state0(side);
        }
    }
}

#ifdef NON_MATCHING
/* 0x1756A0, not matching yet */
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
    draw_cell(D_003661B0, g_fixed_font, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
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
#endif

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
    draw_cell(D_003661B0, g_fixed_font, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
    x = 492.0f;
    if (cr->b7 != 1) {
        x = 444.0f;
    }
    y = 464.0f;
    draw_cell(D_003661B0, g_fixed_font, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
    if (cr->b7 != 1) {
        if (info[0].b2 != 0) {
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
        if (info[1].b2 != 0) {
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

/* a coin error: back to the attract mode, unless already there */
void coin_error(void)
{
    if (scene != 6) {
        task_set(coin_error_start);
    }
}

/* the data */
extern POSF g_8C1306C4[];
extern POSF g_8C1306D4[];
extern POSF g_8C1306E4[];
extern POSF g_8C1306F4[];
POSF D_00363730[] = { { 64.0f, -4.0f }, { 488.0f, -4.0f } };
float D_00363740[] = { 64.0f, 488.0f };
int D_00363750[] = { 254, 255, 254, 254 };
float D_00363760[] = { 14.0f, 508.0f };
DIGPOS D_00363770[] = { { { 100.0f, 26.0f }, { 113.0f, 26.0f } }, { { 594.0f, 26.0f }, { 607.0f, 26.0f } } };
float D_00363790[] = { 64.0f, 504.0f };
