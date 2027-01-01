/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* sound.c - the sound driver's one-shots (sd*), CRI's streams (ADXT_*) and the mixer.
 *
 * The board has a chip with 64 channels and a driver of Sega's running on it. The game uses two
 * things: 32 one-shots, each a sample of a bank with a small header that is the chip's own registers
 * for the channel, and 6 ADX players (music and voices). Both are mixed here, a frame's worth at the
 * end of each frame, so what the game asks (is it over?) depends on frames and not on the machine.
 *
 * How loud a one-shot is comes from the driver (manatee.drv, in the cartridge): the level its bank gives it and
 * the volume the game asks for are added, not multiplied, and a table of the driver's turns the sum into the
 * chip's steps of attenuation; the direct level and the pan have tables of their own. They are read from there.
 *
 * Some one-shots (long shouts, the big hits) go to the chip's effects processor too, that gives them reverberation:
 * effects.c. The music and the players' voices do not: CRI's library leaves them out of it. */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "system.h"
#include "sound.h"
#include "options.h"
#include "effects.h"
#include "louder.h"
#include "point.h"
#include "united.h"

#define RATE 44100

/* ---- one-shots ---- */
#define BANKS 32
#define SHOTS 32
#define SOSB 0x42534F53                 /* the kind of bank a one-shot plays from */
#define SFPB 0x42504653                 /* of the programs for the effects processor */
#define SFOB 0x424F4653                 /* and of where what comes out of it goes */

typedef struct { unsigned char *data; unsigned long size, got; int whose; } BANK;          /* whose: the character that has it as an effect, louder.h */
typedef struct { unsigned char *src; unsigned long size; } BLOCK;       /* what is sent to the driver */

typedef struct {
    short *pcm;                         /* decoded */
    long n, loop;                       /* samples; where it goes back to, or -1 */
    double at, step;
    float vol, vol_to, vol_step;        /* 0 to 255; 128 is the bank's own level */
    int level, pan;                     /* 0 to 255; 128 too */
    int own_vol, own_level, own_pan;    /* what the bank says */
    int fx, fx_in;                      /* how much of it goes to the effects processor, 0 to 15, and to which input */
    float env, env_step;                /* its attack, and its release once stopped */
    int on, stopping;
    int mute;                           /* it goes on from the training point, but is not heard */
} SHOT;

/* what is played does not change: the sound and the moments that are kept (point.c, back.c) have the same one, and the last lets it go */
#define HEAD 16
static void *shared(unsigned long n)
{
    unsigned char *p = calloc(1, n + HEAD);
    if (p) *(long *)p = 1;
    return p ? p + HEAD : 0;
}
static void *share(void *p) { if (p) ++*(long *)((char *)p - HEAD); return p; }
static void leave(void *p) { if (p && !--*(long *)((char *)p - HEAD)) free((char *)p - HEAD); }

static BANK banks[BANKS];
static int held(const unsigned char *data);             /* some point has it */
static BANK fx_banks[2];                /* the programs and the outputs */
static BLOCK blocks[16];
static SHOT shots[SHOTS];

void *gdFsOpen(const char *name, void *dir);
long gdFsClose(void *h);
long gdFsRead(void *h, long n, void *buf);
long gdFsGetFileSize(void *h, long *bytes);

/* ---- the driver's tables ---- */
static struct {
    unsigned char tl[256];              /* 0 to 255, how loud: in steps of 3/8 of a decibel to take off */
    unsigned char send[64];             /* 0 to 63: in the chip's 0 to 15, of 3 decibels each */
    unsigned char pan[128];             /* left to right: in the chip's */
    unsigned char place[32];            /* the chip's pan: from left to right */
} driver;

static int within(int v, int most) { return v < 0 ? 0 : v > most ? most : v; }

static void driver_tables(void)
{
    enum { AT = 0x20 + 0x4F68, SIZE = 256 + 64 + 128 + 32 };
    static int done;
    unsigned char *f = 0;
    long size = 0;
    void *h;
    int i;

    if (done) return;
    done = 1;
    if ((h = gdFsOpen("manatee.drv", 0))) {
        gdFsGetFileSize(h, &size);
        if (size >= AT + SIZE && (f = calloc(1, size + 4096))) gdFsRead(h, (size + 2047) / 2048, f);
        gdFsClose(h);
    }
    if (f && f[AT] == 255 && f[AT + 255] == 0 && f[AT + 256] == 0 && f[AT + 256 + 63] == 15) {
        memcpy(&driver, f + AT, SIZE);
    } else {                            /* much the same */
        for (i = 0; i < 256; i++) driver.tl[i] = i ? within((int)(-160 * log10(i / 255.0)), 255) : 255;
        for (i = 0; i < 64; i++) driver.send[i] = (int)(15 * sqrt(i / 63.0) + 0.5);
        for (i = 0; i < 128; i++) driver.pan[i] = i < 48 ? 16 + (47 - i) / 5 + 1 : i < 80 ? 0 : (i - 80) / 5 + 1;
        for (i = 0; i < 32; i++) driver.place[i] = i < 16 ? 64 + i * 4 : 64 - (i - 16) * 4;
        fprintf(stderr, "manatee.drv is not as expected: the sounds may not be as loud as they should\n");
    }
    free(f);
}

long sdMemBlkCreate(long *h)
{
    static int next;
    next = (next + 1) & 15;
    if (!next) next = 1;
    *h = next;
    return 0;
}

long sdMemBlkSetPrm(long h, void *src, long size, void *func, void *arg)
{
    blocks[h & 15].src = src;
    blocks[h & 15].size = size;
    return 0;
}

