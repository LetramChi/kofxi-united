/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* sound.c - the sound: decodes CRI's ADX (music, voices and effects are all in it) and mixes the players, a frame's worth at a
 * time. It only listens: what the game sees of a player (cri.c) is counted in frames and does not depend on this. */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "options.h"
#include "point.h"
#include "effects.h"
#include "louder.h"

#define VOICES 32
typedef struct {
    int vol, pan[2], music;                 /* as the game put it */
    int on, paused, ch, block, c1, c2;
    const u8 *file;                         /* the ADX, whole */
    const short *plain;                     /* or plain samples, `total` of them */
    LOUDER louder;                          /* louder.h */
    float trim;                             /* how much louder or softer than it comes */
    float gain, echo;                       /* how loud it is, before its place; and how much of that goes to the echo */
    u32 pos, end, total, done;              /* bytes; samples */
    u32 loop_from, loop_to, loop_pos;       /* loop_to 0: it does not */
    int h1[2], h2[2], l1[2], l2[2], kept;   /* the last two samples of each channel, now and where the loop starts */
    float pcm[2][36];                       /* the last three samples of before, and up to 32 new ones */
    int n;                                  /* how many are in it */
    double at, step;
    float left[2], right[2];                /* how much of each channel goes to each side */
    float gl[2], gr[2];                     /* the same, on the way there: a sudden change clicks */
} VOICE;
static VOICE voices[VOICES];
static short out[SOUND_MOST][2];
static FILE *wav;
static u32 wav_bytes;

static u32 be32(const u8 *p) { return p[0] << 24 | p[1] << 16 | p[2] << 8 | p[3]; }
static u32 be16(const u8 *p) { return p[0] << 8 | p[1]; }

void sound_level(int i, int vol, const int pan[2])      /* tenths of a decibel; -15 to 15, or -128: where it belongs */
{
    VOICE *v = &voices[i];
    float g = vol <= -999 ? 0 : powf(10, (vol > 0 ? 0 : vol) / 200.0f);
    int c;

    v->vol = vol, v->pan[0] = pan[0], v->pan[1] = pan[1];
    g *= (v->music ? options.music : options.effects) / 10.0f * v->trim;
    v->gain = g;

    for (c = 0; c < 2; c++) {
        int p = pan[c] == -128 ? (v->ch == 2 ? (c ? 15 : -15) : 0) : pan[c] < -15 ? -15 : pan[c] > 15 ? 15 : pan[c];
        float a = (p + 15) / 30.0f * 1.5707963f;
        v->left[c] = g * cosf(a), v->right[c] = g * sinf(a);
    }
}

