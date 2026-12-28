/* settings.c - KOF XI's GAME SETTINGS pages in the board's operator menu (registered with
 * sxConfigMenuSetGameSetting): play time, difficulty, continue, blood (page 0), flash, versus
 * mode, volumes, factory settings (page 1), the buttons (page 2), the time release (page 3).
 * Page and cursor stay in the backup block (g_backup.set.s0) and in g_settings_cursor. @base 8C05BB70 */
#include "kofxi.h"

const SX_MENU_TEXT g_8C10F474[] = {
    { 16, GREEN, LOC(1, 4), "GAME SETTINGS " },
    { 8, WHITE, LOC(6, 9), ">NEXT PAGE    " },
    { 8, WHITE, LOC(8, 9), "PLAY TIME     " },
    { 8, WHITE, LOC(10, 9), "HOW TO PLAY   " },
    { 8, WHITE, LOC(12, 9), "DIFFICULTY    " },
    { 8, WHITE, LOC(14, 9), "VERSUS LIMIT  " },
    { 8, WHITE, LOC(16, 9), "CONTINUE      " },
    { 8, WHITE, LOC(18, 9), "CONT.SERVICE  " },
    { 8, WHITE, LOC(20, 9), "BLOOD         " },
    { 8, WHITE, LOC(22, 9), "SAVE&EXIT     " },
};
const long g_8C10F514 = sizeof g_8C10F474 / sizeof g_8C10F474[0];

const SX_MENU_TEXT g_8C10F518[] = {
    { 8, WHITE, LOC(8, 22), "SLOW" },
    { 8, WHITE, LOC(8, 22), "LITTLE SLOW" },
    { 8, WHITE, LOC(8, 22), "NORMAL" },
    { 8, WHITE, LOC(8, 22), "LITTLE FAST" },
    { 8, WHITE, LOC(8, 22), "FAST" },
};
const long g_8C10F568 = sizeof g_8C10F518 / sizeof g_8C10F518[0];

const SX_MENU_TEXT g_8C10F56C[] = {
    { 8, WHITE, LOC(10, 22), "OFF" },
    { 8, WHITE, LOC(10, 22), "ON" },
};
const long g_8C10F58C = sizeof g_8C10F56C / sizeof g_8C10F56C[0];

const SX_MENU_TEXT g_8C10F590[] = {
    { 8, WHITE, LOC(12, 22), "1" },
    { 8, WHITE, LOC(12, 22), "2" },
    { 8, WHITE, LOC(12, 22), "3" },
    { 8, WHITE, LOC(12, 22), "4" },
    { 8, WHITE, LOC(12, 22), "5" },
    { 8, WHITE, LOC(12, 22), "6" },
    { 8, WHITE, LOC(12, 22), "7" },
    { 8, WHITE, LOC(12, 22), "8" },
};
const long g_8C10F610 = sizeof g_8C10F590 / sizeof g_8C10F590[0];

const SX_MENU_TEXT g_8C10F614[] = {
    { 8, WHITE, LOC(14, 22), "WITHOUT" },
    { 8, WHITE, LOC(14, 22), "BEAT BY 10" },
    { 8, WHITE, LOC(14, 22), "BEAT BY 20" },
    { 8, WHITE, LOC(14, 22), "BEAT BY 30" },
};
const long g_8C10F654 = sizeof g_8C10F614 / sizeof g_8C10F614[0];

const SX_MENU_TEXT g_8C10F658[] = {
    { 8, WHITE, LOC(16, 22), "OFF" },
    { 8, WHITE, LOC(16, 22), "ON" },
};
const long g_8C10F678 = sizeof g_8C10F658 / sizeof g_8C10F658[0];

const SX_MENU_TEXT g_8C10F67C[] = {
    { 8, WHITE, LOC(18, 22), "OFF" },
    { 8, WHITE, LOC(18, 22), "ON" },
};
const long g_8C10F69C = sizeof g_8C10F67C / sizeof g_8C10F67C[0];

