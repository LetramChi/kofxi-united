/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* dummy.c - see dummy.h. The same in the two versions: game.h says where each thing of the game is.
 *
 * It is the computer's side; with two people, 2P (1P with SWAP CONTROLS) as long as nobody touches its controls.
 * It only holds the stick, as a person would: the guard, its stun and what goes through it are the game's.
 * SNK had an automatic guard for its test menu (cpu.c, cpu_guard_always and cpu_guard_after_hit, that nothing calls). When to guard
 * after the first hit is as there; how high, it takes from a table of what the other is doing, and here from the
 * attack itself.
 *
 * It also plays what somebody recorded for it: the training player's controls move the dummy meanwhile, and each frame
 * is kept as the fighter sees it, back and forward, so it is the same from the other side. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "game.h"
#include "options.h"
#include "menu.h"
#include "training.h"
#include "dummy.h"
#include "place.h"
#include "later.h"

#define UP    1                         /* the board's bits, as board_pad has them. For a fighter, */
#define DOWN  2
#define BACK  4                         /* LEFT is BACK, away from the other, */
#define FRONT 8                         /* and RIGHT is FRONT */

#define SHORT(p, at) (*(short *)((p) + (at)))
#define WORD(p, at) (*(unsigned long *)((p) + (at)))
#define IS_HIT 1UL                      /* of 1172 */
#define IS_DOWN 0x10UL
#define IS_GUARDING 512UL
#define IS_HELD 0x400UL                 /* by a hit it guarded */

static struct { int hits, times, free, near, move, guards; } now;     /* hits: since it was last free; times: of the combo, those already counted */
static int guarding;                    /* it holds the guard */
static int acts;                        /* what it presses is this file's, and not the game's PRACTICE */
static int person;                      /* frames left for who took the controls */
static unsigned long pressing;          /* what it presses in this frame */
unsigned long dummy_pressed[2];

#define TAPES 8                         /* there were 4 until 0.2.0, and the file is the same with more after them */
#define LONGEST 1200                    /* 20 seconds */
static struct { int n; unsigned short bits[LONGEST]; } tape[TAPES];
static struct { int plays, at, tape, rest; } play;     /* plays: 2 a reversal, once */
static int stun;                        /* what holds it: */
enum { WAKES = REVERSAL_WAKING, GUARDED = REVERSAL_GUARD, WAS_HIT = REVERSAL_HIT };
static int falls;                       /* near the ground: 1 it will not roll, 2 back, 3 to the front */
static int last;                        /* what the computer's port had */
static int mine;                        /* and it was given from here */
static int records, tape_waits;         /* it waits for the first thing that is pressed, */
static int tape_count;                  /* or these frames */
int dummy_held;
static unsigned long luck = 2463534242UL;

static int dice(void)
{
    luck ^= luck << 13; luck &= 0xFFFFFFFFUL;
    luck ^= luck >> 17;
    luck ^= luck << 5; luck &= 0xFFFFFFFFUL;
    return luck >> 9;
}

static int guards(const char *me, const char *other, int near)
{
    int move = SHORT(other, 236), times = combo[!(WORD(me, 220) >> 2 & 3)].times;

    /* since it was hit, until it has been free for a while */
    if (WORD(me, 1172) & IS_HIT) {              /* the first of a combo, and those that the combo adds: two combos with little between them count as one */
        if (now.free || !now.hits) now.hits++, now.times = times;
        else if (times > now.times) now.hits += times - now.times, now.times = times;
        now.free = 0;
    }
    else if (WORD(me, 1172) & IS_GUARDING) now.free = 0;
    else if (++now.free > 15) now.hits = 0;
    if (near && (!now.near || move != now.move)) {      /* once for each attack */
        now.guards = dice() & 1;
    }
    now.near = near;
    now.move = move;
    switch (options.dummy_guard) {
    case GUARD_AS_IT_IS: case GUARD_ALL: case GUARD_CRASH: return 1;
    case GUARD_AFTER: case GUARD_AFTER2: case GUARD_AFTER3: return now.hits > options.dummy_guard - GUARD_AFTER;
    case GUARD_RANDOM: return now.guards;
    }
    return 0;
}

/* what can reach it: 0 anything guards it, 1 only standing, 2 only crouching. Each step of a move says it with its
 * boxes, and some only from the one that hits: so the next step is read too, that begins before there is time to
 * change the guard. SNK's table knows the kind of move of the rest */
