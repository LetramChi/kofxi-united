/* 0x34B000-0x34BFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 a[0x20];
    s8 n[0x20];
    s32 id;
    s32 v;
    s8 q[8];
    s32 me;
    s32 sum;
    s8 t1[0x20];
    s8 t2[0x20];
    s8 t3[0x60];
    s8 t4[0x20];
} Z_34BC30;
typedef struct {
    s32 id;
    s8 a[0x20];
    s8 n[0x20];
    s8 r[1];
} Y_34BC30;

extern Z_34BC30 *D_003D4070;
extern s32 D_01DE42C0;
extern s32 D_01DE4378;
extern s32 D_01DEDD90;
extern s8 *D_003D4078;
extern s8 D_003D7720[];
extern s8 D_003D7950[];
extern s8 D_003D7B50[];
extern s8 D_003D7C30[];
extern s8 D_003D7C90[];
extern s8 D_003D7D90[];
extern s8 D_003D7E50[];
extern s8 D_003D83D0[];
extern s8 D_003D84F0[];
extern s8 D_003D86D0[];
extern s8 D_003D86E0[];
extern s8 D_003D86F0[];
extern s8 D_009E9550[];

extern s32 func_0014E3F0(s32, s32);
extern s32 func_0020A460();
extern s32 func_0020A660(s32, s32);
extern s32 func_0020DB00(s32, s32, s8 *);
extern s32 func_0020DC30(s32, s32, s32, s8 *);
extern s32 func_0020DF80(s8 *, s8 *);
extern s32 func_0020E310(s8 *, s8 *);
extern s32 func_0020E500(s32, s32, s8 *, s8 *);
extern s32 func_0020E910(s32, s8 *, s8 *);
extern s32 func_0034BAA0(s8 **);
extern s32 strcmp(s8 *, s8 *);
extern u16 func_001A3420(u8, s32, s32);
extern void *memcpy(void *, void *, u32);
extern void func_00156350(s32, s32);
extern void func_002099E0(s32, s32);
extern void func_0020D6C0(s8 *, s8 *);
extern void func_0020D850(s8 *, s32);
extern void func_003465E0();
extern void func_00347010();
extern void func_00348830();
extern void func_0034A2A0();
extern void func_0034ABE0();
extern void func_0034B030(void);
extern void func_0034B170(void);
extern void func_0034B230(void);
extern void func_0034B350(void);
extern void func_0034B870(void);
extern void func_0034BB50(s8 *, s8 **);
extern void func_0034BC30(s32, Y_34BC30 *);
extern void task_set_next(s8 *);

/* 0x34B030 */
void func_0034B030(void) {
    if (func_001A3420(3U, 0, 0) & 0xFFFF & 0x2000) {
        func_0014E3F0(0x126, 0);
        func_002099E0((s32)func_0034A2A0, 1);
        task_set_next((s8 *)func_0034ABE0);
    }
}

/* 0x34B170 */
void func_0034B170(void) {
    s32 temp_s0;

    temp_s0 = func_001A3420(3U, 0, 0) & 0xFFFF;
    if (temp_s0 & 0xA0) {
        func_0014E3F0(0x125, 0);
        D_01DE4378 = !D_01DE4378;
    }
    if (temp_s0 & 0x2000) {
        if (D_01DE4378 == 0) {
            func_0014E3F0(0x126, 0);
            func_00156350((s32)func_00347010, (s32)func_003465E0);
        } else {
            func_0014E3F0(0x13E, 0);
            task_set_next((s8 *)func_00348830);
        }
    }
}

/* 0x34B230 */
void func_0034B230(void) {
    s32 temp_a0;
    s32 var_s2;
    s32 *var_s1;
    s8 *var_s0;

    func_0020A460();
    func_0020E910(D_01DEDD90 + 4, D_003D7720, D_003D7B50);
    func_0020E310(D_003D7720, D_003D7950);
    var_s2 = 0;
    var_s1 = &D_01DE42C0;
    var_s0 = D_003D7C30;
    do {
        temp_a0 = *var_s1;
        if (temp_a0 >= 0) {
            func_0020E500(temp_a0, 4, D_003D7720, var_s0);
        } else {
            func_0020E500(0, 4, D_003D7720, var_s0);
        }
        var_s2 += 1;
        var_s1 += 1;
        var_s0 += 0x10;
    } while (var_s2 < 6);
}

/* 0x34B350 */
void func_0034B350(void) {
    func_0020A460();
    func_0020E910(D_01DE4378, D_003D7C90, D_003D7E50);
    func_0020E310(D_003D7C90, D_003D7D90);
}