const SX_MENU_TEXT g_8C10F6A0[] = {
    { 8, WHITE, LOC(20, 22), "OFF" },
    { 8, WHITE, LOC(20, 22), "ON" },
};
const long g_8C10F6C0 = sizeof g_8C10F6A0 / sizeof g_8C10F6A0[0];

const SX_MENU_TEXT g_8C10F6C4[] = {
    { 16, GREEN, LOC(1, 4), "GAME SETTINGS " },
    { 8, WHITE, LOC(6, 9), ">NEXT PAGE    " },
    { 8, WHITE, LOC(8, 9), "FLASH         " },
    { 8, WHITE, LOC(10, 9), "VS MODE       " },
    { 8, WHITE, LOC(12, 9), "BGM VOLUME    " },
    { 8, WHITE, LOC(14, 9), "SE VOLUME     " },
    { 8, WHITE, LOC(16, 9), "BUTTON SETTINGS" },
    { 8, WHITE, LOC(18, 9), "RETURN TO FACTORY SETTINGS" },
    { 8, WHITE, LOC(20, 9), "SAVE&EXIT     " },
};
const long g_8C10F754 = sizeof g_8C10F6C4 / sizeof g_8C10F6C4[0];

const SX_MENU_TEXT g_8C10F758[] = {
    { 8, WHITE, LOC(8, 22), "OFF" },
    { 8, WHITE, LOC(8, 22), "ON" },
};
const long g_8C10F778 = sizeof g_8C10F758 / sizeof g_8C10F758[0];

const SX_MENU_TEXT g_8C10F77C[] = {
    { 8, WHITE, LOC(10, 22), "OFF" },
    { 8, WHITE, LOC(10, 22), "ON" },
};
const long g_8C10F79C = sizeof g_8C10F77C / sizeof g_8C10F77C[0];

const SX_MENU_TEXT g_8C10F7A0[] = {
    { 8, WHITE, LOC(12, 22), "0" },
    { 8, WHITE, LOC(12, 22), "1" },
    { 8, WHITE, LOC(12, 22), "2" },
    { 8, WHITE, LOC(12, 22), "3" },
};
const long g_8C10F7E0 = sizeof g_8C10F7A0 / sizeof g_8C10F7A0[0];

const SX_MENU_TEXT g_8C10F7E4[] = {
    { 8, WHITE, LOC(14, 22), "0" },
    { 8, WHITE, LOC(14, 22), "1" },
    { 8, WHITE, LOC(14, 22), "2" },
    { 8, WHITE, LOC(14, 22), "3" },
};
const long g_8C10F824 = sizeof g_8C10F7E4 / sizeof g_8C10F7E4[0];

const SX_MENU_TEXT g_8C10F828[] = {
    { 16, GREEN, LOC(1, 4), "BUTTON SETTINGS" },
    { 8, WHITE, LOC(6, 9), "A/LIGHT PUNCH        :" },
    { 8, WHITE, LOC(8, 9), "B/LIGHT KICK         :" },
    { 8, WHITE, LOC(10, 9), "C/STRONG PUNCH       :" },
    { 8, WHITE, LOC(12, 9), "D/STRONG KICK        :" },
    { 8, WHITE, LOC(14, 9), "E/SPECIAL ATTACK     :" },
    { 8, WHITE, LOC(16, 9), "SAVE&EXIT" },
};
const long g_8C10F898 = sizeof g_8C10F828 / sizeof g_8C10F828[0];

const SX_MENU_TEXT g_8C10F89C[] = {
    { 8, WHITE, LOC(6, 32), "SHOT 1" },
    { 8, WHITE, LOC(6, 32), "SHOT 2" },
    { 8, WHITE, LOC(6, 32), "SHOT 3" },
    { 8, WHITE, LOC(6, 32), "SHOT 4" },
    { 8, WHITE, LOC(6, 32), "SHOT 5" },
};
const long g_8C10F8EC = sizeof g_8C10F89C / sizeof g_8C10F89C[0];

