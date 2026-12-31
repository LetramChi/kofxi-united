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

/* GAME OPTION > SOUND SETTING: its two volumes and its BGM are F1's, the same for the two versions; what a save has of them does not count. The game's own levels stay at the 3, as they come */
extern u8 g_music_arranged, g_music_volume, g_effects_volume;      /* the first is 1 with the arcade's tunes, whatever its name says */
extern u8 D_0035E058;                              /* the tune there is; 0xFF: none; over 36, the sound page's own */
s8 menu_cursor_left_right(s8 at, s8 n);
void music_play(u32 tune);
void music_stop(void);

void port_sound_setting(void)                      /* each frame */
{
    static int was = -1;
    int tune = D_0035E058;

    g_music_volume = g_effects_volume = 3, g_music_arranged = !options.music_version;
    if (was >= 0 && was != options.music_version && tune <= 36) music_stop(), music_play(tune);
    was = options.music_version;
}
static int *volume(int effects) { return effects ? &options.effects : &options.music; }
int port_volume(int effects) { return *volume(effects); }
void port_volume_turn(int effects)
{
    int is = *volume(effects), now = menu_cursor_left_right(is, 11);
    if (now - is == 1 || is - now == 1) *volume(effects) = now, sound_volumes();       /* it stops at the ends, as in F1 */
}
void port_music_turn(void) { options.music_version = menu_cursor_left_right(options.music_version, 2), g_music_arranged = !options.music_version; }
void port_sound_defaults(void) { options.music = options.effects = 10, options.music_version = 0, g_music_arranged = 1, sound_volumes(); }
void port_sound_done(void) { options_save(); }     /* he leaves the page */
