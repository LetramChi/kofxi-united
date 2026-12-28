/* 0x14A000-0x14AFFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 D_00415D00;
extern s32 g_afs_file;
extern s8 D_003DCDD0[];
extern s8 D_003DCDF0[];

extern s32 ADXF_Close(s32);
extern s32 afs_read_start(s32, s32);
extern s32 afs_read_poll(s32, s32);
extern s32 ADXF_GetNumReadSct(s32);
extern s32 ADXF_GetStat(s32);
extern s32 printf(s8 *);

/* 0x14AD20 */
s32 afs_read_poll(s32 arg0, s32 arg1) {
    s32 temp_v0;

    temp_v0 = ADXF_GetStat(g_afs_file);
    if (temp_v0 != 3) {
        if (temp_v0 == 4) {
            ADXF_Close(g_afs_file);
            g_afs_file = 0;
            printf(D_003DCDD0);
            afs_read_start(arg0, arg1);
            return 0;
        }
        printf(D_003DCDF0);
        return 0;
    }
    D_00415D00 = ADXF_GetNumReadSct(g_afs_file);
    ADXF_Close(g_afs_file);
    g_afs_file = 0;
    return 1;
}