long sdMemBlkGetStat(long h, long *stat) { *stat = 1; return 0; }       /* 1: it is all sent */

/* that bank is an effect of this character's: those that come from the PS2 version are lower than the rest */
void port_effect_of(long ch, long num) { banks[num & (BANKS - 1)].whose = ch; }

/* a row of its table of sounds, as it is to be played: those characters' say too little */
unsigned char *port_row_louder(unsigned char *mine, unsigned char *row, long ch)
{
    if (!louder_who(ch) || row[2] < 3 || row[2] > 4) return row;
    memcpy(mine, row, 6);
    mine[4] = louder_level(row[4]);
    return mine;
}

/* a bank can come in pieces, one a call: its header says how long it is */
long sdBankDownloadEx(long h, long kind, long num)
{
    BLOCK *s = &blocks[h & 15];
    BANK *b = &banks[num & (BANKS - 1)];
    unsigned long n;

    if (!s->src) return 0;
    if (kind == SFPB || kind == SFOB) {     /* small, and always whole */
        BANK *f = &fx_banks[kind == SFOB];
        if (memcmp(s->src, kind == SFPB ? "SFPB" : "SFOB", 4) || s->size < 20) return 0;
        n = *(unsigned long *)(s->src + 8);
        if (n > s->size) return 0;
        free(f->data);
        f->size = f->got = 0;
        if (!(f->data = malloc(n))) return -1;
        memcpy(f->data, s->src, n);
        f->size = f->got = n;
        return 0;
    }
    if (kind != SOSB) return 0;
    if (!b->data || b->got >= b->size) {
        if (memcmp(s->src, "SOSB", 4)) return 0;
        if (!held(b->data)) free(b->data);
        b->size = *(unsigned long *)(s->src + 8);
        b->data = calloc(1, b->size + 4);
        b->got = 0;
        b->whose = 0;
        if (!b->data) return -1;
    }
    n = b->size - b->got < s->size ? b->size - b->got : s->size;
    memcpy(b->data + b->got, s->src, n);
    b->got += n;
    return 0;
}

long sdBankDownload(long h, long kind, long num) { return sdBankDownloadEx(h, kind, num); }

/* the chip's 4-bit samples (Yamaha's ADPCM) */
static void adpcm(const unsigned char *p, short *d, long n)
{
    static const int scale[8] = { 230, 230, 230, 230, 307, 409, 512, 614 };
    long i;
    int v = 0, step = 127;

    for (i = 0; i < n; i++) {
        int c = p[i >> 1] >> (i & 1) * 4 & 15, k = step * ((c & 7) * 2 + 1) / 8;
        v += c & 8 ? -k : k;
        v = v < -32768 ? -32768 : v > 32767 ? 32767 : v;
        step = step * scale[c & 7] >> 8;
        step = step < 127 ? 127 : step > 24576 ? 24576 : step;
        d[i] = v;
    }
}

/* seconds the chip takes to go through its 96 dB at a rate of 0-31 (doubled, as KRS is off) */
static float slope(int rate)
{
    if (rate >= 31) return 0.002f;
    if (rate < 2) return 1000.0f;
    return 118.2f / powf(2.0f, (rate * 2 - 2) / 4.0f);
}

long sdShotPlay(long h, signed char bank, signed char no, signed char prio)
{
    SHOT *s = &shots[h & (SHOTS - 1)];
    BANK *b = &banks[bank & (BANKS - 1)];
    unsigned long at, from;
    unsigned short *r;                  /* the channel's registers */
    long n, end;
    int kind;

    s->on = 0;
    if (!b->data || b->got < b->size || (unsigned char)no >= *(unsigned long *)(b->data + 12)) return -1;
    at = ((unsigned long *)(b->data + 16))[(unsigned char)no];
    if (at + 64 > b->size) return -1;
    r = (unsigned short *)(b->data + at + 4);
    from = (r[0] & 0x7F) << 16 | r[1];
    kind = r[0] >> 7 & 3;               /* 0 16 bits, 1 8 bits, 2 and 3 4 bits */
    n = r[3];
    end = from + (kind == 0 ? n * 2 : kind == 1 ? n : (n + 1) / 2);
    if (end > (long)b->size) {
        if (from >= b->size) return -1;
        n = kind == 0 ? (b->size - from) / 2 : kind == 1 ? b->size - from : (b->size - from) * 2;
    }
    leave(s->pcm);
    if (!(s->pcm = shared((n + 2) * sizeof *s->pcm))) return -1;
    if (kind == 0) memcpy(s->pcm, b->data + from, n * 2);
    else if (kind == 1) for (end = 0; end < n; end++) s->pcm[end] = (signed char)b->data[from + end] * 256;
    else adpcm(b->data + from, s->pcm, n);
    s->n = n;
    s->loop = r[0] & 0x200 && r[2] < n ? r[2] : -1;
    s->pcm[n] = s->loop >= 0 ? s->pcm[s->loop] : 0;
    s->pcm[n + 1] = s->loop >= 0 ? s->pcm[s->loop + 1 < n ? s->loop + 1 : s->loop] : 0;
    s->at = 0;
/* the note (60 is 44100 Hz) the sample was recorded as, and 256ths of a semitone: all of the
     * game's give a round rate, 22000, 18000, 24000... */
    s->step = floor(pow(2.0, (60 - (r[20] & 0xFF) + (signed char)(r[20] >> 8) / 256.0) / 12.0) * 16777216 + 0.5) / 16777216;    /* pow() is not the same to the last bit in every PC */
    if (louder_who(b->whose)) {
        LOUDER k = louder_of(b->whose, LOUDER_ARCADE, (float)(s->step * 44100));
        for (end = 0; end < n; end++) s->pcm[end] = (short)louder(s->pcm[end], &k);
        s->pcm[n] = s->pcm[n + 1] = 0;
        if (s->loop >= 0) s->pcm[n] = s->pcm[s->loop], s->pcm[n + 1] = s->pcm[s->loop + 1 < n ? s->loop + 1 : s->loop];
    }
    s->own_vol = 255 - (r[10] >> 8);
    s->own_level = r[9] >> 8 & 15;
    s->own_pan = driver.place[r[9] & 31];
    s->fx = driver.send[r[8] >> 4 & 15 ? (r[8] >> 4 & 15) * 4 : 0];
    s->fx_in = r[8] & 15;
    s->env = (r[4] & 31) >= 31 ? 1.0f : 0.0f;
    s->env_step = 1.0f / (slope(r[4] & 31) * 0.4f * RATE);
    s->stopping = 0;
    s->mute = 0;
    s->on = 1;
    return 0;
}

