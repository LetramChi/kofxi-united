/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* skills.c - see skills.h. What each page has comes from the player's own disc (DATA/SKILL.DAT): numbers of signs, that here are first made into a text, with the arrows, the
 * buttons and the headings between < and >. In English and in Spanish its pieces are then changed for those of skill_words.h, the longest one first; what is not there stays
 * in Japanese. So a page is always whole, and its commands are always those of the game. */
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "options.h"
#include "hd.h"
#include "pen.h"
#include "skills.h"
#include "skill_font.h"
#include "skill_words.h"

#define LETTERS (int)(sizeof skill_letter / sizeof *skill_letter)
#define WORDS_ALL (int)(sizeof skill_word / sizeof *skill_word)
enum { LINES = 20, LONG = 200 };

static char line[LINES][LONG];
static int lines, seen, fresh, language = -1;
static const unsigned short *shown;

/* ---- the letters ---- */
static int number(const char **s)       /* UTF-8, up to 3 bytes */
{
    const unsigned char *p = (const unsigned char *)*s;
    int n = *p < 0x80 || !p[1] ? 1 : *p < 0xE0 || !p[2] ? 2 : 3;
    *s += n;
    return n == 1 ? p[0] : n == 2 ? (p[0] & 31) << 6 | (p[1] & 63) : (p[0] & 15) << 12 | (p[1] & 63) << 6 | (p[2] & 63);
}
static const char *letter(const char **s)
{
    int n = number(s), a = 0, b = LETTERS - 1;
    while (a < b) { int m = (a + b) / 2; if (skill_letter[m].letter < n) a = m + 1; else b = m; }
    return skill_letter[a].letter == n ? skill_letter[a].line : 0;
}
static void add(char *to, const char *s) { if (strlen(to) + strlen(s) < LONG) strcat(to, s); }
static void add_letter(char *to, int n)
{
    char s[4] = { 0 };
    size_t end = strlen(to);
    if ((n == 0x2160 || n == 0x2161) && end && isalpha((unsigned char)to[end - 1])) add(to, " ");       /* the number of a move */
    if (n < 0x80) s[0] = n;
    else if (n < 0x800) s[0] = 0xC0 | n >> 6, s[1] = 0x80 | (n & 63);
    else s[0] = 0xE0 | n >> 12, s[1] = 0x80 | (n >> 6 & 63), s[2] = 0x80 | (n & 63);
    add(to, s);
}

/* ---- the page as a text ---- */
static const struct { short sign; const char *is; } shapes[] = {
    { 7, "<7>" }, { 9, "<1>" }, { 10, "<3>" }, { 20, "<9>" }, { 29, "<6>" }, { 30, "<4>" }, { 31, "<8>" }, { 32, "<2>" }, { 14, "<+>" }, { 15, "<->" }, { 33, "<tame>" }, { 34, "" },
    { 35, "<or>" }, { 36, "" }, { 22, "<SC>" }, { 21, "" }, { 235, "<DC>" }, { 236, "" }, { 17, "<of>" }, { 18, "" }, { 19, "-" }, { 225, "<head>" }, { 222, "" }, { 237, "" }, { 234, "" },
    { 217, "投" }, { 218, "げ" }, { 219, "技" }, { 220, "特" }, { 221, "殊" }, { 223, "必" }, { 224, "殺" }, { 226, "超" }, { 227, "必" }, { 228, "殺" }, { 229, "技" }, { 230, "リ" },
    { 231, "ー" }, { 232, "ダ" }, { 233, "ー" }, { 238, "<LP>" }, { 239, "" }, { 240, "<LK>" }, { 241, "" }, { 242, "<SP>" }, { 243, "" }, { 244, "<SK>" }, { 245, "" }, { 246, "<PR>" },
    { 247, "" }, { 256, "<BO>" }, { 257, "" }, { 248, "1" }, { 249, "2" }, { 250, "3" }, { 251, "4" }, { 252, "5" }, { 253, "6" }, { 254, "7" }, { 255, "8" } };

/* a move and then during, after, or when it hits. also: what there may be between them */
static const struct { const char *is, *before[2], *after[2]; } whens[] = {
    { "ヒット中", { "When ", "Si conecta " }, { " hits", "" } }, { "ヒット時", { "When ", "Si conecta " }, { " hits", "" } }, { "動作中", { "During ", "Durante " }, { "", "" } },
    { "中", { "During ", "Durante " }, { "", "" } }, { "後", { "After ", "Después de " }, { "", "" } } };
static int when(const char *s, size_t *also)
{
    const char *from = s, *end;
    int i;

    if (!strncmp(s, "Ⅰ", 3) || !strncmp(s, "Ⅱ", 3)) s += 3;
    if (!strncmp(s, "（<", 4) && (end = strstr(s, ">）"))) s = end + 4;
    *also = s - from;
    for (i = 0; i < (int)(sizeof whens / sizeof *whens); i++) if (!strncmp(s, whens[i].is, strlen(whens[i].is))) return i;
    return -1;
}

