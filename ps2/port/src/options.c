/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* options.c - what the console's version does of its own with the options (settings.c has them, for the two versions) */
#include <stdio.h>
#include <string.h>
#include <strings.h>
#include "port.h"
#include "options.h"
#include "shots.h"
#include "practice.h"

#define DATA "data/ps2"

/* ---- the buttons of the fight ----
 * They are in kofxi.ini, for the two versions; the game has them in KEY SETTING, that its save brings. The first time the file has not got them: they are the save's and,
 * if there is nothing changed there, those that the arcade version had of its own */
int options_buttons;                            /* the file has them, or they are known by now */
static SHOTS_OWN arcades[2];
static int first_pad[2][DO_COUNT], first_key[2][DO_COUNT];
void options_buttons_first(int p, const unsigned char *setting)
{
    int k;
    memcpy(options.pad[p], first_pad[p], sizeof options.pad[p]), memcpy(options.key[p], first_key[p], sizeof options.key[p]);
    for (k = 0; k < SLOTS; k++) options.does[p][k] = setting[k] < DOES_COUNT ? setting[k] : 0;
    if (options.layout[p] < 2) shot_set_type(p, options.layout[p]);
    if (shots_plain(p)) shots_adopt(p, &arcades[p]);
}

void options_ready(void)
{
    ini_wait();
    options_buttons = 0;
    strcpy(options.data, DATA), options.disc[0] = 0;
}
int options_line(const char *name, const char *v)
{
    if (!strcasecmp(name, "data")) { if (*v) snprintf(options.data, sizeof options.data, "%s", v); return 1; }
    if (!strcasecmp(name, "disc")) return snprintf(options.disc, sizeof options.disc, "%s", v), 1;
    return 0;
}
void options_first(int buttons, const SHOTS_OWN *own)
{
    options_buttons = buttons > 0;
    memcpy(arcades, own, sizeof arcades);
    memcpy(first_pad, options.pad, sizeof first_pad), memcpy(first_key, options.key, sizeof first_key);
}

int options_kept(void) { return practice_away(1), 1; }
void options_put(const char *all) { practice_away(0), ini_save(all); }
int options_shots(void) { return options_buttons; }
const char *options_head(void)
{
    static char s[640];
    *s = 0;
    if (strcmp(options.data, DATA)) snprintf(s, sizeof s, "[ps2_files]\ndata = %s\n", options.data);
    return s;
}