void sound_start(int i, const u8 *f, u32 size)          /* size 0: it is in memory, whole */
{
    VOICE *v = &voices[i];
    double w, a, b, c;
    u32 rate = be32(f + 8), first = be16(f + 2) + 4;
    int k;

    v->on = 0, v->plain = 0, v->trim = 1, v->louder = louder_of(0, 0, 0), v->echo = 0;
    if (be16(f) != 0x8000 || f[4] != 3 || f[6] != 4 || f[7] < 1 || f[7] > 2 || f[5] < 3 || !rate) return;
    v->file = f, v->ch = f[7], v->block = f[5], v->pos = first, v->total = be32(f + 12), v->done = 0;
    v->end = size ? size : first + (v->total + 31) / 32 * v->block * v->ch;
    /* the predictor, from the frequency in the header */
    w = cos(6.283185307179586 * be16(f + 16) / rate);
    a = sqrt(2.0) - w, b = sqrt(2.0) - 1.0;
    c = (a - sqrt((a + b) * (a - b))) / b;
    v->c1 = (int)floor(c * 2.0 * 4096.0), v->c2 = (int)floor(-(c * c) * 4096.0);
    k = f[18] == 4 ? 0x24 : 0x18;           /* where it says whether it repeats: from, its byte, to */
    v->loop_from = v->loop_to = 0;
    if ((f[18] == 3 || f[18] == 4) && first >= k + 20 && be32(f + k) == 1) v->loop_from = be32(f + k + 4), v->loop_to = be32(f + k + 12);
    if (v->loop_to <= v->loop_from) v->loop_to = 0;
    memset(v->h1, 0, sizeof v->h1), memset(v->h2, 0, sizeof v->h2), memset(v->pcm, 0, sizeof v->pcm);
    v->kept = 0, v->n = 3, v->at = 1, v->step = (double)rate / SOUND_RATE;
    v->gl[0] = -1;                          /* the first level, at once */
    v->paused = 0, v->on = 1;
}
void sound_start_plain(int i, const short *pcm, u32 n, u32 rate, float gain)
{
    VOICE *v = &voices[i];

    v->on = 0, v->echo = 0;
    if (!pcm || !n || !rate) return;
    v->plain = pcm, v->trim = gain, v->ch = 1, v->total = n, v->done = 0, v->loop_from = v->loop_to = 0;
    memset(v->pcm, 0, sizeof v->pcm);
    v->kept = 0, v->n = 3, v->at = 1, v->step = (double)rate / SOUND_RATE;
    v->gl[0] = -1;
    v->paused = 0, v->on = 1;
}
void sound_louder(int i, int character)     /* an effect of one of those of louder.h */
{
    VOICE *v = &voices[i];
    v->louder = louder_of(character, LOUDER_PS2, (float)(v->step * SOUND_RATE)), v->trim = LOUDER_ROOM;
    sound_level(i, v->vol, v->pan);
}
void sound_music(int i, int is) { voices[i].music = is; }      /* or one of the effects: they have volumes of their own */
void sound_volumes(void)                    /* the options have changed */
{
    int i;
    for (i = 0; i < VOICES; i++) if (voices[i].on) sound_level(i, voices[i].vol, voices[i].pan);
}
void sound_stop(int i) { voices[i].on = 0; }
void sound_effects_end(void)                /* what was sounding, but the music */
{
    int i;
    for (i = 0; i < VOICES; i++) if (!voices[i].music) voices[i].on = 0;
}
void sound_pause(int i, int on) { voices[i].paused = on; }

/* the next samples of each channel; 0: it is over */
static int more(VOICE *v)
{
    int c, i, n = 32;

    if (v->plain) {
        if (v->done >= v->total) return 0;
        if (v->done + n > v->total) n = v->total - v->done;
        for (i = 0; i < 3; i++) v->pcm[0][i] = v->pcm[0][v->n - 3 + i];
        for (i = 0; i < n; i++) v->pcm[0][3 + i] = v->plain[v->done + i];
        v->done += n, v->n = 3 + n;
        return 1;
    }
    if (v->loop_to && !v->kept && v->done == (v->loop_from & ~31u)) {
        memcpy(v->l1, v->h1, sizeof v->h1), memcpy(v->l2, v->h2, sizeof v->h2);
        v->loop_pos = v->pos, v->kept = 1;
    }
    if (v->loop_to && v->kept && v->done >= v->loop_to) {
        memcpy(v->h1, v->l1, sizeof v->h1), memcpy(v->h2, v->l2, sizeof v->h2);
        v->pos = v->loop_pos, v->done = v->loop_from & ~31u;
    }
    if (v->done >= v->total || v->pos + v->block * v->ch > v->end) return 0;
    for (c = 0; c < v->ch; c++) {
        const u8 *b = v->file + v->pos;
        int scale = (be16(b) & 0x1FFF) + 1, s1 = v->h1[c], s2 = v->h2[c];

        for (i = 0; i < 3; i++) v->pcm[c][i] = v->pcm[c][v->n - 3 + i];
        for (i = 0; i < 32; i++) {
            int d = b[2 + i / 2] >> (i & 1 ? 0 : 4) & 15, s;
            if (d & 8) d -= 16;
            s = d * scale + ((v->c1 * s1 + v->c2 * s2) >> 12);
            s = s < -32768 ? -32768 : s > 32767 ? 32767 : s;
            s2 = s1, s1 = s;
            v->pcm[c][3 + i] = louder(s, &v->louder);
        }
        v->h1[c] = s1, v->h2[c] = s2;
        v->pos += v->block;
    }
    if (v->loop_to && v->done + n > v->loop_to) n = v->loop_to - v->done;       /* it goes back inside a block */
    else if (v->done + n > v->total) n = v->total - v->done;
    v->done += n;
    v->n = 3 + n;
    return 1;
}

