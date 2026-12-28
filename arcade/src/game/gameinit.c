/* gameinit.c - KOF XI's own start: the board's factory defaults, the operator menus' hooks,
 * the backup memory and the game's systems. Both functions are one file: SHC's register
 * allocator carries its state from one function to the next, and game_init only matches
 * after board_setup. @base 8C05B098 */
#include "kofxi.h"

extern long g_8C126CB4[];
extern unsigned char g_setting_switches;
extern unsigned char g_8C27D390;

void high_scores_clear(void);
long settings_screen(void);
long iotest_screen(void);
long backup_load(long n);
long backup_save(long n);
void settings_default(void);
void buttons_default(void);
void scores_default(void);
void wins_default(void);
long fixed_font_load_ok(void);
void game_settings_load(void);
void game_reset(void);
void texture_queue_clear(void);
void texture_reads_clear(void);
void message_windows_clear(void);
void debug_init(void);
void character_slots_clear(void);
void warning_start(void);
void scene_init(void (*func)(void), long a, long b, long c, long d);
void tasks_clear(void);
void box_list_clear(void);
void draw_list_clear(void);
void stage_objects_clear(void);
void pads_clear(void);
void jis_font_free(void);
void sound_volumes_set(void);
void character_sizes_find(void);

void board_setup(void)
{
    SX_SM_GAME game;
    SX_SM_COIN coin;

    sxSysSetVideoMode(g_board_config.mode);
    sxConfigMenuClearUser();
    game.a = 0;
    game.b = 0;
    game.c = 1;
    sxSmSetGame(game);
    coin.type = 0;
    coin.row = 1;
    coin.value = 0;
    coin.chute[0] = 0;
    coin.chute[1] = 0;
    sxSmSetCoin(coin);
    /* the languages each area offers */
    sxConfigSetLanguages(0, 3, 0, 1, 2);
    sxConfigSetLanguages(1, 3, 1, 2, 0);
    sxConfigSetLanguages(2, 3, 2, 0, 1);
    sxConfigSetLanguages(3, 3, 2, 0, 1);
}

long game_init(void)
{
    long areas;
    long ok;
    long i;
    long unused[2];

    areas = sxConfigSetAreas(3, 0, 1, 3);
    sxClearMenuSetHighScore(high_scores_clear);
    sxConfigMenuSetGameSetting(settings_screen);
    sxMenuClearKeys();
    sxMenuSetKeyNext(2);
    sxMenuSetKeyEnter(0x1F0);
    sxTestMenuSetIoTest(iotest_screen);
    sxSramUtlInit(0x01234567, g_8C126CB4);
    for (i = 0; i <= 4; i++) {
        if ((ok = backup_load(i)) != 0) {
            switch (i) {
            case 0:
                break;
            case 1:
                settings_default();
                ok = backup_save(1);
                break;
            case 2:
                buttons_default();
                ok = backup_save(2);
                break;
            case 3:
                scores_default();
                ok = backup_save(3);
                break;
            case 4:
                wins_default();
                ok = backup_save(4);
                break;
            }
        }
    }
    if (fixed_font_load_ok() != 0) {
        return -1;
    }
    game_settings_load();
    game_reset();
    if (g_setting_switches & 4) {
        sxCoinSettingSetNoContinue(0);
    } else {
        sxCoinSettingSetNoContinue(1);
    }
    texture_queue_clear();
    texture_reads_clear();
    message_windows_clear();
    debug_init();
    character_slots_clear();
    scene_init(warning_start, 0, 4, 0, 0);
    tasks_clear();
    box_list_clear();
    njControl3D(32);
    njSetConstantAttr(-1, 0x800);
    draw_list_clear();
    stage_objects_clear();
    pads_clear();
    g_8C27D390 = 0;
    jis_font_free();
    srand(syTmrGetCount());
    sound_volumes_set();
    character_sizes_find();
    return 0;
}

/* the sizes of the blocks in the backup memory (backup.c), then the end */
long g_8C126CB4[7] = { 16, 12, 10, 160, 120, 0, 0 };
