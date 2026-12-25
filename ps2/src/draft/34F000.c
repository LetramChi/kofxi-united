/* 0x34F000-0x34FFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 a;
    s32 b;
    s32 c;
} PG_33F2C0;

extern s32 D_009BD9C0;
extern s32 D_01DDEAB8;
extern s32 D_01DE4370;
extern s32 D_01DEDD80;
extern s32 D_01DFBE70;
extern s8 D_004052C0[];

extern s32 func_0010F948(s8 *, ...);
extern s32 func_0014E3F0(s32, s32);
extern s32 func_001A3420(s32, s32, s32);
extern s32 func_001A48C0(s32);
extern s32 func_002099E0(s8 *, s32);
extern s32 task_set_next(s8 *);
extern void *memset(void *, s32, u32);
extern void func_0020FE58(s32, s32, void *, s32);
extern void func_00343FF0();
extern void func_00347260(void (*)(void));
extern void func_0034E0E0();
extern void func_0034F340(void);
extern void func_0034F360(void);
extern void func_0034F3D0(void);
extern void func_0034F560(void);
extern void func_0034F5A0(void);
extern void func_0034F5E0(void);
extern void func_0034F620(void);
extern void func_0034F670(void);
extern void func_0034F690(void);
extern void func_0034F710(void);
extern void func_0034F790(void);
extern void func_0034FC60(void);
extern void func_0034FCE0(void);

/* 0x34F340 */
void func_0034F340(void) {
    D_01DE4370 = 0;
    task_set_next((s8 *)func_0034F360);
}

/* 0x34F360 */
void func_0034F360(void) {
    PG_33F2C0 b;
    memset(&b, 0, 12);
    b.a = D_01DEDD80;
    b.b = 1;
    b.c = 20;
    func_0020FE58(D_01DDEAB8, 0x1410, &b, 12);
    func_00347260(func_0034F3D0);
}

/* 0x34F560 */
void func_0034F560(void) {
    D_009BD9C0 = 0;
    func_001A48C0(0x1E);
    func_002099E0((s8 *)func_00343FF0, 1);
    task_set_next((s8 *)func_0034F620);
}

/* 0x34F5A0 */
void func_0034F5A0(void) {
    D_009BD9C0 = 0;
    func_001A48C0(0x48);
    func_002099E0((s8 *)func_00343FF0, 1);
    task_set_next((s8 *)func_0034F620);
}

/* 0x34F5E0 */
void func_0034F5E0(void) {
    D_009BD9C0 = 0;
    func_001A48C0(0x1F);
    func_002099E0((s8 *)func_00343FF0, 1);
    task_set_next((s8 *)func_0034F620);
}

/* 0x34F620 */
void func_0034F620(void) {
    if (func_001A3420(3, 0, 0x2000) != 0) {
        func_0014E3F0(0x126, 0);
        task_set_next((s8 *)func_0034E0E0);
    }
}

/* 0x34F670 */
void func_0034F670(void) {
    D_01DFBE70 = 0;
    task_set_next((s8 *)func_0034F690);
}

/* 0x34F690 */
void func_0034F690(void) {
    PG_33F2C0 b;
    func_0010F948(D_004052C0, D_01DFBE70);
    D_01DE4370 = 0;
    memset(&b, 0, 12);
    b.a = D_01DEDD80;
    b.b = 1;
    b.c = 20;
    func_0020FE58(D_01DDEAB8, 0x1410, &b, 12);
    func_00347260(func_0034F790);
}

/* 0x34F710 */
void func_0034F710(void) {
    PG_33F2C0 b;
    memset(&b, 0, 12);
    b.a = D_01DEDD80;
    b.b = D_01DE4370 * 20 + 1;
    b.c = 20;
    func_0020FE58(D_01DDEAB8, 0x1410, &b, 12);
    func_00347260(func_0034F790);
}

/* 0x34FC60 */
void func_0034FC60(void) {
    PG_33F2C0 b;
    memset(&b, 0, 12);
    b.a = D_01DEDD80;
    b.b = D_01DE4370 * 20 + 1;
    b.c = 20;
    func_0020FE58(D_01DDEAB8, 0x1410, &b, 12);
    func_00347260(func_0034FCE0);
}
