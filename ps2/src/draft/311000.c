/* 0x311000-0x311FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 a[0x60];
} B_311AE0;
typedef int __attribute__((mode(TI))) s128_1A0F90;
typedef union {
    s128_1A0F90 q;
    s32 w[4];
} QW_20C040;

extern QW_20C040 D_01D4D960[];
extern int *g_list_packet_at;
extern s32 g_dma_gif;
extern s32 D_01D4D920;
extern s32 D_01D4D928;
extern s32 g_command_list_ask;
extern s32 g_command_list_page;
extern s32 g_command_list_chosen;
extern s32 D_01D4D948;
extern s32 D_01D509C0[];
extern s8 *D_01D50980;
extern s8 *D_01D50988;
extern s8 *D_01D50990;
extern s8 D_00403770[];
extern s8 D_01D509D0[];
extern s8 D_01D50A10[];

extern /* a digit of 24 by 24 of the font n: the GIF packet, its registers and the two corners (texture, colour and
          place) */
    void
    command_list_digit_draw(int, int, unsigned int, int, int);
extern void sceGsSyncPath(s32, s32);
extern void sceGsSetDefLoadImage(void *, s16, s32, s32, s32, s32, s32, s32);
extern void sceGsExecLoadImage(void *, void *);
extern void sceDmaSend(s32, void *);
extern void ps2_FlushCache(s32);
extern void disc_file_read(s8 *, void *);
extern void command_list_file_load(void);
extern void command_list_pictures_send(void);
extern void command_list_packet_begin(void);
extern void command_list_packet_send(void);

/* 0x311A40 */
void command_list_file_load(void) {
    disc_file_read(D_00403770, D_01D509C0);
    g_command_list_chosen = 0;
    g_command_list_page = 0;
    g_command_list_ask = 0;
    D_01D4D928 = D_01D509C0[0];
    D_01D4D920 = D_01D509C0[1];
    D_01D50990 = (s8 *)((s32)D_01D509C0 + D_01D509C0[2]);
    D_01D50980 = D_01D509D0;
    D_01D50988 = D_01D50A10;
}

/* 0x311AE0 */
void command_list_pictures_send(void) {
    B_311AE0 p;
    B_311AE0 c;
    s32 i;
    s32 o;
    sceGsSetDefLoadImage(&c, 0x3880, 1, 0, 0, 0, 8, 2);
    ps2_FlushCache(0);
    sceGsExecLoadImage(&c, D_01D50980);
    sceGsSyncPath(0, 0);
    for (i = 0; i < 8; i++) {
        o = i * 0x10000 / 2;
        sceGsSetDefLoadImage(&p, o / 4 / 64 + 0x3480, 4, 0x14, 0, 0, 0x100, 0x100);
        ps2_FlushCache(0);
        sceGsExecLoadImage(&p, D_01D50988 + (o));
        sceGsSyncPath(0, 0);
    }
}

/* 0x311C00 */
/* a digit of 24 by 24 of the font n: the GIF packet, its registers and the two corners (texture coordinates, colour and
 * place) */
void command_list_digit_draw(int x, int y, unsigned int n, int u, int v) {
    ((long *)g_list_packet_at)[0] = 0x1000000000000004;
    ((long *)g_list_packet_at)[1] = 0xE;
    ((long *)g_list_packet_at)[2] = 0;
    ((long *)g_list_packet_at)[3] = 0x3F;
    ((long *)g_list_packet_at)[4] = (((((n * 65536) / 2) / 4) / 64) + 0x3480) | 0x2007100E21410000;
    ((long *)g_list_packet_at)[5] = 6;
    ((long *)g_list_packet_at)[6] = 0;
    ((long *)g_list_packet_at)[7] = 0x14;
    ((long *)g_list_packet_at)[8] = 5;
    ((long *)g_list_packet_at)[9] = 8;
    ((long *)g_list_packet_at)[10] = 0x60AB400000008001;
    ((long *)g_list_packet_at)[11] = 0x413413;
    g_list_packet_at[24] = u * 16;
    g_list_packet_at[25] = v * 16;
    g_list_packet_at[26] = 0;
    *(g_list_packet_at + 27) = 0;
    ((int *)g_list_packet_at)[28] = 0xFF;
    ((int *)g_list_packet_at)[29] = 0x80;
    ((int *)g_list_packet_at)[30] = 0x80;
    g_list_packet_at[31] = 0x80;
    g_list_packet_at[32] = (x * 16) + 0x6C00;
    g_list_packet_at[33] = (y * 16) + 0x7200;
    g_list_packet_at[34] = 0;
    g_list_packet_at[35] = 0;
    g_list_packet_at[36] = (u + 24) * 16;
    g_list_packet_at[37] = (v + 24) * 16;
    ((int *)g_list_packet_at)[38] = 0;
    g_list_packet_at[39] = 0;
    g_list_packet_at[40] = 0xFF;
    g_list_packet_at[41] = 0x80;
    g_list_packet_at[42] = 0x80;
    g_list_packet_at[43] = 0x80;
    g_list_packet_at[44] = ((x + 24) * 16) + 0x6C00;
    ((int *)g_list_packet_at)[45] = ((y + 24) * 16) + 0x7200;
    g_list_packet_at[46] = 0;
    g_list_packet_at[47] = 0;
    g_list_packet_at += 48;
}

/* 0x311EB0 */
void command_list_packet_send(void) {
    (&D_01D4D960[0])->q = 0;
    (&D_01D4D960[0])->w[0] = (D_01D4D948 * 12) + 0x10000000;
    (&D_01D4D960[(D_01D4D948 * 12) + 1])->q = 0;
    (&D_01D4D960[(D_01D4D948 * 12) + 1])->w[0] = 0x70000000;
    ps2_FlushCache(0);
    sceDmaSend(g_dma_gif, &D_01D4D960[0]);
    while ((*((volatile s32 *)0x1000A000)) & 0x100) {
    }
    command_list_packet_begin();
}