long sdShotStop(long h)
{
    SHOT *s = &shots[h & (SHOTS - 1)];

    if (s->on && !s->stopping) {        /* let it go in a few milliseconds, not to click */
        s->stopping = 1;
        s->env_step = -1.0f / (0.004f * RATE);
    }
    return 0;
}

long sdShotSetVol(long h, signed char vol, long ms)
{
    SHOT *s = &shots[h & (SHOTS - 1)];

    s->vol_to = vol + 128;
    if (ms <= 0) s->vol = s->vol_to;
    s->vol_step = ms <= 0 ? 0 : (s->vol_to - s->vol) / (ms * (RATE / 1000.0f));
    return 0;
}

long sdShotSetDrctLev(long h, signed char lev) { shots[h & (SHOTS - 1)].level = lev + 128; return 0; }

long sdShotSetPan(long h, signed char pan, long ms) { shots[h & (SHOTS - 1)].pan = pan + 128; return 0; }

long sdShotResetPrm(long h)
{
    SHOT *s = &shots[h & (SHOTS - 1)];
    s->vol = s->vol_to = s->level = s->pan = 128;
    s->vol_step = 0;
    return 0;
}

long sdShotOpen(long *h)
{
    static long n;
    driver_tables();
    *h = n++ & (SHOTS - 1);
    sdShotResetPrm(*h);
    return 0;
}

/* how many samples it has played, and whether it still does */
long sdShotGetStat(long h, long *st)
{
    SHOT *s = &shots[h & (SHOTS - 1)];
    st[3] = (long)s->at + 1;
    st[4] = 0;
    st[5] = 0;
    st[6] = s->on;
    return 0;
}

long sdShotStopAll(void) { int i; for (i = 0; i < SHOTS; i++) sdShotStop(i); return 0; }
long sdShotCloseAll(void) { return sdShotStopAll(); }
long sdSndStopAll(void) { return sdShotStopAll(); }

/* ---- the effects processor ---- */
static struct { int on; long left; float l[16], r[16]; } fx;        /* left: samples until its echoes are surely over */

long sdSndClearFxPrg(void)
{
    fx.on = 0;
    effects_none();
    return 0;
}

/* a program, and one of the ways of putting out what it gives: a level and a pan for each of its 16 outputs */
long sdSndSetFxPrg(signed char prg, signed char way)
{
    unsigned char *p = fx_banks[0].data, *o = fx_banks[1].data;
    unsigned long at;
    int i;

    sdSndClearFxPrg();
    if (!p || !o || prg < 0 || way < 0 || prg >= p[12] || way >= o[12]) return 0;
    at = 16 + prg * 4;
    if (at + 4 > fx_banks[0].size || (at = *(unsigned long *)(p + at)) + 0x40 + 0xC00 > fx_banks[0].size) return 0;
    if (o[16] + (way + 1) * 32UL > fx_banks[1].size) return 0;
    o += o[16] + way * 32;
    driver_tables();
    for (i = 0; i < 16; i++) {
        int send = driver.send[(o[i * 2] & 15) * 4], pan = driver.pan[driver.place[o[i * 2 + 1] & 31]];
        float g = send ? powf(2.0f, -(15 - send) / 2.0f) : 0, c = (pan & 15) == 15 ? 0 : powf(2.0f, -(pan & 15) / 2.0f);
        fx.l[i] = pan & 16 ? g : g * c;
        fx.r[i] = pan & 16 ? g * c : g;
    }
    fx.left = 0;
    fx.on = effects_program(p + at + 0x40, p[at + 0x20] & 3);
    return 0;
}

/* what the driver does that has no use here */
#define NOTHING(name) long name(void) { return 0; }
NOTHING(sdMemBlkDestroy)
NOTHING(sdMemBlkDestroyAll)
NOTHING(sdMemBlkSetTransferMode)
NOTHING(sdLibInit)
NOTHING(sdDrvInit)
NOTHING(sdSysHostCmdBufFlush)
NOTHING(sdSysSetSlotNum)
NOTHING(sdBankDownloadSetDivSz)
NOTHING(sdMltDownload)
NOTHING(sdMltDownloadEx)
NOTHING(sdMidiCloseAll)
NOTHING(sdDrvCheckExecute)
NOTHING(sdSndSetPanMode)
NOTHING(sdPstmCloseAll)
NOTHING(sdShotClose)
NOTHING(sdSndMemBlockClear)
NOTHING(sdSndMemBlockFree)

