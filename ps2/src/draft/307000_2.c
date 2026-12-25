/* 0x307000-0x307FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u8 b0;
    s8 p0[0xF];
    s8 p[0x14];
    s32 f;
    s8 q0[8];
    s8 m30[0x90];
    f32 rx[3];
    s8 q1[0x14];
    s8 vE0[0x10];
    f32 r[3];
    s8 q2[4];
    s8 v100[0x10];
    u32 k110;
    s32 k114;
    s32 k118;
    u32 n;
    s32 k120;
    s32 k124;
    s32 k128;
    s8 q3[0x14];
    s32 k140[3];
    s8 q4[4];
    s32 k150;
    s8 q5[4];
    s32 k158;
    s8 q6[0x20];
    s32 k17C;
    s32 k180;
    s32 k184;
} M_307C60;
typedef struct N_307C60 {
    struct N_307C60 *prev;
    struct N_307C60 *next;
    struct N_307C60 *child;
    struct N_307C60 *up;
    M_307C60 *m;
    s8 q[0xC];
    s8 mx[0x40];
    s8 m60[0x50];
    s32 kB0;
    s32 kB4;
    s32 kB8;
    s32 kBC;
} N_307C60;
typedef struct N_307F20 {
    struct N_307F20 *prev;
    struct N_307F20 *next;
    u8 *p;
} N_307F20;
typedef struct {
    u8 b0;
    s8 q[0x4B];
    s32 k4C;
    s32 k50;
} A_307FC0;
typedef struct AN_307FC0 {
    struct AN_307FC0 *prev;
    struct AN_307FC0 *next;
    A_307FC0 *a;
} AN_307FC0;

extern AN_307FC0 *D_01D347A8;
extern AN_307FC0 D_01D35990[];
extern N_307C60 *D_01D347A0;
extern N_307C60 D_01D37890[];
extern N_307F20 *D_01D347A4;
extern N_307F20 D_01D36280[];
extern s16 D_01D11DB0;
extern s32 D_009BE688;
extern s8 *D_01D11DC0;
extern s8 D_004035C8[];
extern s8 D_009BE690[];
extern s8 D_700000D0[];
extern u32 D_01D21E00;
extern u32 D_01D21E20;
extern u8 D_009E9730;
extern u8 D_01D11D48;
extern u8 game_mode;
extern void *D_01D11DB8;

extern s32 func_00101058(void *, s32);
extern s32 func_00101150(s32, s32);
extern s32 func_003059E0(s32 (*)());
extern s32 func_00307040(u8);
extern s32 func_00307170();
extern s32 func_00312250(s32, s32);
extern s32 func_00330330();
extern s32 printf(s8 *, ...);
extern void *syMalloc(s32);
extern void func_001010B8(s32);
extern void func_00102AB0(s32, void *, s32);
extern void func_0010CEE0(s32);
extern void func_001A1D50(void);
extern void func_003070A0(void);
extern void func_00307110(void);
extern void func_00307610(void);
extern void func_003076D0(void);
extern void func_00307800(s32);
extern void func_00307C60(s32 *);
extern void func_00307F20(u8 **);
extern void func_00307FC0(s32 *);
extern void logo_load(s32);
extern void logos_show(void);
#ifdef KOFXI_PORT
extern int port_skips(void);
#endif
extern void syFree(void *);

/* 0x3070A0 */
void func_003070A0(void) {
    u8 var_a0;

    func_00330330();
    if (game_mode == 0xE) {
        var_a0 = 0;
    } else {
        var_a0 = D_009E9730;
    }
    func_00312250(func_00307040(var_a0), 0xFF);
    func_003059E0(func_00307170);
    func_00307170();
}

/* 0x307110 */
void func_00307110(void) {
    u8 var_a0;

    if (game_mode == 0xE) {
        var_a0 = 0;
    } else {
        var_a0 = D_009E9730;
    }
    func_00312250(func_00307040(var_a0), 0xFF);
    func_003059E0(func_00307170);
    func_00307170();
}

/* 0x307610 */
void func_00307610(void) {
    D_01D11DC0 = D_700000D0;
    D_01D11DB0 = 0;
}

/* 0x307800 */
void func_00307800(s32 n) {
    D_01D11D48 = 0x80;
    if (n < 0x20) {
        D_01D11D48 = (u8)n << 2;
    } else if (n >= 0xC0) {
        D_01D11D48 = 0;
    } else if (n >= 0xA0) {
        D_01D11D48 = (u8)(0xC0 - n) << 2;
    }
}

