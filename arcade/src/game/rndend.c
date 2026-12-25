/* rndend.c - after a round: the next stage, what comes next (round, continue, ending) and
 * the task that goes on to it
 * @base 8C0CD7B0 */
#include "kofxi.h"

/* a player's slot, as far as this file reads it (504 bytes) */
typedef struct {
    char unk0[10];
    unsigned char b10;          /* 10 */
    char unk11[9];
    unsigned short w20;         /* 20: rounds won */
    char unk22[10];
    unsigned short w32;         /* 32 */
    unsigned short w34;         /* 34 */
    short w36;                  /* 36 */
    short w38;                  /* 38 */
    char unk40[28];
    long l68;                   /* 68 */
    char unk72[432];
} PLAYER;

extern PLAYER g_8C27CBA4[4];

typedef struct TASK {
    long unk[4];
    void *work;                 /* 16 */
} TASK;

extern long g_8C35BF24;
unsigned char f_8C0A3B50(void);
extern char g_8C27CA9D;
extern unsigned char g_8C27CB5D;
extern unsigned short g_8C27CB64;
unsigned char f_8C0A39C8(void);
extern char g_8C27CA9C;
unsigned char f_8C0A3AF0(void);
void f_8C0CECEC(void);
void f_8C0CED80(void);
extern unsigned short g_8C27CA8A;
void f_8C095814(void);
void f_8C079B50(TASK *t);
void f_8C095568(void);
void f_8C079B32(void (*func)(TASK *t), TASK *t);
void f_8C0CA038(TASK *t);
void f_8C0D1D60(TASK *t);
void f_8C0CEC3C(unsigned char a);
void f_8C0EA218(TASK *t);
void f_8C0EA078(TASK *t);
void f_8C0D95BC(TASK *t);
void f_8C0A5EC8(TASK *t);
void f_8C0669EE(TASK *t);
void f_8C0951D8(TASK *t);
void f_8C0699BC(TASK *t);
void f_8C0E9CD4(TASK *t);
void f_8C0E9E9C(TASK *t);
void f_8C0EA880(TASK *t);
void f_8C06625C(TASK *t);
void f_8C0EA4F0(TASK *t);
void f_8C0EA6B8(TASK *t);
void f_8C0E994C(TASK *t);
#ifdef KOFXI_PORT             /* what it is; SHC gives the ROM's code with the other */
char f_8C0D49EE(void);
#else
unsigned short f_8C0D49EE(void);
#endif
long f_8C0CEF3C(long a);
extern short g_8C27CA96;
extern unsigned char g_8C27CB5F;
extern unsigned char g_8C27CB5E;
extern unsigned char g_8C369E19;
extern unsigned short g_8C27CB66;
void f_8C0CEE14(unsigned char side);
void f_8C0CEEC4(unsigned char side);
extern short g_8C27CA92[2];
void f_8C095732(unsigned char side);
extern unsigned char g_8C27CA8C;
long f_8C0EB008(long n);
long f_8C0EB054(short n);
extern char g_8C36A464[4];
extern char g_8C36A468[4];
extern char g_8C369DE4;
extern char g_8C369DE5;
extern unsigned char g_8C27D384[4];
extern char g_8C36A348[4][80];
extern short g_8C36A47C[4];
extern short g_8C36A474[4];
extern short g_8C36A46C[4];
extern short g_8C27CB78[5];
extern char g_8C27CB72[4];
int rand(void);
char *f_8C0BCF20(long ch, long n);
extern char g_8C12F310[];
void f_8C0CEC4A(unsigned char a);
void f_8C0D1E14(TASK *t);
void f_8C0D3754(TASK *t);
void f_8C095600(void);
void f_8C0D73F8(TASK *t);
void f_8C095668(void);
void f_8C0E9B0C(TASK *t);
void f_8C0EAD2C(TASK *t);
unsigned short f_8C0CD84C(void);

#ifdef KOFXI_PORT
int event_result(int what, int winner, void *task);
int event_next(void *task);
int select_goes(void *task);
#endif

