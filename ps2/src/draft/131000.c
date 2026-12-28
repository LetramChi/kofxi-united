/* 0x131000-0x131FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    char k0;
    unsigned char b1;
    char k2[2];
    unsigned char b4;
    char k5[27];
} M_131170;
typedef struct {
    char k0[5];
    unsigned char members;
    char k6[4];
    unsigned char played_by;
    char kB[0x45];
    unsigned char b50;
    char k51[0xFB];
    M_131170 m[3];
    char k1AC[0x9C];
} P_131170;
typedef struct {
    int a;
    int b;
    int l8;
} E_131170;

extern E_131170 D_00415610[];
extern P_131170 teams[];
extern char D_0035C8A0[];
extern char D_0035C960[];
extern char g_select_textures[];
extern char D_003DC4F0[];
extern int D_00415608;
extern int g_select_step;
extern int D_004159C0[];
extern unsigned char g_select_chosen[4];
extern unsigned char g_select_slots;
extern unsigned char D_004159A9;
extern unsigned char D_004159AA;
extern unsigned char g_select_slot_of;
extern unsigned char D_004159B1;
extern unsigned char D_004159B8;
extern unsigned char g_select_done;
extern unsigned char D_0092F35A;

extern /* loads the player select's pictures */ void select_pictures_load(void *);
extern int common_sounds_read_poll(int);
extern int textures_are_loaded(void);
extern int file_part(int, int);
extern int file_load_unpacked(char *, int);
extern void select_play(void *);
extern void afs_read_stop(void);
extern void object_set_function(void (*)(void *), void *);
extern void file_list_clear(void);
extern void file_slots_clear(void);
extern void texture_queue_add(void *);
extern void movies_clear(void);
extern void movie_add(int, int, void *, void *, void *, int, int);
extern void file_slot_set(int, int);

/* 0x131170 */
/* loads the player select's pictures */
void select_pictures_load(void *t) {
    int i;
    P_131170 *p;
    switch (g_select_step) {
    case 0:
        D_004159B8 = 0;
        g_select_slot_of = 0;
        D_004159B1 = 1;
        g_select_slots = 0;
        D_004159A9 = 1;
        D_004159AA = 0xFF;
        g_select_step = 0x10;
        g_select_chosen[0] = 0xFF;
        g_select_chosen[1] = 0xFF;
        g_select_chosen[2] = 0xFF;
        g_select_chosen[3] = 0xFF;
        for (i = 0; i < 4; i++) {
            p = &teams[i];
            if ((!(p->b50 & 1)) || (p->played_by != 1)) {
                p->m[0].b1 = 0xFF;
                p->m[0].b4 = 0xFF;
                p->m[1].b1 = 0xFF;
                p->m[1].b4 = 0xFF;
                p->m[2].b1 = 0xFF;
                p->m[2].b4 = 0xFF;
                p->members = 3;
                if ((D_0092F35A == 1) || (D_0092F35A == 3)) {
                    p->members = 1;
                }
                p->b50 &= ~1;
            }
            p->b50 &= ~2;
        }
        g_select_done = 0;
    case 0x10:
        file_slot_set(1, file_load_unpacked(D_003DC4F0, 0x600000));
        for (i = 0; ((unsigned int)i) < 54; i++) {
            D_004159C0[i] = file_part(1, i + 1);
        }
        g_select_step = 0x20;
        break;
    case 0x20:
        for (i = 0; ((unsigned int)i) < 54; i++) {
            D_00415610[i].l8 = D_004159C0[i];
        }
        g_select_step = 0x21;
    case 0x21:
        texture_queue_add(g_select_textures);
        g_select_step = 0x22;
        break;
    case 0x22:
        if (textures_are_loaded()) {
            file_slots_clear();
            file_list_clear();
            g_select_step = 0x23;
        }
        break;
    case 0x23:
        D_00415608 = file_part(1, 0x37);
        movies_clear();
        g_select_step = 0x30;
        break;
    case 0x30:
        movie_add(file_part(1, 0), 0, g_select_textures, D_0035C8A0, D_0035C960, 0, 0);
        file_list_clear();
        g_select_step = 0x40;
        afs_read_stop();
        break;
    case 0x40:
        if (common_sounds_read_poll(1)) {
            g_select_step = 0;
            object_set_function(select_play, t);
        }
        break;
    }
}