static int height(char *me, int side)
{
    static const struct { int at, n; } its[] = SIDE_TASKS;      /* fighters, shots, and more shots */
    const unsigned char *script;
    int i, k, says, is = 0;

    for (i = 0; i < 3; i++) for (k = 0; k < its[i].n; k++) {
        char *task = ((char **)(SIDE_AT(side) + its[i].at))[k], *it = task ? *(char **)(task + 16) : 0;
        if (!it || !throw_in_range(it, me)) continue;
        says = it[928];
        if (!i && !(says & 0xC0) && (script = character_motions(SHORT(it, 234)))) says = script[WORD(it, 616) + 4];
        if (says & 0x80) return 2;
        if (says & 0x40) is = 1;
        else if (!i && !is && g_8C11305E[(unsigned char)it[516]] == 4) is = 2;
    }
    return is;
}

static int holds(int side)
{
    char *me = side_fighter(side), *other = side_fighter(!side);
    int near, low = options.dummy == DUMMY_CROUCHES || (game_practice() && game_crouches());

    guarding = 0;

    if (!me || !other) return 0;
    near = throw_range_any(me, !side) != 0;
    if (guards(me, other, near) && (near || WORD(me, 1172) & IS_GUARDING)) {
        int how = options.dummy_guard == GUARD_AS_IT_IS ? 0 : height(me, !side);
        guarding = 1;
        return how == 2 || (low && how != 1) ? DOWN | BACK : BACK;
    }
    return low ? DOWN : options.dummy == DUMMY_JUMPS ? UP : options.dummy == DUMMY_JUMPS_FRONT ? UP | FRONT : options.dummy == DUMMY_JUMPS_BACK ? UP | BACK : 0;
}

/* which side it is; -1: there is none now */
int dummy_side(void)
{
    int people = training_people();

    if (!(options.dummy || game_practice()) || !game_trains() || g_scene_number != 0x303 || !people) return -1;
    return people == 3 ? !options.swap : people == 1;
}

static int which(void)
{
    int people = training_people();

    if (!(options.dummy || placing || game_practice()) || !game_trains() || g_scene_number != 0x303 || !people) return -1;
    return people == 3 ? !options.swap : people == 1;
}

/* from the screen's left and right to the fighter's back and front, or the other way */
static unsigned long turned(const char *me, unsigned long bits)
{
    if (!(pad_read(pad_of(WORD(me, 220)), 4) & 1)) return bits;
    return (bits & ~12UL) | (bits & BACK) << 1 | (bits & FRONT) >> 1;
}

/* ---- what is recorded ---- */
#define TAPE_FILE "saves/recordings.bin"        /* one for the two versions */
static int stale = 1;                   /* it is read once in each fight: the other version may have changed it */
static volatile int unsaved;                     /* it could not be written: what there is here is newer */

static void load(void)
{
    FILE *f;
    int i;

    if (!stale) return;
    later_wait();
    if (unsaved) return;
    stale = 0;
    if (!(f = fopen(TAPE_FILE, "rb"))) return;
    for (i = 0; i < TAPES; i++)
        if (fread(&tape[i].n, 4, 1, f) != 1 || tape[i].n < 0 || tape[i].n > LONGEST ||
            fread(tape[i].bits, 2, tape[i].n, f) != (size_t)tape[i].n) { tape[i].n = 0; break; }
    fclose(f);
}

static void save(void)
{
    int i, n = 0, at = 0;
    char *b;

    for (i = 0; i < TAPES; i++) n += 4 + 2 * tape[i].n;
    game_folder("saves");
    if ((unsaved = !(b = malloc(n)))) return;
    for (i = 0; i < TAPES; i++) {
        memcpy(b + at, &tape[i].n, 4), at += 4;
        memcpy(b + at, tape[i].bits, 2 * tape[i].n), at += 2 * tape[i].n;
    }
    later_write(TAPE_FILE, b, n, &unsaved);
}

static void say(const char *what, int n)
{
    char s[32];
    snprintf(s, sizeof s, "%s %d", what, n + 1);
    menu_notice(s, 0);
}

static void stop_recording(void)
{
    if (tape_waits) menu_notice("NOTHING RECORDED", 0);         /* what was there stays */
    else { say("RECORDED", records - 1); save(); }
    records = tape_waits = tape_count = 0;
}

