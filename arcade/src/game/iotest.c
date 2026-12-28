/* iotest.c - the I/O TEST page KOF XI adds to the board's test menu: both players' buttons and
 * the coin, test and service switches, OFF in white and ON in green. @base 8C05B820 */
#include "kofxi.h"

static void iotest_player1(void);
static void iotest_player2(void);
static void iotest_coins(SX_INPUT_SYSTEM *sys);
static void iotest_print_lines(const SX_MENU_TEXT *lines, long n);

const SX_MENU_TEXT g_8C10EF78[] = {
    { 16, GREEN, LOC(2, 7), "I/O TEST" },
};
const long g_iotest_line_count = 1;

const SX_MENU_TEXT g_8C10EF8C[11] = {
    { 8, GREEN, LOC(7, 9), "PLAYER 1" },
    { 8, WHITE, LOC(9, 9), "START  :OFF" },
    { 8, WHITE, LOC(11, 9), "SHOT1  :OFF" },
    { 8, WHITE, LOC(12, 9), "SHOT2  :OFF" },
    { 8, WHITE, LOC(13, 9), "SHOT3  :OFF" },
    { 8, WHITE, LOC(14, 9), "SHOT4  :OFF" },
    { 8, WHITE, LOC(15, 9), "SHOT5  :OFF" },
    { 8, WHITE, LOC(17, 9), "UP     :OFF" },
    { 8, WHITE, LOC(18, 9), "DOWN   :OFF" },
    { 8, WHITE, LOC(19, 9), "LEFT   :OFF" },
    { 8, WHITE, LOC(20, 9), "RIGHT  :OFF" },
};

const SX_MENU_TEXT g_8C10F03C[11] = {
    { 8, GREEN, LOC(7, 25), "PLAYER 2" },
    { 8, WHITE, LOC(9, 25), "START  :OFF" },
    { 8, WHITE, LOC(11, 25), "SHOT1  :OFF" },
    { 8, WHITE, LOC(12, 25), "SHOT2  :OFF" },
    { 8, WHITE, LOC(13, 25), "SHOT3  :OFF" },
    { 8, WHITE, LOC(14, 25), "SHOT4  :OFF" },
    { 8, WHITE, LOC(15, 25), "SHOT5  :OFF" },
    { 8, WHITE, LOC(17, 25), "UP     :OFF" },
    { 8, WHITE, LOC(18, 25), "DOWN   :OFF" },
    { 8, WHITE, LOC(19, 25), "LEFT   :OFF" },
    { 8, WHITE, LOC(20, 25), "RIGHT  :OFF" },
};

const SX_MENU_TEXT g_8C10F0EC[11] = {
    { 8, GREEN, LOC(7, 9), "PLAYER 1" },
    { 8, WHITE, LOC(9, 9), "START  :ON" },
    { 8, WHITE, LOC(11, 9), "SHOT1  :ON" },
    { 8, WHITE, LOC(12, 9), "SHOT2  :ON" },
    { 8, WHITE, LOC(13, 9), "SHOT3  :ON" },
    { 8, WHITE, LOC(14, 9), "SHOT4  :ON" },
    { 8, WHITE, LOC(15, 9), "SHOT5  :ON" },
    { 8, WHITE, LOC(17, 9), "UP     :ON" },
    { 8, WHITE, LOC(18, 9), "DOWN   :ON" },
    { 8, WHITE, LOC(19, 9), "LEFT   :ON" },
    { 8, WHITE, LOC(20, 9), "RIGHT  :ON" },
};

const SX_MENU_TEXT g_8C10F19C[11] = {
    { 8, GREEN, LOC(7, 25), "PLAYER 2" },
    { 8, WHITE, LOC(9, 25), "START  :ON" },
    { 8, WHITE, LOC(11, 25), "SHOT1  :ON" },
    { 8, WHITE, LOC(12, 25), "SHOT2  :ON" },
    { 8, WHITE, LOC(13, 25), "SHOT3  :ON" },
    { 8, WHITE, LOC(14, 25), "SHOT4  :ON" },
    { 8, WHITE, LOC(15, 25), "SHOT5  :ON" },
    { 8, WHITE, LOC(17, 25), "UP     :ON" },
    { 8, WHITE, LOC(18, 25), "DOWN   :ON" },
    { 8, WHITE, LOC(19, 25), "LEFT   :ON" },
    { 8, WHITE, LOC(20, 25), "RIGHT  :ON" },
};

