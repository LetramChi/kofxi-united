/* padplay.c - the practice's recorded pad: a side's keys, kept while recording and given back when it
 * plays (func_0033B4F0). In a file of its own because the original compiled it in a longer one
 * (docs/matching.md, "The size of the file") */
#include "game/kofxi.h"

extern unsigned char D_009CB240;
extern unsigned char D_009CB241;
extern unsigned char D_009CB242;
extern char D_009CB243;
extern unsigned char D_009CB244;
extern unsigned char D_009CB245;
extern unsigned char D_009CB246;
extern unsigned char D_009CB248;
extern unsigned char D_009CB249;
extern char D_009CB24A;
extern unsigned char D_009E9748;
extern unsigned char D_01DDE818;
extern unsigned char D_01DDE810;
typedef struct {
    char a[0x8C];
    unsigned char v8C;
} O;
typedef struct {
    char q[0x10];
    O *o;
} TK;
extern unsigned char D_009BDB53[][0x248];
typedef struct {
    TK *t[0x92];
} TT;
extern TT D_009BDBC8[];
typedef struct {
    unsigned short n;
    unsigned short d[1];
} P1;
typedef struct {
    unsigned short m;
    unsigned short n;
    unsigned short d[1];
} P2;
typedef struct {
    unsigned char st;
    unsigned short i;
    P1 *a;
    P2 *b;
} Q;
extern Q D_009E8AF0[];
typedef struct {
    unsigned char st;
    unsigned short i;
    unsigned short d[0x258];
} L;
extern L D_009E8B10[];
typedef struct {
    unsigned short x;
    unsigned short y;
    unsigned short w;
    unsigned short h;
    unsigned char z;
    char p[3];
} R;
extern int D_009E9478;
extern unsigned char game_mode;
extern unsigned char D_009E95C0;
extern void func_003396F0(int, int, char *, unsigned int);
extern char D_00404E18[];
extern char D_00404E20[];
extern char D_00404E30[];
extern char D_00404DF0[][3];
extern int D_01DDE8E0;
extern int D_01DDE8C8;
extern int D_009BD590;
extern R D_003D2778;
extern void func_00302AE0(R *, int, char);
extern void func_003054D0(void);
unsigned short func_0033B4F0(int n, unsigned short k)
{
    L *r;
    Q *q;
    unsigned short b;
    unsigned int w;
    char left;
    r = &D_009E8B10[n];
    q = &D_009E8AF0[n];
    if (n >= 2) {
        return k;
    }
    if (D_009E9478 & 0xFF000000) {
        return k;
    }
    if (D_009BDBC8[n].t[D_009BDB53[n][0]] == 0) {
        return k;
    }
    left = (D_009BDBC8[n].t[D_009BDB53[n][0]]->o->v8C & 2) != 0;
    if (game_mode == 8 && D_009E95C0 == 9) {
        switch (r->st) {
        case 0:
            break;
        case 1:
            if (k == 0) {
                if (game_mode == 8) {
                    func_003396F0(n * 0x170 + 0x20, 0x10, D_00404E18, 0);
                }
                return k;
            }
            r->st = 2;
        case 2:
            b = k;
            if (!left && (b & 0xC)) {
                b ^= 0xC;
            }
            r->d[r->i] = b;
            r->i++;
            if (r->i >= 600) {
                r->i = 599;
                r->st = 0;
                D_009E95C0 = 9;
                func_003054D0();
            }
            if (game_mode == 8) {
                D_01DDE8E0 = 0;
                func_003396F0(n * 0x170 + 0x20, 0x10, D_00404E20, 0);
                func_003396F0(n * 0x170 + 0xE0, 0x10, D_00404DF0[10 - r->i / 60], (char)D_01DDE8E0);
            }
            return k;
        }
        switch (q->st) {
        case 0:
            break;
        case 3:
            if (r->st == 0 && game_mode == 8) {
                func_003396F0(n * 0x170 + 0x20, 0x10, D_00404E30, 0);
            }
            if (k) {
                q->st = 0;
            } else {
                w = q->b->d[q->i];
                b = w;
                if (!left && (b & 0xC)) {
                    b ^= 0xC;
                }
                k = (unsigned short)(w & 0x3F00) | (b & 0xFF);
                q->i++;
                D_01DDE8C8 = q->i;
                if (q->i > q->b->n) {
                    q->i = q->b->n;
                    D_01DDE8C8 = q->i;
                    q->st = 0;
                    q->i = 0;
                }
            }
            break;
        }
        return k;
    }
    switch (q->st) {
    case 0:
        if (k && D_009BD590 == 0 && game_mode == 8 && D_009CB240 == 0 && D_009CB242 == 7 && n == (D_009E9748 ^ 1)) {
            return 0;
        }
        break;
    case 3:
        if (k && !(game_mode == 8 && D_009CB240 == 0 && D_009CB242 == 7 && n == (D_009E9748 ^ 1))) {
            q->st = 0;
            break;
        }
        if (game_mode == 8) {
            func_00302AE0(&D_003D2778, n * 0x170 + 0x20, 0x10);
        }
        w = q->a->d[q->i];
        b = w;
        if (!left && (b & 0xC)) {
            b ^= 0xC;
        }
        k = (unsigned short)(w & 0x3F00) | (b & 0xFF);
        q->i++;
        if (q->i > q->a->n) {
            q->st = 0;
        }
        break;
    }
    return k;
}
