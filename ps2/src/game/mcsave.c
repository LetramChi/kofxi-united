/* The save file: the game's records laid out in the card's buffer (0x2FD4A0) and taken back from it (0x2FD760). The
 * layout is ATG's documented save format (docs/memory-map.md in kofxi-ps2-port): 4 checksums, a version (0x80), then
 * the records at fixed offsets, 0x295B8 bytes in all. Working names. */

#ifdef KOFXI_PORT
extern void port_buttons_loaded(void);
#endif
extern void memcpy(void *dst, const void *src, int n);   /* memcpy */
extern void memset(void *dst, int c, int n);             /* memset */
extern void save_checksums_write(unsigned char *save);                 /* writes the checksums */
extern int save_checksums_ok(unsigned char *save);                  /* 1 if the checksums are right */
extern char *mc_buffer;                                        /* the card buffer */
extern unsigned char g_autosave[];
extern char g_character_palettes[], g_friends_list[], g_refused_list[], D_009CB290[], g_options_display[], g_options_game[], g_options_sound[];
extern char key_setting_1p[], g_practice_control[], save_challenges[], save_gallery[], save_unlock_mask[];
extern char D_0092EDF0[], D_0092ED50[], g_score_table[], D_0092EC50[], g_wins_table[], D_01DFBEA8[], D_009BEC40[];

/* 0x2FD4A0: the records into the card buffer, then its checksums; stops the program if the layout ran past the end */
int save_build(void) {
    unsigned short version = 0x80;
    char *p;
    memset(mc_buffer, 0, 0x295B8);
    p = mc_buffer;
    memcpy(p + 0x4, &version, 2);
    memcpy(p + 0x6, g_character_palettes, 0xC000);
    memcpy(p + 0xC006, g_friends_list, 0x2A8);
    memcpy(p + 0xC2AE, g_refused_list, 0x2A8);
    p[0xC556] = g_autosave[0];
    memcpy(p + 0xC557, D_009CB290, 0x1CC24);
    memcpy(p + 0x2917B, g_options_display, 7);
    memcpy(p + 0x29182, g_options_game, 0xB);
    memcpy(p + 0x2918D, g_options_sound, 4);
    memcpy(p + 0x29191, key_setting_1p, 0x12);
    memcpy(p + 0x291A3, g_practice_control, 0xB);
    memcpy(p + 0x291AE, save_challenges, 0x2A);
    memcpy(p + 0x291D8, save_gallery, 0x4A);
    memcpy(p + 0x29222, save_unlock_mask, 2);
    memcpy(p + 0x29224, D_0092EDF0, 0xA0);
    memcpy(p + 0x292C4, D_0092ED50, 0xA0);
    memcpy(p + 0x29364, g_score_table, 0xA0);
    memcpy(p + 0x29404, D_0092EC50, 0x78);
    memcpy(p + 0x2947C, g_wins_table, 0x78);
    memcpy(p + 0x294F4, D_01DFBEA8, 4);
    memcpy(p + 0x294F8, D_009BEC40, 6);
    save_checksums_write((unsigned char *)mc_buffer);
    if ((int)(p + 0x294FE) >= (int)mc_buffer + 0x295B8) {
        *(int *)1 = 1;
    }
    return 1;
}

/* 0x2FD760: the records back from the card buffer; 0 if its checksums are wrong or it has no version */
int save_load(void) {
    unsigned short version;
    char *p = mc_buffer;
    if (save_checksums_ok((unsigned char *)p) == 0) {
        return 0;
    }
    memcpy(&version, p + 0x4, 2);
    if (version == 0) {
        return 0;
    }
    memcpy(g_character_palettes, p + 0x6, 0xC000);
    memcpy(g_friends_list, p + 0xC006, 0x2A8);
    memcpy(g_refused_list, p + 0xC2AE, 0x2A8);
    g_autosave[0] = ((unsigned char *)p)[0xC556];
    memcpy(D_009CB290, p + 0xC557, 0x1CC24);
    memcpy(g_options_display, p + 0x2917B, 7);
    memcpy(g_options_game, p + 0x29182, 0xB);
    memcpy(g_options_sound, p + 0x2918D, 4);
    memcpy(key_setting_1p, p + 0x29191, 0x12);
#ifdef KOFXI_PORT
    port_buttons_loaded();      /* port/src/main.c: BUTTON LAYOUT */
#endif
    memcpy(g_practice_control, p + 0x291A3, 0xB);
    memcpy(save_challenges, p + 0x291AE, 0x2A);
    memcpy(save_gallery, p + 0x291D8, 0x4A);
    memcpy(save_unlock_mask, p + 0x29222, 2);
    memcpy(D_0092EDF0, p + 0x29224, 0xA0);
    memcpy(D_0092ED50, p + 0x292C4, 0xA0);
    memcpy(g_score_table, p + 0x29364, 0xA0);
    memcpy(D_0092EC50, p + 0x29404, 0x78);
    memcpy(g_wins_table, p + 0x2947C, 0x78);
    memcpy(D_01DFBEA8, p + 0x294F4, 4);
    memcpy(D_009BEC40, p + 0x294F8, 6);
    if ((int)(p + 0x294FE) >= (int)mc_buffer + 0x295B8) {
        *(int *)1 = 1;
    }
    return 1;
}
