/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* options.c - the port's options: what they are, and kofxi.ini. The menu (menu.c) shows them. A new option is a
 * line in the table. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include "system.h"
#include "gfx.h"
#include "window.h"
#include "options.h"
#include "trial.h"
#include "net.h"
#include "dummy.h"
#include "text.h"
#include "united.h"

OPTIONS options;

static const char *const languages[] = { "JAPANESE", "ENGLISH", "SPANISH", 0 };
static const char *const off_on[] = { "OFF", "ON", 0 };
static const char *const musics[] = { "ORIGINAL", "ARRANGED", 0 };
static const char *const speeds[] = { "SLOW", "SLIGHTLY SLOW", "NORMAL", "SLIGHTLY FAST", "FAST", 0 };
static const char *const limits[] = { "NO LIMIT", "10 WINS", "20 WINS", "30 WINS", 0 };
static const char *const release[] = { "BY PLAYING", "UNLOCKED", 0 };
static const char *const locks[] = { "LOCKED", "UNLOCKED", 0 };
static const char *const devices[] = { "NONE", "GAMEPAD 1", "GAMEPAD 2", "GAMEPAD 3", "GAMEPAD 4", 0 };
static const char *const readers[] = { "ALL", "XINPUT ONLY", 0 };
static const char *const openers[] = { "NONE", "START + BACK", "GUIDE", 0 };
static const char *const sets[] = { "CASUAL", "FT3", "FT5", "FT10", 0 };
static const char *const times[] = { "10 SECONDS", "20 SECONDS", "30 SECONDS", 0 };
static const char *const renderers[] = { "AUTO", "VULKAN", "DIRECT3D 12", "OPENGL", "SOFTWARE", 0 };
static const char *const cards[] = { "AUTO", "INTEGRATED", "DEDICATED", 0 };
static const char *const presents[] = { "ON", "ON, LESS LAG", "OFF", 0 };
static const char *const filters[] = { "OFF", "PIXEL", "SHARP", "SMOOTH", "SCANLINES", "CRT", 0 };
static const char *const looks[] = { "SMOOTH", "PIXEL", 0 };
static const char *const heights[] = { "480", "720", "960", "1080", "1440", 0 };
static const char *const shapes[] = { "4:3", "16:9", 0 };
static const char *const arts[] = { "BUILT-IN", "PNG", "NONE", 0 };
static const char *const opposites[] = { "NEUTRAL", "UP WINS", "LAST ONE WINS", 0 };
static const char *const layouts[] = { "TYPE A", "TYPE B", "CUSTOM", 0 };
static const char *const zones[] = { "20%", "30%", "40%", "50%", "60%", 0 };
static const char *const speeds_of_all[] = { "100%", "75%", "50%", "25%", 0 };
static const char *const where[] = { "OFF", "AT THE SIDES", "ALWAYS", 0 };
static const char *const lives[] = { "NORMAL", "ALWAYS FULL", "FULL FOR 1P", "FULL FOR 2P", 0 };
static const char *const recovers[] = { "NORMAL", "RECOVERS", "RECOVERS FOR 1P", "RECOVERS FOR 2P", 0 };
static const char *const gauges[] = { "NORMAL", "RECOVERS", "RECOVERS FOR 1P", "RECOVERS FOR 2P", "ALWAYS FULL", "FULL FOR 1P", "FULL FOR 2P", 0 };
static const char *const dummies[] = { "OFF", "STANDS", "CROUCHES", "JUMPS", "JUMPS FORWARD", "JUMPS BACK", 0 };
static const char *const dummy_guards[] = { "OFF", "GUARD", "ALL GUARD", "RANDOM", "1HIT-GUARD", "2HIT-GUARD", "3HIT-GUARD", "CRASH", 0 };
static const char *const escapes[] = { "OFF", "ALWAYS", "RANDOM", 0 };
static const char *const delays[] = { "FIRST MOVE", "IN 1 SECOND", "IN 2 SECONDS", "IN 3 SECONDS", 0 };
static const char *const amounts[] = { "100%", "75%", "50%", "25%", "ONE HIT", 0 };
static const char *const ukemis[] = { "OFF", "BACK", "FORWARD", "RANDOM", 0 };
static const char *const playbacks[] = { "ONCE", "REPEATS", "RANDOM", 0 };
static const char *const meters[] = { "OFF", "BELOW", "ABOVE", 0 };
static const char *const leads[] = { "LEADER", "ANYBODY", "ANYBODY OF 1P", "ANYBODY OF 2P", 0 };
static const char *const stuns[] = { "ON", "OFF", "OFF FOR 1P", "OFF FOR 2P", 0 };
static const char *const combos[] = { "OFF", "COMBOS", "EVERY HIT", 0 };
static const char *const limitless[] = { "NORMAL", "NO LIMIT", 0 };
static const char *const stages[] = { "AS THE GAME", "CAMBODIA", "JAPAN", "AMERICA", "RUSSIA", "SOUTH", "ITALY", "SPAIN", "BOSS 1", "BOSS 2", 0 };
static const char *const resolutions[] = { "AUTO", "640 X 480", "1280 X 960", "1920 X 1440", "2560 X 1920", "3200 X 2400", "3840 X 2880", 0 };