/* the next stage, unless the game is over */
void f_8C0CD7B0(void)
{
    long u16;
    unsigned char b;
    char u14;
    char u13;
    unsigned char j;
    unsigned char i;
    char u10;
    char u9;
    char u8;
    long u4;
    long u0;

    b = f_8C0A3B50();
    if (!b) {
        g_8C27CA9D++;
        for (i = 0; i < 4; i++) {
            if (1 << i & g_8C27CB5D) {
                break;
            }
        }
        for (j = 0; j < 4; j++) {
            if (!(1 << j & g_8C27CB5D)) {
                break;
            }
        }
        return;
    }
    return;
}

/* what comes after the round: 1 the next round, 2 the ending, 4 the continue... */
unsigned short f_8C0CD84C(void)
{
    long u8[2];
    unsigned short s;
    unsigned char m;
    unsigned char w;
    char u3;
    unsigned char i;

    s = g_8C27CB64;
    if (s == 258) {
        return 1;
    }
    m = f_8C0A39C8();
    m = m & 3;
    for (i = 0; i < 4; i++) {
        if (1 << i & g_8C27CB5D) {
            break;
        }
    }
    if (m) {
        w = f_8C0A3B50();
        if (!(g_8C35BF24 & 0x10000)) {
            switch (w) {
            case 0:
                if (g_8C27CA9C == 7) {
                    return 6;
                }
                return 1;
            case 1:
                return 1;
            case 2:
                return 1;
            }
        }
        switch (w) {
        case 0:
            if (g_8C27CA9C == 7) {
                return 6;
            }
            return 1;
        case 1:
            return 1;
        case 2:
            return 1;
        }
    }
    w = f_8C0A3AF0();
    if (w) {
        return 2;
    }
    f_8C0CECEC();
    f_8C0CED80();
    if (g_8C27CA8A & 3) {
        return 7;
    }
    return 4;
}

/* the round is over: goes on to what comes next */
PORT_ONLY(void replay_over(void);)
void f_8C0CD9C4(TASK *t)
{
    unsigned short s;
    unsigned short r;
    char u7;
    unsigned char m;
    char u5;
    unsigned char a;
    char b;
    char c;

    PORT_ONLY(replay_over();)
    f_8C095814();
    m = f_8C0A39C8();
    m = m & 3;
    s = g_8C27CB64;
    if (s == 258) {
        f_8C079B50(t);
        f_8C095568();
        return;
    }
#ifdef KOFXI_PORT
    if (select_goes(t)) return;
#endif
    r = f_8C0CD84C();
#ifdef KOFXI_PORT
    if (event_result(r, !(f_8C0A3AF0() & 1), t)) return;        /* port/src/event.c */
#endif
    switch (r) {
    case 0:
        f_8C079B32(f_8C0CA038, t);
        return;
    case 1:
        f_8C079B32(f_8C0D1D60, t);
        return;
    case 2:
        a = f_8C0A3AF0();
        b = 1;
        c = 0;
        if (a & 1) {
            b = 0;
            c = 1;
        }
        f_8C0CEC3C(b);
        f_8C0CEC4A(c);
        f_8C079B32(f_8C0D1E14, t);
        return;
    case 3:
        f_8C079B32(f_8C0D3754, t);
        f_8C095568();
        f_8C095600();
        return;
    case 4:
        f_8C079B32(f_8C0D73F8, t);
        f_8C095568();
        f_8C095668();
        return;
    case 5:
        f_8C079B32(f_8C0D1D60, t);
        return;
    case 6:
        f_8C079B32(f_8C0E9B0C, t);
        g_8C27CA9C = 13;
        return;
    case 7:
        f_8C079B32(f_8C0EAD2C, t);
        f_8C095568();
        return;
    default:
        f_8C079B32(f_8C0D1D60, t);
        return;
    }
}