const SX_MENU_TEXT g_8C10F8F0[] = {
    { 8, WHITE, LOC(8, 32), "SHOT 1" },
    { 8, WHITE, LOC(8, 32), "SHOT 2" },
    { 8, WHITE, LOC(8, 32), "SHOT 3" },
    { 8, WHITE, LOC(8, 32), "SHOT 4" },
    { 8, WHITE, LOC(8, 32), "SHOT 5" },
};
const long g_8C10F940 = sizeof g_8C10F8F0 / sizeof g_8C10F8F0[0];

const SX_MENU_TEXT g_8C10F944[] = {
    { 8, WHITE, LOC(10, 32), "SHOT 1" },
    { 8, WHITE, LOC(10, 32), "SHOT 2" },
    { 8, WHITE, LOC(10, 32), "SHOT 3" },
    { 8, WHITE, LOC(10, 32), "SHOT 4" },
    { 8, WHITE, LOC(10, 32), "SHOT 5" },
};
const long g_8C10F994 = sizeof g_8C10F944 / sizeof g_8C10F944[0];

const SX_MENU_TEXT g_8C10F998[] = {
    { 8, WHITE, LOC(12, 32), "SHOT 1" },
    { 8, WHITE, LOC(12, 32), "SHOT 2" },
    { 8, WHITE, LOC(12, 32), "SHOT 3" },
    { 8, WHITE, LOC(12, 32), "SHOT 4" },
    { 8, WHITE, LOC(12, 32), "SHOT 5" },
};
const long g_8C10F9E8 = sizeof g_8C10F998 / sizeof g_8C10F998[0];

const SX_MENU_TEXT g_8C10F9EC[] = {
    { 8, WHITE, LOC(14, 32), "SHOT 1" },
    { 8, WHITE, LOC(14, 32), "SHOT 2" },
    { 8, WHITE, LOC(14, 32), "SHOT 3" },
    { 8, WHITE, LOC(14, 32), "SHOT 4" },
    { 8, WHITE, LOC(14, 32), "SHOT 5" },
};
const long g_8C10FA3C = sizeof g_8C10F9EC / sizeof g_8C10F9EC[0];

const SX_MENU_TEXT g_8C10FA40[] = {
    { 16, GREEN, LOC(1, 0), "TIME RELEASE SETTINGS" },
    { 8, WHITE, LOC(6, 9), "RELEASE TYPE :" },
    { 8, WHITE, LOC(8, 9), "NO SAVE&EXIT" },
    { 8, WHITE, LOC(10, 9), "SAVE&EXIT" },
};
const long g_8C10FA80 = sizeof g_8C10FA40 / sizeof g_8C10FA40[0];

const SX_MENU_TEXT g_8C10FA84[] = {
    { 8, WHITE, LOC(6, 23), " TYPE 0" },
    { 8, WHITE, LOC(6, 23), " TYPE 1" },
    { 8, WHITE, LOC(6, 23), " TYPE 2" },
    { 8, WHITE, LOC(6, 23), " TYPE 3" },
    { 8, WHITE, LOC(6, 23), " TYPE 4" },
    { 8, WHITE, LOC(6, 23), " TYPE 5" },
};
const long g_8C10FAE4 = sizeof g_8C10FA84 / sizeof g_8C10FA84[0];

const SX_MENU_TEXT g_8C10FAE8[] = {
    { 8, WHITE, LOC(13, 9), "RELEASE CHARA" },
    { 8, WHITE, LOC(15, 11), "NO CHARA" },
};
const long g_8C10FB08 = sizeof g_8C10FAE8 / sizeof g_8C10FAE8[0];