/* coin A, test, coin B, service */
const SX_MENU_TEXT g_8C10F24C[4] = {
    { 8, WHITE, LOC(23, 9), "COIN A :OFF" },
    { 8, WHITE, LOC(25, 9), "TEST   :OFF" },
    { 8, WHITE, LOC(23, 25), "COIN B :OFF" },
    { 8, WHITE, LOC(25, 25), "SERVICE:OFF" },
};

const SX_MENU_TEXT g_8C10F28C[4] = {
    { 8, WHITE, LOC(23, 9), "COIN A :ON" },
    { 8, WHITE, LOC(25, 9), "TEST   :ON" },
    { 8, WHITE, LOC(23, 25), "COIN B :ON" },
    { 8, WHITE, LOC(25, 25), "SERVICE:ON" },
};

const long g_8C10F2CC = 11;

/* the board's bits for START, SHOT1-5, UP, DOWN, LEFT, RIGHT */
const unsigned long g_8C10F2D0[12] = {
    0x8000, 0x10, 0x20, 0x40, 0x80, 0x100, 1, 2, 4, 8, 0, 0,
};

/* the file's variables, in the order they have in RAM (8C18925C-8C189260) */
long g_8C18925C;

long iotest_screen(void)
{
    SX_INPUT_SYSTEM *sys;
    unsigned char key;

    g_8C18925C = 1;
    sxMenuClearKeys();
    njSetBackColor(0, 0, 0);
    iotest_print_lines(sxMenuExitText, sxMenuExitTextCount);
    sys = sxInputGetSystem();
    iotest_print_lines(g_8C10EF78, g_iotest_line_count);
    iotest_player1();
    iotest_player2();
    iotest_coins(sys);
    switch (key = sxMenuInput()) {
    case 1:
        break;
    case 2:
        g_8C18925C = 0;
        sxMenuClearKeys();
        sxMenuSetKeyNext(2);
        sxMenuSetKeyEnter(0x1F0);
        break;
    case 0:
    default:
        break;
    }
    return g_8C18925C;
}

static void iotest_player1(void)
{
    unsigned char i;
    SX_BUTTONS *p;

    p = sxInputGetPlayer(0);
    iotest_print_lines(&g_8C10EF8C[0], g_iotest_line_count);
    for (i = 1; i < 11; i++) {
        if (p->on & g_8C10F2D0[i - 1]) {
            iotest_print_lines(&g_8C10F0EC[i], g_iotest_line_count);
        } else {
            iotest_print_lines(&g_8C10EF8C[i], g_iotest_line_count);
        }
    }
}

static void iotest_player2(void)
{
    unsigned char i;
    SX_BUTTONS *p;

    p = sxInputGetPlayer(1);
    iotest_print_lines(&g_8C10F03C[0], g_iotest_line_count);
    for (i = 1; i < 11; i++) {
        if (p->on & g_8C10F2D0[i - 1]) {
            iotest_print_lines(&g_8C10F19C[i], g_iotest_line_count);
        } else {
            iotest_print_lines(&g_8C10F03C[i], g_iotest_line_count);
        }
    }
}

static void iotest_coins(SX_INPUT_SYSTEM *sys)
{
    if (sxCoinGetSwitch(1)) {
        iotest_print_lines(&g_8C10F28C[0], g_iotest_line_count);
    } else {
        iotest_print_lines(&g_8C10F24C[0], g_iotest_line_count);
    }
    if (sys->on & 0x4000) {
        iotest_print_lines(&g_8C10F28C[1], g_iotest_line_count);
    } else {
        iotest_print_lines(&g_8C10F24C[1], g_iotest_line_count);
    }
    if (sxCoinGetSwitch(2)) {
        iotest_print_lines(&g_8C10F28C[2], g_iotest_line_count);
    } else {
        iotest_print_lines(&g_8C10F24C[2], g_iotest_line_count);
    }
    if (sys->on & 0x2000) {
        iotest_print_lines(&g_8C10F28C[3], g_iotest_line_count);
    } else {
        iotest_print_lines(&g_8C10F24C[3], g_iotest_line_count);
    }
}

static void iotest_print_lines(const SX_MENU_TEXT *lines, long n)
{
    long i;

    for (i = 0; i < n; i++) {
        njPrintSize(lines[i].size * sxSysGetScreenType());
        njPrintColor(lines[i].color);
        njPrintC(lines[i].loc, lines[i].str);
    }
}
