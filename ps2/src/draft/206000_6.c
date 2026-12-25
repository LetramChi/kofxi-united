/* 0x206000-0x206FFF, part 6: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    void *f;
    unsigned int a;
    unsigned int t;
} NJS_TEXNAME_206DF0;
typedef struct {
    NJS_TEXNAME_206DF0 *textures;
    unsigned int nbTexture;
} NJS_TEXLIST_206DF0;
typedef struct {
    float x;
    float y;
    float z;
    float u;
    float v;
    unsigned int col;
    unsigned int ocol;
} VTX_206DF0;
typedef struct {
    unsigned char b0;
    unsigned char b1;
    unsigned char b2;
    unsigned char b3;
    unsigned char b4;
    unsigned char b5;
    short w6;
    short w8;
    short w10;
    short w12;
    short w14;
} COLOR_206DF0;
typedef struct {
    int l0;
    char unk4[4];
    unsigned short w8;
    unsigned short w10;
    short w12;
    short w14;
    unsigned char b16;
    unsigned char b17;
    unsigned char b18;
    unsigned char b19;
    unsigned char b20;
    unsigned char b21;
    unsigned char b22;
    unsigned char b23;
    COLOR_206DF0 c24;
} PART_206DF0;
typedef struct {
    unsigned char **l0;
    NJS_TEXLIST_206DF0 *l4;
    char unk8[4];
    unsigned int l12;
    char unk16[8];
    unsigned int col[4];
    unsigned int ocol[4];
    char unk56[5];
    unsigned char b61;
    char unk62[2];
} SPRSRC_206DF0;
typedef struct {
    SPRSRC_206DF0 *l0;
    VTX_206DF0 *l4;
    unsigned int l8;
    unsigned int l12;
    char unk16[4];
    unsigned int l20;
    int l24;
    short w28;
    short w30;
    char unk32[2];
    short w34;
    unsigned short w36;
    char unk38[2];
    float f40;
    float f44;
    unsigned char b48;
    char unk49[1];
    short w50;
    short w52;
    unsigned char b54;
    char unk55[1];
    float f56;
} FSPR_206DF0;
typedef struct {
    short w0;
    short w2;
    float f4;
    char b8;
    char unk9[39];
    unsigned char b48;
    unsigned char b49;
    char unk50[14];
    int l64;
    int l68;
    char unk72[68];
    unsigned char b140;
    char unk141[3];
    float f144;
    float f148;
    char unk152[4];
    SPRSRC_206DF0 src;
    unsigned int l220;
    char unk224[10];
    unsigned short w234;
    char unk236[388];
    unsigned int l624;
    char unk628[30];
    unsigned short w658;
    char unk660[4];
    unsigned char b664;
    char unk665[1];
    unsigned char b666;
    char unk667[1];
    PART_206DF0 part[3];
    char unk788[376];
    unsigned int fl[3];
    unsigned int fl2[3];
    char unk1188[76];
    unsigned char b1264;
    char unk1265[271];
    int l1536;
    int l1540;
} OBJ_206DF0;
typedef struct {
    s32 cur;
    s32 p;
    s32 st;
    s32 all;
    s32 p2;
    s32 x;
    s32 y;
    s32 two;
    s32 h20;
    s8 q[0xC];
    s32 z30;
    s8 qb[0x28];
    s32 z5C;
    u8 a60;
    u8 a61;
    u8 a62;
    u8 a63;
    u8 a64;
    u8 a65;
    u8 a66;
    u8 a67;
    s8 q2[4];
    u16 u6C;
    u16 pal[0x25B];
    u8 t[1];
} S_206DF0;

extern S_206DF0 *D_01C09BF8;
extern s32 D_01C09BE0;
extern s32 D_01C09BE4;
extern u16 *D_01C09BF0;
extern u16 D_009BF240[][512];
extern u8 D_003998A0[];
extern u8 D_01DDE820;

extern float func_0012FB50(unsigned int a, unsigned char b, float z0);
extern int func_00160790(COLOR_206DF0 *c);
extern u32 *func_0018D780(u16);
extern void *func_0018DA90(unsigned short ch);
extern void *memcpy(void *, void *, u32);
extern void *memset(void *, s32, u32);
extern void func_0012EEF0(OBJ_206DF0 *o);
extern void func_0019F2C0(int m);
extern void func_002067B0(s32, s32, s32, s32, s32, s32);
extern void func_00206B30(s32, s32, s32, s32, s32, s32);
extern void func_00206DF0(OBJ_206DF0 *);
extern void func_0031E550(void);
extern void func_0032DC80(void *, s32);
extern void func_0032DEE0(s32, s32, void *, void *);

/* 0x206DF0 */
void func_00206DF0(OBJ_206DF0 *o) {
    short x;
    void *tex;
    short y;
    int rows;
    unsigned char *p;
    float sx;
    PART_206DF0 *part;
    short y0;
    float sy;
    float k;
    unsigned int *tbl;
    unsigned int v;
    unsigned int l112;
    short x0;
    unsigned short filt;
    long i;
    u16 *pal;
    sx = o->f144;
    sy = o->f148;
    k = 1.0f;
    if (D_01C09BF8->y) {
        k = 0.5f;
    }
    if (D_01DDE820 == 5) {
        x = D_01C09BE0;
        y = D_01C09BE4;
    } else {
        x = o->w0;
        y = o->w2;
    }
    if (o->b48 & 8) {
        if (o->b140 & 2) {
            x += o->l64 * sx;
        } else {
            x -= o->l64 * sx;
        }
    }
    if (o->b49 & 8) {
        if (o->b140 & 1) {
            y += o->l68 * sy;
        } else {
            y -= o->l68 * sy;
        }
    }
    if (o->b140 & 2) {
        x += o->l1536 * sx;
    } else {
        x -= o->l1536 * sx;
    }
    if (o->b140 & 1) {
        y += o->l1540 * sy;
    } else {
        y -= o->l1540 * sy;
    }
    part = o->part;
    func_0012EEF0(o);
    if (!(o->l624 & 4)) {
        func_0019F2C0(0x18000);
        o->b666 &= ~1;
        for (i = 0; i < 3; i++) {
            if ((o->l220 & 0x180000) && i) {
                continue;
            }
            if (part->b17 && part->b16) {
                switch ((part->b18 >> 4) & 15) {
                case 0:
                    o->f4 = func_0012FB50(o->l220, o->b8, o->f4);
                    break;
                case 1:
                    func_0012FB50(o->l220, 1, o->f4);
                    break;
                case 2:
                    func_0012FB50(o->l220, 2, o->f4);
                    break;
                case 3:
                    func_0012FB50(o->l220, 3, o->f4);
                    break;
                case 4:
                    func_0012FB50(o->l220, 4, o->f4);
                    break;
                case 5:
                    func_0012FB50(o->l220, 5, o->f4);
                    break;
                case 6:
                    func_0012FB50(o->l220, 6, o->f4);
                    break;
                }
                tbl = func_0018D780(o->w234);
                if (tbl[0] <= part->w8) {
                    part->w8 = 0;
                }
                l112 = tbl[part->w8 + 1];
                p = ((unsigned char *)func_0018D780(o->w234)) + l112;
                v = *((unsigned int *)p);
                part->b19 = v;
                part->b20 = v >> 8;
                filt = (v >> 16) & 255;
                rows = (unsigned int)((unsigned char)(v >> 24));
                part->b22 = filt;
                part->b23 = rows;
                if (D_01DDE820 == 5) {
                    memcpy(D_01C09BF8->pal, D_01C09BF0 + ((o->w234 * 0xC00) + (part->b19 * 16)), 0x20);
                } else if (D_01C09BF8->x) {
                    memset(D_01C09BF8->pal, 0, 0x20);
                    if (part->b19 == D_01C09BF8->t[D_01C09BF8->a65 + (D_01C09BF8->z5C * 16)]) {
                        D_01C09BF8->pal[D_01C09BF8->a64 + 1] = 0xFFFF;
                    }
                } else {
                    memcpy(D_01C09BF8->pal,
                           &D_009BF240[D_003998A0[D_01C09BF8->cur]][(D_01C09BF8->h20 * 256) + (part->b19 * 16)], 0x20);
                }
                pal = D_01C09BF8->pal;
                l112 = part->c24.b5;
                l112 = (l112 != 255) ? (l112) : (part->c24.b4);
                if (D_01C09BF8->z30) {
                    l112 = 255;
                }
                if (!(o->l624 & 0x49200)) {
                    if (!(o->l624 & 0x200000)) {
                        func_00160790(&part->c24);
                    }
                }
                v = (unsigned char)(part->b21 ^ o->b140);
                if (v & 2) {
                    x0 = x - ((short)(part->w12 * sx));
                } else {
                    x0 = x + ((short)(part->w12 * sx));
                }
                if (v & 1) {
                    y0 = y - ((short)(part->w14 * sy));
                } else {
                    y0 = y + ((short)(part->w14 * sy));
                }
                tex = *((void **)func_0018DA90(o->w234));
                if (v & 2) {
                    x0 -= sx * (((unsigned short)filt) * 8);
                }
                if (v & 1) {
                    y0 -= sy * (((unsigned short)rows) * 8);
                }
                func_0031E550();
                func_0032DC80(pal, 0);
                func_0032DEE0((unsigned short)filt, (unsigned short)rows, p + 4, tex);
                if (D_01DDE820 == 5) {
                    func_00206B30(x0, y0, (unsigned short)filt, (unsigned short)rows, l112, v);
                } else {
                    func_002067B0(D_01C09BE0 + (x0 * k), D_01C09BE4 + (y0 * k), (unsigned short)filt,
                                  (unsigned short)rows, l112, v);
                }
            }
            part++;
        }
    }
}