/* frames until it plays again: meanwhile it stands, and guards */
static int rest(void) { static const int n[] = { 0, 30, 60, 120, 180 }; return options.play_rest == 5 ? 10 + dice() % 170 : n[options.play_rest]; }

/* any of them, by the chance of each one; -1: there is none. If they do not make 100 and it may, what is left is to do nothing: TAPES */
static int any(int nothing)
{
    int i, all = 0, n;

    for (i = 0; i < TAPES; i++) if (tape[i].n) all += options.chance[i];
    if (!all) return -1;
    n = dice() % (nothing && all < 10 ? 10 : all);
    for (i = 0; i < TAPES; i++) if (tape[i].n && (n -= options.chance[i]) < 0) break;
    return i;
}

static int choose_one(int n)
{
    play.at = play.rest = 0;
    if (n >= 0) play.tape = n;
    return play.plays = n >= 0 && tape[n].n > 0;
}

/* the first one, or the next: 0: there is nothing to play */
static int choose(void) { return choose_one(options.plays == PLAYS_ANY ? any(0) : options.tape - 1); }

int dummy_tape(int slot) { load(); return slot < 1 || slot > TAPES ? 0 : tape[slot - 1].n; }

void dummy_record(void)
{
    if (records) { stop_recording(); return; }
    load();
    if (which() < 0) { menu_notice("RECORDING", "ONLY IN A FIGHT"); return; }
    play.plays = 0;
    records = options.tape;
    tape_waits = 1;
    tape_count = options.record_delay * 60;
}

void dummy_play(void)
{
    if (records) { stop_recording(); return; }
    if (play.plays) { play.plays = 0; menu_notice("PLAYBACK", "STOPPED"); return; }
    load();
    if (which() < 0) menu_notice("PLAYBACK", "ONLY IN A FIGHT");
    else if (!choose()) menu_notice("NOTHING RECORDED", "F6, OR HOLD THE GAMEPAD'S BUTTON");
    else if (options.plays == PLAYS_ANY) menu_notice("PLAYING ANY OF THEM", 0);
    else say("PLAYING", play.tape);
}

/* the gamepad's button: held records, a touch plays or ends either */
void dummy_frame(void)
{
    static int frames;

    if (!options.dummy && !game_practice()) { frames = 0; return; }
    if (dummy_held) {
        if (!frames && records) { stop_recording(); frames = 30; }
        else if (++frames == 30) dummy_record();
    } else {
        if (frames && frames < 30) dummy_play();
        frames = 0;
    }
}

const char *dummy_says(void)
{
    static char s[48];
    int n;

    if (!records) return 0;
    n = tape[records - 1].n;
    if (tape_count) snprintf(s, sizeof s, "RECORDING %d IN %d", records, (tape_count + 59) / 60);
    else if (tape_waits) snprintf(s, sizeof s, "RECORDING %d: MOVE THE DUMMY", records);
    else snprintf(s, sizeof s, "RECORDING %d   %d.%d S   F6: END", records, n / 60, n % 60 / 6);
    return s;
}

/* ---- each frame ---- */
/* the game reads a frame of a port's controls, from the board's bits; what is held */
static int feed(long port, unsigned long b, int before)
{
    static const unsigned long bits[6][2] = { { 0x10, SAYS_A }, { 0x20, SAYS_C }, { 0x40, SAYS_E }, { 0x80, SAYS_B }, { 0x100, SAYS_D }, { 0x8000, 8192 } };
    short *to = PORT_SAYS(port);
    int i, held = b & 15;

    for (i = 0; i < 6; i++) if (b & bits[i][0]) held |= bits[i][1];
    to[1] = before;
    to[2] = held;
    to[3] = held & ~before;
    to[4] = before & ~held;
    pad_to_game(port);
    return held;
}

/* ---- what is said of it ---- */
/* how the reversal went, and how many frames there were to guard between two hits of what was not a combo */
static int since;                       /* frames since the reversal began; 0: none */
static int waits, will;                 /* frames until it begins, and which one it is, + 1 */
static int gap = -1;                    /* free frames since it last guarded a hit; -1: it did not, or it has done something else */
static int hole = -1;                        /* since nothing holds it after a hit; -1: it was not hit */

