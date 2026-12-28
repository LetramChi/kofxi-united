/* The memory card at boot (0x2FD030-): its first functions. Working names; see config/symbol_addrs.txt. */

extern char *D_009EB7C0;
extern char *mc_buffer;
extern char *D_01CB0C48;
extern int sceMcInit(void);                  /* Sony's libmc: sceMcInit, by its use here */
extern void printf(const char *, ...);    /* printf */
extern char D_00403060[];                        /* "MC init faild\n" (a literal, once the data is cut) */
extern char g_card_screen_parts;
extern char D_01CB0C38;

/* 0x2FD030 */
void card_buffer_set(void) {
    char *p = D_009EB7C0;
    mc_buffer = p;
    D_01CB0C48 = p + 0x295B8;
}

/* 0x2FD060: starts libmc; if it fails, says so and stops there (a store to address 1) */
void mc_init(void) {
    if (sceMcInit() < 0) {
        printf(D_00403060);
        *(int *)1 = 1;
    }
    g_card_screen_parts = 0;
    D_01CB0C38 = 0;
}

/* ---- The save in memory: what is copied into the card's buffer, and whether it changed ---- */
extern void memcpy(void *dst, const void *src, int n);
extern int bytes_differ(const void *a, const void *b, int n);      /* 0 when the same (a memcmp of SNK's) */
extern char D_0115F080[];   /* the save as it goes to the card */
extern char g_autosave[];   /* 1 byte */
extern char g_character_palettes[];   /* 0xC000 bytes */
extern char g_options_display[];   /* 7 bytes */
extern char g_options_game[];   /* 11 bytes */
extern char g_options_sound[];   /* 4 bytes */
extern char key_setting_1p[]; /* the KEY SETTING of both players, 18 bytes */
extern char D_009E7EC0[];   /* a copy of the KEY SETTING */

/* 0x2FD0B0: the save's parts into the card buffer (the pointer is set inside the first call: written otherwise, the
 * compiler folds it into each address and the code differs) */
void card_snapshot_take(void) {
    char *p;
    memcpy(p = D_0115F080, g_autosave, 1);
    memcpy(p + 0x1, g_character_palettes, 0xC000);
    memcpy(p + 0xC001, g_options_display, 7);
    memcpy(p + 0xC008, g_options_game, 0xB);
    memcpy(p + 0xC013, g_options_sound, 4);
    memcpy(p + 0xC017, key_setting_1p, 0x12);
}

/* 0x2FD160: 1 if any part differs from the card buffer */
int card_snapshot_differs(void) {
    char *p = D_0115F080;
    if (bytes_differ(p, g_autosave, 1)) return 1;
    if (bytes_differ(g_character_palettes, p + 0x1, 0xC000)) return 1;
    if (bytes_differ(g_options_display, p + 0xC001, 7)) return 1;
    if (bytes_differ(g_options_game, p + 0xC008, 0xB)) return 1;
    if (bytes_differ(g_options_sound, p + 0xC013, 4)) return 1;
    return bytes_differ(key_setting_1p, p + 0xC017, 0x12) != 0;
}

/* 0x2FD260: keeps a copy of the KEY SETTING */
void key_setting_snapshot_take(void) {
    memcpy(D_009E7EC0, key_setting_1p, 0x12);
}

/* 0x2FD280: 1 if the KEY SETTING changed since the copy */
int key_setting_changed(void) {
    int r = bytes_differ(D_009E7EC0, key_setting_1p, 0x12);
    if (r) r = 1;
    return r;
}