/* ---- the board's test tune ----
 * TestSound.mlt has only a score: two notes, C and G, over and over. The cartridge brings no
 * instrument for it, so here it is a plain bell. */
static struct { int on; long at; float l, r, vol; } tune = { 0, 0, 1, 1, 1 };

static void mix_tune(float (*m)[2], int n)
{
    static const float hz[2] = { 523.25f, 392.0f };
    const long note = RATE * 6 / 10;

    for (; n > 0; n--, m++, tune.at++) {
        long i = tune.at % note;
        float t = (float)i / RATE, w = 6.2831853f * hz[tune.at / note & 1] * t, v;

        v = (sinf(w) + 0.3f * sinf(2 * w)) * expf(-4 * t) * 26000 * tune.vol;
        if (i < 200) v *= i / 200.0f;
        if (note - i < 200) v *= (note - i) / 200.0f;
        (*m)[0] += v * tune.l;
        (*m)[1] += v * tune.r;
    }
}

long sdMidiOpen(long *h) { *h = 1; return 0; }
long sdMidiClose(long h) { tune.on = 0; return 0; }
long sdMidiSeqStop(long h) { tune.on = 0; return 0; }
long sdMidiSeqPlay(long h, signed char bank, signed char no, signed char prio) { tune.on = 1; tune.at = 0; return 0; }

long sdMidiSetPan(long h, signed char pan, long ms)
{
    tune.l = pan > 0 ? 1 - pan / 127.0f : 1;
    tune.r = pan < 0 ? 1 + pan / 127.0f : 1;
    return 0;
}

/* only the board's menu uses it: the game puts the operator's volume in each sound */
long sdSndSetMasterVol(signed char vol) { tune.vol = vol / 15.0f; return 0; }

/* the driver comes inside the library: here there is none, but the menu copies it */
long sdDrvGetBuildinImage(const void **p, long *size, void *version)
{
    static const char none[32];
    *p = none;
    *size = sizeof none;
    return 0;
}

long sdSysFinish(void)
{
    tune.on = 0;
    return sdShotStopAll();
}

/* ---- ADX ---- */
enum { STOP = 0, PREP = 2, PLAYING = 3, PLAYEND = 5 };

typedef struct {
    int used, stat, wait, mute;         /* wait: frames in PREP */
    char name[24];
    long tenths;                        /* its volume, in tenths of a decibel */
    float gain;
    unsigned char *file;
    long size, pos, start;              /* bytes */
    int ch, rate, block, c1, c2;
    int h1[2], h2[2];                   /* the last two samples of each channel */
    long total, done;                   /* samples */
    long loop_from, loop_to, loop_pos;  /* loop_to 0: it does not */
    int l1[2], l2[2], kept;             /* h1 and h2 at the loop's start */
    short pcm[2][36];                   /* what is decoded: the last four and 32 new ones */
    int n;                              /* how many are in it, less two: the game sees each one end when it always did */
    double at, step;
    LOUDER louder;                      /* louder.h */
} ADXT;

static ADXT players[8];
static ADXT better;                     /* the same tune as the first one's, from the PS2 version */
static void better_start(const char *name);
static void *file_kept(const char *name, long *size);        /* some moment has it: it was read already */
static void better_stop(void);
static int adx_open(ADXT *p, unsigned char *f);

static unsigned be16(const unsigned char *p) { return p[0] << 8 | p[1]; }
static long be32(const unsigned char *p) { return (long)be16(p) << 16 | be16(p + 2); }

void ADXT_Init(void) {}
void ADXT_Finish(void) {}
void ADXT_EntryErrFunc(void (*func)(void *obj, char *msg), void *obj) {}
void ADXT_SetAutoRcvr(ADXT *p, long on) {}
long ADXT_GetErrCode(ADXT *p) { return 0; }
void ADXT_ClearErrCode(ADXT *p) {}
long ADXT_GetStat(ADXT *p) { return p->stat; }
long ADXT_GetOutVol(ADXT *p) { return p->tenths; }

void *ADXT_Create(long channels, void *work, long size)
{
    int i;
    for (i = 0; i < 8; i++) {
        if (!players[i].used) {
            memset(&players[i], 0, sizeof players[i]);
            players[i].used = 1;
            players[i].gain = 1.0f;
            return &players[i];
        }
    }
    return 0;
}

void ADXT_Stop(ADXT *p)
{
    if (p == players) better_stop();
    leave(p->file);
    p->file = 0;
    p->stat = STOP;
}

void ADXT_Destroy(ADXT *p)
{
    if (p) {
        ADXT_Stop(p);
        p->used = 0;
    }
}

void ADXT_SetOutVol(ADXT *p, long tenths)
{
    p->tenths = tenths < -999 ? -999 : tenths > 0 ? 0 : tenths;
    p->gain = p->tenths <= -999 ? 0.0f : powf(10.0f, p->tenths / 200.0f);
}

void ADXT_StartFname(ADXT *p, const char *name)
{
    long size = 0;
    unsigned char *f = file_kept(name, &size);
    void *h = f ? 0 : gdFsOpen(name, 0);

    ADXT_Stop(p);
    if (!h && !f) return;
    snprintf(p->name, sizeof p->name, "%s", name);
    if (h) {
        gdFsGetFileSize(h, &size);
        if ((f = shared(size + 4096))) gdFsRead(h, (size + 2047) / 2048, f);
        gdFsClose(h);
    }
    p->size = size;
    if (!f || !adx_open(p, f)) leave(f);
    else if (p == players) better_start(name);
    else if (!strncmp(name, "ADXEA", 5)) p->louder = louder_of((int)(strtoul(name + 3, 0, 16) - 0xEA00) / 16 + 41, LOUDER_ARCADE_FILES, p->rate);      /* disc.c: 16 numbers each */
}

