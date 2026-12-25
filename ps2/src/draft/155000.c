/* 0x155000-0x155FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 a[10];
    u8 on;
    s8 b[9];
    s16 h;
    s8 c[0x2E];
    s32 x;
    s32 y;
    s32 z;
    s8 r[0x1F8];
} T_155780;

extern T_155780 teams[];
extern u8 D_009BB820[];
extern u8 D_009BB828[];
extern u8 D_009BD9D8;
extern u8 D_009BDAB8[];
extern u8 D_009BDAF0;
extern u8 D_009BDB08;
extern u8 sides_in_play;

extern void func_001307E0(s32, s32);
extern void func_0014E0E0(void);
extern void func_00155780(u8);
extern void func_0019F740(s32);

/* 0x155780 */
void func_00155780(u8 n) {
    u8 b;
    func_0019F740(n);
    b = 1 << n;
    sides_in_play |= b;
    D_009BDB08 |= b;
    D_009BDAB8[n] = 1;
    D_009BDAF0 &= ~((1 << n) | (1 << n) << 2);
    teams[n].on = 1;
    teams[n].x = 0;
    teams[n].y = 0;
    teams[n].z = 0;
    teams[n].h = 0;
    D_009BB828[n] = 0xFF;
    D_009BB820[n] = 0xFF;
    func_001307E0(0, 0);
    D_009BD9D8 = 0;
    func_0014E0E0();
}
