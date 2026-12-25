/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* mark.c - linked before the first file of the game (MARK 0) and after the last one of the board's
 * library (MARK 1): what is between the two is what restart.c puts back as it was at the start. */
#define NAME2(a, b) a##b
#define NAME(a, b) NAME2(a, b)
unsigned char NAME(mark_data, MARK)[32] __attribute__((aligned(32))) = { 1 };
unsigned char NAME(mark_bss, MARK)[32] __attribute__((aligned(32)));