/* ---- the PS2 version's music ----
 * It is the same recordings at 48,000 Hz, where the cartridge's are at 24,000, and an arranged version of each. With the PS2
 * version's files there, they are what is heard. The cartridge's tune still plays, in silence: when it ends is what the game sees. */
static const struct { unsigned short adx; short piece, tenths; } tunes[] = {        /* ADXnnnn.ADX; its piece of KOFXIBGM.AFS, the arranged one is the next; and tenths of a decibel to sound as loud */
    { 0x0055, 173, 43 },
    { 0x0056, 201, 20 },
    { 0x0057, 207, 22 },
    { 0x0058, 211, 9 },
    { 0x0059, 229, 33 },
    { 0x005A, 237, 9 },
    { 0x0080, 209, 16 },
    { 0x0081, 197, 20 },
    { 0x0082, 199, 35 },
    { 0x0083, 203, 11 },
    { 0x0084, 231, 0 },
    { 0x00AD, 221, 13 },
    { 0x00AE, 241, 30 },
    { 0x00AF, 223, 0 },
    { 0x00B0, 243, 0 },
    { 0x00B1, 205, 3 },
    { 0x00B2, 177, 14 },
    { 0x00B3, 227, 13 },
    { 0x0129, 239, 1 },
    { 0x012A, 215, 10 },
    { 0x012B, 233, 0 },
    { 0x014F, 219, 8 },
    { 0x0150, 217, 10 },
    { 0x0151, 175, 30 },
    { 0x0152, 213, 12 },
    { 0x0153, 225, 1 },
    { 0x0155, 179, 41 },
    { 0x0156, 181, 35 },
    { 0x0157, 183, 34 },
    { 0x0158, 185, 23 },
    { 0x0159, 187, 14 },
    { 0x015A, 189, 22 },
    { 0x015B, 191, 41 },
    { 0x015C, 193, 4 },
    { 0x015D, 195, 2 },
    { 0x015E, 235, 21 },
    { 0x0166, 245, 25 },
};

static int better_version = -1;         /* the option, as it was when the tune started */

/* n bytes of KOFXIBGM.AFS; `at` is the start of a sector if they are more than one, and `to` has room up to the end of the last. 0: it is not there */
static int afs_read(unsigned long at, unsigned long n, unsigned char *to)
{
    static int there;                   /* -1: no */
    unsigned char one[2048];
#ifdef KOFXI_UNITED
    static unsigned long sector, size;

    if (!there) there = united && united->find && united->find("DATA/ZDX/KOFXIBGM.AFS", &sector, &size) ? 1 : -1;
    if (there < 0 || at + n > size) return 0;
    if (at % 2048 == 0 && n >= 2048) return united->read(sector + at / 2048, (n + 2047) / 2048, to);
    if (at / 2048 != (at + n - 1) / 2048 || !united->read(sector + at / 2048, 1, one)) return 0;
    memcpy(to, one + at % 2048, n);
    return 1;
#else
    static FILE *f;                     /* alone: the file, put in the data folder */

    if (!there) {
        char path[600];
        snprintf(path, sizeof path, "%s/KOFXIBGM.AFS", port_data);
        there = (f = fopen(path, "rb")) ? 1 : -1;
    }
    (void)one;
    return there > 0 && !fseek(f, at, SEEK_SET) && fread(to, 1, n, f) == n;
#endif
}

static void better_stop(void)
{
    leave(better.file);
    better.file = 0, better.stat = STOP;
}

static void better_start(const char *name)
{
    unsigned char head[8], entry[8], *f;
    unsigned long number = 0, at, size, count;
    int i;

    better_stop();
    better_version = options.music_version;
    if ((name[0] | 32) != 'a' || (name[1] | 32) != 'd' || (name[2] | 32) != 'x') return;
    number = strtoul(name + 3, 0, 16);
    for (i = 0; i < (int)(sizeof tunes / sizeof *tunes) && tunes[i].adx != number; i++) {}
    if (i == (int)(sizeof tunes / sizeof *tunes) || !afs_read(0, 8, head) || memcmp(head, "AFS", 4)) return;
    count = head[4] | head[5] << 8 | head[6] << 16 | (unsigned long)head[7] << 24;
    number = tunes[i].piece + (options.music_version == 1);
    if (number >= count || !afs_read(8 + 8 * number, 8, entry)) return;
    at = entry[0] | entry[1] << 8 | entry[2] << 16 | (unsigned long)entry[3] << 24;
    size = entry[4] | entry[5] << 8 | entry[6] << 16 | (unsigned long)entry[7] << 24;
    if (size < 64 || size > 64 << 20) return;
    snprintf(better.name, sizeof better.name, "BGM%lu", number);
    if (!(f = file_kept(better.name, &better.size))) {
        if (!(f = shared(size + 4096))) return;
        better.size = size;
        if (!afs_read(at, size, f)) { leave(f); return; }
    }
    if (!adx_open(&better, f)) { leave(f); return; }
    better.gain = powf(10.0f, tunes[i].tenths / 200.0f);
    better.stat = PLAYING;
}

void sound_music_changed(void)          /* the option: the tune that sounds, from its start in the other version */
{
    if (players[0].used && (players[0].stat == PREP || players[0].stat == PLAYING)) better_start(players[0].name);
}

