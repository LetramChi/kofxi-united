/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* settings.c - see settings.h. The menu (menu.c) shows them. It is compiled once for each version: a new option is a line in the table, and it is in both */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include "options.h"
#include "shots.h"
#include "window.h"
#include "desk.h"

OPTIONS options;

#ifdef OF_ARCADE
#ifdef KOFXI_UNITED
#define OWN "atomiswave_"                   /* kofxi.ini is of both versions: what is not common has a name before */
#define OTHERS_ONES "ps2_"
#else
#define OWN ""
#define OTHERS_ONES "ps2_"
#endif
#else
#define OWN "ps2_"
#define OTHERS_ONES "atomiswave_"
#endif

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
static const char *const opposites[] = { "NEUTRAL", "UP WINS", "LAST ONE WINS", 0 };
static const char *const layouts[] = { "TYPE A", "TYPE B", "CUSTOM", 0 };
static const char *const zones[] = { "20%", "30%", "40%", "50%", "60%", 0 };
static const char *const speeds_of_all[] = { "100%", "75%", "50%", "25%", 0 };
static const char *const recovers[] = { "NORMAL", "RECOVERS", "RECOVERS FOR 1P", "RECOVERS FOR 2P", 0 };
static const char *const gauges[] = { "NORMAL", "RECOVERS", "RECOVERS FOR 1P", "RECOVERS FOR 2P", "ALWAYS FULL", "FULL FOR 1P", "FULL FOR 2P", 0 };
static const char *const dummies[] = { "OFF", "STANDS", "CROUCHES", "JUMPS", "JUMPS FORWARD", "JUMPS BACK", 0 };
static const char *const dummy_guards[] = { "OFF", "GUARD", "ALL GUARD", "RANDOM", "1HIT-GUARD", "2HIT-GUARD", "3HIT-GUARD", "CRASH", 0 };
static const char *const paces[] = { "FAST", "NORMAL", 0 };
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
static const char *const shapes[] = { "4:3", "16:9", 0 };
static const char *const arts[] = { "BUILT-IN", "PNG", "NONE", 0 };
static const char *const musics[] = { "ARCADE", "ARRANGED", 0 };
static const char *const where[] = { "OFF", "AT THE SIDES", "ALWAYS", 0 };
static const char *const resolutions[] = { "AUTO", "640 X 480", "1280 X 960", "1920 X 1440", "2560 X 1920", "3200 X 2400", "3840 X 2880", 0 };
#ifndef ARCADE_ALONE
static const char *const updates[] = { "OFF", "ASK ME", "AUTOMATIC", 0 };
#endif
#ifndef ARCADE_ALONE
static const char *const confirms[] = { "CIRCLE", "CROSS", 0 };
#endif
#ifdef OF_ARCADE
static const char *const speeds[] = { "SLOW", "SLIGHTLY SLOW", "NORMAL", "SLIGHTLY FAST", "FAST", 0 };
static const char *const limits[] = { "NO LIMIT", "10 WINS", "20 WINS", "30 WINS", 0 };
static const char *const sets[] = { "CASUAL", "FT3", "FT5", "FT10", 0 };
static const char *const times[] = { "10 SECONDS", "20 SECONDS", "30 SECONDS", 0 };
static const char *const heights[] = { "480", "720", "960", "1080", "1440", 0 };
static const char *const stages[] = { "AS THE GAME", "CAMBODIA", "JAPAN", "AMERICA", "RUSSIA", "SOUTH", "ITALY", "SPAIN", "BOSS 1", "BOSS 2", 0 };
#else
static const char *const icons[] = { "AUTO", "PLAYSTATION", "XBOX", 0 };
static const char *const powers[] = { "NORMAL", "RECOVERY", "RECOVERY 1P", "RECOVERY 2P", "FULL", "FULL 1P", "FULL 2P", "EMPTY", "1 STOCK", "2 STOCKS", 0 };
static const char *const skills[] = { "NORMAL", "RECOVERY", "RECOVERY 1P", "RECOVERY 2P", "FULL", "FULL 1P", "FULL 2P", "EMPTY", "1 STOCK", 0 };
static const char *const rests[] = { "NONE", "HALF A SECOND", "1 SECOND", "2 SECONDS", "3 SECONDS", "RANDOM", 0 };
static const char *const recoveries[] = { "NORMAL", "FAST", "INSTANT", 0 };
static const char *const wakes[] = { "OFF", "SLOT 1", "SLOT 2", "SLOT 3", "SLOT 4", "SLOT 5", "SLOT 6", "SLOT 7", "SLOT 8", "RANDOM", 0 };
static const char *const guards[] = { "OFF", "SLOT 1", "SLOT 2", "SLOT 3", "SLOT 4", "SLOT 5", "SLOT 6", "SLOT 7", "SLOT 8", "RANDOM", "F-GC", "B-GC", 0 };
static const char *const hits[] = { "OFF", "SLOT 1", "SLOT 2", "SLOT 3", "SLOT 4", "SLOT 5", "SLOT 6", "SLOT 7", "SLOT 8", "RANDOM", "S-SHIFT", 0 };
static const char *const chances[] = { "0 %", "10 %", "20 %", "30 %", "40 %", "50 %", "60 %", "70 %", "80 %", "90 %", "100 %", 0 };
static const char *const stages[] = { "AS THE GAME", "CAMBODIA", "JAPAN", "AMERICA", "RUSSIA", "SOUTH", "ITALY", "SPAIN", "BOSS 1", "BOSS 2",
    "ROCKET, DAY", "ROCKET, NIGHT", "CITY, DAY", "CITY, NIGHT", "PARK, DAY", "PARK, SUNSET", "CONCERT", "ARENA", 0 };
