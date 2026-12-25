/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* gpu_none.c - in the place of gpu_sdl.c, in a build without SDL. */
#include "gpu.h"

static int no(void *window, int renderer, int any) { return 0; }
const CARD card_sdl = { no };
