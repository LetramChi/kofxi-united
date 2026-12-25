/* 0x320000-0x320FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u8 a;
    u8 chr;
    u8 c[2];
    u8 d;
    u8 e[3];
    u8 f[24];
} M_13B460;
typedef struct {
    s8 q[0x14C];
    M_13B460 m[7];
    s8 r[0x1C];
} T_13B460;

extern M_13B460 *D_01DC03C0[];
extern T_13B460 teams[];
extern s16 D_01DCF370;
extern s32 D_01D4D918;
extern s32 D_01DC0388;
extern s32 D_01DC03A0[];
extern s8 D_003D0C60[];
extern s8 D_0092F340;
extern s8 D_01DC03E0;
extern u8 D_009BCED0;
extern u8 D_009BD9A0;
extern u8 D_01DC03E8[];

extern s32 func_00320D60(void);
extern s32 func_0032C8E0(s32);
extern s32 njReleaseTexture(s8 *);
extern void func_0012EDD0(void);
extern void func_0014B190(void);
extern void func_0014B510(s8);
extern void func_0014D1F0(void);
extern void func_00150940(void);
extern void func_00153830(void);
extern void func_0015C2F0(void);
extern void func_0017DBA0(void);
extern void func_0017E850(void);
extern void func_0018D430(void);
extern void func_0018D640(void);
extern void func_0018D6C0(void);
extern void func_0018F790(void);
extern void func_00197FF0(void);
extern void func_001A0C00(void);
extern void func_001A58D0(void);
extern void func_00311250(s32);
extern void func_003206C0(void);
extern void func_003208A0(void);
extern void func_003208D0(void);
extern void func_003211F0(void *);
extern void func_00322030(void);
extern void func_00322B60(void);
extern void func_0032D170(void);

/* 0x3208A0 */
void func_003208A0(void) {
    func_0032C8E0(3);
    njReleaseTexture(D_003D0C60);
}

/* 0x3208D0 */
void func_003208D0(void) {
    D_01DC03E0 = 0;
    D_01D4D918 &= ~4;
}

/* 0x320D60 */
s32 func_00320D60(void) {
    s32 i, j, k;
    func_00322030();
    func_00322B60();
    func_0017E850();
    func_0017DBA0();
    func_0015C2F0();
    func_00197FF0();
    func_0018D430();
    func_00150940();
    func_003206C0();
    D_01DCF370 = 0;
    D_009BCED0 = 0;
    D_01DC03E8[0] = 0;
    D_009BD9A0 = 0;
    D_01DC0388 = 1;
    func_0014D1F0();
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            k = j + i * 3;
            D_01DC03A0[k] = k;
            D_01DC03C0[k] = &teams[i].m[j];
            func_00311250(teams[i].m[j].chr);
        }
    }
    func_001A0C00();
    func_00153830();
    func_0014B510(D_0092F340);
    func_0014B190();
    func_0032D170();
    func_0018F790();
    func_0018D6C0();
    func_0012EDD0();
    func_0018D640();
    func_003211F0(D_01DC03E8);
    D_01DC0388 = 0;
    func_001A58D0();
    return 1;
}