#endif

static const char *const sections[PAGES] = { "training", "dummy", "practice", OWN "game", OWN "board", OWN "replays", "controls", "video", "sound", "updates", OWN "system",
                                             "player1_keys", "player2_keys", "player1_gamepad", "player2_gamepad", "player1_buttons", "player2_buttons" };

#define KEY(p, page, name, label, d, def) { page, name, label, &options.key[p][d], 0, 255, def, 0, 'K', 0 }
#define KEYS(p, page, u, dn, l, r, a, b, c, d, e, s, sel, l1, l2, r2) \
    KEY(p, page, "up", "UP", DO_UP, u), KEY(p, page, "down", "DOWN", DO_DOWN, dn), KEY(p, page, "left", "LEFT", DO_LEFT, l), KEY(p, page, "right", "RIGHT", DO_RIGHT, r), \
    KEY(p, page, "light_punch", EACH("A: LIGHT PUNCH", "A"), DO_A, a), KEY(p, page, "light_kick", EACH("B: LIGHT KICK", "B"), DO_B, b), KEY(p, page, "strong_punch", EACH("C: STRONG PUNCH", "C"), DO_C, c), KEY(p, page, "strong_kick", EACH("D: STRONG KICK", "D"), DO_D, d), \
    KEY(p, page, "special_attack", EACH("E: SPECIAL ATTACK", "E"), DO_E, e), KEY(p, page, "start", "START", DO_START, s), KEY(p, page, "select", EACH("COIN", "SELECT"), DO_SELECT, sel), \
    KEY(p, page, "l1", "L1", DO_L1, l1), KEY(p, page, "l2", "L2", DO_L2, l2), KEY(p, page, "r2", "R2", DO_R2, r2)

#define BUTTON_(p, page, name, label, d, def) { page, name, label, &options.pad[p][d], 0, 0, def, 0, 'P', 0 }
#define PADS_(p, page) \
    { page, "device", p ? "2P GAMEPAD" : "1P GAMEPAD", &options.device[p], 0, 4, p + 1, devices, 0, "WHICH GAMEPAD THIS PLAYER USES" }, \
    BUTTON_(p, page, "light_punch", EACH("A: LIGHT PUNCH", "A"), DO_A, PAD_X), BUTTON_(p, page, "light_kick", EACH("B: LIGHT KICK", "B"), DO_B, PAD_A), BUTTON_(p, page, "strong_punch", EACH("C: STRONG PUNCH", "C"), DO_C, PAD_Y), \
    BUTTON_(p, page, "strong_kick", EACH("D: STRONG KICK", "D"), DO_D, PAD_B), BUTTON_(p, page, "special_attack", EACH("E: SPECIAL ATTACK", "E"), DO_E, PAD_RB), BUTTON_(p, page, "start", "START", DO_START, PAD_START), \
    BUTTON_(p, page, "select", EACH("COIN", "SELECT"), DO_SELECT, PAD_BACK), BUTTON_(p, page, "l1", "L1", DO_L1, PAD_LB), BUTTON_(p, page, "l2", "L2", DO_L2, PAD_LT), BUTTON_(p, page, "r2", "R2", DO_R2, PAD_RT), \
    { page, "training_point", "TRAINING POINT", &options.pad[p][DO_POINT], 0, 0, PAD_L3, 0, 'P', EACH("WITH FRAME METER OR HITBOXES ON. HOLD: KEEP. TOUCH: GO BACK", "IN PRACTICE, OR WITH HITBOXES ON. HOLD: KEEP. TOUCH: GO BACK"), p ? "TRAINING BUTTONS OF 2P" : "TRAINING BUTTONS OF 1P" }, \
    { page, "dummy_recording", "DUMMY RECORDING", &options.pad[p][DO_TAPE], 0, 0, PAD_R3, 0, 'P', "IN PRACTICE. HOLD: RECORD. TOUCH: PLAY, OR END" }, \
    { page, "start_positions", "START POSITIONS", &options.pad[p][DO_PLACE], 0, 0, 0, 0, 'P', "OR THE BACKSPACE KEY. HOLDING LEFT OR RIGHT: THAT CORNER" }