#ifdef KOFXI_UNITED
static const char *const confirms[] = { "CIRCLE", "CROSS", 0 };
static const char *const updates[] = { "OFF", "ASK ME", "AUTOMATIC", 0 };
#define OWN "atomiswave_"               /* kofxi.ini is of both versions: what is not common has a name before */
#define INI "kofxi.new"
#else
#define OWN ""
#define INI "kofxi.ini"
#endif
static const char *const sections[PAGES] = { "training", "dummy", "practice", OWN "game", OWN "board", OWN "replays", "controls", "video", "sound", "updates", OWN "system",
                                             "player1_keys", "player2_keys", "player1_gamepad", "player2_gamepad" };

#define KEYS(p, page, u, d, l, r, a, b, c, dd, e, s, coin) \
    { page, "up", "UP", &options.key[p][DO_UP], 0, 255, u, 0, 'K', 0 }, \
    { page, "down", "DOWN", &options.key[p][DO_DOWN], 0, 255, d, 0, 'K', 0 }, \
    { page, "left", "LEFT", &options.key[p][DO_LEFT], 0, 255, l, 0, 'K', 0 }, \
    { page, "right", "RIGHT", &options.key[p][DO_RIGHT], 0, 255, r, 0, 'K', 0 }, \
    { page, "light_punch", "A: LIGHT PUNCH", &options.key[p][DO_A], 0, 255, a, 0, 'K', 0 }, \
    { page, "light_kick", "B: LIGHT KICK", &options.key[p][DO_B], 0, 255, b, 0, 'K', 0 }, \
    { page, "strong_punch", "C: STRONG PUNCH", &options.key[p][DO_C], 0, 255, c, 0, 'K', 0 }, \
    { page, "strong_kick", "D: STRONG KICK", &options.key[p][DO_D], 0, 255, dd, 0, 'K', 0 }, \
    { page, "special_attack", "E: SPECIAL ATTACK", &options.key[p][DO_E], 0, 255, e, 0, 'K', 0 }, \
    { page, "start", "START", &options.key[p][DO_START], 0, 255, s, 0, 'K', 0 }, \
    { page, "coin", "COIN", &options.key[p][DO_COIN], 0, 255, coin, 0, 'K', 0 }

#define PADS(p, page) \
    { page, "device", p ? "2P GAMEPAD" : "1P GAMEPAD", &options.device[p], 0, 4, p + 1, devices, 0, "WHICH GAMEPAD THIS PLAYER USES" }, \
    { page, "light_punch", "A: LIGHT PUNCH", &options.pad[p][DO_A], 0, 0, PAD_X, 0, 'P', 0 }, \
    { page, "light_kick", "B: LIGHT KICK", &options.pad[p][DO_B], 0, 0, PAD_A, 0, 'P', 0 }, \
    { page, "strong_punch", "C: STRONG PUNCH", &options.pad[p][DO_C], 0, 0, PAD_Y, 0, 'P', 0 }, \
    { page, "strong_kick", "D: STRONG KICK", &options.pad[p][DO_D], 0, 0, PAD_B, 0, 'P', 0 }, \
    { page, "special_attack", "E: SPECIAL ATTACK", &options.pad[p][DO_E], 0, 0, PAD_RB, 0, 'P', 0 }, \
    { page, "start", "START", &options.pad[p][DO_START], 0, 0, PAD_START, 0, 'P', 0 }, \
    { page, "coin", "COIN", &options.pad[p][DO_COIN], 0, 0, PAD_BACK, 0, 'P', 0 }, \
    { page, "training_point", "TRAINING POINT", &options.pad[p][DO_POINT], 0, 0, PAD_L3, 0, 'P', "WITH FRAME METER OR HITBOXES ON. HOLD: KEEP. TOUCH: GO BACK", p ? "TRAINING BUTTONS OF 2P" : "TRAINING BUTTONS OF 1P" }, \
    { page, "dummy_recording", "DUMMY RECORDING", &options.pad[p][DO_TAPE], 0, 0, PAD_R3, 0, 'P', "IN PRACTICE. HOLD: RECORD. TOUCH: PLAY, OR END" }, \
    { page, "start_positions", "START POSITIONS", &options.pad[p][DO_PLACE], 0, 0, 0, 0, 'P', "OR THE BACKSPACE KEY. HOLDING LEFT OR RIGHT: THAT CORNER" }

