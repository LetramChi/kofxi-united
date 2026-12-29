/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* chat.c - see chat.h. */
#include <stdio.h>
#include <string.h>
#include "over.h"
#include "pen.h"
#include "chat.h"

const char *const chat_phrases[CHAT_PHRASES] = { "HELLO !", "READY ?", "ONE MOMENT, PLEASE", "GOOD GAME !", "ONE MORE ?", "THANKS, BYE" };

static CHAT_LINE lines[CHAT_LINES];     /* the first one is the last that came */
static int count;
static unsigned number;
static char writing[CHAT_LONG + 1];

void chat_empty(void) { count = 0, *writing = 0; }
static unsigned seen;
void chat_seen(void) { seen = number; }
int chat_unseen(void) { return count && lines[0].number > seen; }
int chat_count(void) { return count; }
const CHAT_LINE *chat_line(int i) { return i >= 0 && i < count ? &lines[i] : 0; }
void chat_add(int who, const char *name, const char *text)
{
    memmove(lines + 1, lines, sizeof lines - sizeof *lines);
    if (count < CHAT_LINES) count++;
    lines[0].who = who, lines[0].number = ++number;
    snprintf(lines[0].name, sizeof lines->name, "%s", name && *name ? name : who == CHAT_1P ? "PLAYER 1" : who == CHAT_2P ? "PLAYER 2" : who == CHAT_WATCHES ? "SPECTATOR" : "");
    snprintf(lines[0].text, sizeof lines->text, "%s", text);
}
void chat_take_out(const char *name)
{
    int i, n = 0;
    for (i = 0; i < count; i++) if (lines[i].who != CHAT_WATCHES || strcmp(lines[i].name, name)) lines[n++] = lines[i];
    count = n;
}
unsigned chat_colour(int who) { return who == CHAT_1P ? 0xFFFF5C96u : who == CHAT_2P ? 0xFF62B2FFu : who == CHAT_WATCHES ? 0xFF6FDC7Eu : 0xFFFFB251u; }

const char *chat_writing(void) { return writing; }
void chat_written(void) { *writing = 0; }
int chat_key(int key)
{
    int n = strlen(writing);
    unsigned char c = key & 255;

    if (key & CHAT_TYPED && key < CHAT_TYPED + 256) {
        if (n == CHAT_LONG || !((c >= ' ' && c <= '~') || c > 0xA0) || (!n && c == ' ')) return CHAT_NOTHING;
        writing[n] = c, writing[n + 1] = 0;
        return CHAT_CHANGED;
    }
    if (key == 8) { if (!n) return CHAT_NOTHING; writing[n - 1] = 0; return CHAT_CHANGED; }
    if (key == 13) return n ? CHAT_SENDS : CHAT_LEAVES;
    if (key == 27) { *writing = 0; return n ? CHAT_CHANGED : CHAT_LEAVES; }
    return CHAT_NOTHING;
}

/* a line in as many as it takes, cut at its spaces */
static int pieces(const char *s, float first, float wide, float size, char to[4][CHAT_LONG + 28])
{
    int n = 0;

    if (first >= wide) first = 0;
    while (*s && n < 4) {
        int k = 0, space = 0;
        float room = n ? wide : wide - first;
        to[n][0] = 0;
        for (;;) {
            if (!s[k]) { space = k; break; }
            if (s[k] == ' ') space = k;
            to[n][k] = s[k], to[n][k + 1] = 0;
            if (wide_of(to[n], size) > room) { if (!space) space = k ? k : 1; break; }
            k++;
        }
        memcpy(to[n], s, space), to[n][space] = 0;
        for (s += space; *s == ' '; s++) {}
        n++;
    }
    return n;
}

void chat_draw_one(const CHAT_LINE *l, float x0, float y0, float x1, float size, int most)
{
    static char part[4][CHAT_LONG + 28];
    int j, n = pieces(l->text, 0, x1 - x0, size, part);
    for (j = 0; j < n && j < most; j++) text(x0, y0 + (j + 0.5f) * size * 1.32f, part[j], size, chat_colour(l->who), 0);
}
void chat_draw_named(const CHAT_LINE *l, float x0, float y0, float x1, float size, int most)
{
    static char part[4][CHAT_LONG + 28];
    float first = wide_of(l->name, size) + size * 0.5f;
    int j, n = pieces(l->text, first, x1 - x0, size, part);
    text(x0, y0 + 0.5f * size * 1.32f, l->name, size, chat_colour(l->who), 0);
    for (j = 0; j < n && j < most; j++) text(j ? x0 : x0 + first, y0 + (j + 0.5f) * size * 1.32f, part[j], size, WHITE, 0);
}

float chat_draw(float x0, float y0, float x1, float y1, float size, int most, int names)
{
    static char part[4][CHAT_LONG + 28];
    float step = size * 1.32f, y = y1;
    int i, k, n;

    for (i = 0; i < count && i < most; i++) {
        const CHAT_LINE *l = &lines[i];
        float first = names && *l->name ? wide_of(l->name, size) + size * 0.5f : 0;
        if (first > (x1 - x0) * 0.6f) first = x1 - x0;                  /* a long name has a line of its own */
        n = pieces(l->text, first, x1 - x0, size, part);
        k = first >= x1 - x0;
        if (y - (n + k) * step < y0 - 1) break;
        y -= (n + k) * step;
        if (first > 0) text(x0, y + step / 2, l->name, k && wide_of(l->name, size) > x1 - x0 ? size * (x1 - x0) / wide_of(l->name, size) : size, chat_colour(l->who), 0);
        { int j; for (j = 0; j < n; j++) text(j || k ? x0 : x0 + first, y + (j + k + 0.5f) * step, part[j], size, l->who == CHAT_SAYS ? chat_colour(CHAT_SAYS) : names ? WHITE : chat_colour(l->who), 0); }
    }
    return y1 - y;
}