/* what each button does in the fight: shots.h */
static const char *const does[] = { "NOTHING", "A", "B", "C", "D", "TAUNT", "E", "A + B", "A + C", "B + D", "C + D + E", "C + E", "COMMAND PLAY", 0 };
#define DOES(p, page) \
    { page, "square", 0, &options.does[p][0], 0, 12, DOES_A, does, 0, 0 }, { page, "cross", 0, &options.does[p][1], 0, 12, DOES_B, does, 0, 0 }, \
    { page, "triangle", 0, &options.does[p][2], 0, 12, DOES_C, does, 0, 0 }, { page, "circle", 0, &options.does[p][3], 0, 12, DOES_D, does, 0, 0 }, \
    { page, "r1", 0, &options.does[p][4], 0, 12, DOES_E, does, 0, 0 }, { page, "l1", 0, &options.does[p][5], 0, 12, DOES_TAUNT, does, 0, 0 }, \
    { page, "r2", 0, &options.does[p][6], 0, 12, DOES_AB, does, 0, 0 }, { page, "l2", 0, &options.does[p][7], 0, 12, DOES_REPEATS, does, 0, 0 }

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
#ifndef OF_ARCADE
    { DUMMY, "dummy_stun_recovery", "STUN RECOVERY", &options.stun_recovery, 0, 2, 0, recoveries, 0, "NORMAL: 5 SECONDS. FAST: AS WHO PRESSES 15 TIMES A SECOND" },
#endif
    { DUMMY, "dummy_counter", "COUNTER HIT", &options.dummy_counter, 0, 1, 0, off_on, 0, "THE FIRST HIT OF EACH COMBO ENTERS AS A COUNTER!" },
    { DUMMY, "dummy_recording", "SLOT", &options.tape, 1, 8, 1, 0, 0, "F6: YOU MOVE THE DUMMY AND IT LEARNS. F6 AGAIN: END", "RECORDING" },
    { DUMMY, "recording_begins", 0, &options.record_delay, 0, 3, 0, delays, 0, "AFTER F6: WITH WHAT YOU PRESS FIRST, OR AFTER A COUNT" },
    { DUMMY, "dummy_playback", "PLAYBACK", &options.plays, 0, 2, 0, playbacks, 0, "F9 PLAYS THE SLOT. RANDOM: ANY OF THEM EACH TIME" },
#ifndef OF_ARCADE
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
#endif
    { TRAINING, "swap_controls", "SWAP CONTROLS", &options.swap, 0, 1, 0, off_on, 0, "1P'S CONTROLS MOVE 2P, AND 2P'S MOVE 1P. NOT SAVED", "WHO PLAYS" },
    { PRACTICE, "life", "LIFE", &options.life, 0, 3, 0, recovers, 0, "RECOVERS: HITS TAKE IT, NOBODY IS BEATEN, AND IT COMES BACK" },
    { PRACTICE, "life_of_1p", "LIFE OF 1P", &options.life_of[0], 0, 4, 0, amounts, 0, "OF THE WHOLE TEAM, FROM NOW AND IN EACH FIGHT" },
    { PRACTICE, "life_of_2p", "LIFE OF 2P", &options.life_of[1], 0, 4, 0, amounts, 0, "OF THE WHOLE TEAM, FROM NOW AND IN EACH FIGHT" },
