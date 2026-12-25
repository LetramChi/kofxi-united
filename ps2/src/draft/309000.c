/* 0x309000-0x309FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    float x;
    float y;
    float z;
    float w;
} V4_309A20;

extern V4_309A20 D_01D31F00[];
extern s32 D_01D34720;
extern s32 D_01D34728;
extern s32 D_01D34730;
extern s32 D_01D34738;
extern s32 D_01D34740;
extern s32 D_01D34748;
extern s32 D_01D34750;
extern s32 D_01D34758;
extern s32 D_01D34760;
extern s32 D_01D34768;
extern s32 D_01D34770;
extern s32 D_01D34778;
extern s32 D_01D34780;
extern s32 D_01D34788;
extern s32 D_01D34790;
extern s8 *D_01D31E50;
extern s8 *D_01D31E58;
extern s8 D_01D320D0[];
extern s8 D_01D32140[];
extern s8 D_01D321A0[][0x60];
extern s8 D_01D32DA0[][0x60];
extern s8 D_01D347A0[];
extern u8 *D_01D33BA0;
extern void *D_01D339A0[];
extern void *D_01D33AA0[];
extern void *D_01D33B20[];

extern /* a matrix's rows by a vector's x, y and z (, in assembler) */
       /* clang-format off */
asm void func_00309740();
extern /* n points of four floats times a matrix, seen in perspective, as the GS takes them, or D_003C0710 for those out of the screen (, in assembler) */
/* clang-format off */
asm void func_00309CA0();
extern /* n triangles' points that must not be drawn (assembler) */
/* clang-format off */
asm void func_00309E80();
extern /* n triangles' points, by number, to the packet: every 32 bytes (assembler) */
/* clang-format off */
asm void func_00309E20();
extern /* n triangles' points, by number, to the packet: every 48 bytes (assembler) */
/* clang-format off */
asm void func_00309DC0();
extern /* whether the eight corners of a box fall off the same side of the screen */ int func_00309A20(void *);
extern s32 func_003087C0(void *, u8 *);
extern void func_00101150(s32, s32);
extern void func_001014C8(void *, s16, s32, s32, s32, s32, s32, s32);
extern void func_001016B0(void *, s16, s32, s32, s32, s32, s32, s32);
extern void func_001017F0(void *, void *);
extern void func_00101970(void *, void *);
extern void func_0010CEE0(s32);
extern void func_003090F0(u8 **);
extern void func_00309250(void);
extern void func_00309630(void);
extern void func_00309710(void);
extern void func_003098C0(void);
extern void func_00309D70(V4_309A20 *out, V4_309A20 *in, void *m, int n);

/* 0x3090F0 */
void func_003090F0(u8 **pp)
{
  u8 *p;
  s32 *h;
  s32 t;
  while (((u32) (*pp)) & 15)
    (*pp)++;
  h = *pp;
  t = h[0];
  p = ((u8 *) h) + 0x10;
  D_01D34790 = t;
  D_01D34748 = t;
  t = h[1];
  D_01D34788 = t;
  D_01D34740 = t;
  t = h[2];
  D_01D34780 = t;
  D_01D34738 = t;
  D_01D34778 = func_003087C0(D_01D347A0, p);
  D_01D34770 = func_003087C0(D_01D347A0, p + 0x20);
  D_01D34768 = func_003087C0(D_01D347A0, p + 0x40);
  D_01D34760 = (s32) (p + 0x60);
  D_01D34758 = (s32) (p + 0xE0);
  D_01D34750 = (s32) (p + 0x160);
  if ((*((s32 *) D_01D34760)) != (-1))
    D_01D34730 = D_01D34760;
  if ((*((s32 *) D_01D34758)) != (-1))
    D_01D34728 = D_01D34758;
  if ((*((s32 *) D_01D34750)) != (-1))
    D_01D34720 = D_01D34750;
  *pp = p + 0x1E0;
}

