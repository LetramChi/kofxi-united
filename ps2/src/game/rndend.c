/* rndend.c - after a round: the next stage, what comes next (round, continue, ending) and
 * the task that goes on to it
 * From kofxi-atomiswave's src/game/rndend.c, the same game on another board. */
#include "game/kofxi.h"

float njRandom(void);         /* 0 to 1 */

/* a player's slot, as far as this file reads it (504 bytes) */
typedef struct {
    char unk0[10];
    unsigned char b10;           /* 10 */
    char unkB[9];
    unsigned short w20;          /* 20: rounds won */
    char unk16[10];
    unsigned short w32;          /* 32 */
    unsigned short w34;          /* 34 */
    unsigned short w36;                   /* 36 */
    unsigned short w38;                   /* 38 */
    char unk28[28];
    int l68;                     /* 68 */
    char unk48[512];
} PLAYER;                       /* 0x248 bytes; a field's name carries its place on the arcade */

extern PLAYER teams[4];

typedef struct TASK {
    int unk[4];
    void *work;                 /* 16 */
} TASK;

extern int D_01D4D918;
unsigned char func_0018A490(void);
extern char D_009BD9F8_2;
extern unsigned char sides_in_play;
extern unsigned short scene;
unsigned char func_0018A1C0(void);
extern char D_009BDA08;
unsigned char func_0018A2F0(void);
void func_0019EC00(void);
void func_0019ECC0(void);
extern unsigned short D_009BDA88;
void func_001A0CF0(void);
void func_00155DC0(TASK *t);
void func_001A0910(void);
void func_00155DA0(void (*func)(TASK *t), TASK *t);
void func_0030D750(TASK *t);
void func_0015DA50_2(TASK *t);
void func_0019EAE0(unsigned char a);
void func_0017B6B0(TASK *t);
void func_0017B4E0(TASK *t);
void func_00130000(TASK *t);
void scene_next(TASK *t);
void func_00130EE0(TASK *t);
void func_001A0660(TASK *t);
void f_8C0699BC(TASK *t);
void func_0017B890(TASK *t);
void func_0017BD10(TASK *t);
void func_00328C70(TASK *t);
void func_00193980(TASK *t);
void func_00329420(TASK *t);
void func_003291D0(TASK *t);
void func_0017B290(TASK *t);
unsigned short func_00174C40(void);
int func_0019EF10(int a);
extern short D_009BDA18;
extern unsigned char D_009BDAF8_2;
extern unsigned char D_009BDB00;
extern unsigned char D_0092F364;
extern unsigned short D_009BDAA8;
void func_0019EDA0(unsigned char side);
void func_0019EE70(unsigned char side);
extern short D_009BDA78[2];
void func_001A0BE0(unsigned char side);
extern unsigned char D_009BDAF0;
int func_0017C330(int n);
int func_0017C410(unsigned short n);
extern char D_009BB828[4];
extern char D_009BB820[4];
extern char D_004155D8;
extern char D_004155D0;
extern unsigned char D_009BDA58[4];
extern char D_009BB6F4[4][80];
extern short D_009BB6B0[4];
extern short D_009BB6B8[4];
extern short D_009BB6C0[4];
extern short D_009BDA60[5];
extern unsigned char D_009BDA90[4];
int rand(void);
char *func_0018DE30(int ch, int n);
extern char D_0035C2E0[];
void func_0019EB30(unsigned char side);
void func_0015DB00(TASK *t);
void func_001709D0(TASK *t);
void func_001A0A20(void);
void func_00328E10(TASK *t);
void func_001A0AD0(void);
void func_0017B040(TASK *t);
void func_0017BF20(TASK *t);
unsigned short func_0019D250(void);
extern unsigned char D_009E9780;       /* the mode */
void func_0019EAF0(void);
extern unsigned short D_009BEC44;
void func_00357F90(void);
void func_00342770(void);
void func_00342680(TASK *t);
void func_0014CC60(void);
void func_0034D4D0(TASK *t);
void func_00350740(TASK *t);
void func_00358030(TASK *t);
void func_002FF690(TASK *t);
int func_00156350(void (*fn)(TASK *t), void (*next)(TASK *t));
extern unsigned short D_009E9718;