static int adx_open(ADXT *p, unsigned char *f)
{
    double w, a, b, c;
    int k = f[18] == 4 ? 36 : 24;       /* where it says whether it repeats: from where, its byte, to where */

    if (p->size < 64 || be16(f) != 0x8000 || f[4] != 3 || f[6] != 4 || f[7] < 1 || f[7] > 2 || f[5] < 3 || !be32(f + 8)) return 0;
    p->file = f;
    p->start = p->pos = be16(f + 2) + 4;
    p->block = f[5];
    p->ch = f[7];
    p->rate = be32(f + 8);
    p->total = be32(f + 12);
    /* the predictor, from the frequency in the header */
    w = cos(6.283185307179586 * be16(f + 16) / p->rate);
    a = sqrt(2.0) - w;
    b = sqrt(2.0) - 1.0;
    c = (a - sqrt((a + b) * (a - b))) / b;
    p->c1 = (int)floor(c * 2.0 * 4096.0);
    p->c2 = (int)floor(-(c * c) * 4096.0);
    p->loop_to = p->loop_from = 0;
    if (f[18] == 3 ? p->start > 44 && be16(f + 22) : f[18] == 4 && p->start >= k + 20 && be32(f + k) == 1) {
        p->loop_from = be32(f + k + 4);
        p->loop_to = be32(f + k + 12);
    }
    if (p->loop_to <= p->loop_from || p->loop_to > p->total) p->loop_to = 0;
    memset(p->h1, 0, sizeof p->h1);
    memset(p->h2, 0, sizeof p->h2);
    memset(p->pcm, 0, sizeof p->pcm);
    p->kept = 0;
    p->done = 0;
    p->n = 2;
    p->at = 1;
    p->step = (double)p->rate / RATE;
    p->louder = louder_of(0, 0, 0);
    p->stat = PREP;
    p->mute = 0;
    p->wait = 2;
    return 1;
}

/* the next 32 samples of each channel; 0 at the end of the file */
static int more(ADXT *p)
{
    int c, i, n = 32;

    if (p->loop_to && !p->kept && p->done == (p->loop_from & ~31L)) {
        memcpy(p->l1, p->h1, sizeof p->h1);
        memcpy(p->l2, p->h2, sizeof p->h2);
        p->loop_pos = p->pos;
        p->kept = 1;
    }
    if (p->loop_to && p->done >= p->loop_to && p->kept) {
        memcpy(p->h1, p->l1, sizeof p->h1);
        memcpy(p->h2, p->l2, sizeof p->h2);
        p->pos = p->loop_pos;
        p->done = p->loop_from & ~31L;
    }
    if (p->done >= p->total || p->pos + p->block * p->ch > p->size) return 0;
    for (c = 0; c < p->ch; c++) {
        const unsigned char *b = p->file + p->pos;
        int scale = (be16(b) & 0x1FFF) + 1, s1 = p->h1[c], s2 = p->h2[c];

        for (i = 0; i < 4; i++) p->pcm[c][i] = p->pcm[c][p->n - 2 + i];
        for (i = 0; i < 32; i++) {
            int d = b[2 + i / 2] >> (i & 1 ? 0 : 4) & 15, v;
            if (d & 8) d -= 16;
            v = d * scale + ((p->c1 * s1 + p->c2 * s2) >> 12);
            v = v < -32768 ? -32768 : v > 32767 ? 32767 : v;
            s2 = s1;
            s1 = v;
            p->pcm[c][4 + i] = (short)louder(v, &p->louder);
        }
        p->h1[c] = s1;
        p->h2[c] = s2;
        p->pos += p->block;
    }
    if (p->loop_to && p->done + n > p->loop_to) n = p->loop_to - p->done;       /* it goes back inside a block */
    else if (p->done + n > p->total) n = p->total - p->done;
    p->done += n;
    p->n = 2 + n;
    return 1;
}

/* ---- the mixer ---- */
static short out[2048][2];
static FILE *wav;
static unsigned long wav_bytes;

static float to_fx[2048][16];
static double left;                     /* of a sample, from one frame to the next */

/* between b and c, f of the way: a curve through the four, as the PS2 version's mixer does. A straight line dulls the sound */
static float curve(float a, float b, float c, float d, float f)
{
    return f == 0 ? b : b + 0.5f * f * (c - a + f * (2 * a - 5 * b + 4 * c - d + f * (3 * (b - c) + d - a)));
}