const SX_MENU_TEXT g_8C10FB0C[] = {
    { 8, WHITE, LOC(13, 9), "RELEASE CHARA" },
    { 8, WHITE, LOC(15, 11), "ADELHIDE" },
};
const long g_8C10FB2C = sizeof g_8C10FB0C / sizeof g_8C10FB0C[0];

const SX_MENU_TEXT g_8C10FB30[] = {
    { 8, WHITE, LOC(13, 9), "RELEASE CHARA" },
    { 8, WHITE, LOC(15, 11), "ADELHIDE" },
    { 8, WHITE, LOC(16, 11), "GAI" },
};
const long g_8C10FB60 = sizeof g_8C10FB30 / sizeof g_8C10FB30[0];

const SX_MENU_TEXT g_8C10FB64[] = {
    { 8, WHITE, LOC(13, 9), "RELEASE CHARA" },
    { 8, WHITE, LOC(15, 11), "ADELHIDE" },
    { 8, WHITE, LOC(16, 11), "GAI" },
    { 8, WHITE, LOC(17, 11), "SILBER" },
};
const long g_8C10FBA4 = sizeof g_8C10FB64 / sizeof g_8C10FB64[0];

const SX_MENU_TEXT g_8C10FBA8[] = {
    { 8, WHITE, LOC(13, 9), "RELEASE CHARA" },
    { 8, WHITE, LOC(15, 11), "ADELHIDE" },
    { 8, WHITE, LOC(16, 11), "GAI" },
    { 8, WHITE, LOC(17, 11), "SILBER" },
    { 8, WHITE, LOC(18, 11), "JAZU" },
};
const long g_8C10FBF8 = sizeof g_8C10FBA8 / sizeof g_8C10FBA8[0];

const SX_MENU_TEXT g_8C10FBFC[] = {
    { 8, WHITE, LOC(13, 9), "RELEASE CHARA" },
    { 8, WHITE, LOC(15, 11), "ADELHIDE" },
    { 8, WHITE, LOC(16, 11), "GAI" },
    { 8, WHITE, LOC(17, 11), "SILBER" },
    { 8, WHITE, LOC(18, 11), "JAZU" },
    { 8, WHITE, LOC(19, 11), "HAYATE" },
};
const long g_8C10FC5C = sizeof g_8C10FBFC / sizeof g_8C10FBFC[0];

/* the time release settings: what each release type sets */
typedef struct {
    unsigned long a;
    unsigned long b;
    unsigned long c;
} RELEASE_TYPE;

extern long g_8C126DF4;             /* the pages were opened before */
extern unsigned char g_8C126DE8[];  /* the row of each cursor position */
extern RELEASE_TYPE g_8C1294B8[];

long backup_save(long n);
void settings_default(void);
void buttons_default(void);

static void settings_print_lines(const SX_MENU_TEXT *lines, long n);
static void settings_print_line(const SX_MENU_TEXT *lines, long i);
static long settings_cursor(long x, long y);
static void setting_next(unsigned char *p, unsigned char n);
static void setting_next_short(unsigned short *p, unsigned short n);
static unsigned short shot_from_button(unsigned short *p, SX_BUTTONS *btn);
static void shot_swap(unsigned short from, unsigned short to, unsigned short skip);

/* the file's variables, in the order they have in RAM (8C189260-8C189270) */
short g_8C189260;                       /* the release type on page 3 */
unsigned char g_8C189262[6];            /* nothing refers to it */
long g_8C189268;                        /* 1 while the pages are open */
unsigned char g_settings_cursor;               /* the cursor */