extern signed char D_01DFBED0;
void func_00350530();
void func_00351C90(TASK *t);
void func_00134850(TASK *t);
void func_00130EE0_2(TASK *t);

/* the next stage, unless the game is over */
void func_0019D1A0(void)
{
    int u16;
    unsigned char b;
    char u14;
    char u13;
    unsigned char j;
    unsigned char i;
    char u10;
    char u9;
    char u8;
    int u4;
    int u0;

    b = func_0018A490();
    if (!b) {
        D_009BD9F8_2++;
        for (i = 0; i < 4; i++) {
            if (sides_in_play & (1 << i)) {
                break;
            }
        }
        for (j = 0; j < 4; j++) {
            if (!(sides_in_play & (1 << j))) {
                break;
            }
        }
        return;
    }
    return;
}

/* what comes after the round: 1 the next round, 2 the ending, 4 the continue... */
unsigned short func_0019D250(void)
{
    int u8[2];
    unsigned short s;
    unsigned char m;
    unsigned char w;
    char u3;
    unsigned char i;

    s = scene;
    if (s == 258) {
        return 1;
    }
    m = func_0018A1C0();
    m = m & 3;
    for (i = 0; i < 4; i++) {
        if (sides_in_play & (1 << i)) {
            break;
        }
    }
    if (m) {
        w = func_0018A490();
        if (!(D_01D4D918 & 0x10000)) {
            switch (w) {
            case 0:
                if (D_009BDA08 == 7) {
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
            if (D_009BDA08 == 7) {
                return 6;
            }
            return 1;
        case 1:
            return 1;
        case 2:
            return 1;
        }
    }
    w = func_0018A2F0();
    if (w) {
        return 2;
    }
    if (D_009E9780 == 1 || D_009E9780 == 3 || D_009E9780 == 5) {
        func_0019EAF0();
        return 8;
    }
    func_0019EC00();
    func_0019ECC0();
    if (D_009BDA88 & 3) {
        return 7;
    }
    return 4;
}

/* the round is over: goes on to what comes next */
void func_0019D430(TASK *t)
{
    unsigned short s;
    unsigned short r;
    char u7;
    unsigned char m;
    char u5;
    unsigned char a;
    unsigned char b;
    unsigned char c;

    func_001A0CF0();
    func_0018A1C0();
    if (scene == 258) {
        func_00155DC0(t);
        func_001A0910();
        return;
    }
    r = func_0019D250();
    if (D_009E9780 == 13 || D_009E9780 == 14) {
        switch (r) {
        case 1:
        case 2:
            if (D_009E9780 == 14) {
                a = func_0018A490();
                if (a) {
                    func_00350530();
                    return;
                }
            } else {
                func_00155DA0(func_00351C90, t);
                return;
            }
            break;
        case 4:
            if (D_009E9780 == 14) {
                func_00155DA0(func_00350530, t);
                return;
            }
            func_00155DA0(func_00351C90, t);
            return;
        }
    }
    switch (r) {
    case 0:
        func_00155DA0(func_0030D750, t);
        return;
    case 1:
        if (D_009E9780 == 7 && D_01DFBED0 == 8) {
            func_00155DA0(func_00134850, t);
            return;
        }
        func_00155DA0(func_0015DA50_2, t);
        return;
    case 2:
        a = func_0018A2F0();
        b = 1;
        c = 0;
        if (a & 1) {
            b = 0;
            c = 1;
        }
        func_0019EAE0(b);
        func_0019EB30(c);
        func_00155DA0(func_0015DB00, t);
        return;
    case 3:
        func_00155DA0(func_001709D0, t);
        func_001A0910();
        func_001A0A20();
        return;
    case 4:
        func_00155DA0(func_00328E10, t);
        func_001A0910();
        func_001A0AD0();
        return;
    case 5:
        func_00155DA0(func_0015DA50_2, t);
        return;
    case 6:
        func_00155DA0(func_0017B040, t);
        D_009BDA08 = 13;
        return;
    case 7:
        func_00155DA0(func_0017BF20, t);
        func_001A0910();
        return;
    case 8:
        func_00155DA0(func_00130EE0_2, t);
        return;
    case 9:
        func_00155DA0(func_00134850, t);
        return;
    default:
        func_00155DA0(func_0015DA50_2, t);
        return;
    }
}

/* after the continue screen or a stage's end: where the game goes in each mode */
/* after the continue screen or a stage's end: where the game goes in each mode */
void func_0019D740(TASK *t)
{
    unsigned char j;
    unsigned char c;
    char u4;
    unsigned short r;
    unsigned char i;
    unsigned char w;
    unsigned char m;
    unsigned char b;
    int x;
    unsigned short s;
    unsigned char a;

    func_001A0CF0();
    m = func_0018A1C0() & 3;
    for (i = 0; i < 4; i++) {
        if (!(m & (1 << i))) {
            break;
        }
    }
    s = scene;
    if (D_009E9780 == 13 || D_009E9780 == 14) {
        switch (s) {
        case 776:
            func_00155DA0(func_0034D4D0, t);
            return;
        case 778:
            func_00155DA0(func_00350740, t);
            return;
        }
    }
    switch (s) {
    case 1:
        r = func_00174C40();
        switch (r) {
        case 0:
            func_00155DA0(func_0017B6B0, t);
            return;
        case 1:
            func_00155DA0(func_0017B4E0, t);
            return;
        case 2:
            func_00155DA0(func_00130000, t);
            return;
        default:
            func_00155DA0(func_00130000, t);
            return;
        }
    case 5:
        r = func_00174C40();
        switch (r) {
        case 0:
            if (D_009E9718) {
                func_00155DA0(func_00358030, t);
                return;
            }
            func_00156350(func_002FF690, func_0017B6B0);
            return;
        case 1:
            func_00155DA0(func_0017B4E0, t);
            return;
        case 2:
            func_00155DA0(func_00130000, t);
            return;
        default:
            func_00155DA0(func_00130000, t);
            return;
        }
    case 7:
        r = func_00174C40();
        switch (r) {
        case 0:
            func_00155DA0(func_0017B6B0, t);
            return;
        case 1:
            func_00155DA0(func_0017B4E0, t);
            return;
        case 2:
            func_00155DA0(scene_next, t);
            return;
        default:
            func_00155DA0(scene_next, t);
            return;
        }
    case 772:
        func_00155DA0(func_00328E10, t);
        func_001A0910();
        func_001A0AD0();
        return;
    case 773:
        func_00155DA0(func_00130EE0, t);
        return;
    case 774:
        func_00155DA0(func_001A0660, t);
        return;
    case 775:
        switch (D_009BDA08) {
        case 0:
            D_009BDA08 = 0;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            func_00155DA0(func_00134850, t);
            return;
        case 9:
            func_00155DA0(func_00134850, t);
            return;
        case 10:
            D_009BDA08 = 8;
            func_00155DA0(func_00134850, t);
            return;
        case 11:
            D_009BDA08 = 6;
            func_00155DA0(func_00134850, t);
            return;
        case 12:
            D_009BDA08 = 7;
            func_00155DA0(func_00134850, t);
            return;
        case 13:
            D_009BDA08 = 14;
            func_00155DA0(func_0017B890, t);
            return;
        case 14:
            if (D_009E9780 == 10) {
                func_00155DA0(func_00342680, t);
                func_0014CC60();
                func_001A0910();
                return;
            }
            D_009BDA08 = 15;
            func_00155DA0(func_0017BD10, t);
            return;
        case 15:
            if (D_009E9780 == 10) {
                func_00155DA0(func_00342680, t);
                func_0014CC60();
                func_001A0910();
                return;
            }
            if (D_009E9780 == 0 || D_009E9780 == 4) {
                func_00342770();
            }
            D_009BDA08 = 16;
            func_00155DA0(func_00328C70, t);
            return;
        case 16:
            func_0019EC00();
            func_0019ECC0();
            if (D_009BDA88 & 3) {
                func_00155DA0(func_0017BF20, t);
                func_001A0910();
                return;
            }
            func_00155DA0(func_00328E10, t);
            func_001A0910();
            func_001A0AD0();
            return;
        }
    case 776:
        if (!m) {
            if (D_009E9780 == 1 || D_009E9780 == 3 || D_009E9780 == 5) {
                func_0019EAF0();
                func_00155DA0(func_00130EE0, t);
                return;
            }
            a = func_0018A2F0();
            b = 1;
            c = 0;
            if (a & 1) {
                b = 0;
                c = 1;
            }
            if (D_009BDA18 == -1 || teams[b].w20 < D_009BDA18) {
                if (D_009BD9F8_2 == 3) {
                    x = func_0019EF10(b);
                    switch (x) {
                    case 0:
                        func_00155DA0(func_00134850, t);
                        return;
                    case 1:
                        D_009BDA08 = 1;
                        break;
                    case 2:
                        D_009BDA08 = 2;
                        break;
                    case 3:
                        D_009BDA08 = 3;
                        break;
                    case 4:
                        D_009BDA08 = 4;
                        break;
                    case 5:
                        D_009BDA08 = 5;
                        break;
                    default:
                        func_00155DA0(func_00134850, t);
                        return;
                    }
                    func_00155DA0(func_00193980, t);
                    return;
                }
                if (D_009BD9F8_2 == 4) {
                    switch (D_009BDA08) {
                    case 0:
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                    case 5:
                        D_009BDA08 = 10;
                        func_00155DA0(func_00329420, t);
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
                        D_009BDA08 = 8;
                        func_00155DA0(func_00134850, t);
                        return;
                    }
                }
                if (D_009BD9F8_2 == 6) {
                    switch (D_009BDA08) {
                    case 0:
                    case 8:
                        D_009BDA08 = 11;
                        func_00155DA0(func_003291D0, t);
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
                        D_009BDA08 = 6;
                        func_00155DA0(func_00134850, t);
                        return;
                    }
                }
                if (D_009BD9F8_2 == 7) {
                    switch (D_009BDA08) {
                    case 0:
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                    case 5:
                        D_009BDA08 = 7;
                        func_00155DA0(func_00134850, t);
                        return;
                    case 6:
                        D_009BDA08 = 12;
                        func_00155DA0(func_0017B290, t);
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
                        D_009BDA08 = 7;
                        func_00155DA0(func_00134850, t);
                        return;
                    }
                }
                func_00155DA0(func_00134850, t);
                return;
            }
            func_0019EC00();
            func_0019ECC0();
            if (D_009BDA88 & 3) {
                func_00155DA0(func_0017BF20, t);
                func_001A0910();
                return;
            }
            func_00155DA0(func_00328E10, t);
            func_001A0910();
            func_001A0AD0();
            return;
        }
        w = func_0018A490();
        switch (w) {
        case 0:
            if (D_009BD9F8_2 == 3) {
                x = func_0019EF10(i);
                switch (x) {
                case 0:
                    func_00155DA0(func_00134850, t);
                    return;
                case 1:
                    D_009BDA08 = 1;
                    break;
                case 2:
                    D_009BDA08 = 2;
                    break;
                case 3:
                    D_009BDA08 = 3;
                    break;
                case 4:
                    D_009BDA08 = 4;
                    break;
                case 5:
                    D_009BDA08 = 5;
                    break;
                default:
                    func_00155DA0(func_00134850, t);
                    return;
                }
                func_00155DA0(func_00193980, t);
                return;
            }
            if (D_009BD9F8_2 == 4) {
                switch (D_009BDA08) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                    D_009BDA08 = 10;
                    func_00155DA0(func_00329420, t);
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
                    D_009BDA08 = 8;
                    func_00155DA0(func_00134850, t);
                    return;
                }
            }
            if (D_009BD9F8_2 == 6) {
                switch (D_009BDA08) {
                case 0:
                case 8:
                    D_009BDA08 = 11;
                    func_00155DA0(func_003291D0, t);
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
                    D_009BDA08 = 6;
                    func_00155DA0(func_00134850, t);
                    return;
                }
            }
            if (D_009BD9F8_2 == 7) {
                switch (D_009BDA08) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                    D_009BDA08 = 7;
                    func_00155DA0(func_00134850, t);
                    return;
                case 6:
                    D_009BDA08 = 12;
                    func_00155DA0(func_0017B290, t);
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
                    D_009BDA08 = 7;
                    func_00155DA0(func_00134850, t);
                    return;
                }
            }
            func_00155DA0(func_00134850, t);
            return;
        case 1:
        case 2:
            func_0019EC00();
            func_0019ECC0();
            if (D_009BDA88 & 3) {
                if (D_009E9780 == 6) {
                    D_009BEC44++;
                    func_00357F90();
                }
                func_00155DA0(func_0017BF20, t);
                func_001A0910();
                return;
            }
            if (D_0092F364 & 4) {
                func_00155DA0(func_001709D0, t);
                func_001A0910();
                func_001A0A20();
                return;
            }
            func_00155DA0(func_00328E10, t);
            func_001A0910();
            func_001A0AD0();
            return;
        }
    case 777:
        func_00155DA0(func_00130EE0, t);
        return;
    case 778:
        m = 0;
        for (j = 0; j < 4; j++) {
            if (!(sides_in_play & 1 << j)) {
                m |= 1 << j;
            }
        }
        if (m & 3) {
            if (D_009BDA08 == 1 || D_009BDA08 == 2 || D_009BDA08 == 3 || D_009BDA08 == 4 || D_009BDA08 == 5) {
                func_00155DA0(func_00134850, t);
                return;
            }
        }
        func_00155DA0(func_00130EE0, t);
        return;
    case 779:
        func_00155DA0(func_00134850, t);
        return;
    case 780:
        D_009BDA88 = 0;
        if (D_0092F364 & 4) {
            if (D_009BDA08 < 12) {
            if ((D_009BDB00 & 3) == 3) {
                func_00155DA0(func_00328E10, t);
                func_001A0910();
                func_001A0AD0();
                return;
            }
            if (D_009BDA18 != -1) {
                if (teams[0].w20 >= D_009BDA18) {
                    func_00155DA0(func_00328E10, t);
                    func_001A0910();
                    func_001A0AD0();
                    return;
                } else if (teams[1].w20 >= D_009BDA18) {
                    func_00155DA0(func_00328E10, t);
                    func_001A0910();
                    func_001A0AD0();
                    return;
                }
            }
            func_00155DA0(func_001709D0, t);
            func_001A0910();
            func_001A0A20();
            return;
        }
        }
        func_00155DA0(func_00328E10, t);
        func_001A0910();
        func_001A0AD0();
        return;
    case 781:
        func_00155DA0(func_00134850, t);
        return;
    case 782:
        func_00155DA0(func_00130EE0, t);
        return;
    case 783:
        if (!m) {
            if (D_009BDAA8 != 776) {
                func_00155DA0(func_00328E10, t);
                func_001A0910();
                func_001A0AD0();
                return;
            }
            a = func_0018A2F0();
            b = 1;
            c = 0;
            if (a & 1) {
                b = 0;
                c = 1;
            }
            if (D_009BDA18 == -1 || teams[b].w20 < D_009BDA18) {
                func_0019EAE0(b);
                func_0019EB30(c);
                func_00155DA0(func_00134850, t);
                return;
            }
            func_0019EC00();
            func_0019ECC0();
            if (D_009BDA88 & 3) {
                func_00155DA0(func_0017BF20, t);
                func_001A0910();
                return;
            }
            func_00155DA0(func_00328E10, t);
            func_001A0910();
            func_001A0AD0();
            return;
        }
        w = func_0018A490();
        switch (w) {
        case 0:
            if (D_009BD9F8_2 == 4) {
                switch (D_009BDA08) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                    D_009BDA08 = 10;
                    func_00155DA0(func_00329420, t);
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
                    D_009BDA08 = 8;
                    func_00155DA0(func_00134850, t);
                    return;
                }
            }
            if (D_009BD9F8_2 == 6) {
                switch (D_009BDA08) {
                case 0:
                case 8:
                    D_009BDA08 = 11;
                    func_00155DA0(func_003291D0, t);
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
                    D_009BDA08 = 6;
                    func_00155DA0(func_00134850, t);
                    return;
                }
            }
            if (D_009BD9F8_2 == 7) {
                switch (D_009BDA08) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                    D_009BDA08 = 7;
                    func_00155DA0(func_00134850, t);
                    return;
                case 6:
                    D_009BDA08 = 12;
                    func_00155DA0(func_0017B290, t);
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
                    D_009BDA08 = 7;
                    func_00155DA0(func_00134850, t);
                    return;
                }
            }
            func_00155DA0(func_00134850, t);
            return;
        case 1:
        case 2:
            func_0019EC00();
            func_0019ECC0();
            if (D_009BDA88 & 3) {
                func_00155DA0(func_0017BF20, t);
                func_001A0910();
                return;
            }
            if (D_0092F364 & 4) {
                func_00155DA0(func_001709D0, t);
                func_001A0910();
                func_001A0A20();
                return;
            }
            func_00155DA0(func_00328E10, t);
            func_001A0910();
            func_001A0AD0();
            return;
        }
    }
    func_00155DA0(func_00328E10, t);
    func_001A0910();
    func_001A0AD0();
    return;
}