static void mix(VOICE *v, float (*m)[2], int n, float *to_echo)
{
    int c, k = n;
    float dl[2], dr[2];

    if (v->gl[0] < 0) memcpy(v->gl, v->left, sizeof v->gl), memcpy(v->gr, v->right, sizeof v->gr);
    for (c = 0; c < 2; c++) dl[c] = (v->left[c] - v->gl[c]) / n, dr[c] = (v->right[c] - v->gr[c]) / n;
    for (; k > 0; k--, m++) {
        int i;
        float f;

        while (v->at >= v->n - 2) {         /* between the samples 1 and 2 of the four it looks at */
            v->at -= v->n - 3;
            if (!more(v)) { v->on = 0; return; }
        }
        i = (int)v->at, f = v->at - i;
        for (c = 0; c < v->ch; c++) {
            const float *p = &v->pcm[c][i - 1];
            float s = f == 0 ? p[1] : p[1] + 0.5f * f * (p[2] - p[0] + f * (2 * p[0] - 5 * p[1] + 4 * p[2] - p[3] + f * (3 * (p[1] - p[2]) + p[3] - p[0])));
            v->gl[c] += dl[c], v->gr[c] += dr[c];
            (*m)[0] += s * v->gl[c], (*m)[1] += s * v->gr[c];
            if (to_echo && !c) to_echo[n - k] += s * v->gain * v->echo;
        }
        v->at += v->step;
    }
    memcpy(v->gl, v->left, sizeof v->gl), memcpy(v->gr, v->right, sizeof v->gr);
}

/* ---- the arcade board's echo ----
 * Its effects processor, with the program and the outputs of the cartridge (data/atomiswave). It works at 44,100 samples a second:
 * what goes in is taken at that pace, and what comes out is stretched back. */
static struct {
    int ready, any;
    long left;                              /* samples until its echoes are surely over */
    float l[16], r[16];                     /* how much of each of its outputs goes to each side */
    float in[SOUND_MOST];
    double at;
    float was[2], is[2];
} echo;

static u8 *whole(const char *name, long least, long *size)
{
    char path[80];
    FILE *f;
    u8 *b = 0;

    snprintf(path, sizeof path, "data/atomiswave/%s", name);
    if (!(f = fopen(path, "rb"))) return 0;
    if (!fseek(f, 0, SEEK_END) && (*size = ftell(f)) >= least && *size < 16 << 20 && (b = malloc(*size)) && (fseek(f, 0, SEEK_SET) || fread(b, 1, *size, f) != (size_t)*size)) free(b), b = 0;
    fclose(f);
    return b;
}

