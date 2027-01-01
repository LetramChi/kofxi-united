/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* older.c - Linux: what a C library of 2022 or later has, and the one before (2.35) has not: other names for what there was already, and a few functions. With them here,
 * a program that is compiled with a new one starts with an older one too. The Makefile leaves the names as they are. */
#ifdef WITH_SDL
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <sys/random.h>
#include <wchar.h>

long own_strtol(const char *, char **, int) __asm__("strtol");
unsigned long own_strtoul(const char *, char **, int) __asm__("strtoul");
long long own_strtoll(const char *, char **, int) __asm__("strtoll");
unsigned long long own_strtoull(const char *, char **, int) __asm__("strtoull");
int own_vsscanf(const char *, const char *, va_list) __asm__("vsscanf");
int own_vfscanf(FILE *, const char *, va_list) __asm__("vfscanf");

long __isoc23_strtol(const char *s, char **e, int b) { return own_strtol(s, e, b); }
unsigned long __isoc23_strtoul(const char *s, char **e, int b) { return own_strtoul(s, e, b); }
long long __isoc23_strtoll(const char *s, char **e, int b) { return own_strtoll(s, e, b); }
unsigned long long __isoc23_strtoull(const char *s, char **e, int b) { return own_strtoull(s, e, b); }
int __isoc23_sscanf(const char *s, const char *f, ...) { va_list a; int n; va_start(a, f), n = own_vsscanf(s, f, a), va_end(a); return n; }
int __isoc23_fscanf(FILE *s, const char *f, ...) { va_list a; int n; va_start(a, f), n = own_vfscanf(s, f, a), va_end(a); return n; }
int __isoc23_vsscanf(const char *s, const char *f, va_list a) { return own_vsscanf(s, f, a); }
long own_wcstol(const wchar_t *, wchar_t **, int) __asm__("wcstol");
long __isoc23_wcstol(const wchar_t *s, wchar_t **e, int b) { return own_wcstol(s, e, b); }

unsigned arc4random(void) { unsigned v = 0; while (getrandom(&v, sizeof v, 0) != sizeof v) {} return v; }
#define COPIES(name, letter, length, copies) \
    size_t name##cpy(letter *to, const letter *s, size_t room) { size_t n = length(s); if (room) { size_t k = n < room ? n : room - 1; copies(to, s, k), to[k] = 0; } return n; } \
    size_t name##cat(letter *to, const letter *s, size_t room) { size_t n = 0; while (n < room && to[n]) n++; return n + name##cpy(to + n, s, room - n); }
COPIES(strl, char, strlen, memcpy)
COPIES(wcsl, wchar_t, wcslen, wmemcpy)
#endif
