/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* pen.c - see pen.h. */
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "hd.h"
#include "pen.h"

static LAYER *l;
static float k;                         /* the layer's dots for each of the 960 */
static int left, top;                   /* where the layer begins, in its dots, from the picture's corner */

static void over_dot(unsigned long *d, unsigned c, float part)
{
    float a = (c >> 24) / 255.0f * part, had, all;
    unsigned r = 0;
    int i;

    if (a >= 0.999f) { *d = c; return; }
    if (!(*d >> 24)) { *d = (unsigned)(a * 255 + 0.5f) << 24 | (c & 0xFFFFFF); return; }
    had = (*d >> 24) / 255.0f * (1 - a), all = a + had;
    if (all <= 0) return;
    for (i = 16; i >= 0; i -= 8) r = r << 8 | (unsigned)(((c >> i & 255) * a + (*d >> i & 255) * had) / all + 0.5f);
    *d = (unsigned)(all * 255 + 0.5f) << 24 | r;
}

/* a box with round corners, a line around it, and cut where the picture's frame is */
void shape(float x0, float y0, float x1, float y1, float r, unsigned fill, unsigned line, float wide, float cut0, float cut1)
{
    int x, y, a = (int)((x0 > cut0 ? x0 : cut0) * k) - left, b = (int)((x1 < cut1 ? x1 : cut1) * k) + 1 - left, y0k = (int)(y0 * k) - top;
    float in = (r > wide ? r : wide) + 1;       /* from here to the other side there is only its fill, but at the top and at the bottom */
    int a_in = (int)((x0 + in) * k) + 1 - left, b_in = (int)((x1 - in) * k) - 1 - left;

    if (a < 0) a = 0;
    if (b > l->w) b = l->w;
    for (y = y0k < 0 ? 0 : y0k; y <= (int)(y1 * k) - top && y < l->h; y++) {
        float Y = (y + top + 0.5f) / k, dy = fabsf(Y - (y0 + y1) / 2) - (y1 - y0) / 2 + r;
        int inside = Y > y0 + wide + 1 && Y < y1 - wide - 1;
        for (x = a; x < b; x++) {
            float X, dx, far, in_it, in_line;
            if (inside && x >= a_in && x < b_in) {
                if (!(fill >> 24)) { x = b_in - 1; continue; }
                over_dot(&l->dots[y * l->w + x], fill, 1);
                continue;
            }
            X = (x + left + 0.5f) / k, dx = fabsf(X - (x0 + x1) / 2) - (x1 - x0) / 2 + r;
            far = (dx > 0 && dy > 0 ? sqrtf(dx * dx + dy * dy) : dx > dy ? dx : dy) - r;
            in_it = 0.5f - far * k;
            if (in_it <= 0) continue;
            if (in_it > 1) in_it = 1;
            in_line = 0.5f + (far + wide) * k;
            if (in_line < 0) in_line = 0;
            if (in_line > 1) in_line = 1;
            if (fill >> 24 && in_line < 1) over_dot(&l->dots[y * l->w + x], fill, line >> 24 == 255 ? in_it : in_it * (1 - in_line));       /* under a line that covers it, whole: or what is behind is seen between the two */
            if (in_line > 0 && line >> 24) over_dot(&l->dots[y * l->w + x], line, in_it * in_line);
        }
    }
}

/* What has been written is kept, for it is written again each time that something else changes: its letters are much slower to draw than to put. Each at whole dots */
enum { WORDS = 96, LONG = 96 };
static struct { char s[LONG]; int font, size, w, h, x, base; unsigned c, around, used, *dots; } word[WORDS];
static unsigned times_used;
static int font = WRITE_ARCHIVO;
void pen_font(int which) { font = which; }

float wide_of(const char *s, float size) { return hd_write(0, 0, 0, font, s, 0, 0, size * 0.688f * k, 0, 0, 0) / k; }
void text(float x, float middle, const char *s, float size, unsigned c, unsigned around)
{
    float cap = size * 0.688f * k, edge = around ? 3 * k : 0;
    int n, old = 0, i, j, x0, y0, size_is = (int)(cap * 64 + 0.5f);

    if (!*s || strlen(s) >= LONG) return;
    for (n = 0; n < WORDS; n++) {
        if (word[n].dots && word[n].font == font && word[n].size == size_is && word[n].c == c && word[n].around == around && !strcmp(word[n].s, s)) break;
        if (!word[n].dots ? word[old].dots != 0 : word[old].dots && word[n].used < word[old].used) old = n;
    }
    if (n == WORDS) {
        n = old;
        free(word[n].dots);
        word[n].x = (int)edge + 4, word[n].base = (int)(cap * 1.3f + edge) + 4;
        word[n].w = (int)hd_write(0, 0, 0, font, s, 0, 0, cap, 0, 0, 0) + 2 * word[n].x + 2, word[n].h = word[n].base + (int)(cap * 0.4f + edge) + 4;
        if (!(word[n].dots = calloc(word[n].w * word[n].h, 4))) return;
        strcpy(word[n].s, s), word[n].font = font, word[n].size = size_is, word[n].c = c, word[n].around = around;
        hd_write(word[n].dots, word[n].w, word[n].h, font, s, word[n].x, word[n].base, cap, c, around, edge);
    }
    word[n].used = ++times_used;
    x0 = (int)floorf(x * k + 0.5f) - word[n].x - left, y0 = (int)floorf(middle * k + cap / 2 + 0.5f) - word[n].base - top;
    for (j = y0 < 0 ? -y0 : 0; j < word[n].h && j + y0 < l->h; j++) for (i = x0 < 0 ? -x0 : 0; i < word[n].w && i + x0 < l->w; i++) {
        unsigned v = word[n].dots[j * word[n].w + i];
        if (v >> 24) over_dot(&l->dots[(j + y0) * l->w + i + x0], v | 0xFF000000u, (v >> 24) / 255.0f);
    }
}
void text_mid(float x, float middle, const char *s, float size, unsigned c, unsigned around) { text(x - wide_of(s, size) / 2, middle, s, size, c, around); }
void text_end(float x, float middle, const char *s, float size, unsigned c, unsigned around) { text(x - wide_of(s, size), middle, s, size, c, around); }