/* 0x34B870 */
void func_0034B870(void) {
    func_0020A460();
    func_0020E310(D_003D83D0, D_003D84F0);
    if (FIELD(D_003D4078, s32, 0x58) != 0) {
        func_0020A660(3, 0);
        func_0020DB00(0xE0, 0x50, D_003D4078 + 0x70);
        func_0020A660(4, 0);
        func_0020DB00(0xE0, 0x77, D_003D4078 + 0x90);
        func_0020A660(3, 0);
        func_0020DB00(0xE0, 0x9E, D_003D4078 + 0xB0);
        func_0020A660(4, 0);
        func_0020DB00(0xE0, 0xC5, D_003D4078 + 0xD0);
        func_0020A660(3, 0);
        func_0020DB00(0xE0, 0xEC, D_003D4078 + 0xF0);
        func_0020A660(4, 0);
        func_0020DB00(0xE0, 0x113, D_003D4078 + 0x110);
        func_0020A660(4, 0);
        func_0020DC30(5, 0xE0, 0x161, D_003D4078 + 0x150);
        func_0020DF80(D_003D83D0, D_003D86E0);
        func_0020DB00(0x1A0, 0x161, D_003D4078 + 0x170);
    }
    if (FIELD(D_003D4078, s32, 0x68) != 0) {
        func_0020DC30(5, 0xE0, 0x13A, D_003D4078 + 0x190);
        func_0020DF80(D_003D83D0, D_003D86D0);
        func_0020DB00(0x1A0, 0x13A, D_003D4078 + 0x1B0);
    }
    if (FIELD(D_003D4078, s32, 0x60) != 0) {
        func_0020A660(3, 0);
        func_0020DC30(5, 0xE0, 0x188, D_003D4078 + 0x1D0);
        func_0020DF80(D_003D83D0, D_003D86F0);
        func_0020DB00(0x1A0, 0x188, D_003D4078 + 0x1F0);
    }
}

/* 0x34BAA0 */
s32 func_0034BAA0(s8 **pp) {
    s32 c = 0;
    s8 *p = *pp;
    if (!p) {
        return 0;
    } else {
        s8 k5352;
        if (!(*p)) {
            k5352 = 0;
            return 0;
        }
        while (((*p) < 0x30) || ((*p) > 57)) {
            p += 1;
            if ((*p) == 0) {
                return 0;
            }
        }

        {
            s8 k6675;
            for (; ((*p) >= 48) && ((*p) <= 57); p += 1) {
                c = (s32)(((u8 *)(c * 10)) + ((*p) - 0x30));
                k6675 = 10;
            }
        }
        *pp = p;
        return c;
    }
}

/* 0x34BB50 */
void func_0034BB50(s8 *d, s8 **pp) {
    s8 *p = *pp;
    s32 t;
    s8 c;
    if (p == 0) {
        *d = 0;
        return;
    }
    t = *p;
    if (t == 0) {
        *d = 0;
        return;
    }
    c = t;
    while (c == 0x20) {
        p++;
        t = *p;
        if (t == 0) {
            *d = 0;
            return;
        }
        c = t;
    }
    while (c != 0x3A) {
        p++;
        t = *p;
        if (t == 0) {
            *d = 0;
            return;
        }
        c = t;
    }
    p++;
    {
        s32 e;
        while ((t = *p, e = !t, e == 0) && (c = t, c != 0x20)) {
            *d = t;
            p++;
            d++;
        }
    }
    *d = 0;
    *pp = p;
}

/* 0x34BC30 */
void func_0034BC30(s32 k, Y_34BC30 *y) {
    s8 *p;
    memcpy(D_003D4070[k].a, y->a, 0x20);
    memcpy(D_003D4070[k].n, y->n, 0x20);
    if (strcmp(D_003D4070[k].n, D_009E9550) == 0) {
        D_003D4070[k].me = 1;
    } else {
        D_003D4070[k].me = 0;
    }
    D_003D4070[k].id = y->id;
    p = y->r;
    func_0034BAA0(&p);
    D_003D4070[k].v = func_0034BAA0(&p);
    D_003D4070[k].sum = func_0034BAA0(&p);
    D_003D4070[k].sum += func_0034BAA0(&p);
    D_003D4070[k].sum += func_0034BAA0(&p);
    func_0020D6C0(D_003D4070[k].t1, D_003D4070[k].n);
    func_0020D850(D_003D4070[k].t2, D_003D4070[k].id);
    func_0020D850(D_003D4070[k].t3, D_003D4070[k].v);
    func_0020D850(D_003D4070[k].t4, D_003D4070[k].sum);
}
