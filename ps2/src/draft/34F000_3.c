/* 0x34F000-0x34FFFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u16 name[16];
    s8 str[32];
    u8 st;
    u8 kind;
    u8 flags;
    u8 count;
    u8 icon;
    s32 id;
} E_34EF00;
typedef struct {
    s32 id;
    s8 name[44];
    s32 k30;
    s8 q[92];
    u32 at;
    s8 r[68];
} I_34EF00;
typedef struct {
    s32 a;
    s32 n;
    I_34EF00 it[1];
} Z_34EF00;
typedef struct {
    s32 a0;
    s32 a4;
    s32 a8;
    s8 q[68];
    s8 name[140];
    u32 flags;
    s8 r[668];
} MSG_34EF00;

extern E_34EF00 *D_003D4088;
extern Z_34EF00 D_01DEDDC0;
extern s32 D_003D40B0;
extern s32 D_01DDEAB8;
extern s32 D_01DE4368;
extern s32 D_01DE4370;
extern s32 D_01DEDD90;
extern s32 D_01DFBE70;
extern s8 D_009E9550[];
extern s8 D_009E9570[];
extern u16 D_01DFBDD0[][16];
extern u8 D_009E94F0;
extern u8 D_009E94F8;
extern u8 D_009E9500;
extern u8 D_01DE4308;
extern u8 D_01DFBEA8;
extern u8 D_01DFBEA9;
extern u8 D_01DFBEAA;
extern u8 D_01DFBEAB;

extern s32 func_0034A460(s32, void *);
extern u8 func_0034A4E0(E_34EF00 *);
extern u8 func_0034A590(E_34EF00 *);
extern void *memcpy(void *, void *, u32);
extern void *memset(void *, s32, u32);
extern void *strcpy(void *, void *);
extern void func_0020D6C0(u16 *, s8 *);
extern void func_0020FE58(s32, s32, void *, s32);
extern void func_00343080(void);
extern void func_00347260(void *);
extern void func_0034F710(void);
extern void func_0034F790(void);
extern void func_0034FC60(void);
extern void func_0034FCE0(void);
extern void func_00350150(void);
extern void func_00350250(void);
extern void task_set_next(void *);

static inline s32 full_34F790(E_34EF00 *e, s32 i) {
    return e[i].st == 1;
}

static inline s32 full_34FCE0(E_34EF00 *e, s32 i) {
    return e[i].st == 1;
}

/* 0x34F790 */
void func_0034F790(void) {
    s32 i;
    u32 at;
    u8 v;
    u8 t;
    u16 sel;
    Z_34EF00 *z = (Z_34EF00 *)(&D_01DEDDC0);
    MSG_34EF00 m;
    func_00343080();
    sel = 0xFFFF;
    D_01DE4368 = z->a / 20;
    if ((D_01DFBE70 < 5) && z->n) {
        for (i = 0; i < z->n; i++) {
            func_0020D6C0(D_003D4088[i].name, z->it[i].name);
            strcpy(D_003D4088[i].str, z->it[i].name);
            at = z->it[i].at;
            D_003D4088[i].st = z->it[i].k30;
            D_003D4088[i].count = at >> 16;
            D_003D4088[i].icon = at;
            D_003D4088[i].id = z->it[i].id;
            D_003D4088[i].flags = func_0034A4E0(&D_003D4088[i]);
            t = at >> 8;
            if (t) {
                D_003D4088[i].kind = t;
            }
            if (((D_01DFBEA9 == 1) || (D_01DFBEA8 == D_003D4088[i].icon)) ||
                ((D_01DFBEA9 == 2) && (D_003D4088[i].kind == 1))) {
                if ((D_003D4088[i].st == 1) && (func_0034A460(D_01DFBE70, &D_003D4088[i]) == 0)) {
                    if (D_01DFBEA9) {
                        v = func_0034A590(&D_003D4088[i]);
                        if (!(v & 1)) {
                            sel = i;
                            if (D_01DFBEAB == 0) {
                                break;
                            }
                            if (!(v & 2)) {
                                sel = 0xFFFF;
                            }
                        }
                    } else {
                        sel = i;
                    }
                }
            }
        }
    }
    if (sel != 0xFFFF) {
        D_01DE4308 = D_003D4088[sel].icon;
        if ((D_01DFBEA9 == 2) && (D_003D4088[sel].kind == 1)) {
            D_01DE4308 = D_01DFBEA8;
        }
        D_003D40B0 = D_003D4088[sel].id;
        D_009E9500 = D_003D4088[sel].count;
        if (D_009E9500 < 1) {
            D_009E9500 = 1;
        }
        if (D_01DEDD90) {
            if (D_009E9500 > 99) {
                D_009E9500 = 99;
            }
        }
        strcpy(D_009E9570, D_003D4088[sel].str);
        memcpy(D_01DFBDD0[D_01DFBE70], D_003D4088[sel].name, 0x20);
        D_01DFBE70++;
        task_set_next(func_00350250);
    } else if (D_01DE4370 == D_01DE4368) {
        if (D_01DFBEAB == 2) {
            D_01DE4370 = 0;
            task_set_next(func_0034FC60);
        } else {
            v = (D_01DEDD90 == 0) ? (D_009E94F0) : (D_009E94F8);
            memset(&m, 0, 0x37C);
            i = 0;
            i += D_01DFBEAA;
            i <<= 8;
            i += v;
            i <<= 8;
            i += D_01DFBEA9;
            i <<= 8;
            i += D_01DFBEA8;
            m.a0 = 1;
            m.a4 = 0;
            m.a8 = 0;
            D_01DE4308 = D_01DFBEA8;
            m.flags = i;
            strcpy(m.name, D_009E9550);
            func_0020FE58(D_01DDEAB8, 0x1110, &m, 0x37C);
            func_00347260(func_00350150);
        }
    } else {
        D_01DE4370++;
        task_set_next(func_0034F710);
    }
}

