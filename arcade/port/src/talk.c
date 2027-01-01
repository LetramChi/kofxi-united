/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* talk.c - see talk.h.
 *
 * Between the two players a line goes by the match's own port, as a kind of packet of its own ('T'), again and again until the other one says that it has it ('U').
 * In a fight it is only for the two. Out of it the host, who is in the middle, passes it to who watches (hall.h), and what they say to the other player.
 * What they write while there is a fight waits until it ends. */
#include <stdio.h>
#include <string.h>
#include "kofxi.h"
#include "options.h"
#include "over.h"
#include "pen.h"
#include "hd.h"
#include "chat.h"
#include "window.h"
#include "report.h"
#include "replay.h"
#include "link.h"
#include "net.h"
#include "talk.h"
#include "buttons.h"

extern unsigned short g_scene_number;       /* the scene */
int event_set(int won[2], int *number);

typedef struct __attribute__((packed)) { unsigned char number, who; char name[25], text[CHAT_LONG + 4]; } LINE;
#define WAITING 8
static LINE out[WAITING];
static int out_n;
static unsigned char number, last_in;
static double sent;
static int on, types, phrases, chosen, held_was, frames;
static unsigned long age[4], clock_now;          /* since when what each one has said is seen */
#define SEEN_FOR 420                    /* frames */
#define LOOKED 300                      /* the first ones of a match, or of a fight that is watched: what can be done */
const char *talk_test;

static int in_fight(void) { return g_scene_number == 0x303; }
int talk_place(void) { HALL_IS who; return replay_live_is(&who); }
int talk_types(void) { return types; }
int talk_holds(void) { return phrases || held_was; }

void talk_opens(void)
{
    chat_empty();
    out_n = number = last_in = types = phrases = held_was = frames = 0;
    memset(age, 0, sizeof age);
    on = 1;
}
void talk_ends(void) { on = types = phrases = held_was = 0; chat_empty(); memset(age, 0, sizeof age); }

static void seen(int who, const char *name, const char *text) { chat_add(who, name, text), age[who & 3] = clock_now + 1; }

static void to_him(int who, const char *name, const char *text)
{
    if (out_n == WAITING) return;
    memset(&out[out_n], 0, sizeof *out);
    if (!++number) number = 1;
    out[out_n].number = number, out[out_n].who = who;
    snprintf(out[out_n].name, sizeof out->name, "%s", name ? name : "");
    snprintf(out[out_n].text, sizeof out->text, "%s", text);
    out_n++, sent = 0;
}
static void to_them(int who, const char *name, const char *text)       /* only the host has them */
{
    HALL_SAYS k = { 'T', who };
    if (!net_hall || net_side() || net_hall->people() < 1 || in_fight()) return;
    snprintf(k.name, sizeof k.name, "%s", name ? name : ""), snprintf(k.text, sizeof k.text, "%s", text);
    net_hall->send(0, &k, sizeof k);
}
static void i_say(const char *text)
{
    int me = net_side();
    seen(me, net_name(me), text);
    to_him(me, net_name(me), text);
    to_them(me, net_name(me), text);
}

static void clean(char *s) { char *to = s; for (; *s; s++) if ((*s >= ' ' && *s <= '~') || (unsigned char)*s > 0xA0) *to++ = *s; *to = 0; }

/* those who watch: what they say, how the set goes, and the fight that there is for who comes in the middle */
static void with_them(void)
{
    static HALL_IS was;
    HALL_IS now;
    char b[200];
    int n, from, id, i, won[2];

    if (!net_hall || net_side() || net_hall->frame() == HALL_OFF) return;
    memset(&now, 0, sizeof now);
    now.letter = 'S';
    for (i = 0; i < 2; i++) snprintf(now.name[i], sizeof now.name[i], "%s", net_name(i) ? net_name(i) : "");
    event_set(won, &n);
    now.set = options.set, now.won[0] = won[0], now.won[1] = won[1];
    net_hall->score(won[0], won[1], event_won());
    now.state = in_fight() ? HALL_FIGHTS : HALL_BETWEEN, now.people = net_hall->people();
    if (now.people && memcmp(&was, &now, sizeof now)) was = now, net_hall->send(0, &now, sizeof now);
    while ((id = net_hall->came())) net_hall->send(id, &now, sizeof now), replay_for(id);
    while (!in_fight() && (n = net_hall->next(&from, b, sizeof b - 1)) >= 0) {
        const char *who = 0;
        char name[25];
        b[n] = 0;
        for (i = 0; i < now.people; i++) { const char *p = net_hall->person(i, &id); if (id == from) who = p; }
        if (*b != 'T' || !who) continue;
        clean(b + 1), b[1 + CHAT_LONG] = 0;
        if (!b[1]) continue;
        snprintf(name, sizeof name, "%s", who);
        seen(CHAT_WATCHES, name, b + 1), to_him(CHAT_WATCHES, name, b + 1), to_them(CHAT_WATCHES, name, b + 1);
    }
}