const OPTION table[] = {
    { TRAINING, "frame_meter", "FRAME METER", &options.meter, 0, 2, 0, meters, 0, "WHAT EACH ONE DOES, FRAME BY FRAME, AND EACH MOVE'S. F4", "ON THE SCREEN" },
    { TRAINING, "hitboxes", "HITBOXES", &options.boxes, 0, 1, 0, off_on, 0, "RED: HITS. BLUE: CAN BE HIT. PINK: THROWS. F7" },
    { TRAINING, "damage_stun", "DAMAGE AND STUN", &options.combo, 0, 2, 1, combos, 0, "WHAT THE COMBO TAKES. EACH BAR IS 112" },
    { TRAINING, "input_history", "INPUT HISTORY", &options.inputs, 0, 2, 1, where, 0, "WHAT EACH ONE PRESSES, AND FOR HOW MANY FRAMES" },
    { TRAINING, "speed", "GAME SPEED", &options.speed, 0, 3, 0, speeds_of_all, 0, "SLOWER, AND WITHOUT SOUND. NOT SAVED", "THE FIGHT" },
    { DUMMY, "dummy", "DUMMY", &options.dummy, 0, 5, 0, dummies, 0, "WHAT THE OTHER ONE DOES. WITH TWO PLAYERS IT IS 2P", "WHAT IT DOES" },
    { DUMMY, "dummy_guard", "GUARD", &options.dummy_guard, 0, 7, 0, dummy_guards, 0, "ALL: HIGH AND LOW, AS NEEDED. THE OTHERS, ONLY AS IT STANDS" },
    { DUMMY, "dummy_throw_escape", "THROW ESCAPE", &options.throws, 0, 2, 0, escapes, 0, "OF THE THROWS THAT CAN BE ESCAPED" },
    { DUMMY, "dummy_ukemi", "UKEMI", &options.ukemi, 0, 3, 0, ukemis, 0, "HOW IT ROLLS AS IT FALLS. RANDOM: BACK, FORWARD OR NONE" },
    { DUMMY, "dummy_counter", "COUNTER HIT", &options.dummy_counter, 0, 1, 0, off_on, 0, "THE FIRST HIT OF EACH COMBO ENTERS AS A COUNTER!" },
    { DUMMY, "dummy_recording", "SLOT", &options.tape, 1, 8, 1, 0, 0, "F6: YOU MOVE THE DUMMY AND IT LEARNS. F6 AGAIN: END", "RECORDING" },
    { DUMMY, "recording_begins", 0, &options.record_delay, 0, 3, 0, delays, 0, "AFTER F6: WITH WHAT YOU PRESS FIRST, OR AFTER A COUNT" },
    { DUMMY, "dummy_playback", "PLAYBACK", &options.plays, 0, 2, 0, playbacks, 0, "F9 PLAYS THE SLOT. RANDOM: ANY OF THEM EACH TIME" },
    { TRAINING, "swap_controls", "SWAP CONTROLS", &options.swap, 0, 1, 0, off_on, 0, "1P'S CONTROLS MOVE 2P, AND 2P'S MOVE 1P. NOT SAVED", "WHO PLAYS" },
    { PRACTICE, "life", "LIFE", &options.life, 0, 3, 0, recovers, 0, "RECOVERS: HITS TAKE IT, NOBODY IS BEATEN, AND IT COMES BACK" },
    { PRACTICE, "life_of_1p", "LIFE OF 1P", &options.life_of[0], 0, 4, 0, amounts, 0, "OF THE WHOLE TEAM, FROM NOW AND IN EACH FIGHT" },
    { PRACTICE, "life_of_2p", "LIFE OF 2P", &options.life_of[1], 0, 4, 0, amounts, 0, "OF THE WHOLE TEAM, FROM NOW AND IN EACH FIGHT" },
    { PRACTICE, "power", "POWER", &options.power, 0, 6, 0, gauges, 0, "OF THE SUPERS. RECOVERS: SPENT, AND BACK AFTER THE COMBO" },
    { PRACTICE, "skill", "SKILL", &options.skill, 0, 6, 0, gauges, 0, "FOR QUICK AND SAVING SHIFTS. RECOVERS: AS THE POWER" },
    { PRACTICE, "guard_gauge", "GUARD GAUGE", &options.guard_gauge, 0, 6, 0, gauges, 0, "WHEN IT IS EMPTY THE GUARD IS CRUSHED" },
    { PRACTICE, "leader_desperation", "LEADER DESPERATION", &options.all_lead, 0, 3, 0, leads, 0, "WHO MAY DO IT. ITS COST IN POWER IS THE SAME" },
    { PRACTICE, "stun", "STUN", &options.no_stun, 0, 3, 0, stuns, 0, "OFF: NEVER STUNNED, HOWEVER LONG THE COMBO" },
    { PRACTICE, "time_stop", "TIME STOP", &options.time_stop, 0, 1, 0, off_on, 0, "THE FIGHT'S CLOCK STANDS STILL" },
    { GAME, "language", "LANGUAGE", &options.language, 0, 2, 1, languages, 0, "OF THE TEXTS. IT CHANGES WITH RESTART GAME" },
    { GAME, "how_to_play", "HOW TO PLAY", &options.how_to_play, 0, 1, 1, off_on, 0, "THE EXPLANATION BEFORE THE FIRST FIGHT" },
    { GAME, "hidden_characters", "HIDDEN CHARACTERS", &options.hidden, 0, 1, 1, release, 0, "ADELHEID, GAI, SILBER, JAZU AND HAYATE", "CHARACTERS" },
    { GAME, "boss_characters", "BOSS CHARACTERS", &options.bosses, 0, 1, 1, locks, 0, "SHION AND MAGAKI" },
    { GAME, "ps2_characters", "PS2 CHARACTERS", &options.ps2, 0, 1, 1, off_on, 0, "MAI, ROBERT, MR. BIG... WHEN THE GAME STARTS AGAIN" },
    { GAME, "same_characters", "SAME CHARACTERS", &options.same, 0, 1, 0, off_on, 0, "A TEAM MAY REPEAT A CHARACTER" },
    { GAME, "stage", "STAGE", &options.stage, 0, 9, 0, stages, 0, "OF EVERY FIGHT, FROM THE NEXT ONE", "MATCH" },
    { GAME, "select_time", "SELECT TIME", &options.select_time, 0, 1, 0, limitless, 0, "TO CHOOSE CHARACTERS, LEADER AND ORDER" },
    { GAME, "event_mode", "EVENT MODE", &options.event, 0, 1, 0, off_on, 0, "TWO PLAYERS, FREE PLAY. AFTER EACH MATCH BOTH CHOOSE" },
    { GAME, "set", "SET", &options.set, 0, 3, 0, sets, 0, "IN EVENT MODE: THE FIRST TO WIN 3, 5 OR 10. NETPLAY HAS ITS OWN" },
    { GAME, "time_to_choose", 0, &options.event_time, 1, 3, 2, times, 0, "ON THE SCREEN BETWEEN MATCHES" },
    { BOARD, "free_play", "FREE PLAY", &options.free_play, 0, 1, 0, off_on, 0, "WITHOUT COINS" },
    { BOARD, "difficulty", "DIFFICULTY", &options.difficulty, 1, 8, 4, 0, 0, "OF THE COMPUTER, FROM 1 TO 8" },
    { BOARD, "play_time", "CLOCK SPEED", &options.play_time, 0, 4, 2, speeds, 0, "OF THE FIGHT'S CLOCK" },
    { BOARD, "continue", "CONTINUE", &options.cont, 0, 1, 1, off_on, 0, "WHEN THE COMPUTER WINS" },
    { BOARD, "versus_limit", "WIN LIMIT", &options.versus_limit, 0, 3, 0, limits, 0, "WINS IN A ROW THAT END THE WINNER'S GAME" },
    { BOARD, "vs_mode", "VS MODE", &options.vs_mode, 0, 1, 0, off_on, 0, "ONLY FIGHTS BETWEEN TWO PLAYERS" },
    { BOARD, "blood", "BLOOD", &options.blood, 0, 1, 1, off_on, 0, "IN SOME HITS" },
    { BOARD, "flash", "FLASHES", &options.flash, 0, 1, 1, off_on, 0, "THE SCREEN'S FLASHES" },
    { BOARD, "demo_sound", "DEMO SOUND", &options.demo_sound, 0, 1, 1, off_on, 0, "WHEN NOBODY PLAYS" },
    { BOARD, "continue_service", 0, &options.cont_service, 0, 1, 1, off_on, 0, "A HELP TO CHOOSE, AFTER CONTINUING" },
    { BOARD, "board_music_volume", 0, &options.board_music, 0, 3, 3, 0, 0, 0 },
    { BOARD, "board_effects_volume", 0, &options.board_effects, 0, 3, 3, 0, 0, 0 },
    { REPLAYS, "save_replays", "SAVE REPLAYS", &options.replays, 0, 1, 0, off_on, 0, "EACH FIGHT IS KEPT WHEN IT ENDS: THE LAST 400, A FEW KB EACH" },
    { REPLAYS, "save_online_replays", "SAVE ONLINE", &options.net_replays, 0, 1, 1, off_on, 0, "THE FIGHTS OF NETPLAY. EACH PC KEEPS ITS OWN" },
    { CONTROLS, "layout_of_1p", 0, &options.layout[0], 0, 2, 2, layouts, 0, 0 },
    { CONTROLS, "layout_of_2p", 0, &options.layout[1], 0, 2, 2, layouts, 0, 0 },
    { CONTROLS, "opposite_directions", "OPPOSITE DIRECTIONS", &options.socd, 0, 2, 0, opposites, 0, "BOTH HELD AT ONCE. UP WINS: UP + DOWN IS UP; LEFT + RIGHT, NEITHER", "BOTH PLAYERS" },
    { CONTROLS, "stick_dead_zone", "STICK DEAD ZONE", &options.dead_zone, 0, 4, 3, zones, 0, "HOW FAR AN ANALOG STICK HAS TO GO TO COUNT AS A DIRECTION" },
    { CONTROLS, "gamepads", 0, &options.only_xinput, 0, 1, 0, readers, 0, "XINPUT ONLY: IF DS4WINDOWS OR STEAM SHOW ONE TWICE" },
    { CONTROLS, "gamepad_button", "MENU BUTTON", &options.menu_button, 0, 2, BY_GUIDE, openers, 0, "OF THE GAMEPAD, TO OPEN THIS MENU. F1 ALWAYS DOES" },
#ifdef KOFXI_UNITED
    { CONTROLS, "confirm_button", "CONFIRM BUTTON", &options.confirm, 0, 1, 1, confirms, 0, "OF THIS MENU AND THE PS2 VERSION'S. THE ARCADE'S GAME HAS ITS OWN", "IN THE MENUS" },
#endif
    { VIDEO, "fullscreen", "FULL SCREEN", &options.fullscreen, 0, 1, 0, off_on, 0, "F11 AND ALT + ENTER TOO", "WINDOW" },
    { VIDEO, "window_shape", "WINDOW SHAPE", &options.wide, 0, 1, 0, shapes, 0, "4:3: ONLY THE GAME. 16:9: WITH INFORMATION AT THE SIDES" },
    { VIDEO, "side_art", "SIDE PANELS", &options.art, 0, 2, 0, arts, 0, "PNG: OVERLAYS/KOFXI.PNG OR THE FIRST ONE IN THAT FOLDER" },
    { VIDEO, "window_height", 0, &options.scale, 0, 4, 2, heights, 0, "OUT OF THE FULL SCREEN. THE MOUSE CHANGES IT TOO" },
    { VIDEO, "window_width", 0, &options.window_w, 0, 16384, 0, 0, 0, 0 },
    { VIDEO, "window_lines", 0, &options.window_h, 0, 16384, 0, 0, 0, 0 },
    { VIDEO, "window_maximized", 0, &options.maximized, 0, 1, 0, off_on, 0, 0 },
    { VIDEO, "resolution", "RESOLUTION", &options.resolution, 0, 6, 0, resolutions, 0, "WHAT THE CARD DRAWS AT. AUTO: AS THE WINDOW ASKS", "PICTURE" },
    { VIDEO, "filter", "FILTER", &options.filter, 0, 5, 2, filters, 0, "OFF: NO SMOOTHING AT ALL. PIXEL: ONLY THE ARCADE'S OWN" },
    { VIDEO, "characters", "CHARACTERS", &options.sprites, 0, 1, 0, looks, 0, "SMOOTH: AS THE ARCADE AND THE CONSOLE CAME. PIXEL: SHARP, DOT BY DOT" },
    { VIDEO, "player_labels", 0, &options.labels, 0, 1, 1, off_on, 0, "AT THE SIDES, WITH THE 16:9 SHAPE" },
    { VIDEO, "team_names", 0, &options.teams, 0, 1, 1, off_on, 0, "AT THE SIDES. GREEN: THE LEADER. >: WHO IS FIGHTING" },
    { VIDEO, "renderer", "RENDERER", &options.renderer, 0, 4, 0, renderers, 0, 0 },
    { VIDEO, "graphics_card", 0, &options.card, 0, 2, 0, cards, 0, "FOR LAPTOPS WITH TWO. WITH OPENGL, WINDOWS DECIDES" },
    { VIDEO, "present", "V-SYNC", &options.present, 0, 2, 0, presents, 0, "LESS LAG: SHOWS EACH PICTURE SOONER. OFF: SOONEST, BUT IT MAY TEAR" },
    { VIDEO, "show_fps", "SHOW FPS", &options.show_fps, 0, 1, 1, off_on, 0, "IN THE TITLE OR, IN FULL SCREEN, ON THE PICTURE. ONLINE, THE PING TOO" },
    { SOUND, "music_volume", "MUSIC VOLUME", &options.music, 0, 10, 10, 0, 0, "ONLY THE MUSIC. FROM 0 TO 10", "SOUND" },
    { SOUND, "effects_volume", "EFFECTS VOLUME", &options.effects, 0, 10, 10, 0, 0, "HITS, VOICES AND THE ANNOUNCER. FROM 0 TO 10" },
    { SOUND, "music_version", "MUSIC", &options.music_version, 0, 1, 0, musics, 0, "ARRANGED: THE PS2 VERSION'S, WITH ITS FILES" },
    { SOUND, "reverb", 0, &options.reverb, 0, 1, 1, off_on, 0, "THE BOARD'S OWN, IN SOME SHOUTS AND BIG HITS" },
#ifdef KOFXI_UNITED
    { UPDATES, "new_versions", "NEW VERSIONS", &options.updates, 0, 2, 1, updates, 0, "ASK ME: AS THE GAME OPENS. AUTOMATIC: BY ITSELF, FOR THE NEXT TIME" },
#endif
    { SYSTEM, "console", 0, &options.console, 0, 1, 0, off_on, 0, "THE PORT'S MESSAGES. WITHOUT IT THEY GO TO KOFXI.LOG" },
    KEYS(0, KEYS1, 0x26, 0x28, 0x25, 0x27, 'A', 'Z', 'S', 'X', 'D', '1', '5'),
    KEYS(1, KEYS2, 0, 0, 0, 0, 0, 0, 0, 0, 0, '2', '6'),
    PADS(0, PAD1),
    PADS(1, PAD2),
};
const int options_count = sizeof table / sizeof table[0];
#define COUNT options_count

