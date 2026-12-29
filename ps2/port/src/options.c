/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* options.c - the port's options and kofxi.ini. The menu (menu.c) shows them. A new option is a line in the table. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include "port.h"
#include "options.h"
#include "practice.h"
#include "window.h"

#define FILE_NAME "kofxi.ini"
#define DATA "data/ps2"
OPTIONS options;

static const char *const updates[] = { "OFF", "ASK ME", "AUTOMATIC", 0 };
static const char *const off_on[] = { "OFF", "ON", 0 };
static const char *const release[] = { "BY PLAYING", "UNLOCKED", 0 };
static const char *const locks[] = { "LOCKED", "UNLOCKED", 0 };
static const char *const languages[] = { "JAPANESE", "ENGLISH", "SPANISH", 0 };
static const char *const devices[] = { "NONE", "GAMEPAD 1", "GAMEPAD 2", "GAMEPAD 3", "GAMEPAD 4", 0 };
static const char *const readers[] = { "ALL", "XINPUT ONLY", 0 };
static const char *const openers[] = { "NONE", "START + BACK", "GUIDE", 0 };
static const char *const renderers[] = { "AUTO", "VULKAN", "DIRECT3D 12", "OPENGL", "SOFTWARE", 0 };
static const char *const cards[] = { "AUTO", "INTEGRATED", "DEDICATED", 0 };
static const char *const presents[] = { "ON", "ON, LESS LAG", "OFF", 0 };
static const char *const filters[] = { "OFF", "PIXEL", "SHARP", "SMOOTH", "SCANLINES", "CRT", 0 };
static const char *const looks[] = { "SMOOTH", "PIXEL", 0 };
static const char *const confirms[] = { "CIRCLE", "CROSS", 0 };
static const char *const icons[] = { "AUTO", "PLAYSTATION", "XBOX", 0 };
static const char *const opposites[] = { "NEUTRAL", "UP WINS", "LAST ONE WINS", 0 };
static const char *const layouts[] = { "TYPE A", "TYPE B", "CUSTOM", 0 };
static const char *const zones[] = { "20%", "30%", "40%", "50%", "60%", 0 };
static const char *const speeds_of_all[] = { "100%", "75%", "50%", "25%", 0 };
static const char *const recovers[] = { "NORMAL", "RECOVERS", "RECOVERS FOR 1P", "RECOVERS FOR 2P", 0 };
static const char *const gauges[] = { "NORMAL", "RECOVERS", "RECOVERS FOR 1P", "RECOVERS FOR 2P", "ALWAYS FULL", "FULL FOR 1P", "FULL FOR 2P", 0 };
static const char *const dummies[] = { "OFF", "STANDS", "CROUCHES", "JUMPS", "JUMPS FORWARD", "JUMPS BACK", 0 };
static const char *const dummy_guards[] = { "OFF", "GUARD", "ALL GUARD", "RANDOM", "1HIT-GUARD", "2HIT-GUARD", "3HIT-GUARD", "CRASH", 0 };
static const char *const escapes[] = { "OFF", "ALWAYS", "RANDOM", 0 };
static const char *const powers[] = { "NORMAL", "RECOVERY", "RECOVERY 1P", "RECOVERY 2P", "FULL", "FULL 1P", "FULL 2P", "EMPTY", "1 STOCK", "2 STOCKS", 0 };
static const char *const skills[] = { "NORMAL", "RECOVERY", "RECOVERY 1P", "RECOVERY 2P", "FULL", "FULL 1P", "FULL 2P", "EMPTY", "1 STOCK", 0 };
static const char *const rests[] = { "NONE", "HALF A SECOND", "1 SECOND", "2 SECONDS", "3 SECONDS", "RANDOM", 0 };
static const char *const delays[] = { "FIRST MOVE", "IN 1 SECOND", "IN 2 SECONDS", "IN 3 SECONDS", 0 };
static const char *const amounts[] = { "100%", "75%", "50%", "25%", "ONE HIT", 0 };
static const char *const recoveries[] = { "NORMAL", "FAST", "INSTANT", 0 };
static const char *const ukemis[] = { "OFF", "BACK", "FORWARD", "RANDOM", 0 };
static const char *const playbacks[] = { "ONCE", "REPEATS", "RANDOM", 0 };
static const char *const meters[] = { "OFF", "BELOW", "ABOVE", 0 };
/* as dummy.h has them: REACT_ */
static const char *const wakes[] = { "OFF", "SLOT 1", "SLOT 2", "SLOT 3", "SLOT 4", "SLOT 5", "SLOT 6", "SLOT 7", "SLOT 8", "RANDOM", 0 };
static const char *const guards[] = { "OFF", "SLOT 1", "SLOT 2", "SLOT 3", "SLOT 4", "SLOT 5", "SLOT 6", "SLOT 7", "SLOT 8", "RANDOM", "F-GC", "B-GC", 0 };
static const char *const hits[] = { "OFF", "SLOT 1", "SLOT 2", "SLOT 3", "SLOT 4", "SLOT 5", "SLOT 6", "SLOT 7", "SLOT 8", "RANDOM", "S-SHIFT", 0 };
static const char *const chances[] = { "0 %", "10 %", "20 %", "30 %", "40 %", "50 %", "60 %", "70 %", "80 %", "90 %", "100 %", 0 };
static const char *const leads[] = { "LEADER", "ANYBODY", "ANYBODY OF 1P", "ANYBODY OF 2P", 0 };
static const char *const stuns[] = { "ON", "OFF", "OFF FOR 1P", "OFF FOR 2P", 0 };
static const char *const combos[] = { "OFF", "COMBOS", "EVERY HIT", 0 };
static const char *const limitless[] = { "NORMAL", "NO LIMIT", 0 };
static const char *const stages[] = { "AS THE GAME", "CAMBODIA", "JAPAN", "AMERICA", "RUSSIA", "SOUTH", "ITALY", "SPAIN", "BOSS 1", "BOSS 2",
    "ROCKET, DAY", "ROCKET, NIGHT", "CITY, DAY", "CITY, NIGHT", "PARK, DAY", "PARK, SUNSET", "CONCERT", "ARENA", 0 };
