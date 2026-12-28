/* 0x311000-0x311FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 *D_01D50990;
extern s32 D_01D4D920;
extern s32 D_01D4D948;
extern s8 *g_list_packet_at;
extern s8 D_01D4D970[];

extern void ps2_FlushCache(s32);
extern void command_list_pictures_send(void);
extern void command_list_digit_draw(s32, s32, u16, u16, u16);
extern void command_list_packet_begin(void);
extern void command_list_packet_send(void);
extern void command_list_page_draw(u8, u8);
#ifdef KOFXI_PORT
extern int port_skills(const u16 *);
#endif

/* 0x311E90 */
void command_list_packet_begin(void) {
    g_list_packet_at = D_01D4D970;
}

/* 0x311F50 */
void command_list_page_draw(u8 a, u8 b) {
    s32 x = 12, y = 16;
    u16 *s;
    ps2_FlushCache(0);
    s = (u16 *)((s8 *)D_01D50990 + D_01D50990[b + a * D_01D4D920]);
#ifdef KOFXI_PORT
    if (port_skills(s)) return;         /* over the game, at the size of the window (skills.c) */
#endif
    D_01D4D948 = 0;
    command_list_pictures_send();
    command_list_packet_begin();
    while (*s != 0xFFFF) {
        if (*s == 0xFFFE) {
            x = 12;
            y += 24;
        } else if (*s == 0xFFFD) {
            x += 24;
        } else {
            command_list_digit_draw(x, y, *s / 100, *s % 10 * 24, *s % 100 / 10 * 24);
            D_01D4D948++;
            if (D_01D4D948 == 64) {
                command_list_packet_send();
                D_01D4D948 = 0;
            }
            x += 24;
        }
        s++;
    }
    command_list_packet_send();
}