/* after the continue screen or a stage's end: where the game goes in each mode */
void f_8C0CDB98(TASK *t)
{
    unsigned short s;
    unsigned short r;
    unsigned char j;
    unsigned char i;
    unsigned char m;
    unsigned char w;
    unsigned char a;
    unsigned char b;
    unsigned char c;
    char u4;
    long x;

    f_8C095814();
    m = f_8C0A39C8();
    m = m & 3;
    for (i = 0; i < 4; i++) {
        if (!(1 << i & m)) {
            break;
        }
    }
    s = g_8C27CB64;
#ifdef KOFXI_PORT
    if (event_next(t)) return;
#endif
    switch (s) {
    case 1:
        r = f_8C0D49EE();
        switch (r) {
        case 0:
            f_8C079B32(f_8C0EA218, t);
            return;
        case 1:
            f_8C079B32(f_8C0EA078, t);
            return;
        case 2:
            f_8C079B32(f_8C0D95BC, t);
            return;
        default:
            f_8C079B32(f_8C0D95BC, t);
            return;
        }
    case 5:
        r = f_8C0D49EE();
        switch (r) {
        case 0:
            f_8C079B32(f_8C0EA218, t);
            return;
        case 1:
            f_8C079B32(f_8C0EA078, t);
            return;
        case 2:
            f_8C079B32(f_8C0D95BC, t);
            return;
        default:
            f_8C079B32(f_8C0D95BC, t);
            return;
        }
    case 7:
        r = f_8C0D49EE();
        switch (r) {
        case 0:
            f_8C079B32(f_8C0EA218, t);
            return;
        case 1:
            f_8C079B32(f_8C0EA078, t);
            return;
        case 2:
            f_8C079B32(f_8C0A5EC8, t);
            return;
        default:
            f_8C079B32(f_8C0A5EC8, t);
            return;
        }
    case 772:
        f_8C079B32(f_8C0D73F8, t);
        f_8C095568();
        f_8C095668();
        return;
    case 773:
        f_8C079B32(f_8C0669EE, t);
        return;
    case 774:
        f_8C079B32(f_8C0951D8, t);
        return;
    case 775:
        switch (g_8C27CA9C) {
        case 0:
            g_8C27CA9C = 0;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            f_8C079B32(f_8C0699BC, t);
            return;
        case 9:
            f_8C079B32(f_8C0699BC, t);
            return;
        case 10:
            g_8C27CA9C = 8;
            f_8C079B32(f_8C0699BC, t);
            return;
        case 11:
            g_8C27CA9C = 6;
            f_8C079B32(f_8C0699BC, t);
            return;
        case 12:
            g_8C27CA9C = 7;
            f_8C079B32(f_8C0699BC, t);
            return;
        case 13:
            g_8C27CA9C = 14;
            f_8C079B32(f_8C0E9CD4, t);
            return;
        case 14:
            g_8C27CA9C = 15;
            f_8C079B32(f_8C0E9E9C, t);
            return;
        case 15:
            g_8C27CA9C = 16;
            f_8C079B32(f_8C0EA880, t);
            return;
        case 16:
            f_8C0CECEC();
            f_8C0CED80();
            if (g_8C27CA8A & 3) {
                f_8C079B32(f_8C0EAD2C, t);
                f_8C095568();
                return;
            }
            f_8C079B32(f_8C0D73F8, t);
            f_8C095568();
            f_8C095668();
            return;
        }
    case 776:
        if (!m) {
            a = f_8C0A3AF0();
            b = 1;
            c = 0;
            if (a & 1) {
                b = 0;
                c = 1;
            }
            if (g_8C27CA96 == -1 || g_8C27CBA4[b].w20 < g_8C27CA96) {
                if (a == g_8C27CB5F) {
                }
                if (g_8C27CA9D == 3) {
                    x = f_8C0CEF3C(b);
                    switch (x) {
                    case 0:
                        f_8C079B32(f_8C0699BC, t);
                        return;
                    case 1:
                        g_8C27CA9C = 1;
                        break;
                    case 2:
                        g_8C27CA9C = 2;
                        break;
                    case 3:
                        g_8C27CA9C = 3;
                        break;
                    case 4:
                        g_8C27CA9C = 4;
                        break;
                    case 5:
                        g_8C27CA9C = 5;
                        break;
                    default:
                        f_8C079B32(f_8C0699BC, t);
                        return;
                    }
                    f_8C079B32(f_8C06625C, t);
                    return;
                }
                if (g_8C27CA9D == 4) {
                    switch (g_8C27CA9C) {
                    case 0:
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                    case 5:
                        g_8C27CA9C = 10;
                        f_8C079B32(f_8C0EA4F0, t);
                        return;
                    case 6:
                    case 7:
                    case 8:
                    case 9:
                    case 10:
                    case 11:
                    case 12:
                    case 13:
                    case 14:
                    case 15:
                    case 16:
                    default:
                        g_8C27CA9C = 8;
                        f_8C079B32(f_8C0699BC, t);
                        return;
                    }
                }
                if (g_8C27CA9D == 6) {
                    switch (g_8C27CA9C) {
                    case 0:
                    case 8:
                        g_8C27CA9C = 11;
                        f_8C079B32(f_8C0EA6B8, t);
                        return;
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                    case 5:
                    case 6:
                    case 7:
                    case 9:
                    case 10:
                    case 11:
                    case 12:
                    case 13:
                    case 14:
                    case 15:
                    case 16:
                    default:
                        g_8C27CA9C = 6;
                        f_8C079B32(f_8C0699BC, t);
                        return;
                    }
                }
                if (g_8C27CA9D == 7) {
                    switch (g_8C27CA9C) {
                    case 0:
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                    case 5:
                        g_8C27CA9C = 7;
                        f_8C079B32(f_8C0699BC, t);
                        return;
                    case 6:
                        g_8C27CA9C = 12;
                        f_8C079B32(f_8C0E994C, t);
                        return;
                    case 7:
                    case 8:
                    case 9:
                    case 10:
                    case 11:
                    case 12:
                    case 13:
                    case 14:
                    case 15:
                    case 16:
                    default:
                        g_8C27CA9C = 7;
                        f_8C079B32(f_8C0699BC, t);
                        return;
                    }
                }
                f_8C079B32(f_8C0699BC, t);
                return;
            }
            f_8C0CECEC();
            f_8C0CED80();
            if (g_8C27CA8A & 3) {
                f_8C079B32(f_8C0EAD2C, t);
                f_8C095568();
                return;
            }
            f_8C079B32(f_8C0D73F8, t);
            f_8C095568();
            f_8C095668();
            return;
        }
        w = f_8C0A3B50();
        switch (w) {
        case 0:
            if (g_8C27CA9D == 3) {
                x = f_8C0CEF3C(i);
                switch (x) {
                case 0:
                    f_8C079B32(f_8C0699BC, t);
                    return;
                case 1:
                    g_8C27CA9C = 1;
                    break;
                case 2:
                    g_8C27CA9C = 2;
                    break;
                case 3:
                    g_8C27CA9C = 3;
                    break;
                case 4:
                    g_8C27CA9C = 4;
                    break;
                case 5:
                    g_8C27CA9C = 5;
                    break;
                default:
                    f_8C079B32(f_8C0699BC, t);
                    return;
                }
                f_8C079B32(f_8C06625C, t);
                return;
            }
            if (g_8C27CA9D == 4) {
                switch (g_8C27CA9C) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                    g_8C27CA9C = 10;
                    f_8C079B32(f_8C0EA4F0, t);
                    return;
                case 6:
                case 7:
                case 8:
                case 9:
                case 10:
                case 11:
                case 12:
                case 13:
                case 14:
                case 15:
                case 16:
                default:
                    g_8C27CA9C = 8;
                    f_8C079B32(f_8C0699BC, t);
                    return;
                }
            }
            if (g_8C27CA9D == 6) {
                switch (g_8C27CA9C) {
                case 0:
                case 8:
                    g_8C27CA9C = 11;
                    f_8C079B32(f_8C0EA6B8, t);
                    return;
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                case 9:
                case 10:
                case 11:
                case 12:
                case 13:
                case 14:
                case 15:
                case 16:
                default:
                    g_8C27CA9C = 6;
                    f_8C079B32(f_8C0699BC, t);
                    return;
                }
            }
            if (g_8C27CA9D == 7) {
                switch (g_8C27CA9C) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                    g_8C27CA9C = 7;
                    f_8C079B32(f_8C0699BC, t);
                    return;
                case 6:
                    g_8C27CA9C = 12;
                    f_8C079B32(f_8C0E994C, t);
                    return;
                case 7:
                case 8:
                case 9:
                case 10:
                case 11:
                case 12:
                case 13:
                case 14:
                case 15:
                case 16:
                default:
                    g_8C27CA9C = 7;
                    f_8C079B32(f_8C0699BC, t);
                    return;
                }
            }
            f_8C079B32(f_8C0699BC, t);
            return;
        case 1:
        case 2:
            f_8C0CECEC();
            f_8C0CED80();
            if (g_8C27CA8A & 3) {
                f_8C079B32(f_8C0EAD2C, t);
                f_8C095568();
                return;
            }
            if (g_8C369E19 & 4) {
                f_8C079B32(f_8C0D3754, t);
                f_8C095568();
                f_8C095600();
                return;
            }
            f_8C079B32(f_8C0D73F8, t);
            f_8C095568();
            f_8C095668();
            return;
        }
    case 777:
        f_8C079B32(f_8C0669EE, t);
        return;
    case 778:
        m = 0;
        for (j = 0; j < 4; j++) {
            if (!(1 << j & g_8C27CB5D)) {
                m |= 1 << j;
            }
        }
        if (m & 3) {
            if (g_8C27CA9C == 1 || g_8C27CA9C == 2 || g_8C27CA9C == 3 || g_8C27CA9C == 4 || g_8C27CA9C == 5) {
                f_8C079B32(f_8C0699BC, t);
                return;
            }
        }
        f_8C079B32(f_8C0669EE, t);
        return;
    case 779:
        f_8C079B32(f_8C0699BC, t);
        return;
    case 780:
        g_8C27CA8A = 0;
        if (g_8C369E19 & 4) {
            if (g_8C27CA9C < 12) {
            if ((g_8C27CB5E & 3) == 3) {
                f_8C079B32(f_8C0D73F8, t);
                f_8C095568();
                f_8C095668();
                return;
            }
            if (g_8C27CA96 != -1) {
                if (g_8C27CBA4[0].w20 >= g_8C27CA96) {
                    f_8C079B32(f_8C0D73F8, t);
                    f_8C095568();
                    f_8C095668();
                    return;
                } else if (g_8C27CBA4[1].w20 >= g_8C27CA96) {
                    f_8C079B32(f_8C0D73F8, t);
                    f_8C095568();
                    f_8C095668();
                    return;
                }
            }
            f_8C079B32(f_8C0D3754, t);
            f_8C095568();
            f_8C095600();
            return;
        }
        }
        f_8C079B32(f_8C0D73F8, t);
        f_8C095568();
        f_8C095668();
        return;
    case 781:
        f_8C079B32(f_8C0699BC, t);
        return;
    case 782:
        f_8C079B32(f_8C0669EE, t);
        return;
    case 783:
        if (!m) {
            if (g_8C27CB66 != 776) {
                f_8C079B32(f_8C0D73F8, t);
                f_8C095568();
                f_8C095668();
                return;
            }
            a = f_8C0A3AF0();
            b = 1;
            c = 0;
            if (a & 1) {
                b = 0;
                c = 1;
            }
            if (g_8C27CA96 == -1 || g_8C27CBA4[b].w20 < g_8C27CA96) {
                if (a == g_8C27CB5F) {
                }
                f_8C0CEC3C(b);
                f_8C0CEC4A(c);
                f_8C079B32(f_8C0699BC, t);
                return;
            }
            f_8C0CECEC();
            f_8C0CED80();
            if (g_8C27CA8A & 3) {
                f_8C079B32(f_8C0EAD2C, t);
                f_8C095568();
                return;
            }
            f_8C079B32(f_8C0D73F8, t);
            f_8C095568();
            f_8C095668();
            return;
        }
        w = f_8C0A3B50();
        switch (w) {
        case 0:
            if (g_8C27CA9D == 4) {
                switch (g_8C27CA9C) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                    g_8C27CA9C = 10;
                    f_8C079B32(f_8C0EA4F0, t);
                    return;
                case 6:
                case 7:
                case 8:
                case 9:
                case 10:
                case 11:
                case 12:
                case 13:
                case 14:
                case 15:
                case 16:
                default:
                    g_8C27CA9C = 8;
                    f_8C079B32(f_8C0699BC, t);
                    return;
                }
            }
            if (g_8C27CA9D == 6) {
                switch (g_8C27CA9C) {
                case 0:
                case 8:
                    g_8C27CA9C = 11;
                    f_8C079B32(f_8C0EA6B8, t);
                    return;
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                case 9:
                case 10:
                case 11:
                case 12:
                case 13:
                case 14:
                case 15:
                case 16:
                default:
                    g_8C27CA9C = 6;
                    f_8C079B32(f_8C0699BC, t);
                    return;
                }
            }
            if (g_8C27CA9D == 7) {
                switch (g_8C27CA9C) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                    g_8C27CA9C = 7;
                    f_8C079B32(f_8C0699BC, t);
                    return;
                case 6:
                    g_8C27CA9C = 12;
                    f_8C079B32(f_8C0E994C, t);
                    return;
                case 7:
                case 8:
                case 9:
                case 10:
                case 11:
                case 12:
                case 13:
                case 14:
                case 15:
                case 16:
                default:
                    g_8C27CA9C = 7;
                    f_8C079B32(f_8C0699BC, t);
                    return;
                }
            }
            f_8C079B32(f_8C0699BC, t);
            return;
        case 1:
        case 2:
            f_8C0CECEC();
            f_8C0CED80();
            if (g_8C27CA8A & 3) {
                f_8C079B32(f_8C0EAD2C, t);
                f_8C095568();
                return;
            }
            if (g_8C369E19 & 4) {
                f_8C079B32(f_8C0D3754, t);
                f_8C095568();
                f_8C095600();
                return;
            }
            f_8C079B32(f_8C0D73F8, t);
            f_8C095568();
            f_8C095668();
            return;
        }
    }
    f_8C079B32(f_8C0D73F8, t);
    f_8C095568();
    f_8C095668();
    return;
}