static const char *const shapes[] = { "4:3", "16:9", 0 };
static const char *const arts[] = { "BUILT-IN", "PNG", "NONE", 0 };
static const char *const where[] = { "OFF", "AT THE SIDES", "ALWAYS", 0 };
static const char *const resolutions[] = { "AUTO", "640 X 480", "1280 X 960", "1920 X 1440", "2560 X 1920", "3200 X 2400", "3840 X 2880", 0 };

static const char *const sections[PAGES] = { "training", "dummy", "practice", "ps2_game", "controls", "video", "sound", "updates", "player1_keys", "player2_keys", "player1_gamepad", "player2_gamepad" };

#define KEY(p, page, name, label, d, def) { page, name, label, &options.key[p][d], 0, 255, def, 0, 'K', 0 }
#define KEYS(p, page, u, dn, l, r, a, b, c, d, e, s, sel, l1, l2, r2) \
    KEY(p, page, "up", "UP", DO_UP, u), KEY(p, page, "down", "DOWN", DO_DOWN, dn), KEY(p, page, "left", "LEFT", DO_LEFT, l), KEY(p, page, "right", "RIGHT", DO_RIGHT, r), \
    KEY(p, page, "light_punch", "A", DO_A, a), KEY(p, page, "light_kick", "B", DO_B, b), KEY(p, page, "strong_punch", "C", DO_C, c), KEY(p, page, "strong_kick", "D", DO_D, d), \
    KEY(p, page, "special_attack", "E", DO_E, e), KEY(p, page, "start", "START", DO_START, s), KEY(p, page, "select", "SELECT", DO_SELECT, sel), \
    KEY(p, page, "l1", "L1", DO_L1, l1), KEY(p, page, "l2", "L2", DO_L2, l2), KEY(p, page, "r2", "R2", DO_R2, r2)

