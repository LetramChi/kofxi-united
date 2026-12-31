/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* training.c - see training.h. The same in the two versions: game.h says where each thing of the game is, and only.c has what one of them
 * has and the other has not. The game asks and tells through its calls between #ifdef KOFXI_PORT and in PORT_ONLY(). */
#include <string.h>
#include "game.h"
#include "options.h"
#include "training.h"
#include "point.h"
#include "meter.h"
#include "dummy.h"

/* SNK's switches: */
#define TIME_STOP  0x10UL               /* of the first word */
#define PS_SAME    0x80UL               /* of the third */

typedef struct { char unk0[8]; short life, may_heal, stun, guard; char unk16[16]; } MEMBER;    /* may_heal: what it gets back while it waits, up to there */
typedef struct {
    char unk0[3];
    unsigned char current;              /* who fights */
    char unk4[3];
    unsigned char hits;                 /* of its combo, as HIT COMBO counts them */
    char unk8[2];
    unsigned char plays;                /* 1 a person, 2 the computer */
    char unk11[45];
    long gauge[2];                      /* the power, 112 a stock; the skill, up to 224 */
    char unk64[SIDE_THROWN - 64];
    struct { char unk0[16]; void *work; } *thrown[THROWN];    /* its projectiles' tasks */
    char unk[SIDE_TEAM - SIDE_THROWN - 4 * THROWN];
    MEMBER team[3];
    char rest[156];
} SIDE;
#define sides ((SIDE *)SIDE_AT(0))
typedef char side_is_whole[sizeof(SIDE) == SIDE_SIZE ? 1 : -1];

static void flag(unsigned long *word, unsigned long bit, int on) { *word = on ? *word | bit : *word & ~bit; }

/* ---- what the combos take ----
 * player.c says when it takes from the life or the stun gauge, in the same frame the hit is counted; so what is
 * shown is what the game took, with its own chance (up to 4 % either way), its lesser damage in long combos and
 * on fighters with little life. The bars would not do: the ones who wait get life back meanwhile.
 *
 * A combo goes on until who takes it can act again, falls to the ground, or the game counts from 1 again.
 * Throws are in it too, that HIT COMBO does not count. */
COMBO combo[2];                         /* of the side that hits */
static struct { int over, last, guarded, rest, spent[2], ours[2]; long had[2], own[2]; } taking[2];     /* rest: frames since nothing holds it; spent: until each gauge comes back; ours: POWER or SKILL has it, and own is what it had before */
#define COMBO_STAYS 60                  /* frames */
#define HELD 0x411UL                    /* of a fighter's 1172: it was hit, is on the ground, or guards a hit */
#define LIFE_WAITS 45                   /* the life and the gauges come back that long after the combo, so that it can be seen */

void training_guarded(long side) { if (side < 2) taking[side].guarded = taking[side].over = 1; }

void training_fighter(long side, long member, long action)
{
    if (side > 1 || member != sides[side].current || (action & 0xFFFF) == 0xFFFF) return;
    /* it does something by itself, or it is on the ground */
    if (action < 256 || action == 293 || action == 294 || action == 297 || action == 298) taking[side].over = 1;
}

void training_damage(long side, long damage)
{
    COMBO *c;
    int hits;

    if (side > 1) return;
    if (damage > 0) taking[side].rest = 0;
    if (damage <= 0 || taking[side].guarded) return;   /* what a guarded hit takes is of no combo */
    c = &combo[!side];
    hits = sides[!side].hits;
    if (taking[side].over || hits < taking[side].last || (hits == 1 && taking[side].last)) memset(c, 0, sizeof *c);
    taking[side].over = 0;
    taking[side].last = hits;
    c->times++;
    c->damage += damage;
    c->left = COMBO_STAYS;
    c->signed_ = 0;
}

/* after the damage of the same hit */
void training_stun(long side, long stun)
{
    if (side < 2 && stun > 0 && !taking[side].over) combo[!side].stun += stun;
}

static int is_for(int option, int side) { return (option == 1 || option == 2 + side) && game_trains(); }     /* 1 both, 2 1P, 3 2P */

int training_people(void) { return (sides[0].plays == 1) | (sides[1].plays == 1) << 1; }

int training_changes(void)
{
    return !EVENT_MODE && (options.dummy || options.life || options.life_of[0] || options.life_of[1] || options.power || options.skill ||
           options.guard_gauge || options.all_lead || options.no_stun || options.time_stop);
}

int training_on(void)
{
    return training_changes() || options.meter || options.boxes || options.speed || game_practice();
}

/* over what is pressed */
void training_input(void)
{
    if (options.swap && training_people() != 1) {       /* against the computer there is nobody else to move */
        unsigned long p = board_pad[0];
        board_pad[0] = board_pad[1];
        board_pad[1] = p;
    }
    game_input();
}