/* 0x309250 */
void func_00309250(void) {
    s32 i;
    for (i = 0; i < 32; i++) {
        if (D_01D33BA0[i] == 8) { func_001014C8(D_01D32140, 0x3480, 4, 0x13, 0, 0, 0x100, 0x100); func_0010CEE0(0); func_001017F0(D_01D32140, D_01D33B20[i]); func_00101150(0, 0);
            func_001016B0(D_01D320D0, 0x3480, 4, 0, 0, 0, 0x100, 0x40); func_0010CEE0(0); func_00101970(D_01D320D0, D_01D33B20[i]); func_00101150(0, 0);
            if (i < 7) { func_001014C8(D_01D32DA0[i], i * 0x10000 / 4 / 64 + 0x3480, 4, 0, 0, 0, 0x100, 0x40); func_001014C8(D_01D321A0[i], i * 0x400 / 4 / 64 + 0x3E80, 1, 0, 0, 0, 16, 16); }
            else { func_001014C8(D_01D32DA0[i], 0x3B80, 4, 0, 0, 0, 0x100, 0x40); func_001014C8(D_01D321A0[i], 0x3E9C, 1, 0, 0, 0, 16, 16); } }
        else if (D_01D33BA0[i] == 4) { func_001014C8(D_01D32140, 0x3480, 4, 0x14, 0, 0, 0x100, 0x100); func_0010CEE0(0); func_001017F0(D_01D32140, D_01D33B20[i]); func_00101150(0, 0);
            func_001016B0(D_01D320D0, 0x3480, 4, 0, 0, 0, 0x100, 0x20); func_0010CEE0(0); func_00101970(D_01D320D0, D_01D33B20[i]); func_00101150(0, 0);
            if (i < 7) { func_001014C8(D_01D32DA0[i], i * 0x10000 / 4 / 64 + 0x3480, 4, 0, 0, 0, 0x100, 0x20); func_001014C8(D_01D321A0[i], i * 0x400 / 4 / 64 + 0x3E80, 1, 0, 0, 0, 8, 2); }
            else { func_001014C8(D_01D32DA0[i], 0x3B80, 4, 0, 0, 0, 0x100, 0x20); func_001014C8(D_01D321A0[i], 0x3E9C, 1, 0, 0, 0, 8, 2); } }
    }
}

/* 0x309710 */
void func_00309710(void) {
    D_01D31E58 = D_01D31E50 + 0x200000;
    func_00309630();
}

/* 0x309740 */
/* a matrix's rows by a vector's x, y and z (VU0, in assembler) */
/* clang-format off */
asm void func_00309740(void) { .set noreorder
    lqc2 vf15, 0(a1)
    lqc2 vf6, 0(a0)
    lqc2 vf7, 0x10(a0)
    lqc2 vf8, 0x20(a0)
    vmulx.x vf6, vf6, vf15x
    vmuly.y vf7, vf7, vf15y
    vmulz.z vf8, vf8, vf15z
    sqc2 vf6, 0(a0)
    sqc2 vf7, 0x10(a0)
    jr ra
    sqc2 vf8, 0x20(a0)
}

/* 0x3098C0 */
void func_003098C0(void) {
    s32 i;
    for (i = 0; i < 7; i++) {
        if (D_01D33BA0[i] == 8) {
            if (D_01D339A0[i]) { func_0010CEE0(0); func_001017F0(D_01D32DA0[i], D_01D339A0[i]); func_00101150(0, 0); func_001017F0(D_01D321A0[i], D_01D33AA0[i]); }
            else { func_0010CEE0(0); func_001017F0(D_01D32DA0[i], D_01D33B20[i]); func_00101150(0, 0); func_001017F0(D_01D321A0[i], D_01D33AA0[i]); }
        } else if (D_01D33BA0[i] == 4) { func_0010CEE0(0); func_001017F0(D_01D32DA0[i], D_01D33B20[i]); func_00101150(0, 0); func_001017F0(D_01D321A0[i], D_01D33AA0[i]); }
    }
}

/* 0x309A20 */
/* whether the eight corners of a box fall off the same side of the screen */
int func_00309A20(void *m)
{
  V4_309A20 v[8];
  func_00309D70(v, D_01D31F00, m, 8);
  if ((((((((v[0].x < 1728.0f) && (v[1].x < 1728.0f)) && (v[2].x < 1728.0f)) && (v[3].x < 1728.0f)) && (v[4].x < 1728.0f)) && (v[5].x < 1728.0f)) && (v[6].x < 1728.0f)) && (v[7].x < 1728.0f))
  {
    return 1;
  }
  if ((((((((v[0].x > 2368.0f) && (v[1].x > 2368.0f)) && (v[2].x > 2368.0f)) && (v[3].x > 2368.0f)) && (v[4].x > 2368.0f)) && (v[5].x > 2368.0f)) && (v[6].x > 2368.0f)) && (v[7].x > 2368.0f))
  {
    return 1;
  }
  if ((((((((v[0].y > 2272.0f) && (v[1].y > 2272.0f)) && (v[2].y > 2272.0f)) && (v[3].y > 2272.0f)) && (v[4].y > 2272.0f)) && (v[5].y > 2272.0f)) && (v[6].y > 2272.0f)) && (v[7].y > 2272.0f))
  {
    return 1;
  }
  if ((((((((v[0].y < 1824.0f) && (v[1].y < 1824.0f)) && (v[2].y < 1824.0f)) && (v[3].y < 1824.0f)) && (v[4].y < 1824.0f)) && (v[5].y < 1824.0f)) && (v[6].y < 1824.0f)) && (v[7].y < 1824.0f))
  {
    return 1;
  }
  return 0;
}