/* the dummy, life and gauges are of the console's PRACTICE, that has pages for them (practice.c) and keeps them: they are not in this menu nor in its part of the file */
static int of_practice(const OPTION *o) { return o->page == DUMMY || o->page == PRACTICE; }

/* of the options of GAME, those that are of both versions: in a section of their own, that each one reads and writes */
#define SHARED "both_games"
static int shared(const OPTION *o)
{
#ifdef KOFXI_UNITED
    return o->value == &options.language || o->value == &options.how_to_play || o->value == &options.hidden || o->value == &options.bosses
           || o->value == &options.same || o->value == &options.select_time;
#else
    return 0;
#endif
}

const BUTTON buttons[] = {
    { PAD_A, "A" }, { PAD_B, "B" }, { PAD_X, "X" }, { PAD_Y, "Y" }, { PAD_LB, "LB" }, { PAD_RB, "RB" }, { PAD_LT, "LT" },
    { PAD_RT, "RT" }, { PAD_L3, "L3" }, { PAD_R3, "R3" }, { PAD_START, "START" }, { PAD_BACK, "BACK" }
};
const int buttons_count = sizeof buttons / sizeof buttons[0];
#define BUTTONS buttons_count

void options_say(const OPTION *o, char *s, int size)
{
    int i, v = *o->value;

    snprintf(s, size, "NONE");
    if (o->kind == 'K') {
        if (v) window_key_name(v, s, size);
    } else if (o->kind == 'P') {
        for (i = 0; i < BUTTONS; i++) if (buttons[i].bit == v) snprintf(s, size, "%s", buttons[i].name);
    } else if (o->names) {
        snprintf(s, size, "%s", o->names[v - o->min]);
    } else {
        snprintf(s, size, "%d", v);
    }
}