/* its seven corners to the right, turned; each dot's part of it is how far it is from the nearest side */
void arrow(float x, float y, float r, int way, unsigned fill, unsigned line)
{
    static const float at[7][2] = { { 1, 0 }, { 0.08f, 0.92f }, { 0.08f, 0.38f }, { -0.95f, 0.38f }, { -0.95f, -0.38f }, { 0.08f, -0.38f }, { 0.08f, -0.92f } };
    static const signed char ways[10][2] = { { 0, 0 }, { -1, 1 }, { 0, 1 }, { 1, 1 }, { -1, 0 }, { 0, 0 }, { 1, 0 }, { -1, -1 }, { 0, -1 }, { 1, -1 } };
    float c = ways[way][0], s = ways[way][1], big = c && s ? 0.70711f : 1, reach = r * 1.4f + 3;
    int i, j, a, b, all = (int)(reach * k) + 1, mx = (int)(x * k) - left, my = (int)(y * k) - top;

    for (j = my - all; j <= my + all; j++) for (i = mx - all; i <= mx + all; i++) {
        float X = (i + left + 0.5f) / k - x, Y = (j + top + 0.5f) / k - y, u = (X * c + Y * s) * big, v = (Y * c - X * s) * big, far = 1e9f, p;
        int in = 0;
        if (i < 0 || j < 0 || i >= l->w || j >= l->h) continue;
        for (a = 0, b = 6; a < 7; b = a++) {
            float ax = at[a][0] * r, ay = at[a][1] * r, ex = at[b][0] * r - ax, ey = at[b][1] * r - ay, t = ((u - ax) * ex + (v - ay) * ey) / (ex * ex + ey * ey), dx, dy;
            t = t < 0 ? 0 : t > 1 ? 1 : t;
            dx = u - ax - t * ex, dy = v - ay - t * ey;
            if (dx * dx + dy * dy < far) far = dx * dx + dy * dy;
            if ((ay > v) != (at[b][1] * r > v) && u < ex * (v - ay) / ey + ax) in = !in;
        }
        far = in ? -sqrtf(far) : sqrtf(far);
        p = 0.5f - (far - 2) * k;               /* with its line, 2 wide */
        if (p > 0) over_dot(&l->dots[j * l->w + i], line, p > 1 ? 1 : p);
        p = 0.5f - far * k;
        if (p > 0) over_dot(&l->dots[j * l->w + i], fill, p > 1 ? 1 : p);
    }
}

void title(const char *s)
{
    shape(25.5f, 30, 502.5f, 114, 42, LIGHT, 0, 0, 0, 960);           /* one over another, as the game's own: measured on it at 4x */
    shape(32.4f, 34.5f, 495.6f, 109.5f, 37.5f, WHITE, 0, 0, 0, 960);
    shape(57.75f, 39, 470.25f, 105, 33, LIGHT, 0, 0, 0, 960);
    text_mid(264, 74.3f, s, 45.4f, WHITE, 0);
}

int pen_part(LAYER *to, int x, int y, int h, float x0, float y0, float x1, float y1)
{
    int times = h > 1700 ? 2 : 1;

    l = to;
    k = h / times / 720.0f;
    left = (int)(x0 * k), top = (int)(y0 * k);
    if (!over_size(l, (int)(x1 * k) - left, (int)(y1 * k) - top)) return 0;
    l->times = times, l->x = x + left * times, l->y = y + top * times;
    return 1;
}

int pen_on(LAYER *to, int x, int y, int w, int h)
{
    int times = h > 1700 ? 2 : 1;

    l = to, left = top = 0;
    if (!over_size(l, w / times, h / times)) return 0;
    l->times = times, l->x = x, l->y = y;
    k = l->h / 720.0f;
    return 1;
}

void pen_more(LAYER *to)
{
    l = to, left = top = 0;
    k = l->h / 720.0f;
    l->fresh = 1;
}