static void look(const char *me)
{
    unsigned long suffers = WORD(me, 1172);
    int action = SHORT(me, 236);
    char s[40];

    if (since) {
        if (suffers & (IS_HIT | IS_HELD)) { menu_notice("REVERSAL", suffers & IS_HIT ? "IT WAS HIT BEFORE" : "IT HAD TO GUARD"); since = 0; }
        else if (WORD(me, 1168) & 3 || WORD(me, 1164) & 0x03007FE0UL || (action > 7 && (action < 39 || action > 53) && (action < 256 || action > 303))) {
            snprintf(s, sizeof s, "FRAME %d", since);
            menu_notice("REVERSAL", s);
            since = 0;
        } else if (++since > 30 + options.react_delay) { menu_notice("REVERSAL", "NOTHING CAME OUT"); since = 0; }
    }
    if (options.gaps) {
        if (suffers & IS_HELD) {
            if (gap > 0) snprintf(s, sizeof s, gap == 1 ? "%d FRAME" : "%d FRAMES", gap), menu_notice("GAP IN THE GUARD", s);
            gap = 0;
        } else if (suffers & IS_HIT) {
            if (gap > 0) snprintf(s, sizeof s, gap == 1 ? "%d FRAME: IT WAS HIT" : "%d FRAMES: IT WAS HIT", gap), menu_notice("GAP IN THE GUARD", s);
            gap = -1;
        } else if (gap >= 0 && ++gap > 20) gap = -1;    /* it is another attack, and not the same string */
    }
    if (suffers & IS_HIT) hole = suffers & IS_DOWN ? -1 : 0;
    else if (suffers & IS_DOWN || action == 293 || action == 294) hole = -1;
    else if (hole >= 0) {
        if (suffers & IS_HELD) {
            if (options.dummy_guard >= GUARD_AFTER || options.gaps) {
                snprintf(s, sizeof s, hole == 1 ? "%d FRAME TO GUARD" : "%d FRAMES TO GUARD", hole);
                menu_notice("NOT A COMBO", s);
            }
            hole = -1;
        } else if (!(suffers & 0x08000000UL) && ++hole > 40) hole = -1;
    }
}

/* What it does as soon as it can: the recording. The game takes a move when its button is pressed, with the lever's
 * last frames behind it. When the dummy will be free is not known before it is, so the lever's part goes in all at
 * once, and the button in the first frame that takes it. If it jumps first, or the button comes after a second, the
 * recording is not one move: it plays from its beginning. */
#define ONE_MOVE 60

static void reversal(const char *me)
{
    unsigned long suffers = WORD(me, 1172);
    long port = pad_of(WORD(me, 220));
    int i, up = 0, was = stun, how;

    stun = suffers & IS_DOWN || SHORT(me, 236) == 293 || SHORT(me, 236) == 294 ? WAKES :        /* an ukemi, to the front and back */
           suffers & IS_HIT ? was == WAKES ? WAKES : WAS_HIT : suffers & IS_HELD ? GUARDED : 0;
    if (stun) waits = will = 0;
    if (was && !stun && !play.plays && (how = options.react[was - 1]) && how < REACT_OWN) {
        load();
        i = how == REACT_RANDOM ? any(1) : how - 1;
        if (i == TAPES) return;                 /* this time, nothing */
        if (i < 0 || !tape[i].n) { menu_notice("REVERSAL", "NOTHING RECORDED"); return; }
        will = i + 1, waits = options.react_delay, since = 1;
    } else if (will && waits) waits--;
    if (!will || waits || play.plays) return;
    i = will - 1, will = 0;
    if (!choose_one(i)) return;
    play.plays = 2;
    for (i = 0; i < tape[play.tape].n && i < ONE_MOVE && !(tape[play.tape].bits[i] & 0x1F0); i++) {
        if (tape[play.tape].bits[i] & UP) up = 1;
        else if (up) return;
    }
    if (i == tape[play.tape].n || i == ONE_MOVE) return;
    for (up = 0; up < 30; up++) last = feed(port, 0, up ? 0 : last);     /* what the lever did before does not count */
    for (; play.at < i; play.at++) last = feed(port, turned(me, tape[play.tape].bits[play.at]), last);
}