/* values that had another name */
static const struct { int *value; const char *name; int is; } before[] = {
    { &options.hidden, "BY PLAY TIME", 0 }, { &options.stage, "AS THE ARCADE", 0 },
    { &options.play_time, "LITTLE SLOW", 1 }, { &options.play_time, "LITTLE FAST", 3 },
    { &options.versus_limit, "WITHOUT", 0 }, { &options.versus_limit, "BEAT BY 10", 1 }, { &options.versus_limit, "BEAT BY 20", 2 }, { &options.versus_limit, "BEAT BY 30", 3 },
    { &options.present, "VSYNC", 0 }, { &options.present, "MAILBOX", 1 }, { &options.present, "IMMEDIATE", 2 },
};

static void read_value(const OPTION *o, const char *s)
{
    char name[32];
    int i;

    if (o->kind == 'K') {
        if (!strcasecmp(s, "NONE")) *o->value = 0;
        for (i = 1; i < 256; i++) {
            window_key_name(i, name, sizeof name);
            if (!strcasecmp(s, name)) { *o->value = i; return; }
        }
    } else if (o->kind == 'P') {
        if (!strcasecmp(s, "NONE")) *o->value = 0;
        for (i = 0; i < BUTTONS; i++) if (!strcasecmp(s, buttons[i].name)) *o->value = buttons[i].bit;
    } else {
        for (i = 0; o->names && o->names[i]; i++) if (!strcasecmp(s, o->names[i])) { *o->value = i + o->min; return; }
        for (i = 0; i < (int)(sizeof before / sizeof before[0]); i++) if (o->value == before[i].value && !strcasecmp(s, before[i].name)) { *o->value = before[i].is; return; }
        if (o->value == &options.life) for (i = 1; lives[i]; i++) if (!strcasecmp(s, lives[i])) { *o->value = i; return; }     /* as it was called before */
        if (o->value == &options.dummy_guard) *o->value = !strcasecmp(s, "ALWAYS") ? GUARD_ALL : !strcasecmp(s, "AFTER 1ST HIT") ? GUARD_AFTER : *o->value;
        if (*s < '0' || *s > '9') return;
        i = atoi(s);
        if (i >= o->min && i <= o->max) *o->value = i;
    }
}