/* what is said of a command begins with a capital: not when something is before it, and then with a comma. "or" does not have it */
static void say(char *to, const char *is, int phrase)
{
    size_t n = strlen(to);
    char first[2] = { 0, 0 };

    if (phrase && n && to[strspn(to, " ")] && isupper((unsigned char)*is) && !isupper((unsigned char)is[1]) && !(is[1] & 0x80)) {
        if (n > 1 && to[n - 1] == ' ' && isalnum((unsigned char)to[n - 2]) && !(n > 3 && !strcmp(to + n - 4, " or ")) && !(n > 2 && !strcmp(to + n - 3, " o ")) && strcmp(to + strspn(to, " "), "or ") && strcmp(to + strspn(to, " "), "o "))
            to[n - 1] = 0, add(to, ", ");
        *first = tolower((unsigned char)*is), add(to, first), is++;
    }
    add(to, is);
}

static void words(const char *s, char *line_is)         /* in the language */
{
    char to[LONG] = "";
    while (*s) {
        int i, best = -1;
        size_t n = 0;
        for (i = 0; i < WORDS_ALL; i++) if (strlen(skill_word[i].is) > n && !strncmp(s, skill_word[i].is, strlen(skill_word[i].is))) best = i, n = strlen(skill_word[i].is);
        if (best >= 0) {
            const char *is = language == 2 && skill_word[best].spanish ? skill_word[best].spanish : skill_word[best].english;
            size_t also;
            int how = is[0] & 0x80 || isalnum((unsigned char)*is) ? when(s + n, &also) : -1;
            if (how >= 0) say(to, whens[how].before[language == 2], 1), add(to, is);
            else say(to, is, skill_word[best].spanish != 0);
            for (s += n; how >= 0 && also; ) {          /* which of them it is: a number, or its button between ( ) */
                const char *p = s;
                int c = number(&s);
                also -= s - p;
                if (c == 0xFF08) add(to, " ("); else if (c == 0xFF09) add(to, ")"); else add_letter(to, c);
            }
            if (how >= 0) add(to, whens[how].after[language == 2]), s += strlen(whens[how].is);
        }
        else add_letter(to, number(&s));
    }
    for (s = to; *s == ' '; s++) *line_is++ = ' ';       /* and no two spaces together */
    for (; *s; s++) if (*s != ' ' || s[1] != ' ') *line_is++ = *s;
    *line_is = 0;
}

static void read_page(const unsigned short *p)
{
    int i;

    for (lines = 0; lines < LINES; lines++) {
        char *s = line[lines];
        for (*s = 0; *p < 0xFFFE; p++) {
            if (*p == 0xFFFD) { add(s, " "); continue; }
            for (i = 0; i < (int)(sizeof shapes / sizeof *shapes) && shapes[i].sign != *p; i++) {}
            if (i < (int)(sizeof shapes / sizeof *shapes)) add(s, shapes[i].is);
            else if (*p < 676 && skill_sign[*p]) add_letter(s, skill_sign[*p]);
        }
        if (language) words(s, s);
        if (*p++ == 0xFFFF) { lines++; break; }
    }
}

int port_skills(const unsigned short *page)
{
    if (page != shown || options.language != language) shown = page, language = options.language, fresh = 1, read_page(page);
    seen = 2;
    return 1;
}
void skills_frame(void) { if (seen) seen--; }

/* ---- the drawing ---- */
#define YELLOW 0xFFFFE900u
#define GREEN  0xFF56E86Cu
#define GOLD   0xFFFFB400u
#define GOLD2  0xFFE08A00u
#define RED    0xFFF0585Cu
#define GREY   0xFFB4B9C4u
#define BLACK  0xFF20232Bu

static const struct { const char *is; unsigned c; } caps[] = { { "LP", 0xFFD935D9u }, { "LK", 0xFF3E6CF0u }, { "SP", 0xFF27B043u }, { "SK", 0xFFE24346u }, { "BO", 0xFF6C717Du }, { "PR", 0xFF6C717Du } };