void func_0019EAE0(unsigned char a)
{
}

/* a player gives up: the side is out and the CPU takes it */
void func_0019EB30(unsigned char side)
{
    char z = 0;

    teams[side].b10 = 0;
    sides_in_play &= ~(1 << side);
    D_009BDB00 |= 1 << side;
    func_0019EDA0(side);
    func_0019EE70(side);
    D_009BDA78[0] = 0;
    D_009BDA78[1] = 59;
    func_001A0BE0(side);
    D_009BDAF0 |= (1 << side) << 2;
}

/* the players' scores: which of them makes the ranking */
void func_0019EC00(void)
{
    int i;
    int n;

    D_009BDA88 &= 0xFFFE;
    for (i = 0; i < 4; i++) {
        if (sides_in_play & (1 << i)) {
            n = func_0017C330(teams[i].l68);
            if (n <= 9) {
                D_009BDA88 |= 1;
                D_009BB828[i] = n;
                D_004155D8 = n + 1;
            }
        }
    }
}

/* the same for the rounds won */
void func_0019ECC0(void)
{
    int i;
    int n;

    D_009BDA88 &= 0xFFFD;
    if (D_009E9780 == 0 || D_009E9780 == 6) {
        for (i = 0; i < 4; i++) {
            if (sides_in_play & 1 << i) {
                n = func_0017C410(teams[i].w20);
                if (n <= 9) {
                    D_009BDA88 |= 2;
                    D_009BB820[i] = n;
                    D_004155D0 = n + 1;
                }
            }
        }
    }
}