void f_8C0CEC3C(unsigned char a)
{
}

/* a player gives up: the side is out and the CPU takes it */
void f_8C0CEC4A(unsigned char side)
{
    char z = 0;

    g_8C27CBA4[side].b10 = 0;
    g_8C27CB5D &= ~(1 << side);
    g_8C27CB5E |= 1 << side;
    f_8C0CEE14(side);
    f_8C0CEEC4(side);
    g_8C27CA92[0] = 0;
    g_8C27CA92[1] = 59;
    f_8C095732(side);
    g_8C27CA8C |= 1 << side + 2;
}

/* the players' scores: which of them makes the ranking */
void f_8C0CECEC(void)
{
    long i;
    long n;

    g_8C27CA8A &= 0xFFFE;
    for (i = 0; i < 4; i++) {
        if (1 << i & g_8C27CB5D) {
            n = f_8C0EB008(g_8C27CBA4[i].l68);
            if (n <= 9) {
                g_8C27CA8A |= 1;
                g_8C36A464[i] = n;
                g_8C369DE4 = n + 1;
            }
        }
    }
}

/* the same for the rounds won */
void f_8C0CED80(void)
{
    long i;
    long n;

    g_8C27CA8A &= 0xFFFD;
    for (i = 0; i < 4; i++) {
        if (1 << i & g_8C27CB5D) {
            n = f_8C0EB054(g_8C27CBA4[i].w20);
            if (n <= 9) {
                g_8C27CA8A |= 2;
                g_8C36A468[i] = n;
                g_8C369DE5 = n + 1;
            }
        }
    }
}