#ifdef OF_ARCADE
    { PRACTICE, "power", "POWER", &options.power, 0, 6, 0, gauges, 0, "OF THE SUPERS. RECOVERS: SPENT, AND BACK AFTER THE COMBO" },
#else
    { PRACTICE, "power", "POWER", &options.power, 0, 9, 0, powers, 0, "OF THE SUPERS. RECOVERS: SPENT, AND BACK AFTER THE COMBO" },
#endif
#ifdef OF_ARCADE
    { PRACTICE, "skill", "SKILL", &options.skill, 0, 6, 0, gauges, 0, "FOR QUICK AND SAVING SHIFTS. RECOVERS: AS THE POWER" },
#else
    { PRACTICE, "skill", "SKILL", &options.skill, 0, 8, 0, skills, 0, "FOR QUICK AND SAVING SHIFTS. RECOVERS: AS THE POWER" },
#endif
    { PRACTICE, "guard_gauge", "GUARD GAUGE", &options.guard_gauge, 0, 6, 0, gauges, 0, "WHEN IT IS EMPTY THE GUARD IS CRUSHED" },
    { PRACTICE, "leader_desperation", "LEADER DESPERATION", &options.all_lead, 0, 3, 0, leads, 0, "WHO MAY DO IT. ITS COST IN POWER IS THE SAME" },
    { PRACTICE, "stun", "STUN", &options.no_stun, 0, 3, 0, stuns, 0, "OFF: NEVER STUNNED, HOWEVER LONG THE COMBO" },
    { PRACTICE, "time_stop", "TIME STOP", &options.time_stop, 0, 1, 0, off_on, 0, "THE FIGHT'S CLOCK STANDS STILL" },
    { GAME, "language", "LANGUAGE", &options.language, 0, 2, 1, languages, 0, EACH("OF THE TEXTS. IT CHANGES WITH RESTART GAME", "WHAT THEY SAY WHEN THEY WIN, AND THE STORY. AFTER THE FIGHT") },
    { GAME, "how_to_play", "HOW TO PLAY", &options.how_to_play, 0, 1, 1, off_on, 0, EACH("THE EXPLANATION BEFORE THE FIRST FIGHT", "THE ARCADE'S DEMONSTRATION, BEFORE THE CHARACTER SELECT") },
#ifndef OF_ARCADE
    { GAME, "story_scenes", "STORY SCENES", &options.scenes, 0, 1, 1, off_on, 0, "IN ARCADE PLAY. THE GALLERY HAS THEM ALWAYS" },
#endif
    { GAME, "loading_screens", "LOADING SCREENS", &options.loads, 0, 1, 0, paces, 0, "THE NEXT STAGE SCREEN. NORMAL: SOME SECONDS, LIGHT PUNCH OR START TO GO ON" },
    { GAME, "hidden_characters", "HIDDEN CHARACTERS", &options.hidden, 0, 1, 1, release, 0, EACH("ADELHEID, GAI, SILBER, JAZU AND HAYATE", "ALL BUT SHION AND MAGAKI. YOUR SAVE KEEPS WHAT YOU EARN"), "CHARACTERS" },
    { GAME, "boss_characters", "BOSS CHARACTERS", &options.bosses, 0, 1, 1, locks, 0, "SHION AND MAGAKI" },
#ifdef OF_ARCADE
    { GAME, "ps2_characters", "PS2 CHARACTERS", &options.ps2, 0, 1, 1, off_on, 0, "MAI, ROBERT, MR. BIG... WHEN THE GAME STARTS AGAIN" },
#endif
    { GAME, "same_characters", "SAME CHARACTERS", &options.same, 0, 1, 0, off_on, 0, "A TEAM MAY REPEAT A CHARACTER" },
#ifndef OF_ARCADE
    { GAME, "unlock_gallery", "GALLERY", &options.gallery, 0, 1, 1, off_on, 0, "ALL ITS PICTURES. YOUR SAVE STAYS AS IT IS", "UNLOCKED" },
    { GAME, "unlock_challenges", "CHALLENGES CLEARED", &options.challenges, 0, 1, 1, off_on, 0, "ALL SHOWN AS CLEARED. YOUR SAVE STAYS AS IT IS" },
