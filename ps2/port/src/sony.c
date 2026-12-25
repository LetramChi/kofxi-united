/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* sony.c - Sony's libraries, as far as the game uses them: kernel, IOP, disc, pads, clock, C library. The functions keep the
 * console's addresses for a name; what each one is stands beside it. */
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "port.h"
#include "point.h"

/* ---- the C library ---- */
int game_printf(const char *f, ...)
{
    va_list a;
    int n;

    va_start(a, f);
    n = vfprintf(stderr, f, a);
    va_end(a);
    return n;
}
int func_0010F948(const char *f, ...)       /* scePrintf */
{
    va_list a;
    int n;

    va_start(a, f);
    n = vfprintf(stderr, f, a);
    va_end(a);
    return n;
}
int game_vsprintf(char *o, const char *f, va_list a) { return vsprintf(o, f, a); }
int game_sprintf(char *o, const char *f, ...)
{
    va_list a;
    int n;

    va_start(a, f);
    n = vsprintf(o, f, a);
    va_end(a);
    return n;
}
/* the console can read at address 0 and the game does: here there is nothing, zeros */
static const void *there(const void *p)
{
    static const char none[4096];
    return (unsigned)p < 0x10000 ? none : p;
}
void *game_memcpy(void *o, const void *a, unsigned n) { return memmove(o, there(a), n < 4096 || a == there(a) ? n : 4096); }
void *game_memset(void *o, int c, unsigned n) { return memset(o, c, n); }
void *func_001271D0(void *o, const void *a, unsigned n) { return memmove(o, a, n); }        /* memmove */
int func_00127088(const void *a, const void *b, unsigned n) { return memcmp(a, b, n); }     /* memcmp */
int game_strcmp(const char *a, const char *b) { return strcmp(there(a), there(b)); }
char *game_strcpy(char *o, const char *a) { return strcpy(o, there(a)); }
char *game_strncpy(char *o, const char *a, unsigned n) { return strncpy(o, there(a), n); }
unsigned func_0012A0F8(const char *s) { return strlen(there(s)); }                                 /* strlen */
int func_00123140(int v) { return v < 0 ? -v : v; }                                         /* abs */
void *func_001265F8(unsigned n) { return port_alloc(n, 0); }                                    /* malloc */
float game_sqrtf(float v) { return sqrtf(v); }
float game_atanf(float v) { return atanf(v); }
float func_0011AB20(float v) { return cosf(v); }
float func_0011AD70(float v) { return sinf(v); }
double fptodp(float v) { return v; }
s64 func_001215E8(s64 a, s64 b) { return b ? (s64)((u64)a / (u64)b) : 0; }                  /* __udivdi3 */

/* rand, as in the console's library: the state is where the library has it */
#define SEED (*(u64 *)(*(u32 *)0x35BDE8 + 0xA8))
void func_00128EE0(u32 v) { SEED = v; }                                                     /* srand */
int game_rand(void)
{
    SEED = SEED * 6364136223846793005ull + 1;
    return SEED >> 32 & 0x7FFFFFFF;
}

/* the places of a variable argument list, 8 bytes each */
char *port_slots(void *last)
{
    static s64 ring[64][8];
    static int at;
    s64 *o = ring[at++ & 63];
    int *a = (int *)last + 1, i;

    for (i = 0; i < 8; i++) o[i] = a[i];
    return (char *)o;
}

/* ---- the clock (libtimer): the bus's, by frames ---- */
s64 func_001A6A40(void)
{
    static unsigned frame, step;

    if (frame != port_frames) frame = port_frames, step = 0;
    if (step < 2000) step++;
    return (s64)port_frames * 2457600 + step * 100;
}
void func_001A5908(int n) { }

/* ---- the kernel: one thread, no interrupts ---- */
void func_0010CEE0(int n) { }                       /* FlushCache */
int func_0010CA60(void *t) { return 2; }            /* CreateThread */
int func_0010CAF0(int t, int p) { return 0; }       /* ChangeThreadPriority */
int func_0010CB50(void) { return 1; }               /* GetThreadId */
int func_0010CC60(void *s) { return 1; }            /* CreateSema */
int func_0010CC90(int s) { return s; }              /* iSignalSema */
int func_0010CCA0(int s) { return s; }              /* WaitSema */
int func_0010DDA0(int t, int a) { return 0; }       /* StartThread */

/* ---- the IOP: there is none ---- */
void iop_load_modules(void) { }
int func_00114A18(void) { return 0; }               /* sceDevctl */
void func_0010FEC8(void) { }
void func_0011CD60(void) { }

/* ---- the disc (libcdvd) ---- */
int func_0011C3A8(u32 lsn, u32 count, void *to, void *mode) { return disc_read(lsn, count, to); }   /* sceCdRead */
int func_0011B970(int mode) { return 0; }           /* sceCdSync */
int func_0011C658(void) { return 0; }               /* sceCdGetError */
int func_0011C188(int mode) { return 2; }           /* sceCdDiskReady */
int func_0011C7A8(void) { return 0; }               /* sceCdBreak */
int func_0011C860(int *open) { *open = 0; return 1; }   /* sceCdTrayReq */
static int bcd(int v) { return v / 10 << 4 | v % 10; }
unsigned port_seed;                                 /* tests: the clock at the start, for the same chances each time */
int func_0011CA10(u8 *c)                            /* sceCdReadClock */
{
    time_t t = port_seed ? port_seed : time(0);
    struct tm *n = gmtime(&t);

    c[0] = 0, c[1] = bcd(n->tm_sec), c[2] = bcd(n->tm_min), c[3] = bcd(n->tm_hour), c[4] = 0;
    c[5] = bcd(n->tm_mday), c[6] = bcd(n->tm_mon + 1), c[7] = bcd(n->tm_year % 100);
    return 1;
}

/* ---- the pads (libpad): two DualShock 2, always there ---- */
u16 port_pad[2];                                    /* the console's bits, 1 pressed */

int func_0011CAD0(int m) { return 1; }                              /* scePadInit */
int func_0011CF28(int port, int slot, void *area) { return 1; }     /* scePadPortOpen */
int func_0011D3F0(int port, int slot) { return 6; }                 /* scePadGetState: stable */
int func_0011D558(int port, int slot) { return 0; }                 /* scePadGetReqState: complete */
int func_0011D818(int port, int slot, int what, int n)              /* scePadInfoMode */
{
    return what == 4 ? n < 0 ? 2 : n ? 7 : 4 : what == 3 ? 1 : 7;
}
int func_0011D950(int port, int slot, int on, int lock) { return 1; }       /* scePadSetMainMode */
int func_0011D5E8(int port, int slot, int n, int what) { return 0; }        /* scePadInfoAct: no motors */
int func_0011DAD0(int port, int slot, void *a) { return 1; }                /* scePadSetActAlign */
int func_0011DA08(int port, int slot, void *a) { return 1; }                /* scePadSetActDirect */
int func_0011D378(int port, int slot, u8 *b)                                /* scePadRead */
{
    u16 v = ~port_pad[port & 1];

    memset(b, 0, 32);
    b[1] = 0x73;
    b[2] = v, b[3] = v >> 8;
    b[4] = b[5] = b[6] = b[7] = 0x80;
    return 32;
}

/* ---- the network: out ---- */
int func_00224798(void) { return 0; }
int func_002249A0(void) { return 0; }
int func_00220150(void) { return 0; }
int func_00225EF8(int n) { return 0; }
int func_0020ED00(int a, int b) { return 0; }
int func_0020ED98(int *s) { *s = 0; return 0; }
int func_002EB928(void) { return 0; }
int netcnf_bind(void) { return 0; }