/* 0x309CA0 */
/* n points of four floats times a matrix, seen in perspective, as the GS takes them, or D_003C0710 for those out of the screen (VU0, in assembler) */
/* clang-format off */
asm void func_00309CA0(void) { .set noreorder
    lui v1, 0x3C            /* D_003C0710: the compiler takes no symbol here */
    daddu t1, a2, zero
    daddu t0, a3, zero
    addiu v1, v1, 0x710
    lqc2 vf4, 0(a1)
    lqc2 vf5, 0x10(a1)
    lqc2 vf6, 0x20(a1)
    lqc2 vf7, 0x30(a1)
    lq a2, 0(v1)
    ori a3, zero, 0x4580
    dsll a3, a3, 16
    dsll a3, a3, 16
    ori a3, a3, 0x4580
    dsll a3, a3, 16
    qmtc2.ni a3, vf13
    vsub.xyzw vf11, vf0, vf0
L309CE0:
    lqc2 vf8, 0(t1)
    vmulax.xyzw ACC, vf4, vf8x
    vmadday.xyzw ACC, vf5, vf8y
    vmaddaz.xyzw ACC, vf6, vf8z
    vmaddw.xyzw vf9, vf7, vf8w
    vdiv Q, vf0w, vf9w
    vwaitq
    vmulq.xyz vf9, vf9, Q
    vnop
    ctc2.ni zero, vi16
    vsub.xyw vf12, vf9, vf11
    vsub.xy vf12, vf13, vf9
    vnop
    vnop
    vnop
    vnop
    cfc2.ni a3, vi16
    andi a3, a3, 0xC0
    bnez a3, L309D54
    nop
    vmfir.w vf9, vi0
    vftoi4.xyzw vf10, vf9
    sqc2 vf10, 0(a0)
    addi t0, t0, -1
    addi t1, t1, 0x10
    bne zero, t0, L309CE0
    addi a0, a0, 0x10
    j L309D68
    nop
L309D54:
    sq a2, 0(a0)
    addi t0, t0, -1
    addi t1, t1, 0x10
    bne zero, t0, L309CE0
    addi a0, a0, 0x10
L309D68:
    jr ra
    nop
}

/* 0x309DC0 */
/* n triangles' points, by number, to the packet: every 48 bytes (assembler) */
/* clang-format off */
asm void func_00309DC0(void) { .set noreorder
    daddu t0, a2, zero
    daddu v1, a3, zero
L309DC8:
    lhu a2, 0(t0)
    addu a2, a2, a1
    lq a3, 0(a2)
    sq a3, 0x20(a0)
    lhu a2, 2(t0)
    addu a2, a2, a1
    lq a3, 0(a2)
    sq a3, 0x50(a0)
    lhu a2, 4(t0)
    addu a2, a2, a1
    lq a3, 0(a2)
    sq a3, 0x80(a0)
    addiu a0, a0, 0x90
    addiu t0, t0, 6
    addi v1, v1, -1
    bne zero, v1, L309DC8
    nop
    jr ra
    nop
}

/* 0x309E20 */
/* n triangles' points, by number, to the packet: every 32 bytes (assembler) */
/* clang-format off */
asm void func_00309E20(void) { .set noreorder
    daddu t0, a2, zero
    daddu v1, a3, zero
L309E28:
    lhu a2, 0(t0)
    addu a2, a2, a1
    lq a3, 0(a2)
    sq a3, 0x10(a0)
    lhu a2, 2(t0)
    addu a2, a2, a1
    lq a3, 0(a2)
    sq a3, 0x30(a0)
    lhu a2, 4(t0)
    addu a2, a2, a1
    lq a3, 0(a2)
    sq a3, 0x50(a0)
    addiu a0, a0, 0x60
    addiu t0, t0, 6
    addi v1, v1, -1
    bne zero, v1, L309E28
    nop
    jr ra
    nop
}

/* 0x309E80 */
/* n triangles' points that must not be drawn (assembler) */
/* clang-format off */
asm void func_00309E80(void) { .set noreorder
    lui v1, 0x3C            /* D_003C0720: the compiler takes no symbol here */
    addiu v1, v1, 0x720
    lw a3, 0x2C(a0)
    bltzl a3, L309EB8
    nop
    lq a2, 0(v1)
L309E98:
    sq a2, 0x20(a0)
    sq a2, 0x50(a0)
    sq a2, 0x80(a0)
    addiu a0, a0, 0x90
    addi a1, a1, -1
    bne zero, a1, L309E98
    nop
    nop
L309EB8:
    jr ra
    nop
}
