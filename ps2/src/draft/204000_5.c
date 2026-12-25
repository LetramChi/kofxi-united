/* 0x204000-0x204FFF, part 5: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u16 page;
    u16 u;
    u16 v;
    u16 w;
    u16 h;
    u16 next;
} PIECE_204890;
typedef struct {
    u16 x;
    u16 y;
} POS_204890;
typedef struct {
    s32 k0;
    s32 a[5];
    s32 k18;
} G_204890;

extern G_204890 *D_01C09BF8;
extern PIECE_204890 D_00399C80[];
extern PIECE_204890 D_00399F74[];
extern PIECE_204890 D_0039A058[];
extern PIECE_204890 D_0039A100[];
extern POS_204890 D_0039A160[];
extern s32 D_00399820[];
extern u16 *D_009EB7C8;
extern u8 D_003998A0[];

extern void func_00204480(s32, s32, PIECE_204890 *);
extern void func_00204510(void);
extern void func_00204890(void);
extern void func_00204D20(u8, u8, u8);

/* 0x204890 */
void func_00204890(void) {
    s32 v;
    s32 *y;
    s8 m = 0;
    PIECE_204890 r;
    POS_204890 *q = &D_0039A160[27];
    for (v = 0; v < 16; v++) {
        if (D_009EB7C8[(D_003998A0[D_01C09BF8->k0] * 16) + v] != 0xFFFF) {
            r.page = 1;
            r.u = 0;
            r.v = (v * 16) + 0x28;
            r.w = 0x100;
            r.h = 16;
#ifdef KOFXI_PORT
            r.next = 0; /* never given: what the stack had */
#endif
            func_00204480(q->x, D_00399820[m], &r);
            m++;
        }
    }
    if (D_01C09BF8->k18) {
        {
            POS_204890 *p = &D_0039A160[28];
            func_00204480(p->x, p->y, D_0039A058);
        }
        {
            POS_204890 *p = &D_0039A160[28];
            func_00204480(p->x - 0x20, p->y - 0x10, D_0039A100);
        }
    }
    func_00204510();
}

/* 0x204D20 */
void func_00204D20(u8 h, u8 m, u8 s) {
    func_00204480(((POS_204890 *)((s32)(&D_0039A160[16])))->x + (h * 4), ((POS_204890 *)((s32)(&D_0039A160[16])))->y,
                  D_00399F74);
    func_00204480(((POS_204890 *)((s32)(&D_0039A160[17])))->x + (m * 4), ((POS_204890 *)((s32)(&D_0039A160[17])))->y,
                  D_00399F74);
    func_00204480(((POS_204890 *)((s32)(&D_0039A160[18])))->x + (s * 4), ((POS_204890 *)((s32)(&D_0039A160[18])))->y,
                  D_00399F74);
    func_00204480(((POS_204890 *)((s32)(&D_0039A160[22])))->x, ((POS_204890 *)((s32)(&D_0039A160[22])))->y,
                  &D_00399C80[h % 10]);
    func_00204480(((POS_204890 *)((s32)(&D_0039A160[19])))->x, ((POS_204890 *)((s32)(&D_0039A160[19])))->y,
                  &D_00399C80[h / 10]);
    func_00204480(((POS_204890 *)((s32)(&D_0039A160[23])))->x, ((POS_204890 *)((s32)(&D_0039A160[23])))->y,
                  &D_00399C80[m % 10]);
    func_00204480(((POS_204890 *)((s32)(&D_0039A160[20])))->x, ((POS_204890 *)((s32)(&D_0039A160[20])))->y,
                  &D_00399C80[m / 10]);
    func_00204480(((POS_204890 *)((s32)(&D_0039A160[24])))->x, ((POS_204890 *)((s32)(&D_0039A160[24])))->y,
                  &D_00399C80[s % 10]);
    func_00204480(((POS_204890 *)((s32)(&D_0039A160[21])))->x, ((POS_204890 *)((s32)(&D_0039A160[21])))->y,
                  &D_00399C80[s / 10]);
}