#endif
#ifdef OF_ARCADE
    { GAME, "stage", "STAGE", &options.stage, 0, 9, 0, stages, 0, "OF EVERY FIGHT, FROM THE NEXT ONE", "MATCH" },
#else
    { GAME, "stage", "STAGE", &options.stage, 0, 17, 0, stages, 0, "FROM THE NEXT FIGHT ON. PRACTICE HAS ITS OWN, AND CHALLENGES", "MATCH" },
#endif
    { GAME, "select_time", "SELECT TIME", &options.select_time, 0, 1, 0, limitless, 0, "TO CHOOSE CHARACTERS, LEADER AND ORDER" },
#ifdef OF_ARCADE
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
#endif
    { CONTROLS, "layout_of_1p", 0, &options.layout[0], 0, 2, 2, layouts, 0, 0 },
    { CONTROLS, "layout_of_2p", 0, &options.layout[1], 0, 2, 2, layouts, 0, 0 },
    { CONTROLS, "opposite_directions", "OPPOSITE DIRECTIONS", &options.socd, 0, 2, 0, opposites, 0, "BOTH HELD AT ONCE. UP WINS: UP + DOWN IS UP; LEFT + RIGHT, NEITHER", "BOTH PLAYERS" },
    { CONTROLS, "stick_dead_zone", "STICK DEAD ZONE", &options.dead_zone, 0, 4, 3, zones, 0, "HOW FAR AN ANALOG STICK HAS TO GO TO COUNT AS A DIRECTION" },
    { CONTROLS, "gamepads", 0, &options.only_xinput, 0, 1, 0, readers, 0, "XINPUT ONLY: IF DS4WINDOWS OR STEAM SHOW ONE TWICE" },
    { CONTROLS, "gamepad_button", "MENU BUTTON", &options.menu_button, 0, 2, BY_GUIDE, openers, 0, "OF THE GAMEPAD, TO OPEN THIS MENU. F1 ALWAYS DOES" },
#ifndef ARCADE_ALONE
    { CONTROLS, "confirm_button", "CONFIRM BUTTON", &options.confirm, 0, 1, 1, confirms, 0, EACH("OF THIS MENU AND THE PS2 VERSION'S. THE ARCADE'S GAME HAS ITS OWN", "IN MENUS AND THE PAUSE. CHOOSING THE TEAM AND FIGHTS STAY AS THEY ARE"), "IN THE MENUS" },
#endif
#ifndef OF_ARCADE
    { CONTROLS, "button_icons", "BUTTON ICONS", &options.icons, 0, 2, 0, icons, 0, "ONLY HOW THEY ARE DRAWN. AUTO: AS THE GAMEPAD IN USE" },
#endif
    { VIDEO, "fullscreen", "FULL SCREEN", &options.fullscreen, 0, 1, 0, off_on, 0, "F11 AND ALT + ENTER TOO", "WINDOW" },
    { VIDEO, "window_shape", "WINDOW SHAPE", &options.wide, 0, 1, 0, shapes, 0, "4:3: ONLY THE GAME. 16:9: WITH INFORMATION AT THE SIDES" },
    { VIDEO, "side_art", "SIDE PANELS", &options.art, 0, 2, 0, arts, 0, "PNG: OVERLAYS/KOFXI.PNG OR THE FIRST ONE IN THAT FOLDER" },
#ifdef OF_ARCADE
    { VIDEO, "window_height", 0, &options.scale, 0, 4, 2, heights, 0, "OUT OF THE FULL SCREEN. THE MOUSE CHANGES IT TOO" },