void options_defaults(int page)          /* -1: all of them */
{
    int i;
    for (i = 0; i < COUNT; i++) if (page < 0 || table[i].page == page) *table[i].value = table[i].def;
}

/* ---- the five buttons ----
 * The gamepad's and the keyboard's are this version's own: in the PS2 one they are square, cross... that the menus use too, and KEY SETTING says
 * what each does. With nothing of its own in the file, this one takes that one's */
static int is_shot(const OPTION *o)
{
    int p;
    for (p = 0; p < 2; p++) if ((o->value >= &options.pad[p][DO_A] && o->value <= &options.pad[p][DO_E]) || (o->value >= &options.key[p][DO_A] && o->value <= &options.key[p][DO_E])) return 1 + p;
    return 0;
}
static const char *const shots[2] = { OWN "player1_buttons", OWN "player2_buttons" };

static int came(const int *value) { int i; for (i = 0; i < COUNT; i++) if (table[i].value == value) return table[i].def; return 0; }
static int swapped(int d, int type) { return type == 1 && (d == DO_B || d == DO_C) ? DO_B + DO_C - d : d; }      /* TYPE B: one where the other was */
static int type_was[2];

int buttons_type(int p)                 /* 0 TYPE A, 1 TYPE B, 2 CUSTOM */
{
    int *now = options.device[p] ? options.pad[p] : options.key[p], type, d;

    for (type = 0; type < 2; type++) {
        for (d = DO_A; d <= DO_E && now[d] && now[d] == came(&now[swapped(d, type)]); d++) {}
        if (d > DO_E) return type;
    }
    return 2;
}

