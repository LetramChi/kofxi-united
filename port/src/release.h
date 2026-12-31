/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* release.h - the number of the release, only here: the F1 menu, the log and the program's properties say it. `make dev` makes the one for
 * tests, which can be in the same folder as the finished one: another name and another log, and the menu says DEV */
#define RELEASE_NUMBERS 0,5,0,0
#ifdef KOFXI_DEV
#define RELEASE "0.5.0 DEV"
#define PROGRAM "kofxi-dev"
#else
#define RELEASE "0.5.0"
#define PROGRAM "kofxi"
#endif
