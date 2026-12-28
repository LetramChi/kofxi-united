/* 0x154000-0x154FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    unsigned int n;
    unsigned int e[1];
} HEAD_1543F0;
typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 b6 : 2;
} BT_1549B0;
typedef struct {
    u8 w58;
    u8 w59;
    u8 w5A[4];
    u8 w5E;
    u8 w5F;
    u8 w60;
    u8 w61;
    u8 w62;
    u8 w63;
    u8 w64;
    u8 w65;
} OP_1549B0;
typedef struct {
    u8 w58;
    u8 w59;
    u8 w5A[4];
    u8 w5E;
    u8 w5F;
    u8 w60;
    u8 w61;
    u8 w62;
    u8 w63;
    BT_1549B0 w64;
    u8 w65;
} OB_1549B0;

extern HEAD_1543F0 *D_0092EF70;
extern OP_1549B0 D_0092F358;
extern char *D_0092EF78;
extern char *D_0092EF80;
extern char *D_0092EF88;
extern char g_stage_textures[];
extern char D_0035E7C0[];
extern char D_003DD118[];
extern char D_003DD150[];
extern int *D_0092EF58;
extern int *g_scene3d_file;
extern int g_stage_file;
extern int D_0092EF68;
extern int D_009BDA20;
extern signed char g_stage_loaded;
extern u16 g_stage_flags;
extern u8 D_0092F358_2;
extern u8 D_0092F359_2;
extern u8 g_setting_wins_limit_as2;
extern u8 game_language_as3;
extern u8 g_board_area_as2;
extern u8 D_0092F361_2;
extern u8 D_0092F362_2;
extern u8 D_0092F363_2;
extern u8 D_0092F365_2;
extern u8 D_009CB271;
extern u8 D_009CB272;

extern /* loads the stage n: the picture and its parts, or one of the three-dimensional ones from the ninth on */ void
stage_load_with_3d(signed char);
extern int file_part(int, int);
extern int sprintf(char *, const char *, ...);
extern s32 scene3d_draw_ask();
extern void stage_3d_draw_ask(void);
extern void sound_tables_free(int);
extern void disc_file_read(char *, void *);
extern void disc_file_read_checked(char *, void *, int);
extern void scene3d_load(void);
extern void scene3d_free(void);
extern void clip_entries_restore(void);
extern void movie_add_with_tables(void *, int, void *, int, int);
extern void movies_free(void);
extern void file_slot_set(int, void *);
extern void settings_defaults(void);
extern void game_options_default(void);
extern void njReleaseTexture(void *);
extern void njSetBackColor(int, int, int);

/* 0x154190 */
void stage_3d_draw_ask(void) {
    if (!(g_stage_flags & 2)) {
        scene3d_draw_ask();
    }
}

/* 0x1543F0 */
/* loads the stage n: the picture and its parts, or one of the three-dimensional ones from the ninth on */
void stage_load_with_3d(signed char n) {
    char buf[64];
    int *p;
    unsigned int i;
    HEAD_1543F0 *h;
    unsigned int k;
    movies_free();
    if (D_009BDA20) {
        p = g_scene3d_file;
        g_scene3d_file = 0;
        scene3d_free();
    } else {
        if (D_0092EF58) {
            p = D_0092EF58;
            D_0092EF70 = 0;
            D_0092EF88 = 0;
            D_0092EF80 = 0;
            D_0092EF78 = 0;
        }
        sound_tables_free(2);
        njReleaseTexture(g_stage_textures);
        njReleaseTexture(D_0035E7C0);
    }
    g_stage_loaded = n;
    if (n < 9) {
        sprintf(buf, D_003DD118, n);
        D_0092EF58 = p;
        disc_file_read_checked(buf, p, 0x380000);
        file_slot_set(4, D_0092EF58);
        D_0092EF70 = (HEAD_1543F0 *)file_part(4, 0);
        D_0092EF68 = file_part(4, 1);
        if (g_stage_loaded == 4) {
            g_stage_file = file_part(4, 2);
        } else {
            g_stage_file = 0;
        }
        h = D_0092EF70;
        k = h->n;
        for (i = 0; i < k; i++) {
            unsigned int off = h->e[i] & 0xFFFFFF;
            switch ((h->e[i] >> 24) & 0xFF) {
            case 0:
                D_0092EF88 = ((char *)h) + off;
                break;
            case 1:
                D_0092EF80 = ((char *)h) + off;
                break;
            case 2:
                D_0092EF78 = ((char *)h) + off;
                break;
            case 3:
                clip_entries_restore();
                movie_add_with_tables(h, 3, g_stage_textures, 1, 0x100);
                break;
            }
        }
        D_009BDA20 = 0;
    } else {
        njSetBackColor(0, 0, 0);
        sprintf(buf, D_003DD150, g_stage_loaded - 8);
        g_scene3d_file = p;
        disc_file_read(buf, p);
        scene3d_load();
        D_009BDA20 = 1;
    }
}

/* 0x1549B0 */
void game_options_default(void) {
    settings_defaults();
    D_0092F358_2 = D_009CB272;
    D_0092F359_2 = D_009CB271;
    g_setting_wins_limit_as2 = 0;
    game_language_as3 = 0;
    g_board_area_as2 = 0;
    D_0092F361_2 = 0x7F;
    D_0092F362_2 = 3;
    D_0092F363_2 = 3;
    D_0092F358.w64 = 0;
    D_0092F358.w64 |= 1;
    D_0092F358.w64 |= 2;
    D_0092F358.w64 |= 4;
    D_0092F358.w64 |= 8;
    D_0092F358.w64 |= 0x20;
    D_0092F358.w64 |= 0x10;
    D_0092F365_2 = 1;
}
