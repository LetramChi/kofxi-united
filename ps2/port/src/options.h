/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* options.h - the port's options: settings.h has them, for the two versions; here, what is of the console's */
#ifndef PORT_OPTIONS_H
#define PORT_OPTIONS_H
#include "settings.h"
enum { BY_AUTO, BY_VULKAN, BY_DIRECT3D, BY_OPENGL, BY_SOFTWARE };        /* options.renderer: who draws */
extern int options_buttons;                 /* what each button does is known: kofxi.ini has it */
void options_buttons_first(int p, const unsigned char *setting);        /* KEY SETTING, as the game has just put it, into the options */
#endif