static float piece(const char *is, float x, float y, float size, int draw)     /* what is between < and >; how wide */
{
    float w = size * 1.02f;
    unsigned i;

    if (is[0] >= '1' && is[0] <= '9' && !is[1]) { if (draw) arrow(x + w / 2, y, size * 0.44f, is[0] - '0', YELLOW, BLACK); return w; }
    for (i = 0; i < sizeof caps / sizeof *caps; i++) if (!strcmp(is, caps[i].is)) {
        w = size * 1.72f;
        if (draw) shape(x + 2, y - size * 0.46f, x + w - 2, y + size * 0.46f, size * 0.46f, caps[i].c, WHITE, 2.2f, 0, 960), text_mid(x + w / 2, y, is, size * 0.74f, WHITE, 0);
        return w;
    }
    if (*is == '+' || *is == '-') { if (draw) text_mid(x + w / 2, y, is, size, GREY, BLACK); return w; }
    if (!strcmp(is, "SC") || !strcmp(is, "DC")) { w = wide_of(is, size * 0.86f); if (draw) text(x + size * 0.35f, y, is, size * 0.86f, *is == 'S' ? 0xFF9FE4FFu : GREEN, BLACK); return w + size * 0.45f; }
    is = !strcmp(is, "or") ? language == 2 ? "o" : "or" : !strcmp(is, "tame") ? language == 2 ? "Carga" : language ? "Charge" : "タメ" : "";
    w = wide_of(is, size * 0.92f);
    if (draw) text(x + size * 0.35f, y, is, size * 0.92f, GREY, BLACK);
    return w + size * 0.7f;
}
static float write_line(const char *s, float x, float y, float size, int draw)
{
    float from = x;
    int command = *s == ' ';            /* the second line of each: what to do */

    while (*s) {
        char is[LONG];
        size_t n;
        if (*s == ' ') { x += size * (language ? 0.35f : 0.8f), s++; continue; }
        if (*s == '<') {
            n = strcspn(++s, ">");
            memcpy(is, s, n), is[n] = 0, s += n + (s[n] == '>');
            x += piece(is, x, y, size, draw);
            continue;
        }
        n = strcspn(s, "<");
        memcpy(is, s, n), is[n] = 0, s += n;
        while (n && is[n - 1] == ' ') is[--n] = 0, s--;                         /* those go as the others */
        if (draw) text(x, y, is, size, command ? 0xFFDDE2EDu : WHITE, BLACK);
        x += wide_of(is, size);
    }
    return x - from;
}

static void heading(const char *s, float y)     /* its plate, the bar up to the end, and which page it is */
{
    const char *of = strstr(s, "<of>");
    char is[LONG];
    size_t n = of ? (size_t)(of - s) : strlen(s);
    float w, end = 906;

    memcpy(is, s, n), is[n] = 0;
    while (n && is[n - 1] == ' ') is[--n] = 0;
    w = wide_of(is, 27) + 76;
    shape(70, y - 6, end, y + 8, 7, GOLD, GOLD2, 2, 0, 960);
    shape(54, y - 20, 54 + w, y + 20, 20, GREEN, BLACK, 2, 0, 960);
    shape(64, y - 18, 44 + w, y + 18, 18, YELLOW, 0, 0, 0, 960);
    shape(71, y - 18, 37 + w, y + 18, 18, GOLD, GOLD2, 2, 0, 960);
    text_mid(54 + w / 2, y, is, 27, WHITE, 0xFF7A4300u);
    if (!of) return;
    shape(end - 126, y - 20, end, y + 20, 20, YELLOW, BLACK, 2, 0, 960);
    shape(end - 117, y - 18, end - 9, y + 18, 18, RED, 0, 0, 0, 960);
    shape(end - 110, y - 18, end - 16, y + 18, 18, GOLD, GOLD2, 2, 0, 960);
    text_mid(end - 63, y, of + 4, 27, WHITE, 0xFF7A4300u);
}

void skills_over(int x, int y, int w, int h)
{
    static int bw, bh, bx, by, next;      /* next: the line where it goes on */
    static float at, step;
    LAYER *l = &over[OVER_SKILLS];
    int i, blank = 0, drawn = 0;

    if (!seen) {
        if (l->dots) over_none(l);
        bw = 0;
        return;
    }
    if (bw != w || bh != h || bx != x || by != y || fresh) {
        bw = w, bh = h, bx = x, by = y, fresh = 0;
        next = LINES;
        if (!pen_on(l, x, y, w, h)) return;
        next = 0, at = 52;
        for (i = 0; i < lines; i++) blank += !line[i][strspn(line[i], " ")];
        step = 640.0f / (lines - blank * 0.5f);
        if (step > 48) step = 48;
    } else if (next >= lines) return;
    else pen_more(l);
    hd_other(letter, SKILL_CAP);
    pen_font(WRITE_OTHER);
    for (; next < lines && drawn < 3; next++) {         /* a few in each frame: all of them at once would be late for it */
        const char *s = line[next];
        float size = step > 42 ? 33 : step * 0.78f, wide;
        if (!s[strspn(s, " ")]) { at += step * 0.5f; continue; }
        if (!strncmp(s, "<head>", 6)) heading(s + 6, at);
        else {
            wide = write_line(s, 0, 0, size, 0);
            if (wide > (*s == ' ' ? 828 : 852)) size *= (*s == ' ' ? 828 : 852) / wide;
            write_line(s, 54 + (*s == ' ' ? 24 : 0), at, size, 1);
        }
        at += step, drawn++;
    }
    pen_font(WRITE_ARCHIVO);
}