/* what each one of that side has: game.c asks when a fight begins. With 0 the first hit beats it */
int training_life(long side) { return side > 1 || !game_trains() ? 112 : 112 - 28 * options.life_of[side]; }

void training_frame(void)
{
    static int lives[2];                /* of the options, the ones there are in the fight */
    int i, k;

    flag(&g_debug_bits[0], TIME_STOP, options.time_stop && !game_replays());
    flag(&g_character_switches[0], PS_SAME, options.same);
    if (options.select_time || game_chooses()) {
        g_select_time_full[1] = 90;
        g_order_time_full[1] = 60;
    }
    for (i = 0; i < 2; i++) {
        if (combo[i].left) combo[i].left--;
        taking[i].guarded = 0;
    }
    if (g_scene_number != 0x303) {
        memset(combo, 0, sizeof combo);
        memset(taking, 0, sizeof taking);
        memcpy(lives, options.life_of, sizeof lives);
        return;
    }
    for (i = 0; i < 2; i++) {
        SIDE *s = &sides[i];
        if (options.life_of[i] && game_practice()) for (k = 0; k < 3; k++) {          /* PRACTICE gives all of it back */
            if (s->team[k].life > training_life(i)) s->team[k].life = training_life(i);
            if (s->team[k].may_heal > training_life(i)) s->team[k].may_heal = training_life(i);
        }
        if (is_for(options.life, i)) {
            if (taking[i].rest >= LIFE_WAITS) for (k = 0; k < 3; k++) if (s->team[k].life >= 0) s->team[k].life = s->team[k].may_heal = training_life(i);
        }
        if (lives[i] != options.life_of[i] && !game_replays()) {           /* changed in the fight */
            for (k = 0; k < 3; k++) if (s->team[k].life >= 0) s->team[k].life = s->team[k].may_heal = training_life(i);
            lives[i] = options.life_of[i];
        }
        if (options.dummy_guard == GUARD_CRASH && i == dummy_side()) s->team[s->current].guard = -1;      /* the first hit it guards crushes it: as the game's own CRASH */
        else if (is_for(options.guard_gauge - 3, i) || (is_for(options.guard_gauge, i) && taking[i].rest >= LIFE_WAITS)) s->team[s->current].guard = 112;
        for (k = 0; k < 2; k++) {
            int option = k ? options.skill : options.power, full = k ? 224 : 336;
            /* with another option that is not for this side it has again what it had: to FULL 1P one goes through FULL, that is for both */
            if (!game_trains()) taking[i].ours[k] = 0;
            else if (option > 6 || is_for(option - 3, i) || is_for(option, i)) { if (!taking[i].ours[k]) taking[i].ours[k] = 1, taking[i].own[k] = s->gauge[k]; }
            else if (taking[i].ours[k]) taking[i].ours[k] = taking[i].spent[k] = 0, taking[i].had[k] = s->gauge[k] = taking[i].own[k];
            /* what is spent is so until nobody is held by a hit */
            if (s->gauge[k] < taking[i].had[k]) taking[i].spent[k] = LIFE_WAITS;
            else if (taking[i].spent[k] && taking[0].rest && taking[1].rest) taking[i].spent[k]--;
            /* or exactly so many stocks, when a combo and what was spent are over */
            if (option > 6 && game_trains() && !taking[i].spent[k] && taking[0].rest >= LIFE_WAITS && taking[1].rest >= LIFE_WAITS) s->gauge[k] = 112 * (option - 7);
            else if ((is_for(option - 3, i) || (is_for(option, i) && !taking[i].spent[k])) && s->gauge[k] < full) s->gauge[k] = full;
            taking[i].had[k] = s->gauge[k];
        }
    }
}

/* ---- the boxes ----
 * SNK's own drawing of them (debug_draw_boxes) is of everything that is drawn like a fighter: shadows, images left behind,
 * Duck King's chick, each with the box that pushes. Here only of the two that fight and what they throw, and only
 * the boxes in use. They are read when the game has just drawn the frame, so they are those of the picture; over.c
 * draws them over it. */
typedef struct { short x, y; unsigned char kind, unk5[2], w, h, unk9; } BOX;
SHOWN shown;

/* May a blow or something thrown touch it? The game's own test (hitbox.c, body_boxes_pair): of its first four boxes, one of a kind that attacks look
 * for, and that is on. 927 says which are: a move's script puts some out (script_cmd_b927_off) and they are still in the drawing. Throws are not in
 * this: they look for the box that pushes. */