#endif
    { VIDEO, "player_labels", 0, &options.labels, 0, 1, 1, off_on, 0, "AT THE SIDES, WITH THE 16:9 SHAPE" },
    { VIDEO, "team_names", 0, &options.teams, 0, 1, 1, off_on, 0, "AT THE SIDES. GREEN: THE LEADER. >: WHO IS FIGHTING" },
    { VIDEO, "window_width", 0, &options.window_w, 0, 16384, 0, 0, 0, 0 },
    { VIDEO, "window_lines", 0, &options.window_h, 0, 16384, 0, 0, 0, 0 },
    { VIDEO, "window_maximized", 0, &options.maximized, 0, 1, 0, off_on, 0, 0 },
    { VIDEO, "resolution", "RESOLUTION", &options.resolution, 0, 6, 0, resolutions, 0, "WHAT THE CARD DRAWS AT. AUTO: AS THE WINDOW ASKS", "PICTURE" },
    { VIDEO, "auto_resolution", 0, &options.auto_most, 0, 3, 0, 0, 0, "WHAT AUTO HAS FOUND OUT. 0: NOTHING YET" },
    { VIDEO, "filter", "FILTER", &options.filter, 0, 5, 2, filters, 0, EACH("OFF: NO SMOOTHING AT ALL. PIXEL: ONLY THE ARCADE'S OWN", "OFF: NO SMOOTHING AT ALL. PIXEL: ONLY THE GAME'S OWN") },
    { VIDEO, "characters", "CHARACTERS", &options.sprites, 0, 1, 0, looks, 0, "SMOOTH: AS THE ARCADE AND THE CONSOLE CAME. PIXEL: SHARP, DOT BY DOT" },
    { VIDEO, "renderer", "RENDERER", &options.renderer, 0, 4, 0, renderers, 0, 0 },
    { VIDEO, "graphics_card", 0, &options.card, 0, 2, 0, cards, 0, "FOR LAPTOPS WITH TWO. WITH OPENGL, WINDOWS DECIDES" },
    { VIDEO, "present", "V-SYNC", &options.present, 0, 2, 0, presents, 0, "LESS LAG: SHOWS EACH PICTURE SOONER. OFF: SOONEST, BUT IT MAY TEAR" },
    { VIDEO, "show_fps", "SHOW FPS", &options.show_fps, 0, 1, 1, off_on, 0, "IN THE TITLE OR, IN FULL SCREEN, ON THE PICTURE. ONLINE, THE PING TOO" },
    { SOUND, "music_volume", "MUSIC VOLUME", &options.music, 0, 10, 10, 0, 0, "ONLY THE MUSIC. FROM 0 TO 10", "SOUND" },
    { SOUND, "effects_volume", "EFFECTS VOLUME", &options.effects, 0, 10, 10, 0, 0, "HITS, VOICES AND THE ANNOUNCER. FROM 0 TO 10" },
    { SOUND, "music_version", "MUSIC", &options.music_version, 0, 1, 0, musics, 0, EACH("THE ARCADE'S TUNES, OR THE ARRANGED ONES", "ARRANGED: THE PS2 VERSION'S, WITH ITS FILES") },
    { SOUND, "reverb", 0, &options.reverb, 0, 1, 1, off_on, 0, EACH("THE BOARD'S OWN, IN SOME SHOUTS AND BIG HITS", "THE ARCADE BOARD'S OWN, IN SOME SHOUTS AND BIG HITS") },
#ifndef ARCADE_ALONE
    { UPDATES, "new_versions", "NEW VERSIONS", &options.updates, 0, 2, 1, updates, 0, "ASK ME: AS THE GAME OPENS. AUTOMATIC: BY ITSELF, FOR THE NEXT TIME" },
#endif
#ifdef OF_ARCADE
    { SYSTEM, "console", 0, &options.console, 0, 1, 0, off_on, 0, "THE PORT'S MESSAGES. WITHOUT IT THEY GO TO KOFXI.LOG" },
#endif
#ifndef OF_ARCADE
    { UPDATES, "skipped_version", 0, &options.skipped, 0, 999999, 0, 0, 0, 0 },
#endif
    KEYS(0, KEYS1, 0x26, 0x28, 0x25, 0x27, 'A', 'Z', 'S', 'X', 'D', '1', '5', 'F', 'V', 'C'),
    KEYS(1, KEYS2, 0, 0, 0, 0, 0, 0, 0, 0, 0, '2', '6', 0, 0, 0),
    PADS_(0, PAD1),
    PADS_(1, PAD2),
    DOES(0, BUTTONS1),
    DOES(1, BUTTONS2),
};
const int options_count = sizeof option_table / sizeof option_table[0];
#define COUNT options_count

/* the dummy, life and gauges are of the console's PRACTICE, that has pages for them (practice.c) and keeps them: they are not in this menu nor in its part of the file */
static int of_practice(const OPTION *o) { return o->page == DUMMY || o->page == PRACTICE; }