/* of A to E, which of the five places it is in, by the official layout; -1: in another */
int buttons_place(int p, int shot)
{
    int *now = options.device[p] ? options.pad[p] : options.key[p], d;
    for (d = DO_A; d <= DO_E; d++) if (now[DO_A + shot] && now[DO_A + shot] == came(&now[d])) return d - DO_A;
    return -1;
}

static void put(int *now, int type)
{
    int d, k, v;
    for (d = DO_A; d <= DO_E; d++) if ((v = came(&now[swapped(d, type)]))) {
        for (k = 0; k < DO_COUNT; k++) if (now[k] == v) now[k] = now[d];          /* the control that had it takes what this one leaves */
        now[d] = v;
    }
}

void buttons_set(int p, int type)
{
    put(options.pad[p], type), put(options.key[p], type);
    options.layout[p] = type, type_was[p] = buttons_type(p);
}

/* after a change by hand; with another device it is not a change */
void buttons_changed(int by_hand)
{
    int p, type;
    for (p = 0; p < 2; p++) if ((type = buttons_type(p)) != type_was[p]) { type_was[p] = type; if (by_hand) options.layout[p] = type; }
}

void options_load(void)
{
    char line[256], *s, *v, *e;
    int page = -1, i, skip = 0, both = 0, old[2] = { 0, 0 }, own = 0, ours[COUNT];       /* both: this section is of the two versions; what it says goes before what is in another */
    char said[COUNT];
    FILE *f;

    options_defaults(-1);
    options.language_said = 0;
    memset(said, 0, sizeof said);
    for (i = 0; i < COUNT; i++) ours[i] = -1;
    if (!(f = fopen("kofxi.ini", "r"))) { buttons_changed(0); return; }
    while (fgets(line, sizeof line, f)) {
        for (s = line; *s == ' ' || *s == '\t'; s++) {}
        for (e = s + strlen(s); e > s && strchr(" \t\r\n", e[-1]); ) *--e = 0;
        if (*s == '[') {
            if ((e = strchr(s, ']'))) *e = 0;
            for (page = PAGES - 1; page >= 0 && strcasecmp(s + 1, sections[page]); page--) {}
            skip = !strncasecmp(s + 1, "ps2_", 4);
            both = !strcasecmp(s + 1, SHARED);
            own = !strcasecmp(s + 1, shots[0]) ? 1 : !strcasecmp(s + 1, shots[1]) ? 2 : 0;
        } else if (!skip && *s && *s != ';' && *s != '#' && (v = strchr(s, '='))) {
            for (e = v; e > s && strchr(" \t", e[-1]); e--) {}
            *e = 0;
            for (v++; *v == ' ' || *v == '\t'; v++) {}
            if (own) {
                int was, key = !strncasecmp(s, "key_", 4);
                for (i = 0; i < COUNT; i++) if (is_shot(&table[i]) == own && (table[i].kind == 'K') == key && !strcasecmp(s + 4 * key, table[i].name)) {
                    was = *table[i].value;
                    *table[i].value = -1, read_value(&table[i], v);
                    ours[i] = *table[i].value, *table[i].value = was;
                }
                continue;
            }
            if (!strncasecmp(s, "button_type_", 12) && (s[12] == '1' || s[12] == '2')) old[s[12] - '1'] = !strcasecmp(v, "TYPE B");
            for (i = 0; i < COUNT; i++) {
                /* but for the controls a name is of only one option: it may be under the title it had before */
                if (!of_practice(&table[i]) && (table[i].page == page || (page < KEYS1 && table[i].page < KEYS1)) &&
                    (!strcasecmp(s, table[i].name) || (!strcasecmp(s, "life_amount") && (table[i].value == &options.life_of[0] || table[i].value == &options.life_of[1])) || (!strcasecmp(s, "gauges") && (table[i].value == &options.power || table[i].value == &options.skill)))) {
                    if (said[i] && !both) continue;
                    said[i] = both;
                    read_value(&table[i], v);           /* both, before */
                    if (table[i].value == &options.language) options.language_said = 1;
                }
            }
        }
    }
    fclose(f);
    for (i = 0; i < 2; i++) if (old[i]) {       /* one test version kept TYPE B as B and C changed for one another, in the menus too */
        int key = options.key[i][DO_B], pad = options.pad[i][DO_B];
        options.key[i][DO_B] = options.key[i][DO_C], options.key[i][DO_C] = key;
        options.pad[i][DO_B] = options.pad[i][DO_C], options.pad[i][DO_C] = pad;
        options.layout[i] = 1;
    }
    for (i = 0; i < COUNT; i++) if (ours[i] >= 0) *table[i].value = ours[i];
    for (i = 0; i < 2; i++) if (options.layout[i] < 2 && buttons_type(i) != options.layout[i]) buttons_set(i, options.layout[i]);      /* chosen in the other version */
    buttons_changed(0);
    options.speed = options.swap = 0;
}