#define BUTTON_(p, page, name, label, d, def) { page, name, label, &options.pad[p][d], 0, 0, def, 0, 'P', 0 }
#define PADS_(p, page) \
    { page, "device", p ? "2P GAMEPAD" : "1P GAMEPAD", &options.device[p], 0, 4, p + 1, devices, 0, "WHICH GAMEPAD THIS PLAYER USES" }, \
    BUTTON_(p, page, "light_punch", "A", DO_A, PAD_X), BUTTON_(p, page, "light_kick", "B", DO_B, PAD_A), BUTTON_(p, page, "strong_punch", "C", DO_C, PAD_Y), \
    BUTTON_(p, page, "strong_kick", "D", DO_D, PAD_B), BUTTON_(p, page, "special_attack", "E", DO_E, PAD_RB), BUTTON_(p, page, "start", "START", DO_START, PAD_START), \
    BUTTON_(p, page, "select", "SELECT", DO_SELECT, PAD_BACK), BUTTON_(p, page, "l1", "L1", DO_L1, PAD_LB), BUTTON_(p, page, "l2", "L2", DO_L2, PAD_LT), BUTTON_(p, page, "r2", "R2", DO_R2, PAD_RT), \
    { page, "training_point", "TRAINING POINT", &options.pad[p][DO_POINT], 0, 0, PAD_L3, 0, 'P', "IN PRACTICE, OR WITH HITBOXES ON. HOLD: KEEP. TOUCH: GO BACK", p ? "TRAINING BUTTONS OF 2P" : "TRAINING BUTTONS OF 1P" }, \
    { page, "dummy_recording", "DUMMY RECORDING", &options.pad[p][DO_TAPE], 0, 0, PAD_R3, 0, 'P', "IN PRACTICE. HOLD: RECORD. TOUCH: PLAY, OR END" }, \
    { page, "start_positions", "START POSITIONS", &options.pad[p][DO_PLACE], 0, 0, 0, 0, 'P', "OR THE BACKSPACE KEY. HOLDING LEFT OR RIGHT: THAT CORNER" }