/* what it does while it is still held, that needs no recording: the game takes it in some frames only, so it is pressed again and again */
static unsigned long own(const char *me)
{
    static const unsigned long shifts[2] = { 0x30, 0x180 };     /* A + C the second of the team comes, B + D the third */
    int way = options.react[REVERSAL_GUARD - 1] - REACT_OWN;

    if (WORD(me, 1172) & IS_HELD && way >= 0) return turned(me, way ? BACK : FRONT) | (port_frames & 2 ? 0x90 : 0);
    if (stun == WAS_HIT && options.react[REVERSAL_HIT - 1] == REACT_OWN && !(port_frames & 1)) return shifts[port_frames >> 1 & 1];
    return 0;
}

/* A + B, in the frames that the game takes it; with the lever to the front it goes there */
static unsigned long ukemi(char *me, unsigned long b)
{
    if (!(WORD(me, 1172) & IS_HIT) || !falls_from_high(me)) { falls = 0; return b; }
    if (!falls) falls = 1 + (options.ukemi == 3 ? dice() % 3 : options.ukemi);
    return falls == 1 ? b : falls == 2 ? 0x90 : 0x90 | turned(me, FRONT);
}

void dummy_input(void)
{
    int side = which();
    unsigned long b;
    char *me;

    dummy_pressed[0] = dummy_pressed[1] = pressing = 0;
    acts = 1;
    if (side < 0 || !(me = side_fighter(side))) {
        if (records) stop_recording();
        play.plays = person = 0;
        stale = 1;
        return;
    }
    if (placing) board_pad[0] = board_pad[1] = stun = 0;
    else if (records) {
        b = board_pad[!side] & 0x81FF;
        board_pad[!side] = 0;
        if (tape_count ? !--tape_count : b && tape_waits) tape_waits = tape[records - 1].n = 0;
        if (!tape_waits) {
            tape[records - 1].bits[tape[records - 1].n++] = turned(me, b);
            if (tape[records - 1].n == LONGEST) stop_recording();
        }
        pressing = b;
    } else {
        if (training_people() == 3 && board_pad[side]) { person = 60; play.plays = 0; }
        if (person) { person--; acts = 0; return; }
        look(me);
        reversal(me);
        if (play.plays && !play.rest) {
            pressing = turned(me, tape[play.tape].bits[play.at]);
            if (++play.at >= tape[play.tape].n && (play.plays == 2 || options.plays == PLAYS_ONCE || !choose())) play.plays = 0;
            else if (!play.at) play.rest = rest();
        } else {
            if (play.rest) play.rest--;
            unsigned long is = own(me);
            pressing = ukemi(me, turned(me, holds(side)));
            if (is) pressing = is;
            if (game_practice()) acts = guarding || falls > 1 || is || will;
        }
    }
    if (!acts) return;
    if (training_people() == 3) board_pad[side] = pressing;
    else dummy_pressed[side] = pressing;
}

/* command.c asks in each frame that a throw can be escaped */
int dummy_escapes(long side)
{
    static unsigned long last_asked;
    static int does;

    if (!options.throws || side != dummy_side() || person) return 0;
    if (port_frames - last_asked > 1) does = options.throws == 1 || dice() & 1;
    last_asked = port_frames;
    return does;
}

/* player.c asks before the computer thinks; not 0: it does not have to */
long dummy_plays(long id)
{
    if (which() != (id >> 2 & 3) || training_people() == 3) return 0;
    if (!acts) {                                /* PRACTICE's own dummy goes on, and it does not let go of what was held here */
        if (mine) { mine = 0; last = feed(pad_of(id), 0, last); return 1; }
        last = PORT_SAYS(pad_of(id))[2];
        return 0;
    }
    mine = 1;
    last = feed(pad_of(id), pressing, last);
    return 1;
}

/* back at the training point: what was playing begins again, unless it was playing when the point was kept */
int dummy_playing(void) { return play.plays; }
int dummy_stop(void)
{
    int was = play.plays == 1;

    if (records) stop_recording();
    play.plays = 0;
    return was;
}
void dummy_back(int was)
{
    if (records) { records = 0; menu_notice("RECORDING", "LEFT"); }
    if (was && !play.plays) choose();
}

void dummy_state(PART *part)
{
    part(&now, sizeof now);
    part(&person, sizeof person);
    part(&last, sizeof last);
    part(&play, sizeof play);
    part(&stun, sizeof stun);
    part(&falls, sizeof falls);
    part(&since, sizeof since);
    part(&waits, sizeof waits);
    part(&will, sizeof will);
    part(&mine, sizeof mine);
    part(&hole, sizeof hole);
    part(&gap, sizeof gap);
}