static void with_him(void)
{
    LINE k;
    unsigned char got;
    double now = report_clock();

    while (link_receive('T', &k, sizeof k) == sizeof k) {
        got = k.number;
        link_send('U', &got, 1);
        if (got == last_in) continue;           /* the answer was lost */
        last_in = got;
        k.name[24] = k.text[CHAT_LONG] = 0;
        clean(k.name), clean(k.text);
        if (!*k.text || (k.who == CHAT_WATCHES && net_side() == 0) || k.who > CHAT_WATCHES) continue;
        if (k.who != CHAT_WATCHES) k.who = !net_side(), snprintf(k.name, sizeof k.name, "%s", net_name(k.who) ? net_name(k.who) : "");
        seen(k.who, k.name, k.text);
        if (k.who != CHAT_WATCHES) to_them(k.who, k.name, k.text);
    }
    while (link_receive('U', &got, 1) == 1) if (out_n && got == out[0].number) memmove(out, out + 1, --out_n * sizeof *out), sent = 0;
    if (out_n && now - sent > 200) sent = now, link_send('T', out, sizeof *out);
}

static const char *coin_name(void)
{
    int i;
    for (i = 0; i < buttons_count; i++) if (buttons[i].bit == options.pad[0][DO_COIN]) return buttons[i].name;
    return "SELECT";
}

/* the key that begins to write: the first of these that is not of the player */
static int write_key(void)
{
    static const char some[] = "TYUOP";
    const char *c;
    int i, k;
    for (c = some; *c; c++) {
        for (k = i = 0; i < DO_COUNT; i++) k |= options.key[0][i] == *c;
        if (!k) return *c;
    }
    return KEY_F9;
}

static void keys(void)
{
    int key;
    unsigned long pad = window_pad(options.device[0] - 1), held = pad & options.pad[0][DO_COIN], b = 0, now;
    static unsigned long before;
    int i;

    if (buttons_open()) { types = phrases = held_was = 0, before = ~0ul; return; }

    while ((key = window_key())) {
        if (types) {
            switch (chat_key(key)) {
            case CHAT_SENDS: i_say(chat_writing()), chat_written(), types = 0; break;
            case CHAT_LEAVES: types = 0; break;
            }
        } else if (key == write_key()) types = 1, chat_written();
    }
    /* the gamepad: its button of the coin, that nobody uses here, held */
    for (i = DO_A; i <= DO_E; i++) b |= options.pad[0][i];
    now = pad & ~before, before = pad;
    if (held && !held_was && !types) phrases = 1, chosen = 0, held_was = 1;
    if (!held) phrases = 0;
    if (phrases) {
        if (now & PAD_UP) chosen = (chosen + CHAT_PHRASES - 1) % CHAT_PHRASES;
        if (now & PAD_DOWN) chosen = (chosen + 1) % CHAT_PHRASES;
        if (now & b) i_say(chat_phrases[chosen]), phrases = 0;
    }
    if (held_was && !held && !(pad & (b | 15))) held_was = 0;        /* what is still held is not for the game */
}

void talk_frame(void)
{
    clock_now++;
    if (!on || !net_plays()) return;
    frames++;
    with_him();
    with_them();
    if (window_can_pick) keys();
    if (talk_test && frames % 600 == 0) {
        if (*talk_test == '?') types = 1, chat_written(), talk_test++;
        if (types) { const char *c = talk_test; while (*c) chat_key(CHAT_TYPED | (unsigned char)*c++); }
        else if (*talk_test == '!') phrases = 1;
        else i_say(talk_test);
    }
}

/* ---- what is seen ---- */
static int is_new(int who) { return age[who] && clock_now - age[who] < SEEN_FOR; }

/* what one has said: over the game, under his life bar and what the game says there (CHANGE, the hits). Never at the sides, that are of the inputs */
static void said(LAYER *l, int who, int gx, int gy, int gh)
{
    float x0 = who ? 500 : 24, x1 = x0 + 436, y0 = 222, high = 58;
    int i;
    const CHAT_LINE *k = 0;

    for (i = 0; i < chat_count() && !k; i++) if (chat_line(i)->who == who) k = chat_line(i);
    if (!k) { over_none(l); return; }
    if (wide_of(k->text, 18) <= x1 - x0 - 24) {                     /* one line: no more place than it needs */
        float w = wide_of(k->text, 18) + 25;
        high = 34;
        if (who) x0 = x1 - w; else x1 = x0 + w;
    }
    if (!pen_part(l, gx, gy, gh, x0 - 4, y0 - 4, x1 + 4, y0 + high + 4)) return;
    shape(x0, y0, x1, y0 + high, 12, 0xB8101010u, 0, 0, -400, 1400);
    chat_draw_one(k, x0 + 12, y0 + 5, x1 - 12, 18, 2);
}