const OPTION option_table[] = {
    { TRAINING, "frame_meter", "FRAME METER", &options.meter, 0, 2, 0, meters, 0, "WHAT EACH ONE DOES, FRAME BY FRAME, AND EACH MOVE'S. F4", "ON THE SCREEN" },
    { TRAINING, "hitboxes", "HITBOXES", &options.boxes, 0, 1, 0, off_on, 0, "RED: HITS. BLUE: CAN BE HIT. PINK: THROWS. F7" },
    { TRAINING, "damage_stun", "DAMAGE AND STUN", &options.combo, 0, 2, 1, combos, 0, "WHAT THE COMBO TAKES. EACH BAR IS 112" },
    { TRAINING, "input_history", "INPUT HISTORY", &options.inputs, 0, 2, 1, where, 0, "WHAT EACH ONE PRESSES, AND FOR HOW MANY FRAMES" },
    { TRAINING, "speed", "GAME SPEED", &options.speed, 0, 3, 0, speeds_of_all, 0, "SLOWER, AND WITHOUT SOUND. NOT SAVED", "THE FIGHT" },
    { DUMMY, "dummy", "DUMMY", &options.dummy, 0, 5, 0, dummies, 0, "WHAT THE OTHER ONE DOES. WITH TWO PLAYERS IT IS 2P", "WHAT IT DOES" },
    { DUMMY, "dummy_guard", "GUARD", &options.dummy_guard, 0, 7, 0, dummy_guards, 0, "ALL: HIGH AND LOW, AS NEEDED. THE OTHERS, ONLY AS IT STANDS" },
    { DUMMY, "dummy_throw_escape", "THROW ESCAPE", &options.throws, 0, 2, 0, escapes, 0, "OF THE THROWS THAT CAN BE ESCAPED" },
    { DUMMY, "dummy_ukemi", "UKEMI", &options.ukemi, 0, 3, 0, ukemis, 0, "HOW IT ROLLS AS IT FALLS. RANDOM: BACK, FORWARD OR NONE" },
    { DUMMY, "dummy_stun_recovery", "STUN RECOVERY", &options.stun_recovery, 0, 2, 0, recoveries, 0, "NORMAL: 5 SECONDS. FAST: AS WHO PRESSES 15 TIMES A SECOND" },
    { DUMMY, "dummy_counter", "COUNTER HIT", &options.dummy_counter, 0, 1, 0, off_on, 0, "THE FIRST HIT OF EACH COMBO ENTERS AS A COUNTER!" },
    { DUMMY, "dummy_recording", "SLOT", &options.tape, 1, 8, 1, 0, 0, "F6: YOU MOVE THE DUMMY AND IT LEARNS. F6 AGAIN: END", "RECORDING" },
    { DUMMY, "recording_begins", 0, &options.record_delay, 0, 3, 0, delays, 0, "AFTER F6: WITH WHAT YOU PRESS FIRST, OR AFTER A COUNT" },
    { DUMMY, "dummy_playback", "PLAYBACK", &options.plays, 0, 2, 0, playbacks, 0, "F9 PLAYS THE SLOT. RANDOM: ANY OF THEM EACH TIME" },
    { DUMMY, "dummy_playback_pause", "REPEAT PAUSE", &options.play_rest, 0, 5, 0, rests, 0, "BETWEEN ONE TIME AND THE NEXT" },
    { DUMMY, "guard_gaps", "GUARD GAPS", &options.gaps, 0, 1, 1, off_on, 0, "FRAMES FREE BETWEEN TWO HITS" },
    { DUMMY, "combo_record", "COMBO RECORD", &options.records_shown, 0, 1, 1, off_on, 0, "THE LAST COMBO AND THE BEST ONE" },
    { DUMMY, "react_waking", "WAKING UP", &options.react[0], 0, 9, 0, wakes, 0, 0 },
    { DUMMY, "react_guard", "AFTER GUARD", &options.react[1], 0, 11, 0, guards, 0, 0 },
    { DUMMY, "react_hit", "AFTER A HIT", &options.react[2], 0, 10, 0, hits, 0, 0 },
    { DUMMY, "react_delay", "DELAY", &options.react_delay, 0, 30, 0, 0, 0, 0 },
    { DUMMY, "chance_1", 0, &options.chance[0], 0, 10, 10, chances, 0, 0 },
    { DUMMY, "chance_2", 0, &options.chance[1], 0, 10, 10, chances, 0, 0 },
    { DUMMY, "chance_3", 0, &options.chance[2], 0, 10, 10, chances, 0, 0 },
    { DUMMY, "chance_4", 0, &options.chance[3], 0, 10, 10, chances, 0, 0 },
    { DUMMY, "chance_5", 0, &options.chance[4], 0, 10, 10, chances, 0, 0 },
    { DUMMY, "chance_6", 0, &options.chance[5], 0, 10, 10, chances, 0, 0 },
    { DUMMY, "chance_7", 0, &options.chance[6], 0, 10, 10, chances, 0, 0 },
    { DUMMY, "chance_8", 0, &options.chance[7], 0, 10, 10, chances, 0, 0 },
    { TRAINING, "swap_controls", "SWAP CONTROLS", &options.swap, 0, 1, 0, off_on, 0, "1P'S CONTROLS MOVE 2P, AND 2P'S MOVE 1P. NOT SAVED", "WHO PLAYS" },
    { PRACTICE, "life", "LIFE", &options.life, 0, 3, 0, recovers, 0, "RECOVERS: HITS TAKE IT, NOBODY IS BEATEN, AND IT COMES BACK" },
    { PRACTICE, "life_of_1p", "LIFE OF 1P", &options.life_of[0], 0, 4, 0, amounts, 0, "OF THE WHOLE TEAM, FROM NOW AND IN EACH FIGHT" },
    { PRACTICE, "life_of_2p", "LIFE OF 2P", &options.life_of[1], 0, 4, 0, amounts, 0, "OF THE WHOLE TEAM, FROM NOW AND IN EACH FIGHT" },
    { PRACTICE, "power", "POWER", &options.power, 0, 9, 0, powers, 0, "OF THE SUPERS. RECOVERS: SPENT, AND BACK AFTER THE COMBO" },
    { PRACTICE, "skill", "SKILL", &options.skill, 0, 8, 0, skills, 0, "FOR QUICK AND SAVING SHIFTS. RECOVERS: AS THE POWER" },
    { PRACTICE, "guard_gauge", "GUARD GAUGE", &options.guard_gauge, 0, 6, 0, gauges, 0, "WHEN IT IS EMPTY THE GUARD IS CRUSHED" },
    { PRACTICE, "leader_desperation", "LEADER DESPERATION", &options.all_lead, 0, 3, 0, leads, 0, "WHO MAY DO IT. ITS COST IN POWER IS THE SAME" },
    { PRACTICE, "stun", "STUN", &options.no_stun, 0, 3, 0, stuns, 0, "OFF: NEVER STUNNED, HOWEVER LONG THE COMBO" },
    { PRACTICE, "time_stop", "TIME STOP", &options.time_stop, 0, 1, 0, off_on, 0, "THE FIGHT'S CLOCK STANDS STILL" },
    { GAME, "language", "LANGUAGE", &options.language, 0, 2, 1, languages, 0, "WHAT THEY SAY WHEN THEY WIN, AND THE STORY. AFTER THE FIGHT" },
    { GAME, "how_to_play", "HOW TO PLAY", &options.how_to_play, 0, 1, 1, off_on, 0, "THE ARCADE'S DEMONSTRATION, BEFORE THE CHARACTER SELECT" },
    { GAME, "story_scenes", "STORY SCENES", &options.scenes, 0, 1, 1, off_on, 0, "IN ARCADE PLAY. THE GALLERY HAS THEM ALWAYS" },
    { GAME, "hidden_characters", "HIDDEN CHARACTERS", &options.hidden, 0, 1, 1, release, 0, "ALL BUT SHION AND MAGAKI. YOUR SAVE KEEPS WHAT YOU EARN", "CHARACTERS" },
    { GAME, "boss_characters", "BOSS CHARACTERS", &options.bosses, 0, 1, 1, locks, 0, "SHION AND MAGAKI" },
    { GAME, "same_characters", "SAME CHARACTERS", &options.same, 0, 1, 0, off_on, 0, "A TEAM MAY REPEAT A CHARACTER" },
    { GAME, "unlock_gallery", "GALLERY", &options.gallery, 0, 1, 1, off_on, 0, "ALL ITS PICTURES. YOUR SAVE STAYS AS IT IS", "UNLOCKED" },
    { GAME, "unlock_challenges", "CHALLENGES CLEARED", &options.challenges, 0, 1, 1, off_on, 0, "ALL SHOWN AS CLEARED. YOUR SAVE STAYS AS IT IS" },
    { GAME, "stage", "STAGE", &options.stage, 0, 17, 0, stages, 0, "FROM THE NEXT FIGHT ON. PRACTICE HAS ITS OWN, AND CHALLENGES", "MATCH" },
    { GAME, "select_time", "SELECT TIME", &options.select_time, 0, 1, 0, limitless, 0, "TO CHOOSE CHARACTERS, LEADER AND ORDER" },
    { CONTROLS, "layout_of_1p", 0, &options.layout[0], 0, 2, 2, layouts, 0, 0 },
    { CONTROLS, "layout_of_2p", 0, &options.layout[1], 0, 2, 2, layouts, 0, 0 },
    { CONTROLS, "opposite_directions", "OPPOSITE DIRECTIONS", &options.socd, 0, 2, 0, opposites, 0, "BOTH HELD AT ONCE. UP WINS: UP + DOWN IS UP; LEFT + RIGHT, NEITHER", "BOTH PLAYERS" },
    { CONTROLS, "stick_dead_zone", "STICK DEAD ZONE", &options.dead_zone, 0, 4, 3, zones, 0, "HOW FAR AN ANALOG STICK HAS TO GO TO COUNT AS A DIRECTION" },
    { CONTROLS, "gamepads", 0, &options.only_xinput, 0, 1, 0, readers, 0, "XINPUT ONLY: IF DS4WINDOWS OR STEAM SHOW ONE TWICE" },
    { CONTROLS, "gamepad_button", "MENU BUTTON", &options.menu_button, 0, 2, BY_GUIDE, openers, 0, "OF THE GAMEPAD, TO OPEN THIS MENU. F1 ALWAYS DOES" },
    { CONTROLS, "confirm_button", "CONFIRM BUTTON", &options.confirm, 0, 1, 1, confirms, 0, "IN MENUS AND THE PAUSE. CHOOSING THE TEAM AND FIGHTS STAY AS THEY ARE", "IN THE MENUS" },
    { CONTROLS, "button_icons", "BUTTON ICONS", &options.icons, 0, 2, 0, icons, 0, "ONLY HOW THEY ARE DRAWN. AUTO: AS THE GAMEPAD IN USE" },
    { VIDEO, "fullscreen", "FULL SCREEN", &options.fullscreen, 0, 1, 0, off_on, 0, "F11 AND ALT + ENTER TOO", "WINDOW" },
    { VIDEO, "window_shape", "WINDOW SHAPE", &options.wide, 0, 1, 0, shapes, 0, "4:3: ONLY THE GAME. 16:9: WITH INFORMATION AT THE SIDES" },
    { VIDEO, "side_art", "SIDE PANELS", &options.art, 0, 2, 0, arts, 0, "PNG: OVERLAYS/KOFXI.PNG OR THE FIRST ONE IN THAT FOLDER" },
    { VIDEO, "player_labels", 0, &options.labels, 0, 1, 1, off_on, 0, "AT THE SIDES, WITH THE 16:9 SHAPE" },
    { VIDEO, "team_names", 0, &options.teams, 0, 1, 1, off_on, 0, "AT THE SIDES. GREEN: THE LEADER. >: WHO IS FIGHTING" },
    { VIDEO, "window_width", 0, &options.window_w, 0, 16384, 0, 0, 0, 0 },
    { VIDEO, "window_lines", 0, &options.window_h, 0, 16384, 0, 0, 0, 0 },
    { VIDEO, "window_maximized", 0, &options.maximized, 0, 1, 0, off_on, 0, 0 },
    { VIDEO, "resolution", "RESOLUTION", &options.resolution, 0, 6, 0, resolutions, 0, "WHAT THE CARD DRAWS AT. AUTO: AS THE WINDOW ASKS", "PICTURE" },
    { VIDEO, "filter", "FILTER", &options.filter, 0, 5, 2, filters, 0, "OFF: NO SMOOTHING AT ALL. PIXEL: ONLY THE GAME'S OWN" },
    { VIDEO, "characters", "CHARACTERS", &options.sprites, 0, 1, 0, looks, 0, "SMOOTH: AS THE ARCADE AND THE CONSOLE CAME. PIXEL: SHARP, DOT BY DOT" },
    { VIDEO, "renderer", "RENDERER", &options.renderer, 0, 4, 0, renderers, 0, 0 },
    { VIDEO, "graphics_card", 0, &options.card, 0, 2, 0, cards, 0, "FOR LAPTOPS WITH TWO. WITH OPENGL, WINDOWS DECIDES" },
    { VIDEO, "present", "V-SYNC", &options.present, 0, 2, 0, presents, 0, "LESS LAG: SHOWS EACH PICTURE SOONER. OFF: SOONEST, BUT IT MAY TEAR" },
    { VIDEO, "show_fps", "SHOW FPS", &options.show_fps, 0, 1, 1, off_on, 0, "IN THE TITLE OR, IN FULL SCREEN, ON THE PICTURE. ONLINE, THE PING TOO" },
    { SOUND, "music_volume", "MUSIC VOLUME", &options.music, 0, 10, 10, 0, 0, "ONLY THE MUSIC. FROM 0 TO 10", "SOUND" },
    { SOUND, "effects_volume", "EFFECTS VOLUME", &options.effects, 0, 10, 10, 0, 0, "HITS, VOICES AND THE ANNOUNCER. FROM 0 TO 10" },
    { SOUND, "reverb", 0, &options.reverb, 0, 1, 1, off_on, 0, "THE ARCADE BOARD'S OWN, IN SOME SHOUTS AND BIG HITS" },
    { UPDATES, "new_versions", "NEW VERSIONS", &options.updates, 0, 2, 1, updates, 0, "ASK ME: AS THE GAME OPENS. AUTOMATIC: BY ITSELF, FOR THE NEXT TIME" },
    { UPDATES, "skipped_version", 0, &options.skipped, 0, 999999, 0, 0, 0, 0 },
    KEYS(0, KEYS1, 0x26, 0x28, 0x25, 0x27, 'A', 'Z', 'S', 'X', 'D', '1', '5', 'F', 'V', 'C'),
    KEYS(1, KEYS2, 0, 0, 0, 0, 0, 0, 0, 0, 0, '2', '6', 0, 0, 0),
    PADS_(0, PAD1),
    PADS_(1, PAD2),
};
const int options_count = sizeof option_table / sizeof option_table[0];
#define COUNT options_count