/* 0x307870 */
void logos_show(void) {
    s32 i, n;
    D_01D11D48 = 0x80;
    D_01D11DB8 = syMalloc(0x140000);
#ifdef KOFXI_PORT                       /* the PC port: SNK's alone, the last one, and a button takes it away */
    for (i = 4; i < 5; i++) {
#else
    for (i = 0; i < 5; i++) {
#endif
        logo_load(i);
        for (n = 0; n < 0xC2; n++) {
#ifdef KOFXI_PORT
            if (n < 0xA0 && port_skips()) {
                n = n < 0x20 ? 0xC0 - n : 0xA0;     /* it goes out from the light it has */
            }
#endif
            func_001010B8(0);
            func_001A1D50();
            func_0010CEE0(0);
            func_0010CEE0(0);
            func_00101150(0, 0);
            if (func_00101058(D_009BE690, n)) {
                printf(D_004035C8);
            }
            func_00101150(0, 0);
            func_00307800(n);
            func_003076D0();
            func_00102AB0(D_009BE688, 0, 0);
            if (func_00101150(0, 0)) {
                while (1) {
                }
            }
        }
    }
    syFree(D_01D11DB8);
}

/* 0x307C60 */
void func_00307C60(s32 *p) {
    N_307C60 *c = D_01D37890;
    u8 *s = (u8 *)*p;
    u32 cnt = 1;
    N_307C60 *n;
    M_307C60 *m;
    u32 i;
    if (*s != 0xFF) {
        D_01D347A0 = D_01D37890;
    }
    while (*s != 0xFF) {
        if (*s == 1) {
            n = &D_01D37890[cnt];
            cnt++;
            c->child = n;
            n->up = c;
            c = c->child;
        }
        if (*s == 2) {
            n = &D_01D37890[cnt];
            cnt++;
            c->next = n;
            n->prev = c;
            n->up = c->up;
            c = c->next;
        }
        if (*s == 0) {
            if (c->prev) {
                c = c->prev;
            } else if (c->up) {
                c = c->up;
            }
        }
        s++;
    }
    D_01D37890[cnt].m = 0;
    s++;
    while ((s32)s & 0xF) {
        s++;
    }
    if (cnt >= 0x1D6) {
        *(s32 *)1 = 1;
    }
    D_01D21E00 = cnt;
    D_01D21E20 = 0;
    m = (M_307C60 *)s;
    if (m->b0) {
        c = D_01D37890;
        do {
            c->m = m;
            c++;
            if (m->k114) {
                m->k114 = (s32)((u8 *)m + m->k114);
            }
            if (m->k118) {
                m->k118 = (s32)((u8 *)m + m->k118);
            }
            if (m->k120) {
                m->k120 = (s32)((u8 *)m + m->k120);
            }
            if (m->k124) {
                m->k124 = (s32)((u8 *)m + m->k124);
            }
            if (m->k128) {
                m->k128 = (s32)((u8 *)m + m->k128);
            }
            for (i = 0; i < 3; i++) {
                if (m->k140[i]) {
                    m->k140[i] = (s32)((u8 *)m + m->k140[i]);
                }
            }
            if (m->k150) {
                m->k150 = (s32)((u8 *)m + m->k150);
            }
            if (m->k158) {
                m->k158 = (s32)((u8 *)m + m->k158);
            }
            if (m->k180) {
                m->k180 = (s32)((u8 *)m + m->k180);
            }
            if (m->k110 > 0x1000) {
                *(s32 *)1 = 1;
            }
            D_01D21E20 += m->n;
            m = (M_307C60 *)((s32)m + m->k184);
        } while (m->b0);
    }
    *p = (s32)m + 4;
}

/* 0x307F20 */
void func_00307F20(u8 **pp) {
    u8 *s = *pp;
    u32 n = 0;
    N_307F20 *c;
    if (*s) {
        c = D_01D36280;
        D_01D347A4 = c;
        D_01D36280[0].p = s;
        s += 0x64;
    }
    while (*s) {
        c->next = &D_01D36280[n + 1];
        D_01D36280[n + 1].prev = c;
        n++;
        c = c->next;
        c->p = s;
        s += 0x64;
    }
    if (n >= 0x1D6) {
        *(s32 *)1 = 1;
    }
    *pp = s + 4;
}

/* 0x307FC0 */
void func_00307FC0(s32 *p) {
    A_307FC0 *s;
    s32 cnt;
    AN_307FC0 *c;
    s = (A_307FC0 *)*p;
    cnt = 0;
    if (s->b0) {
        D_01D347A8 = c = &D_01D35990[0];
        D_01D35990[0].a = s;
        s->k50 = (s32)((u8 *)s + s->k50);
        s = (A_307FC0 *)((s32)s + (D_01D35990[0].a->k4C * 8 + 0x54));
    }
    while (s->b0) {
        c->next = &D_01D35990[cnt + 1];
        D_01D35990[cnt + 1].prev = c;
        cnt++;
        c = c->next;
        c->next = 0;
        c->a = s;
        s->k50 = (s32)((u8 *)s + s->k50);
        s = (A_307FC0 *)((s32)s + (c->a->k4C * 8 + 0x54));
    }
    if ((u32)cnt >= 0xBE) {
        *(s32 *)1 = 1;
    }
    *p = (s32)s + 4;
}