void talk_over(int gx, int gy, int gw, int gh)
{
    static struct { int gx, gy, gh, say[3], hint, types, phrases, chosen, live; unsigned number; char writing[CHAT_LONG + 1], live_name[2][25]; } was, is;
    LAYER *l = &over[OVER_WRITE];
    HALL_IS who;
    int i, sides = options.wide && gx >= 60;
    float wide = 720.0f * gx / gh;

    if (wide > 160) wide = 160;
    memset(&is, 0, sizeof is);
    is.gx = gx, is.gy = gy, is.gh = gh;
    if (on) {
        for (i = 0; i < 3; i++) is.say[i] = is_new(i);
        is.number = is.say[0] || is.say[1] || is.say[2] ? chat_line(0) ? chat_line(0)->number : 0 : 0;
        is.types = types, is.phrases = phrases, is.chosen = chosen;
        is.hint = frames > 60 && frames < 60 + LOOKED && !types && !phrases;
        snprintf(is.writing, sizeof is.writing, "%s", types ? chat_writing() : "");
    }
    if (replay_live_is(&who)) {
        is.live = replay_live_new() ? 2 : 1;
        memcpy(is.live_name, who.name, sizeof is.live_name);
    }
    if (!memcmp(&is, &was, sizeof is)) return;
    was = is;
    pen_font(WRITE_ARCHIVO);
    for (i = 0; i < 2; i++) {
        if (is.say[i]) said(&over[OVER_SAID1 + i], i, gx, gy, gh);
        else if (is.live && (sides || is.live == 2)) {          /* who they are */
            float x0 = sides ? i ? 962 : -wide + 2 : i ? 500 : 24, x1 = x0 + (sides ? wide - 4 : 436), size = sides ? 15 : 19, y = sides ? 612 : 250, w;
            const char *s = is.live_name[i][0] ? is.live_name[i] : i ? "PLAYER 2" : "PLAYER 1";
            if (!pen_part(&over[OVER_SAID1 + i], gx, gy, gh, x0, y - 22, x1, y + 22)) continue;
            w = wide_of(s, size);
            if (w > x1 - x0 - 8) size *= (x1 - x0 - 8) / w, w = x1 - x0 - 8;
            text(i ? x1 - 4 - w : x0 + 4, y, s, size, chat_colour(i), 0xFF000000u);
        } else over_none(&over[OVER_SAID1 + i]);
    }
    if (is.say[2] && pen_part(&over[OVER_SAID3], gx, gy, gh, 180, 534, 780, 592)) {
        const CHAT_LINE *k = 0;
        for (i = 0; i < chat_count() && !k; i++) if (chat_line(i)->who == CHAT_WATCHES) k = chat_line(i);
        shape(184, 538, 776, 588, 14, 0xD0101010u, 0, 0, 0, 960);
        if (k) chat_draw_named(k, 200, 543, 762, 17, 2);
    } else over_none(&over[OVER_SAID3]);
    if (is.types && pen_part(l, gx, gy, gh, 150, 594, 810, 634)) {
        char s[CHAT_LONG + 2];
        float size = 19;
        snprintf(s, sizeof s, "%s_", is.writing);
        shape(154, 598, 806, 630, 12, WHITE, DARK, 2, 0, 960);
        if (wide_of(s, size) > 626) size *= 626 / wide_of(s, size);
        text(167, 614, s, size, ORANGE, 0);
    } else if (is.phrases && pen_part(l, gx, gy, gh, net_side() ? 640 : 20, 216, net_side() ? 940 : 320, 440)) {
        float x = net_side() ? 644 : 24;
        shape(x, 220, x + 292, 436, 16, 0xE0202020u, DARK, 2, 0, 960);
        for (i = 0; i < CHAT_PHRASES; i++) {
            float y = 228 + 33.5f * i;
            if (i == is.chosen) shape(x + 8, y, x + 284, y + 31, 13, CHOSEN, 0, 0, 0, 960);
            text(x + 22, y + 15.5f, chat_phrases[i], 19, WHITE, 0);
        }
    } else if ((is.hint || (is.live == 2 && !options.meter)) && pen_part(l, gx, gy, gh, 230, 594, 730, 634)) {
        char s[60];
        if (is.hint) snprintf(s, sizeof s, "%c : WRITE     HOLD %s : PHRASES", write_key(), coin_name()); else strcpy(s, "WATCHING     START : LEAVE");
        shape(480 - wide_of(s, 17) / 2 - 22, 599, 480 + wide_of(s, 17) / 2 + 22, 629, 15, EXITS, DARK, 2, 0, 960);
        text_mid(480, 614, s, 17, WHITE, 0);
    } else over_none(l);
}
