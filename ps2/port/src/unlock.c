/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* unlock.c - characters, gallery and challenges, open from the options. What the player has earned is not touched: it goes on being counted
 * and saved as it is, and it is what there is with the options off. The game asks here instead of looking at it. */
#include <string.h>
#include "port.h"
#include "options.h"

extern u16 save_unlock_mask;
extern u8 save_gallery[74], save_challenges[40];

/* a bit each: the arcade's five hidden ones, Shion and Magaki (0x60), and the seven of the PS2 */
u16 port_unlocked(void)
{
    return (options.hidden ? 0x3F9F : save_unlock_mask & 0x3F9F) | (options.bosses ? 0x60 : 0);
}

static u8 *all(int on, u8 *earned, int with)
{
    static u8 full[2][74];
    int i;

    if (!on) return earned;
    for (i = 0; i < 74; i++) full[with == 1][i] = with;
    return full[with == 1];
}
u8 *port_gallery(void) { return all(options.gallery, save_gallery, 0xFF); }
u8 *port_challenges(void) { return all(options.challenges, save_challenges, 1); }

/* the main menu's frame, with "Complete": what the game asks for is earned, or all of it is open from the options */
extern s32 gallery_complete(void);             /* the whole gallery */
int port_complete(void)
{
    return ((save_unlock_mask & 0x3FFF) == 0x3FFF && gallery_complete()) || (options.hidden && options.bosses && options.gallery && options.challenges);
}

/* GAME OPTION > GRAPHIC SETTING was for a television: its place, its lines and how sharp the console sent the picture. It is not in the menu (its CHARACTER is CHARACTERS in F1),
 * and what a save has of it does not count: the picture is the arcade's. DEMO CUT, that was there too, is STORY SCENES in F1. */
extern u8 g_options_display[7];                    /* screen, character, focus, position across and down, demo cut, load type */
void port_graphic_setting(void)
{
    memset(g_options_display, 0, 7);
    g_options_display[1] = options.sprites ? 5 : 0;     /* CHARACTER: the console's own filter for them had six types, from the softest to none; F1 has the two ends, as the arcade's */
    g_options_display[5] = !options.scenes;
}
