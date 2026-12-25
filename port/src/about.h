/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* about.h - F1, HELP, ABOUT: the same in the two versions. A title, or a line under it.
 * Who else helped, and with what, is in README.md and in the notices that go with the program.
 * The first lines are this program's notice of who made it and under which license. NOTICE.md asks whoever shares a work based on this one to keep that credit */
#include "release.h"

static const char *const about[][2] = {
    { "THE KING OF FIGHTERS XI. VERSION " RELEASE, 0 },
    { "", "(C) 2026 LETRAMCHI AND CONTRIBUTORS" }, { "", "GITHUB.COM/LETRAMCHI/KOFXI-UNITED" }, { "", "LICENSE: AGPL-3.0. NO WARRANTY" },
    { "", "MADE WITH THE HELP OF AI: CLAUDE" }, { "", "" },
    { "THE GAME IS SNK'S. NOT FOR SALE", 0 }, { 0, 0 } };
