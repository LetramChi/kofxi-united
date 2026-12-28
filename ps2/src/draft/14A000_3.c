/* 0x14A000-0x14AFFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 D_00415D00;
extern s32 g_afs_file;
extern s8 D_003DCDD0[];

extern s32 ADXF_OpenAfs(s32, s32);
extern s32 ADXF_GetFsizeSct(s32);
extern s32 ADXF_GetStat(s32);
extern s32 printf(s8 *, ...);
extern u64 afs_read_now(u16, void *);
extern void ADXF_Close(s32);
extern void sceGsSyncV(s32);
extern void sceGsSyncPath(s32, s32);
extern void ADXF_ReadNw(s32, s32, void *);
extern void func_001B3FA8(void);
extern void func_001B40F0(void);

/* 0x14ADF0 */
u64 afs_read_now(u16 f, void *d) {
    s32 p;
    s32 size;
    s32 r;
    p = ADXF_OpenAfs(0, f);
    size = ADXF_GetFsizeSct(p) * 2048;
    ADXF_ReadNw(p, size / 2048, d);
    sceGsSyncPath(0, 0);
    while ((r = ADXF_GetStat(p)) != 3) {
        if (r == 4) {
            ADXF_Close(p);
            printf(D_003DCDD0);
            p = ADXF_OpenAfs(0, f);
            size = ADXF_GetFsizeSct(p) * 2048;
            ADXF_ReadNw(p, size / 2048, d);
            sceGsSyncPath(0, 0);
        }
        func_001B3FA8();
        func_001B40F0();
        sceGsSyncV(0);
    }
    ADXF_Close(p);
    g_afs_file = 0;
    D_00415D00 = 0;
    return (u32)size;
}