/* the dummy, life and gauges are of the console's PRACTICE, that has pages for them (practice.c) and keeps them: they are not in this menu nor in its part of the file */
static int of_practice(const OPTION *o) { return o->page == DUMMY || o->page == PRACTICE; }

/* of the options of GAME, those that are of both versions: in a section of their own, that each one reads and writes */
#define SHARED "both_games"
static int shared(const OPTION *o)
{
    return o->value == &options.language || o->value == &options.how_to_play || o->value == &options.hidden || o->value == &options.bosses
           || o->value == &options.same || o->value == &options.select_time;
}

const BUTTON buttons[] = {
    { PAD_A, "A" }, { PAD_B, "B" }, { PAD_X, "X" }, { PAD_Y, "Y" }, { PAD_LB, "LB" }, { PAD_RB, "RB" }, { PAD_LT, "LT" },
    { PAD_RT, "RT" }, { PAD_L3, "L3" }, { PAD_R3, "R3" }, { PAD_START, "START" }, { PAD_BACK, "BACK" }
};
const int buttons_count = sizeof buttons / sizeof buttons[0];

void options_say(const OPTION *o, char *s, int size)
{
    int i, v = *o->value;

    snprintf(s, size, "NONE");
    if (o->kind == 'K') {
        if (v) window_key_name(v, s, size);
    } else if (o->kind == 'P') {
        for (i = 0; i < buttons_count; i++) if (buttons[i].bit == v) snprintf(s, size, "%s", buttons[i].name);
    } else if (o->names) {
        snprintf(s, size, "%s", o->names[v - o->min]);
    } else {
        snprintf(s, size, "%d", v);
    }
}