long settings_screen(void)
{
    SX_BUTTONS *player;
    SX_INPUT_SYSTEM *sys;
    SX_SYSTEM_CONFIG config;
    long sel;
    long ok;
    unsigned short max[4];
    unsigned short old;
    unsigned long *tm;

    max[0] = (unsigned short)g_8C10F514 - 1;
    max[1] = (unsigned short)g_8C10F754 - 1;
    max[2] = (unsigned short)g_8C10F898 - 1;
    max[3] = (unsigned short)g_8C10FA80 - 1;
    g_8C189268 = 1;
    njSetBackColor(0, 0, 0);
    sxSettingDraw(sxMenuFrameA, sxMenuFrameACount);
    sxSettingDraw(sxMenuFrameB, sxMenuFrameBCount);
    sys = sxInputGetSystem();
    player = sxInputGetPlayer(0);
    if (g_8C126DF4 == 0) {
        g_settings_cursor = 0;
        g_8C126DF4 = 1;
        g_backup.set.s0 = 0;
    }
    sxConfigGet(&config);
    if (config.area == 1) {
        g_backup.set.s7 = 0;
    }
    /* the page */
    switch (g_backup.set.s0) {
    case 0:
        settings_print_lines(g_8C10F474, g_8C10F514);
        settings_print_line(g_8C10F518, g_backup.set.s1);
        settings_print_line(g_8C10F56C, g_backup.set.s2);
        settings_print_line(g_8C10F590, g_backup.set.s3);
        settings_print_line(g_8C10F614, g_backup.set.s4);
        settings_print_line(g_8C10F658, g_backup.set.s5);
        settings_print_line(g_8C10F67C, g_backup.set.s6);
        settings_print_line(g_8C10F6A0, g_backup.set.s7);
        break;
    case 1:
        settings_print_lines(g_8C10F6C4, g_8C10F754);
        settings_print_line(g_8C10F758, g_backup.set.s8);
        settings_print_line(g_8C10F77C, g_backup.set.s9);
        settings_print_line(g_8C10F7A0, g_backup.set.s10);
        settings_print_line(g_8C10F7E4, g_backup.set.s11);
        break;
    case 2:
        settings_print_lines(g_8C10F828, g_8C10F898);
        settings_print_line(g_8C10F89C, g_backup.btn[0]);
        settings_print_line(g_8C10F8F0, g_backup.btn[1]);
        settings_print_line(g_8C10F944, g_backup.btn[2]);
        settings_print_line(g_8C10F998, g_backup.btn[3]);
        settings_print_line(g_8C10F9EC, g_backup.btn[4]);
        break;
    case 3:
        settings_print_lines(g_8C10FA40, g_8C10FA80);
        settings_print_line(g_8C10FA84, g_8C189260);
        switch (g_8C189260) {
        case 0:
            settings_print_lines(g_8C10FAE8, g_8C10FB08);
            break;
        case 1:
            settings_print_lines(g_8C10FB0C, g_8C10FB2C);
            break;
        case 2:
            settings_print_lines(g_8C10FB30, g_8C10FB60);
            break;
        case 3:
            settings_print_lines(g_8C10FB64, g_8C10FBA4);
            break;
        case 4:
            settings_print_lines(g_8C10FBA8, g_8C10FBF8);
            break;
        case 5:
            settings_print_lines(g_8C10FBFC, g_8C10FC5C);
            break;
        }
        break;
    default:
        break;
    }
    /* the input: 1 moves the cursor down, 2 takes the line */
    switch (g_backup.set.s0) {
    case 0:
        sel = settings_cursor(7, g_8C126DE8[g_settings_cursor]);
        switch (sel) {
        case 1:
            g_settings_cursor++;
            if (g_settings_cursor >= max[g_backup.set.s0]) {
                g_settings_cursor = 0;
            }
            break;
        case 2:
            switch (g_settings_cursor) {
            case 0:
                g_backup.set.s0 = 1;
                g_settings_cursor = 0;
                break;
            case 1:
                setting_next(&g_backup.set.s1, g_8C10F568);
                break;
            case 2:
                setting_next(&g_backup.set.s2, g_8C10F58C);
                break;
            case 3:
                setting_next(&g_backup.set.s3, g_8C10F610);
                break;
            case 4:
                setting_next(&g_backup.set.s4, g_8C10F654);
                break;
            case 5:
                setting_next(&g_backup.set.s5, g_8C10F678);
                break;
            case 6:
                setting_next(&g_backup.set.s6, g_8C10F69C);
                break;
            case 7:
                if (config.area == 1) {
                    g_backup.set.s7 = 0;
                } else {
                    setting_next(&g_backup.set.s7, g_8C10F6C0);
                }
                break;
            case 8:
                if ((ok = backup_save(1)) != 0) {
                    settings_default();
                }
                if (g_backup.set.s5 == 1) {
                    sxCoinSettingSetNoContinue(0);
                } else {
                    sxCoinSettingSetNoContinue(1);
                }
                if ((ok = backup_save(2)) != 0) {
                    buttons_default();
                }
                g_8C126DF4 = 0;
                g_8C189268 = 0;
                break;
            default:
                break;
            }
            break;
        }
        break;
    case 1:
        sel = settings_cursor(7, g_8C126DE8[g_settings_cursor]);
        switch (sel) {
        case 1:
            g_settings_cursor++;
            if (g_settings_cursor >= max[g_backup.set.s0]) {
                g_settings_cursor = 0;
            }
            break;
        case 2:
            switch (g_settings_cursor) {
            case 0:
                g_backup.set.s0 = 0;
                g_settings_cursor = 0;
                break;
            case 1:
                setting_next(&g_backup.set.s8, g_8C10F778);
                break;
            case 2:
                setting_next(&g_backup.set.s9, g_8C10F79C);
                break;
            case 3:
                setting_next(&g_backup.set.s10, g_8C10F7E0);
                break;
            case 4:
                setting_next(&g_backup.set.s11, g_8C10F824);
                break;
            case 5:
                g_backup.set.s0 = 2;
                g_settings_cursor = 0;
                break;
            case 6:
                settings_default();
                buttons_default();
                g_settings_cursor = 1;
                break;
            case 7:
                if ((ok = backup_save(1)) != 0) {
                    settings_default();
                }
                if (g_backup.set.s5 == 1) {
                    sxCoinSettingSetNoContinue(0);
                } else {
                    sxCoinSettingSetNoContinue(1);
                }
                if ((ok = backup_save(2)) != 0) {
                    buttons_default();
                }
                g_8C126DF4 = 0;
                g_8C189268 = 0;
                break;
            case 8:
                g_8C189260 = 0;
                g_backup.set.s0 = 3;
                g_settings_cursor = 0;
                break;
            default:
                break;
            }
            break;
        }
        break;
    case 2:
        sel = settings_cursor(7, g_8C126DE8[g_settings_cursor]);
        switch (sel) {
        case 1:
            g_settings_cursor++;
            if (g_settings_cursor >= max[g_backup.set.s0]) {
                g_settings_cursor = 0;
            }
            break;
        case 2:
            switch (g_settings_cursor) {
            case 0:
                old = shot_from_button(&g_backup.btn[0], player);
                shot_swap(g_backup.btn[0], old, 0);
                break;
            case 1:
                old = shot_from_button(&g_backup.btn[1], player);
                shot_swap(g_backup.btn[1], old, 1);
                break;
            case 2:
                old = shot_from_button(&g_backup.btn[2], player);
                shot_swap(g_backup.btn[2], old, 2);
                break;
            case 3:
                old = shot_from_button(&g_backup.btn[3], player);
                shot_swap(g_backup.btn[3], old, 3);
                break;
            case 4:
                old = shot_from_button(&g_backup.btn[4], player);
                shot_swap(g_backup.btn[4], old, 4);
                break;
            case 5:
                if ((ok = backup_save(2)) != 0) {
                    buttons_default();
                }
                g_backup.set.s0 = 1;
                g_settings_cursor = 5;
                break;
            default:
                break;
            }
            break;
        default:
            break;
        }
        break;
    case 3:
        sel = settings_cursor(7, g_8C126DE8[g_settings_cursor]);
        switch (sel) {
        case 1:
            g_settings_cursor++;
            if (g_settings_cursor >= max[g_backup.set.s0]) {
                g_settings_cursor = 0;
            }
            break;
        case 2:
            switch (g_settings_cursor) {
            case 0:
                setting_next_short((unsigned short *)&g_8C189260, 6);
                break;
            case 1:
                g_backup.set.s0 = 1;
                g_settings_cursor = 8;
                break;
            case 2:
                tm = sxSysGetTime();
                tm[0] = g_8C1294B8[g_8C189260].a;
                tm[1] = g_8C1294B8[g_8C189260].b;
                g_backup.set.s0 = 1;
                g_settings_cursor = 8;
                break;
            default:
                break;
            }
            break;
        default:
            break;
        }
        break;
    default:
        break;
    }
    return g_8C189268;
}