/* 0x34FCE0 */
void func_0034FCE0(void) {
    s32 i;
    u32 at;
    u8 v;
    u8 t;
    u16 sel;
    Z_34EF00 *z = (Z_34EF00 *)(&D_01DEDDC0);
    MSG_34EF00 m;
    func_00343080();
    sel = 0xFFFF;
    D_01DE4368 = z->a / 20;
    if ((D_01DFBE70 < 5) && z->n) {
        for (i = 0; i < z->n; i++) {
            func_0020D6C0(D_003D4088[i].name, z->it[i].name);
            strcpy(D_003D4088[i].str, z->it[i].name);
            at = z->it[i].at;
            D_003D4088[i].st = z->it[i].k30;
            D_003D4088[i].count = at >> 16;
            D_003D4088[i].icon = at;
            D_003D4088[i].id = z->it[i].id;
            D_003D4088[i].flags = func_0034A4E0(&D_003D4088[i]);
            t = at >> 8;
            if (t) {
                D_003D4088[i].kind = t;
            }
            if (((D_01DFBEA9 == 1) || (D_01DFBEA8 == D_003D4088[i].icon)) ||
                ((D_01DFBEA9 == 2) && (D_003D4088[i].kind == 1))) {
                if ((D_003D4088[i].st == 1) && (func_0034A460(D_01DFBE70, &D_003D4088[i]) == 0)) {
                    if (D_01DFBEA9) {
                        if (!(func_0034A590(&D_003D4088[i]) & 1)) {
                            sel = i;
                        }
                    } else {
                        sel = i;
                    }
                }
            }
        }
    }
    if (sel != 0xFFFF) {
        D_01DE4308 = D_003D4088[sel].icon;
        if ((D_01DFBEA9 == 2) && (D_003D4088[sel].kind == 1)) {
            D_01DE4308 = D_01DFBEA8;
        }
        D_003D40B0 = D_003D4088[sel].id;
        D_009E9500 = D_003D4088[sel].count;
        if (D_009E9500 <= 0) {
            D_009E9500 = 1;
        }
        if (D_009E9500 > 99) {
            D_009E9500 = 99;
        }
        strcpy(D_009E9570, D_003D4088[sel].str);
        memcpy(D_01DFBDD0[D_01DFBE70], D_003D4088[sel].name, 0x20);
        D_01DFBE70++;
        task_set_next(func_00350250);
    } else if (D_01DE4370 == D_01DE4368) {
        v = (D_01DEDD90 == 0) ? (D_009E94F0) : (D_009E94F8);
        memset(&m, 0, 0x37C);
        i = 0;
        i += D_01DFBEAA;
        i <<= 8;
        i += v;
        i <<= 8;
        i += D_01DFBEA9;
        i <<= 8;
        i += D_01DFBEA8;
        m.a0 = 1;
        m.a4 = 0;
        m.a8 = 0;
        D_01DE4308 = D_01DFBEA8;
        m.flags = i;
        strcpy(m.name, D_009E9550);
        func_0020FE58(D_01DDEAB8, 0x1110, &m, 0x37C);
        func_00347260(func_00350150);
    } else {
        D_01DE4370++;
        task_set_next(func_0034FC60);
    }
}