static int read_value(const OPTION *o, const char *s)
{
    char name[32];
    int i;

    if (o->kind && !strcasecmp(s, "NONE")) return *o->value = 0, 1;
    if (o->kind == 'K') {
        for (i = 1; i < 256; i++) {
            window_key_name(i, name, sizeof name);
            if (!strcasecmp(s, name)) return *o->value = i, 1;
        }
    } else if (o->kind == 'P') {
        for (i = 0; i < buttons_count; i++) if (!strcasecmp(s, buttons[i].name)) return *o->value = buttons[i].bit, 1;
    } else {
        static const char *const before[][2] = { { "AFTER FIRST HIT", "1HIT-GUARD" }, { "ALL RANDOM", "RANDOM" }, { "RECOVERS", "RECOVERY" }, { "RECOVERS FOR 1P", "RECOVERY 1P" },
            { "RECOVERS FOR 2P", "RECOVERY 2P" }, { "ALWAYS FULL", "FULL" }, { "FULL FOR 1P", "FULL 1P" }, { "FULL FOR 2P", "FULL 2P" } };     /* as 0.2.0 wrote them */
        for (i = 0; o->names && o->names[i]; i++) if (!strcasecmp(s, o->names[i])) return *o->value = i + o->min, 1;
        for (i = 0; i < 8 && strcasecmp(s, before[i][0]); i++) {}
        if (i < 8 && o->names) { s = before[i][1]; for (i = 0; o->names[i]; i++) if (!strcasecmp(s, o->names[i])) return *o->value = i + o->min, 1; }
        if (*s < '0' || *s > '9') return 0;
        i = atoi(s);
        if (i >= o->min && i <= o->max) return *o->value = i, 1;
    }
    return 0;
}