#define TOUCHED(is) (((is) >= 1 && (is) <= 6) || (is) == 9)
static int touchable(const char *o)
{
    const BOX *b = (const BOX *)(o + 788);
    const unsigned char *flags = (const unsigned char *)o;
    int i;

    if (*(const unsigned short *)(o + 932) & 128) return 0;     /* it is in none of the tests */
    for (i = 0; i < 4; i++) if (flags[926] & flags[927] & 1 << i && (b[i].w || b[i].h) && TOUCHED(g_box_kinds[b[i].kind])) return 1;
    return 0;
}

/* returns 1 if one of them hits, 2 if it only throws */
static int boxes(const char *o, int fighter)
{
    const BOX *b = (const BOX *)(o + 788);
    const unsigned char *flags = (const unsigned char *)o;
    int x = ((const short *)o)[0] - g_view_left, y = ((const short *)o)[1] - g_view_top, i, is, n = 0, hits = 0;
    float wide = *(const float *)(o + 144), high = *(const float *)(o + 148);

    for (i = 0; i < 7; i++, b++) {
        float cx, cy, w = b->w * wide, h = b->h * high;
        AREA *a = &shown.box[shown.boxes];
        if (i == 6 ? !fighter || flags[643] & 0x10 : !(flags[926] >> i & 1)) continue;
        if ((!b->w && !b->h) || shown.boxes == SHOWN_BOXES) continue;
        is = g_box_kinds[b->kind];
        cx = flags[140] & 2 ? x + b->x * wide : x - b->x * wide;
        cy = flags[140] & 1 ? y + b->y * high : y - b->y * high;
        a->kind = i == 6 ? BOX_PUSH : i == 4 ? BOX_THROW : (is >= 8 && is <= 10) || (is >= 15 && is <= 18) ? BOX_ATTACK : is == 6 ? BOX_GUARD : BOX_HURT;
        if (a->kind == BOX_ATTACK) hits = 1;
        else if (a->kind == BOX_THROW && !hits) hits = 2;
        a->x0 = cx - w; a->x1 = cx + w;
        a->y0 = cy - h; a->y1 = cy + h;
        shown.boxes++;
        n++;
    }
    if ((n || fighter) && shown.crosses < SHOWN_CROSSES) {      /* where it stands */
        shown.cross[shown.crosses][0] = x;
        shown.cross[shown.crosses++][1] = y;
    }
    return hits;
}

void training_look(void)
{
    const char *who[2] = { 0, 0 };
    FIGHT_SIGNS sign;
    int i, k, hits[2] = { 0, 0 }, shots[2] = { 0, 0 }, safe[2] = { 0, 0 };

    memset(&shown, 0, sizeof shown);
    if (g_scene_number != 0x303) { game_signs(0); meter_restart(); return; }
    /* it is seen as long as the game's HIT COMBO. What that does not count (throws, a single hit) has its own time */
    game_signs(&sign);
    for (i = 0; i < 2; i++) {
        COMBO *c = &combo[i];
        if (sign.combo[i]) { c->signed_ = 1; c->left = 2; }
        else if (c->signed_) c->left = 0;
        c->hidden = sign.across;
        if (c->left && sign.counter[i]) c->lower = 1;           /* and it stays there: it moves once at most */
    }
    for (i = 0; i < 128 && g_draw_list[i]; i++) {        /* a fighter's number: its side, its place, and whose it is */
        unsigned long id = *(unsigned long *)(g_draw_list[i] + 220);
        k = id >> 2 & 3;
        if (id & 0x300 && k < 2 && (int)(id >> 4 & 3) == sides[k].current && !who[k]) who[k] = g_draw_list[i];
    }
    for (i = 0; i < 2; i++) {
        if (who[i]) {
            hits[i] = boxes(who[i], 1);
            safe[i] = !touchable(who[i]);
            if (*(const unsigned long *)(who[i] + 1172) & HELD) taking[i].rest = 0; else taking[i].rest++;
        }
        for (k = 0; k < THROWN; k++) if (sides[i].thrown[k] && sides[i].thrown[k]->work) shots[i] |= boxes(sides[i].thrown[k]->work, 0) != 0;
    }
    meter_frame(who, hits, shots, safe);
}

/* player.c asks when a hit takes more life than there is: it stays at nothing, and goes on */
int training_no_death(long side) { return side < 2 && is_for(options.life, side); }

/* player.c asks before a hit takes from the stun gauge */
int training_no_stun(long side) { return is_for(options.no_stun, side); }
/* command.c asks when who is not the leader wants the leader's own move */
int training_leads(int side) { return is_for(options.all_lead, side); }

/* hitreact.c asks if the hit is to be a counter: not if that fighter was already held by another */
int training_counter(long side, const void *who)
{
    if (!options.dummy_counter || side != dummy_side()) return 0;
    return !(*(const unsigned long *)((const char *)who + 1172) & HELD);
}

void training_state(PART *part)
{
    meter_state(part);
    part(combo, sizeof combo);
    part(taking, sizeof taking);
}