static void echo_load(void)                 /* the first program and the first way out, which is what the game asks the board for */
{
    enum { TABLES = 0x20 + 0x4F68 };        /* in the driver: 256 volumes, 64 sends, 128 pans and 32 places */
    long ps, os, ds;
    u8 *p = whole("FX_Program.fpb", 0x60, &ps), *o = p ? whole("FX_Output.fob", 20, &os) : 0, *d = o ? whole("manatee.drv", TABLES + 480, &ds) : 0;
    u32 at;
    int i;

    if (d && !memcmp(p, "SFPB", 4) && !memcmp(o, "SFOB", 4) && p[12] && o[12] && o[16] + 32 <= os &&
        (at = p[16] | p[17] << 8 | p[18] << 16 | (u32)p[19] << 24) + 0x40 + 0xC00 <= (u32)ps && d[TABLES] == 255 && d[TABLES + 256 + 63] == 15) {
        const u8 *send = d + TABLES + 256, *pan = send + 64, *place = pan + 128, *way = o + o[16];

        for (i = 0; i < 16; i++) {
            int s = send[(way[i * 2] & 15) * 4], q = pan[place[way[i * 2 + 1] & 31] & 127];
            float g = s ? powf(2.0f, -(15 - s) / 2.0f) : 0, c = (q & 15) == 15 ? 0 : powf(2.0f, -(q & 15) / 2.0f);
            echo.l[i] = q & 16 ? g : g * c, echo.r[i] = q & 16 ? g * c : g;
        }
        echo.ready = effects_program(p + at + 0x40, p[at + 0x20] & 3);
    }
    free(p), free(o), free(d);
}

void sound_echo(int i, int steps)
{
    static int tries;

    if (!echo.ready && tries < 200 && !(tries++ & 7)) echo_load();     /* the arcade's files may come later */
    voices[i].echo = powf(2.0f, steps / 2.0f);
}

static void echo_mix(float (*m)[2], int n)
{
    int i, k;

    if (echo.any) echo.left = 44100 * 10;
    if (!echo.ready || echo.left <= 0) { echo.any = 0; return; }
    for (i = 0; i < n; i++) {
        for (echo.at += 44100.0 / SOUND_RATE; echo.at >= 1; echo.at -= 1) {
            float in[16] = { echo.any ? echo.in[i] : 0 }, out[16];

            effects_run(in, out);
            memcpy(echo.was, echo.is, sizeof echo.was), echo.is[0] = echo.is[1] = 0, echo.left--;
            for (k = 0; k < 16; k++) echo.is[0] += out[k] * echo.l[k], echo.is[1] += out[k] * echo.r[k];
        }
        for (k = 0; k < 2; k++) m[i][k] += echo.was[k] + (echo.is[k] - echo.was[k]) * (float)echo.at;
    }
    echo.any = 0;
}

/* what is heard in this frame; extra: samples more or fewer, so as to keep pace with the sound card */
int sound_frame(const short **data, int extra)
{
    static float m[SOUND_MOST][2];
    static double rest;
    int n, i, k;

    rest += SOUND_RATE * 1001 / 60000.0;
    n = (int)rest, rest -= n, n += extra;
    memset(m, 0, n * sizeof *m);
    for (i = 0; i < VOICES; i++) if (voices[i].on && !voices[i].paused) {
        int with = voices[i].echo > 0 && options.reverb && echo.ready;
        if (with && !echo.any) memset(echo.in, 0, sizeof echo.in), echo.any = 1;
        mix(&voices[i], m, n, with ? echo.in : 0);
    }
    echo_mix(m, n);
    for (i = 0; i < n; i++) for (k = 0; k < 2; k++) {
        float v = m[i][k] * 0.8f;           /* room for several at once */
        out[i][k] = v > 32767 ? 32767 : v < -32768 ? -32768 : (short)lrintf(v);
    }
    if (wav) fwrite(out, 4, n, wav), wav_bytes += n * 4;
    *data = out[0];
    return n;
}

/* ---- tests: a recording of all that is heard ---- */
static void wav_head(void)
{
    u32 h[11] = { 0x46464952, 36 + wav_bytes, 0x45564157, 0x20746D66, 16, 0x00020001, SOUND_RATE, SOUND_RATE * 4, 0x00100004, 0x61746164, wav_bytes };
    fseek(wav, 0, SEEK_SET), fwrite(h, 4, 11, wav);
}
static void wav_close(void) { wav_head(), fclose(wav); }
void sound_record(const char *file) { if ((wav = fopen(file, "wb"))) wav_head(), atexit(wav_close); }

void sound_state(PART *part) { part(voices, sizeof voices); }
