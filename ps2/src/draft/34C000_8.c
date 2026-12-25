/* 0x34C000-0x34CFFF, part 8: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 a;
    s32 b;
    s32 c;
} PG_33F2C0;
typedef struct {
    s8 n[0x1A];
    s8 m[0x1A];
    s8 r[0xA4];
} I_34CF90;
typedef struct {
    s32 a;
    s32 n;
    s8 q[0x98];
    I_34CF90 it[1];
} J_34CF90;
typedef struct {
    u8 a;
    s8 n[0x21];
    s8 m[0x22];
    s8 u[0x42];
    s8 v[0x42];
} Z_34CF90;

extern J_34CF90 D_01DEDDC0;
extern Z_34CF90 *D_003D4090;
extern s32 D_01DDEAB8;
extern s32 D_01DE4370;

extern void *memcpy(void *, void *, u32);
extern void *memset(void *, s32, u32);
extern void func_0020D730(s8 *, s8 *);
extern void func_0020FE58(s32, s32, void *, s32);
extern void func_00347260(void (*)(void));
extern void func_0034CF90(void);
extern void func_0034D130(void);

/* 0x34CF90 */
void func_0034CF90(void) {
    PG_33F2C0 b;
    u16 i;
    s8 *p;
    J_34CF90 *j = (J_34CF90 *)(s32)&D_01DEDDC0;
    if (j->n) {
        for (i = 0; i < j->n; i++) {
            D_003D4090[i].a = 0xFF;
            p = j->it[i].n;
            memcpy(D_003D4090[i].n, p, 16);
            D_003D4090[i].n[15] = 0;
            memcpy(D_003D4090[i].m, p + 0x1A, 16);
            D_003D4090[i].m[15] = 0;
            func_0020D730(D_003D4090[i].u, D_003D4090[i].n);
            func_0020D730(D_003D4090[i].v, D_003D4090[i].m);
        }
    }
    memset(&b, 0, 12);
    b.a = 0;
    b.b = D_01DE4370 * 20 + 11;
    b.c = 10;
    func_0020FE58(D_01DDEAB8, 0x1410, &b, 12);
    func_00347260(func_0034D130);
}