/* sxMenuDraw, as SNK copied it */
static void settings_print_lines(const SX_MENU_TEXT *lines, long n)
{
    long i;

    for (i = 0; i < n; i++) {
        njPrintSize(lines[i].size * sxSysGetScreenType());
        njPrintColor(lines[i].color);
        njPrintC(lines[i].loc, lines[i].str);
    }
}

/* one line of a list: the value of a setting */
static void settings_print_line(const SX_MENU_TEXT *lines, long i)
{
    njPrintSize(lines[i].size * sxSysGetScreenType());
    njPrintColor(lines[i].color);
    njPrintC(lines[i].loc, lines[i].str);
}

/* the cursor, a red triangle at column x, row y; then the menu's input */
static long settings_cursor(long x, long y)
{
    NJS_POLYGON_VTX v[3];
    long i;
    long px;
    long py;

    for (i = 0; i < 3; i++) {
        v[i].col = 0xFFC00000;
        v[i].z = 4.0f;
    }
    px = x * sxSysGetScreenType() * 8;
    py = y * sxSysGetScreenType() * 8;
    v[0].x = px;
    v[0].y = py;
    v[2].x = px;
    v[2].y = sxSysGetScreenType() * 8 + py;
    v[1].x = sxSysGetScreenType() * 8 + px;
    v[1].y = sxSysGetScreenType() * 4 + py;
    njDrawPolygon(v, 3, 1);
    return sxMenuInput();
}