/* a side's score makes the ranking: its name is entered */
void func_0019EDA0(unsigned char side)
{
    int n;

    n = func_0017C330(teams[side].l68);
    if (n <= 9) {
        D_009BDA58[side] |= 1;
        D_009BB828[side] = n;
        D_009BB6F4[side][0] = 0;
        D_009BB6B0[side] = 0;
        D_009BB6B8[side] = 0;
        D_009BB6C0[side] = 0;
    }
}

/* the same for the rounds won */
void func_0019EE70(unsigned char side)
{
    int n;

    n = func_0017C410(teams[side].w20);
    if (n <= 9) {
        D_009BDA58[side] |= 2;
        D_009BB820[side] = n;
        D_009BB6F4[side][0] = 0;
    }
}

/* the ending a side has earned: 1, 2, 3 or 4/5 at random */
int func_0019EF10(int side)
{
    PLAYER *p;
    int r;

    r = 0;
    p = &teams[side];
    if (p->w34 >= 2 && !p->w36 && p->w38 == 0 && D_009BDA60[4] <= 10800 && !D_009BDA90[side]) {
        r = 2;
    } else if (p->w34 + p->w32 >= 6 && !p->w36 && !p->w38) {
        if ((int)(njRandom() * 20.0f) % 2) {
            r = 4;
        } else {
            r = 5;
        }
    } else if (p->w34 >= 1 && D_009BDA60[4] <= 10800 && D_009BDA90[side] == 0) {
        r = 1;
    } else {
        r = 3;
    }
    return r;
}
