/* 0x153000-0x153FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef union {
    struct {
        u32 ofs : 24;
        u32 ty : 8;
    } b;
    u32 w;
} EN_153640;
typedef struct {
    u32 n;
    EN_153640 e[1];
} HD_153640;

extern HD_153640 *D_0092EF70;
extern s32 D_0092EF60;
extern s32 D_0092EF68;
extern s8 *D_0092EF78;
extern s8 *D_0092EF80;
extern s8 *D_0092EF88;
extern s8 D_0035E7B8[];
extern s8 D_003DD118[];
extern s8 D_003DD130[];
extern s8 D_0092F340;
extern void *D_0092EF58;
extern void *D_01D31E50;

extern s32 func_00153640(void);
extern s32 func_001537D0(void);
extern s32 func_0032C8B0(s32, s32);
extern s32 sprintf(s8 *, s8 *, ...);
extern void *syMalloc(s32);
extern void func_001A40D0(s8 *, void *, s32);
extern void func_00309710(void);
extern void func_003225E0(void *, s32, void *, s32, s32);
extern void func_0032C890(s32, void *);

/* 0x153640 */
s32 func_00153640(void) {
    s8 nm[0x20];
    u32 i;
    HD_153640 *p;
    u32 n;
    sprintf(nm, D_003DD118, D_0092F340);
    D_0092EF58 = syMalloc(0x380000);
    func_001A40D0(nm, D_0092EF58, 0x380000);
    func_0032C890(4, D_0092EF58);
    D_0092EF70 = (HD_153640 *)func_0032C8B0(4, 0);
    D_0092EF68 = func_0032C8B0(4, 1);
    if (D_0092F340 == 4) {
        D_0092EF60 = func_0032C8B0(4, 2);
    } else {
        D_0092EF60 = 0;
    }
    p = D_0092EF70;
    n = p->n;
    for (i = 0; i < n; i++) {
        u32 o = p->e[i].b.ofs;
        switch ((p->e[i].w >> 24) & 0xFF) {
        case 0:
            D_0092EF88 = ((s8 *)p) + o;
            break;
        case 1:
            D_0092EF80 = ((s8 *)p) + o;
            break;
        case 2:
            D_0092EF78 = ((s8 *)p) + o;
            break;
        case 3:
            func_003225E0(p, 3, D_0035E7B8, 1, 0x100);
            break;
        }
    }
    return 1;
}

/* 0x1537D0 */
s32 func_001537D0(void) {
    s8 nm[0x20];
    sprintf(nm, D_003DD130, D_0092F340 - 8);
    D_01D31E50 = syMalloc(0x380000);
    func_001A40D0(nm, D_01D31E50, 0x380000);
    func_00309710();
    return 1;
}