/* of the options of GAME, those that are of both versions: in a section of their own, that each one reads and writes */
#define SHARED "both_games"
static int shared(const OPTION *o)
{
#ifdef ARCADE_ALONE
    return 0;
#else
    return o->value == &options.language || o->value == &options.how_to_play || o->value == &options.loads || o->value == &options.hidden || o->value == &options.bosses
           || o->value == &options.same || o->value == &options.select_time;
#endif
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

/* values that had another name */
static const struct { int *value; const char *name; int is; } before[] = {
    { &options.hidden, "BY PLAY TIME", 0 }, { &options.music_version, "ORIGINAL", 0 }, { &options.stage, "AS THE ARCADE", 0 }, { &options.present, "VSYNC", 0 }, { &options.present, "MAILBOX", 1 }, { &options.present, "IMMEDIATE", 2 },
#ifdef OF_ARCADE
    { &options.play_time, "LITTLE SLOW", 1 }, { &options.play_time, "LITTLE FAST", 3 },
    { &options.versus_limit, "WITHOUT", 0 }, { &options.versus_limit, "BEAT BY 10", 1 }, { &options.versus_limit, "BEAT BY 20", 2 }, { &options.versus_limit, "BEAT BY 30", 3 },
#endif
};
static const char *const called[][2] = { { "AFTER FIRST HIT", "1HIT-GUARD" }, { "ALL RANDOM", "RANDOM" }, { "RECOVERS", "RECOVERY" }, { "RECOVERS FOR 1P", "RECOVERY 1P" },
    { "RECOVERS FOR 2P", "RECOVERY 2P" }, { "ALWAYS FULL", "FULL" }, { "FULL FOR 1P", "FULL 1P" }, { "FULL FOR 2P", "FULL 2P" } };       /* as 0.2.0 wrote them */

static int named(const OPTION *o, const char *s)
{
    int i;
    for (i = 0; o->names && o->names[i]; i++) if (!strcasecmp(s, o->names[i])) return *o->value = i + o->min, 1;
    return 0;
}
static int read_value(const OPTION *o, const char *s)       /* 0: it is not one of its values */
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
        if (named(o, s)) return 1;
        for (i = 0; i < (int)(sizeof before / sizeof before[0]); i++) if (o->value == before[i].value && !strcasecmp(s, before[i].name)) return *o->value = before[i].is, 1;
        for (i = 0; i < (int)(sizeof called / sizeof called[0]); i++) if (!strcasecmp(s, called[i][0]) && named(o, called[i][1])) return 1;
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
void options_defaults(int page)
{
    int i;
    for (i = 0; i < COUNT; i++) if (page < 0 || option_table[i].page == page) *option_table[i].value = option_table[i].def;
#ifdef WITH_SDL
    if (desk_console() && (page < 0 || page == CONTROLS)) options.menu_button = BY_BOTH;      /* the GUIDE button is Steam's there */
#endif
}

static struct { int *value, was, is; } once[8];
static int once_n;
void options_once(int *value, int v)
{
    if (once_n < 8) once[once_n].value = value, once[once_n].was = *value, once[once_n++].is = v;
    *value = v;
}

/* the five that the arcade version had of its own before 0.4.1, and in which section */
#ifdef ARCADE_ALONE
static const char *const own_ones[2] = { "player1_buttons", "player2_buttons" };
#else
static const char *const own_ones[2] = { "atomiswave_player1_buttons", "atomiswave_player2_buttons" };
#endif
static int own_shot(const char *name, const char *v, SHOTS_OWN *to)            /* 1: it was one of them */
{
    static const char *const shots[5] = { "light_punch", "light_kick", "strong_punch", "strong_kick", "special_attack" };
    int key = !strncasecmp(name, "key_", 4), i, k, was;

    for (i = 0; i < 5 && strcasecmp(name + 4 * key, shots[i]); i++) {}
    if (i == 5) return 0;
    for (k = 0; k < COUNT; k++) if (option_table[k].value == (key ? &options.key[0][DO_A + i] : &options.pad[0][DO_A + i])) {
        was = *option_table[k].value;
        if (read_value(&option_table[k], v)) (key ? to->key : to->pad)[i] = *option_table[k].value;
        *option_table[k].value = was;
    }
    return 1;
}

void options_load(void)
{
    char line[1200], *s, *v, *e;
    int page = -1, i, own = 0, known = 0, skip = 0, both = 0, old[2] = { 0, 0 };   /* skip: it is the other version's; both: of the two, and it goes before what is in another section */
    char said[COUNT];
    SHOTS_OWN ours[2];
    FILE *f;
#ifdef OF_ARCADE
    int coin[2][2] = { { 0 } };
#endif

    options_defaults(-1);
    memset(said, 0, sizeof said), memset(ours, -1, sizeof ours);
    options_ready();
    if (!(f = fopen("kofxi.ini", "r"))) { options_first(-1, ours); return; }
    while (fgets(line, sizeof line, f)) {
        for (s = line; *s == ' ' || *s == '\t'; s++) {}
        for (e = s + strlen(s); e > s && strchr(" \t\r\n", e[-1]); ) *--e = 0;
        if (*s == '[') {
            if ((e = strchr(s, ']'))) *e = 0;
            for (page = PAGES - 1; page >= 0 && strcasecmp(s + 1, sections[page]); page--) {}
            skip = !strncasecmp(s + 1, OTHERS_ONES, strlen(OTHERS_ONES));
            both = !strcasecmp(s + 1, SHARED);
            own = !strcasecmp(s + 1, own_ones[0]) ? 1 : !strcasecmp(s + 1, own_ones[1]) ? 2 : 0;
        } else if (*s && *s != ';' && *s != '#' && (v = strchr(s, '='))) {
            for (e = v; e > s && strchr(" \t", e[-1]); e--) {}
            *e = 0;
            for (v++; *v == ' ' || *v == '\t'; v++) {}
            if (own && own_shot(s, v, &ours[own - 1])) continue;
            if (skip || options_line(s, v)) continue;
#ifdef OF_ARCADE
            if (!strcasecmp(s, "coin")) for (i = 0; i < COUNT; i++) if (option_table[i].page == page && !strcmp(option_table[i].name, "select")) {      /* as it was called before 0.4.1 */
                int was = *option_table[i].value;
                read_value(&option_table[i], v);
                if (*option_table[i].value != option_table[i].def) coin[page == KEYS2 || page == PAD2][page >= PAD1] = *option_table[i].value;
                *option_table[i].value = was;
            }
#endif
            if (!strncasecmp(s, "button_type_", 12) && (s[12] == '1' || s[12] == '2')) old[s[12] - '1'] = !strcasecmp(v, "TYPE B");
            if (!strcasecmp(s, "gpu")) options_read(&options.card, v);          /* as it was called before */
            /* but for the controls a name is of only one option: it may be under another title, or none */
            for (i = 0; i < COUNT; i++) {
                const OPTION *o = &option_table[i];
                if (of_practice(o) || !(o->page == page || (page < KEYS1 && o->page < KEYS1)) || strcasecmp(s, o->name) || (said[i] && !both)) continue;
                said[i] = both, known |= page >= BUTTONS1;
                read_value(o, v);
#ifdef OF_ARCADE
                if (o->value == &options.language) options.language_said = 1;
#endif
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
#ifdef OF_ARCADE
    for (i = 0; i < 2; i++) {
        if (coin[i][0]) options.key[i][DO_COIN] = coin[i][0];
        if (coin[i][1]) options.pad[i][DO_COIN] = coin[i][1];
    }
#endif
    options_first(known, ours);
    for (i = 0; i < once_n; i++) once[i].was = *once[i].value, *once[i].value = once[i].is;      /* the command line's, again */
    options.speed = options.swap = 0;       /* these are not kept */
}

void options_save(void)
{
    static char all[32768];
    char s[32];
    const char *now = "";
    int i, k, n, at;

    if (!options_kept()) return;
#define PUT(...) at += snprintf(all + at, sizeof all - at, __VA_ARGS__), at = at < (int)sizeof all ? at : (int)sizeof all - 1
    at = 0;
    PUT("%s", options_head());
    for (n = 0; n < 2; n++) for (i = 0; i < COUNT; i++) {
        const OPTION *o = &option_table[i];
        const char *section = shared(o) ? SHARED : sections[o->page];
        int v = *o->value;
        if (shared(o) == n || of_practice(o) || (o->page >= BUTTONS1 && !options_shots())) continue;     /* those of both first */
        for (k = 0; k < once_n; k++) if (once[k].value == o->value && once[k].is == v) *o->value = once[k].was;      /* the command line's */
        if (strcmp(section, now)) { now = section; PUT("\n[%s]\n", now); }
        options_say(o, s, sizeof s);
        *o->value = v;
        PUT("%s = %s\n", o->name, s);
    }
#undef PUT
    options_put(all);
}