/* m 0: nobody listens, but it goes on all the same */
static void mix_shot(SHOT *s, float (*m)[2], int n)
{
    float (*e)[16] = m && s->fx && fx.on && options.reverb ? to_fx : 0, wet = powf(2.0f, -(15 - s->fx) / 2.0f), g0 = 0;
    int pan = driver.pan[within(s->own_pan + s->pan - 128, 127)], send = driver.send[within(s->own_level * 4 + s->level / 2 - 64, 63)], was = -1;
    float l = 1, r = 1, c = (pan & 15) == 15 ? 0 : powf(2.0f, -(pan & 15) / 2.0f), g = 0;

    if (pan & 16) r = c; else l = c;                    /* the chip only turns one side down */
    for (; n > 0; n--) {
        if (m && (int)s->vol != was) {                       /* steps of 3/8 of a decibel, and of 3 */
            int tl = driver.tl[within(s->own_vol + 2 * (was = (int)s->vol) - 256, 255)];
            g0 = tl < 255 ? powf(2.0f, -tl / 16.0f) * options.effects / 10 : 0;
            g = send ? g0 * powf(2.0f, -(15 - send) / 2.0f) : 0;
        }
        if (m) {
            long i = (long)s->at;
            float f = (float)(s->at - i), v = curve(s->pcm[i ? i - 1 : 0], s->pcm[i], s->pcm[i + 1], s->pcm[i + 2], f) * s->env;

            if (s->mute) v = 0;
            if (e) (*e++)[s->fx_in] += v * g0 * wet;        /* before its level and its pan */
            v *= g;
            (*m)[0] += v * l;
            (*m++)[1] += v * r;
        }
        if (s->vol_step) {
            s->vol += s->vol_step;
            if ((s->vol_step > 0) == (s->vol >= s->vol_to)) { s->vol = s->vol_to; s->vol_step = 0; }
        }
        if (s->env < 1.0f || s->stopping) {
            s->env += s->env_step;
            if (s->env >= 1.0f) s->env = 1.0f;
            if (s->env <= 0.0f) { s->env = 0; s->on = 0; return; }
        }
        s->at += s->step;
        if (s->at >= s->n) {
            if (s->loop < 0) { s->on = 0; return; }
            s->at -= s->n - s->loop;
        }
    }
}

/* what the channels sent, through the effects processor */
static void mix_effects(float (*m)[2], int n)
{
    float out[16];
    int i, k, any = 0;

    for (i = 0; i < n; i++) for (k = 0; k < 16; k++) if (to_fx[i][k] != 0) any = 1;
    if (any) fx.left = RATE * 10;
    if (fx.left <= 0) return;                               /* nothing sounds there */
    fx.left -= n;
    for (i = 0; i < n; i++) {
        effects_run(to_fx[i], out);
        for (k = 0; k < 16; k++) {
            m[i][0] += out[k] * fx.l[k];
            m[i][1] += out[k] * fx.r[k];
        }
    }
    if (any) memset(to_fx, 0, sizeof to_fx);
}

static void mix_adx(ADXT *p, float (*m)[2], int n, float gain)
{

    for (; n > 0; n--) {
        long i;
        float f, l, r;

        while (p->at >= p->n - 1) {
            p->at -= p->n - 2;
            if (!more(p)) {
                leave(p->file);
                p->file = 0;
                p->stat = PLAYEND;
                return;
            }
        }
        if (!m) { p->at += p->step; continue; }
        i = (long)p->at;
        f = (float)(p->at - i);
        l = curve(p->pcm[0][i], p->pcm[0][i + 1], p->pcm[0][i + 2], p->pcm[0][i + 3], f);        /* one sample late, not to need the next block */
        r = p->ch == 2 ? curve(p->pcm[1][i], p->pcm[1][i + 1], p->pcm[1][i + 2], p->pcm[1][i + 3], f) : l;
        (*m)[0] += l * gain;
        (*m++)[1] += r * gain;
        p->at += p->step;
    }
}

static int stretch(int n, int to)
{
    static short was[2048][2];
    int i, k;

    memcpy(was, out, n * sizeof *was);
    for (i = 0; i < to; i++) {
        long at = (long)i * (n - 1) * 256 / (to - 1);
        for (k = 0; k < 2; k++) {
            int a = was[at >> 8][k], b = at >> 8 < n - 1 ? was[(at >> 8) + 1][k] : a;
            out[i][k] = a + (b - a) * (at & 255) / 256;
        }
    }
    return to;
}

int sound_frame(const short **data, int extra)
{
    static float all[2048][2], (*m)[2];
    int n, i, k;

    left += RATE / 59.94;
    n = (int)left;
    left -= n;
    m = data ? all : 0;
    if (m) memset(m, 0, n * sizeof *m);
    for (i = 0; i < SHOTS; i++) if (shots[i].on) mix_shot(&shots[i], m, n);
    if (m && fx.on) mix_effects(m, n);
    for (i = 0; i < 8; i++) {
        if (players[i].stat == PREP && --players[i].wait <= 0) players[i].stat = PLAYING;
        /* the first is for the music; the second, for the announcer, and the others for the fighters' long voices */
        if (players[i].stat == PLAYING) {
            float gain = players[i].mute ? 0 : players[i].gain * (i ? options.effects : options.music) / 10;
            int ours = !i && better.stat != STOP;       /* once ours has ended it is over, a little before or after */

            if (!i && better_version != options.music_version) sound_music_changed();
            mix_adx(&players[i], m, n, ours ? 0 : gain);
            if (ours && better.stat == PLAYING) mix_adx(&better, m, n, gain * better.gain);
        }
    }
    if (!m) return n;
    if (tune.on) mix_tune(m, n);
    for (i = 0; i < n; i++)
        for (k = 0; k < 2; k++) {
            float v = m[i][k] * 0.3f;           /* room for several at once */
            out[i][k] = v > 32767 ? 32767 : v < -32768 ? -32768 : (short)v;
        }
    /* The PC's card may be a little fast or slow. The game asks which sounds have ended, so for it all go on at the same
     * pace in every PC: it is what comes out that is made a little longer or shorter */
    if (extra) n = stretch(n, n + extra);
    if (wav) {
        fwrite(out, 4, n, wav);
        wav_bytes += n * 4;
    }
    *data = out[0];
    return n;
}

/* ---- the training point ----
 * The game waits for some sounds to end, so they go back to where they were, but in silence: half a shout each time
 * would only disturb. The music goes on, if it is still the same one. */
typedef struct KEPT {
    struct KEPT *next;
    BANK banks[BANKS];
    SHOT shots[SHOTS];
    ADXT players[8], better;
    BLOCK blocks[16];
    double left;
    int exact;
} KEPT;
static KEPT *points;