/* a side's score makes the ranking: its name is entered */
void f_8C0CEE14(unsigned char side)
{
    long n;

    n = f_8C0EB008(g_8C27CBA4[side].l68);
    if (n <= 9) {
        g_8C27D384[side] |= 1;
        g_8C36A464[side] = n;
        g_8C36A348[side][0] = 0;
        g_8C36A47C[side] = 0;
        g_8C36A474[side] = 0;
        g_8C36A46C[side] = 0;
    }
}

/* the same for the rounds won */
void f_8C0CEEC4(unsigned char side)
{
    long n;

    n = f_8C0EB054(g_8C27CBA4[side].w20);
    if (n <= 9) {
        g_8C27D384[side] |= 2;
        g_8C36A468[side] = n;
        g_8C36A348[side][0] = 0;
    }
}

/* the ending a side has earned: 1, 2, 3 or 4/5 at random */
long f_8C0CEF3C(long side)
{
    PLAYER *p;
    long r;

    r = 0;
    p = &g_8C27CBA4[side];
    if (p->w34 >= 2 && !p->w36 && p->w38 == 0 && g_8C27CB78[4] <= 10800 && !g_8C27CB72[side]) {
        r = 2;
    } else if (p->w34 + p->w32 >= 6 && !p->w36 && !p->w38) {
        if ((long)(rand() * 0.0006103515625f) % 2) {
            r = 4;
        } else {
            r = 5;
        }
    } else if (p->w34 >= 1 && g_8C27CB78[4] <= 10800 && g_8C27CB72[side] == 0) {
        r = 1;
    } else {
        r = 3;
    }
    return r;
}