void options_save(void)
{
    char s[32];
    int i, k;
    const char *now = "";
    FILE *f = trial_on || net_on() ? 0 : fopen(INI, "w");

    if (!f) return;
    fprintf(f, "; The King of Fighters XI - options (also in the game's menu: Esc)\n");
    for (k = 0; k < 2; k++) for (i = 0; i < COUNT; i++) {
        const char *section = shared(&table[i]) ? SHARED : sections[table[i].page];
        if (shared(&table[i]) == k) continue;           /* those of both first */
        if (is_shot(&table[i]) || of_practice(&table[i])) continue;
        if (strcmp(section, now)) fprintf(f, "\n[%s]\n", now = section);
        options_say(&table[i], s, sizeof s);
        fprintf(f, "%s = %s\n", table[i].name, s);
    }
    for (k = 0; k < 2; k++) {
        fprintf(f, "\n[%s]\n", shots[k]);
        for (i = 0; i < COUNT; i++) if (is_shot(&table[i]) == k + 1) {
            options_say(&table[i], s, sizeof s);
            fprintf(f, "%s%s = %s\n", table[i].kind == 'K' ? "key_" : "", table[i].name, s);
        }
    }
    fclose(f);
#ifdef KOFXI_UNITED
    united->save(INI);
#endif
}

/* ---- the picture while the ROM set is read ---- */
#define WHITE 0xFFFFFFUL
#define GREY 0x9098A8UL
#define YELLOW 0xFFD040UL

static void text(int x, int y, const char *s, unsigned long colour)
{
    int i, j;

    for (; *s; s++, x += 12) {
        int c = *s >= 'a' && *s <= 'z' ? *s - 32 : *s;
        if (c < 32 || c > 95 || x < 0 || x > 626) continue;
        for (j = 0; j < 14; j++)
            for (i = 0; i < 10; i++)
                if (font[c - 32][j / 2] >> (4 - i / 2) & 1) {
                    gfx_screen[y + j + 2][x + i + 2] = 0xFF000000UL;
                    gfx_screen[y + j][x + i] = 0xFF000000UL | colour;
                }
    }
}

static void centred(int y, const char *s, unsigned long colour) { text(320 - (int)strlen(s) * 6, y, s, colour); }

void options_progress(const char *what, int percent)
{
    int x, y;

    gfx_waiting = 0;
    for (y = 0; y < 480; y++) for (x = 0; x < 640; x++) gfx_screen[y][x] = 0xFF000000UL;
    centred(176, "THE KING OF FIGHTERS XI", YELLOW);
    centred(224, what, WHITE);
    for (y = 260; y < 272; y++) for (x = 120; x < 520; x++) gfx_screen[y][x] = x < 120 + percent * 4 ? 0xFFFFD040UL : 0xFF303848UL;
    centred(300, "ONLY THE FIRST TIME", GREY);
    window_show();
    window_input();
}