static int held(const unsigned char *data)
{
    KEPT *k;
    int i;

    if (data) for (k = points; k; k = k->next) for (i = 0; i < BANKS; i++) if (k->banks[i].data == data) return 1;
    return 0;
}

int sound_loading(void)
{
    int i;
    for (i = 0; i < BANKS; i++) if (banks[i].got < banks[i].size) return 1;
    return 0;
}

static void *file_kept(const char *name, long *size)
{
    KEPT *k;
    int i;

    for (k = points; k; k = k->next) for (i = 0; i < 9; i++) {
        ADXT *p = i < 8 ? &k->players[i] : &k->better;
        if (p->file && !strcmp(p->name, name)) { *size = p->size; return share(p->file); }
    }
    return 0;
}

void *sound_keep(int exact)
{
    KEPT *k;
    int i;

    if (sound_loading()) return 0;
    if (!(k = calloc(1, sizeof *k))) return 0;
    memcpy(k->banks, banks, sizeof banks);
    memcpy(k->shots, shots, sizeof shots);
    memcpy(k->players, players, sizeof players);
    memcpy(k->blocks, blocks, sizeof blocks);
    k->left = left;
    for (i = 0; i < SHOTS; i++) {
        SHOT *s = &k->shots[i];
        if (!exact) s->mute = 1;
        s->pcm = s->on ? share(s->pcm) : 0;
    }
    k->exact = exact;
    for (i = !exact; i < 8; i++) {
        ADXT *p = &k->players[i];
        if (!exact) p->mute = 1;
        share(p->file);
    }
    if (!exact) k->players[0].file = 0;
    else k->better = better, share(better.file);
    k->next = points;
    points = k;
    return k;
}

void sound_back(const void *kept)
{
    const KEPT *k = kept;
    ADXT *p = players;
    const ADXT *was = k->players;
    int i, playing = p->stat == PREP || p->stat == PLAYING;

    for (i = 0; i < SHOTS; i++) {
        SHOT *s = &shots[i];
        leave(s->pcm);
        *s = k->shots[i];
        share(s->pcm);
    }
    for (i = !k->exact; i < 8; i++) {
        leave(players[i].file);
        players[i] = k->players[i];
        share(players[i].file);
    }
    for (i = 0; i < BANKS; i++) {
        if (!held(banks[i].data)) free(banks[i].data);
        banks[i] = k->banks[i];
    }
    memcpy(blocks, k->blocks, sizeof blocks);
    left = k->left;
    if (k->exact) {
        leave(better.file);
        better = k->better;
        share(better.file);
        return;
    }
    if (was->stat != PREP && was->stat != PLAYING) ADXT_Stop(p);
    else if (!playing || strcmp(p->name, was->name)) {
        char name[24];
        strcpy(name, was->name);
        ADXT_StartFname(p, name);
    }
    p->used = was->used;
    p->tenths = was->tenths;
    p->gain = was->gain;
}

void sound_let_go(void *kept)
{
    KEPT *k = kept, **p;
    int i, j;

    for (p = &points; *p != k; p = &(*p)->next) {}
    *p = k->next;
    for (i = 0; i < BANKS; i++) {
        unsigned char *data = k->banks[i].data;
        for (j = 0; j < BANKS && banks[j].data != data; j++) {}
        if (j == BANKS && !held(data)) free(data);
    }
    for (i = 0; i < SHOTS; i++) leave(k->shots[i].pcm);
    for (i = 0; i < 8; i++) leave(k->players[i].file);
    leave(k->better.file);
    free(k);
}

/* where everything goes: for the tests */
unsigned long sound_sum(void)
{
    unsigned long sum = 2166136261UL, i;
    int k;

#define SUM(v) for (i = 0; i < sizeof (v); i++) sum = (sum ^ ((unsigned char *)&(v))[i]) * 16777619UL
    for (k = 0; k < SHOTS; k++) { SUM(shots[k].on); if (shots[k].on) { SUM(shots[k].at); SUM(shots[k].vol); SUM(shots[k].env); SUM(shots[k].n); } }
    for (k = 0; k < 9; k++) { ADXT *p = k < 8 ? &players[k] : &better; SUM(p->stat); SUM(p->wait); if (p->stat == PLAYING) { SUM(p->at); SUM(p->pos); SUM(p->pcm); } }
    SUM(left);
    return sum;
}

void sound_restart(void)
{
    int i;

    tune.on = 0;
    for (i = 0; i < SHOTS; i++) shots[i].on = 0;
    for (i = 0; i < 8; i++) ADXT_Destroy(&players[i]);
    for (i = 0; i < BANKS; i++) {
        free(banks[i].data);
        memset(&banks[i], 0, sizeof banks[i]);
    }
    memset(blocks, 0, sizeof blocks);
    sdSndClearFxPrg();
}

/* ---- a recording, to listen to what a run without a window played ---- */
static void wav_header(void)
{
    unsigned long h[11] = { 0x46464952, 36 + wav_bytes, 0x45564157, 0x20746D66, 16, 0x00020001, RATE, RATE * 4,
                            0x00100004, 0x61746164, wav_bytes };
    fseek(wav, 0, SEEK_SET);
    fwrite(h, 4, 11, wav);
}

static void wav_close(void) { wav_header(); fclose(wav); }

void sound_record(const char *file)
{
    if ((wav = fopen(file, "wb")) != 0) {
        wav_header();
        atexit(wav_close);
    }
}