int options_read(int *value, const char *s)
{
    int i;

    for (i = 0; i < COUNT; i++) if (option_table[i].value == value) return read_value(&option_table[i], s);
    return 0;
}

static struct { int *value, was, is; } once[8];
static int once_n;
void options_once(int *value, int v)
{
    if (once_n < 8) once[once_n].value = value, once[once_n].was = *value, once[once_n++].is = v;
    *value = v;
}

void options_load(void)
{
    char line[1200], *s, *v, *e;
    int page = -1, i, skip = 0, both = 0, old[2] = { 0, 0 };       /* skip: it is the arcade version's; both: of the two, and it goes before what is in another section */
    char said[COUNT];
    FILE *f;

    memset(said, 0, sizeof said);
    for (i = 0; i < COUNT; i++) *option_table[i].value = option_table[i].def;
    strcpy(options.data, DATA), options.disc[0] = 0;
    if (!(f = fopen(FILE_NAME, "r"))) return;
    while (fgets(line, sizeof line, f)) {
        for (s = line; *s == ' ' || *s == '\t'; s++) {}
        for (e = s + strlen(s); e > s && strchr(" \t\r\n", e[-1]); ) *--e = 0;
        if (*s == '[') {
            if ((e = strchr(s, ']'))) *e = 0;
            for (page = PAGES - 1; page >= 0 && strcasecmp(s + 1, sections[page]); page--) {}
            skip = !strncasecmp(s + 1, "atomiswave_", 11);
            both = !strcasecmp(s + 1, SHARED);
        } else if (!skip && *s && *s != ';' && *s != '#' && (v = strchr(s, '='))) {
            for (e = v; e > s && strchr(" \t", e[-1]); e--) {}
            *e = 0;
            for (v++; *v == ' ' || *v == '\t'; v++) {}
            if (!strcasecmp(s, "data")) { if (*v) snprintf(options.data, sizeof options.data, "%s", v); }
            else if (!strcasecmp(s, "disc")) snprintf(options.disc, sizeof options.disc, "%s", v);
            else if (!strncasecmp(s, "button_type_", 12) && (s[12] == '1' || s[12] == '2')) old[s[12] - '1'] = !strcasecmp(v, "TYPE B");
            else if (!strcasecmp(s, "gpu")) options_read(&options.card, v);         /* as it was called before */
            /* but for the controls a name is of only one option: it may be under another title, or none */
            else for (i = 0; i < COUNT; i++)
                if (!of_practice(&option_table[i]) && (option_table[i].page == page || (page < KEYS1 && option_table[i].page < KEYS1)) && !strcasecmp(s, option_table[i].name) && (both || !said[i])) said[i] = both, read_value(&option_table[i], v);
        }
    }
    fclose(f);
    for (i = 0; i < 2; i++) if (old[i]) {       /* one test version kept TYPE B as B and C changed for one another, in the menus too */
        int key = options.key[i][DO_B], pad = options.pad[i][DO_B];
        options.key[i][DO_B] = options.key[i][DO_C], options.key[i][DO_C] = key;
        options.pad[i][DO_B] = options.pad[i][DO_C], options.pad[i][DO_C] = pad;
        options.layout[i] = 1;
    }
    for (i = 0; i < once_n; i++) once[i].was = *once[i].value, *once[i].value = once[i].is;      /* the command line's, again */
    options.speed = options.swap = 0;       /* these are not kept */
}

void options_save(void)
{
    char s[32];
    int i, k, n;
    const char *now = "";
    FILE *f = fopen(FILE_NAME ".new", "w");

    if (!f) return;
    practice_away(1);
    if (strcmp(options.data, DATA)) fprintf(f, "[ps2_files]\ndata = %s\n", options.data);
    for (n = 0; n < 2; n++) for (i = 0; i < COUNT; i++) {
        const OPTION *o = &option_table[i];
        const char *section = shared(o) ? SHARED : sections[o->page];
        int v = *o->value;
        if (shared(o) == n || of_practice(o)) continue;         /* those of both first */
        for (k = 0; k < once_n; k++) if (once[k].value == o->value && once[k].is == v) *o->value = once[k].was;      /* the command line's */
        if (strcmp(section, now)) fprintf(f, "\n[%s]\n", now = section);
        options_say(o, s, sizeof s);
        *o->value = v;
        fprintf(f, "%s = %s\n", o->name, s);
    }
    practice_away(0);
    fclose(f);
    ini_save(FILE_NAME ".new");
}
