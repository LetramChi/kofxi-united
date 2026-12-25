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
extern int *D_01D4D950;
extern s32 D_009BE688;
extern s32 D_01D4D920;
extern s32 D_01D4D928;
extern s32 D_01D4D930;
extern s32 D_01D4D938;
extern s32 D_01D4D940;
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
    func_00311C00(int, int, unsigned int, int, int);
extern void func_00101150(s32, s32);
extern void func_001014C8(void *, s16, s32, s32, s32, s32, s32, s32);
extern void func_001017F0(void *, void *);
extern void func_00102810(s32, void *);
extern void func_0010CEE0(s32);
extern void func_001A3DB0(s8 *, void *);
extern void func_00311A40(void);
extern void func_00311AE0(void);
extern void func_00311E90(void);
extern void func_00311EB0(void);

/* 0x311A40 */
void func_00311A40(void) {
    func_001A3DB0(D_00403770, D_01D509C0);
    D_01D4D940 = 0;
    D_01D4D938 = 0;
    D_01D4D930 = 0;
    D_01D4D928 = D_01D509C0[0];
    D_01D4D920 = D_01D509C0[1];
    D_01D50990 = (s8 *)((s32)D_01D509C0 + D_01D509C0[2]);
    D_01D50980 = D_01D509D0;
    D_01D50988 = D_01D50A10;
}

/* 0x311AE0 */
void func_00311AE0(void) {
    B_311AE0 p;
    B_311AE0 c;
    s32 i;
    s32 o;
    func_001014C8(&c, 0x3880, 1, 0, 0, 0, 8, 2);
    func_0010CEE0(0);
    func_001017F0(&c, D_01D50980);
    func_00101150(0, 0);
    for (i = 0; i < 8; i++) {
        o = i * 0x10000 / 2;
        func_001014C8(&p, o / 4 / 64 + 0x3480, 4, 0x14, 0, 0, 0x100, 0x100);
        func_0010CEE0(0);
        func_001017F0(&p, D_01D50988 + (o));
        func_00101150(0, 0);
    }
}

/* 0x311C00 */
/* a digit of 24 by 24 of the font n: the GIF packet, its registers and the two corners (texture coordinates, colour and
 * place) */
void func_00311C00(int x, int y, unsigned int n, int u, int v) {
    ((long *)D_01D4D950)[0] = 0x1000000000000004;
    ((long *)D_01D4D950)[1] = 0xE;
    ((long *)D_01D4D950)[2] = 0;
    ((long *)D_01D4D950)[3] = 0x3F;
    ((long *)D_01D4D950)[4] = (((((n * 65536) / 2) / 4) / 64) + 0x3480) | 0x2007100E21410000;
    ((long *)D_01D4D950)[5] = 6;
    ((long *)D_01D4D950)[6] = 0;
    ((long *)D_01D4D950)[7] = 0x14;
    ((long *)D_01D4D950)[8] = 5;
    ((long *)D_01D4D950)[9] = 8;
    ((long *)D_01D4D950)[10] = 0x60AB400000008001;
    ((long *)D_01D4D950)[11] = 0x413413;
    D_01D4D950[24] = u * 16;
    D_01D4D950[25] = v * 16;
    D_01D4D950[26] = 0;
    *(D_01D4D950 + 27) = 0;
    ((int *)D_01D4D950)[28] = 0xFF;
    ((int *)D_01D4D950)[29] = 0x80;
    ((int *)D_01D4D950)[30] = 0x80;
    D_01D4D950[31] = 0x80;
    D_01D4D950[32] = (x * 16) + 0x6C00;
    D_01D4D950[33] = (y * 16) + 0x7200;
    D_01D4D950[34] = 0;
    D_01D4D950[35] = 0;
    D_01D4D950[36] = (u + 24) * 16;
    D_01D4D950[37] = (v + 24) * 16;
    ((int *)D_01D4D950)[38] = 0;
    D_01D4D950[39] = 0;
    D_01D4D950[40] = 0xFF;
    D_01D4D950[41] = 0x80;
    D_01D4D950[42] = 0x80;
    D_01D4D950[43] = 0x80;
    D_01D4D950[44] = ((x + 24) * 16) + 0x6C00;
    ((int *)D_01D4D950)[45] = ((y + 24) * 16) + 0x7200;
    D_01D4D950[46] = 0;
    D_01D4D950[47] = 0;
    D_01D4D950 += 48;
}

/* 0x311EB0 */
void func_00311EB0(void) {
    (&D_01D4D960[0])->q = 0;
    (&D_01D4D960[0])->w[0] = (D_01D4D948 * 12) + 0x10000000;
    (&D_01D4D960[(D_01D4D948 * 12) + 1])->q = 0;
    (&D_01D4D960[(D_01D4D948 * 12) + 1])->w[0] = 0x70000000;
    func_0010CEE0(0);
    func_00102810(D_009BE688, &D_01D4D960[0]);
    while ((*((volatile s32 *)0x1000A000)) & 0x100) {
    }
    func_00311E90();
}
