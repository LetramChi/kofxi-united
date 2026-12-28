/* 0x1A7000-0x1A7FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef int __attribute__((mode(TI))) s128_1A0F90;

extern int D_01BEFCC0[];
extern int D_01BF31B0[];

extern /* the packet that draws a picture of 640 by 448 in squares of 64 by 32 */ void screen_picture_packet_make(void);

/* 0x1A7B70 */
/* the packet that draws a picture of 640 by 448 in squares of 64 by 32 */
void screen_picture_packet_make(void) {
    int *p;
    int x;
    int y;
    int u;
    int v;
    *((s128_1A0F90 *)D_01BEFCC0) = 0;
    D_01BEFCC0[0] = 0x1000034E;
    ((long *)D_01BEFCC0)[2] = 0x1000000000000004;
    ((long *)D_01BEFCC0)[3] = 0xE;
    ((long *)D_01BEFCC0)[4] = 0;
    ((long *)D_01BEFCC0)[5] = 0x3F;
    ((long *)D_01BEFCC0)[6] = 0x200000066802A300;
    ((long *)D_01BEFCC0)[7] = 6;
    ((long *)D_01BEFCC0)[8] = 0x60;
    ((long *)D_01BEFCC0)[9] = 0x14;
    ((long *)D_01BEFCC0)[10] = 5;
    ((long *)D_01BEFCC0)[11] = 8;
    ((long *)D_01BEFCC0)[12] = 0x60AB40000000808C;
    ((long *)D_01BEFCC0)[13] = 0x513513;
    p = &D_01BEFCC0[28];
    v = 0;
    for (y = 0; y < 14; y++) {
        u = 0;
        for (x = 0; x < 10; x++) {
            p[0] = u * 16;
            p[1] = v * 16;
            p[2] = 0;
            p[3] = 0;
            p[4] = 0x80;
            p[5] = 0x80;
            p[6] = 0x80;
            p[7] = 0x40;
            p[8] = (u * 16) + 0x6C00;
            p[9] = (v * 16) + 0x7200;
            p[10] = 0;
            p[11] = 0;
            p[12] = ((u + 64) * 16) - 8;
            p[13] = ((v + 32) * 16) - 8;
            p[14] = 0;
            p[15] = 0;
            p[16] = 0x80;
            p[17] = 0x80;
            p[18] = 0x80;
            p[19] = 0x40;
            p[20] = ((u + 64) * 16) + 0x6C00;
            p[21] = ((v + 32) * 16) + 0x7200;
            p[22] = 0;
            p[23] = 0;
            p += 24;
            u += 64;
        }
        v += 32;
    }
    *((s128_1A0F90 *)D_01BF31B0) = 0;
    D_01BF31B0[0] = 0x70000000;
}