/* the next value of a setting, back to 0 after the last */
static void setting_next(unsigned char *p, unsigned char n)
{
    (*p)++;
    if (*p >= n) {
        *p = 0;
    }
}

static void setting_next_short(unsigned short *p, unsigned short n)
{
    (*p)++;
    if (*p >= n) {
        *p = 0;
    }
}

/* a button pressed while the line is selected: the shot it now does; returns the one before */
static unsigned short shot_from_button(unsigned short *p, SX_BUTTONS *btn)
{
    unsigned short old = 0xFFFF;

    if (btn->release & 0x10) {
        old = *p;
        *p = 0;
    }
    if (btn->release & 0x20) {
        old = *p;
        *p = 1;
    }
    if (btn->release & 0x40) {
        old = *p;
        *p = 2;
    }
    if (btn->release & 0x80) {
        old = *p;
        *p = 3;
    }
    if (btn->release & 0x100) {
        old = *p;
        *p = 4;
    }
    return old;
}

/* the button that had that shot gets the old one: two buttons never share a shot */
static void shot_swap(unsigned short from, unsigned short to, unsigned short skip)
{
    long i;

    for (i = 0; i < 5; i++) {
        if (i != skip) {
            if (g_backup.btn[i] == from) {
                g_backup.btn[i] = to;
                break;
            }
        }
    }
}

/* the data */
unsigned char g_8C126DE8[] = { 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 0, 0 };
long g_8C126DF4 = 0;
