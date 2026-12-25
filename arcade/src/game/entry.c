/* entry.c - the match's settings and who is playing: the resets, the board's settings, and
 * once a frame a side joining or continuing, wherever the game is
 * @base 8C0D9C58 */
#include "kofxi.h"

typedef struct {
    long unk[4];
    void *work;                 /* 16 */
} TASK;

/* a player, as far as this file writes it (504 bytes) */
typedef struct {
    char unk0[10];
    unsigned char b10;          /* 10: how the player plays */
    char unk11[9];
    unsigned short w20;         /* 20: the wins in a row */
    char unk22[46];
    long l68;                   /* 68 */
    long l72;                   /* 72 */
    long l76;                   /* 76: the score */
    char unk80[424];
} PLAYER;

/* the operator's settings, saved in the backup memory */
extern unsigned char g_8C189129;
extern unsigned char g_8C18912A;
extern unsigned char g_8C18912B;
extern unsigned char g_8C18912C;
extern unsigned char g_8C18912D;
extern unsigned char g_8C18912E;
extern unsigned char g_8C18912F;
extern unsigned char g_8C189130;
extern unsigned char g_8C189131;
extern unsigned char g_8C189132;
extern unsigned char g_8C189133;

extern long g_8C35AB4C;
extern unsigned char g_8C27CA89;
extern unsigned char g_8C27CA8C;
extern long g_8C27CA98;
extern char g_8C27CA9C;                /* the round's step */
extern unsigned char g_8C27CA9D;
extern unsigned char g_8C27CA9E;
extern unsigned char g_8C27CA9F;
extern unsigned char g_8C27CAA1;
extern unsigned char g_8C27CAA2;
extern unsigned char g_8C27CAA4;       /* 255: a screen is already ending */
extern unsigned char g_8C27CB5C;
extern unsigned char g_8C27CB5D;       /* the sides playing, a bit each */
extern unsigned char g_8C27CB5E;
extern unsigned char g_8C27CB5F;       /* the side that has just joined */
extern unsigned char g_8C27CB62;
extern unsigned char g_8C27CB63;       /* the sides with new credits */
extern unsigned short g_8C27CB64;      /* what the game is showing: kind and screen */
extern unsigned char g_8C27CB6C[];
extern unsigned char g_8C27CB70;       /* the sides */
extern long g_8C27CB98;
extern PLAYER g_8C27CBA4[4];
extern unsigned char g_8C36A464[];
extern unsigned char g_8C36A468[];

void f_8C066624(void);
void f_8C07A118(void (*func)(TASK *t));
void f_8C07A134(void (*func)(TASK *t));
void f_8C0948FC(void);
void f_8C094E9E(void);
void f_8C0952DA(void);
void f_8C095324(unsigned char side);
void f_8C09535C(unsigned char side);
void f_8C095398(void);
void f_8C095814(void);
void f_8C095854(void);
void f_8C0A1ADC(void);
#ifdef KOFXI_PORT             /* what it is; SHC gives the ROM's code with the other */
char f_8C0D4510(unsigned char side);
#else
long f_8C0D4510(unsigned char side);
#endif
#ifdef KOFXI_PORT             /* what it is; SHC gives the ROM's code with the other */
char f_8C0D4720(unsigned char side);
#else
long f_8C0D4720(unsigned char side);
#endif
void f_8C0D9C38(long a, long b);
void f_8C0EA068(void);
void sxCreditTakeOne(unsigned char side);

/* the screens to go to, and the ends of the ones being left */
void f_8C06625C(TASK *t);
void f_8C0668E4(TASK *t);
void f_8C06CA7C(TASK *t);
void f_8C0A5F44(TASK *t);
void f_8C0CBBAC(TASK *t);
void f_8C0D1EEC(TASK *t);
void f_8C0D384C(TASK *t);
void f_8C0D3930(TASK *t);
void f_8C0D96C6(TASK *t);
void f_8C0E98EC(TASK *t);
void f_8C0E9A6C(TASK *t);
void f_8C0EA078(TASK *t);
void f_8C0EA1D0(TASK *t);
void f_8C0EA218(TASK *t);
void f_8C0EA364(TASK *t);
void f_8C0EA498(TASK *t);
void f_8C0EA618(TASK *t);
void f_8C0EA7E0(TASK *t);
void f_8C0EACCC(TASK *t);

void f_8C0DABC8(unsigned char side);
void f_8C0DACF4(unsigned char side);

/* the file's variables, in the order they have in RAM (8C369E10-8C369E9C) */
/* and as the game uses them */
unsigned char g_8C369E10;
unsigned char g_8C369E11;
unsigned char g_8C369E12;
unsigned char g_8C369E13;
unsigned char g_8C369E14;
unsigned char g_8C369E15;
unsigned char g_8C369E16;
unsigned char g_8C369E17;
unsigned char g_8C369E18;
unsigned char g_8C369E19;               /* the switches, a bit each */
unsigned char g_8C369E1A;
short g_8C369E1C;
unsigned char g_8C369E1E[126];          /* nothing refers to it */

/* back to nobody playing */
void f_8C0D9C58(void)
{
    long i;

    g_8C35AB4C = 0;
    g_8C27CB5D = 0;
    g_8C27CB5E = 0;
    g_8C27CB64 = 0;
    g_8C27CB70 = 2;
    g_8C27CA9C = 0;
    g_8C27CA9D = 0;
    g_8C27CA98 = 0;
    g_8C27CA9E = 0;
    g_8C27CA9F = 0;
    g_8C27CAA1 = 0;
    g_8C27CAA2 = 0;
    g_8C369E1C = 0;
    g_8C27CB62 = 0;
    g_8C27CB63 = 0;
    g_8C27CAA4 = 0;
    for (i = 0; i < 4; i++) {
        g_8C36A464[i] = 255;
        g_8C36A468[i] = 255;
    }
    f_8C0D9C38(0, 0);
    f_8C0948FC();
    f_8C094E9E();
    return;
}

/* the same, keeping the screen and the credits */
void f_8C0D9D60(void)
{
    long i;

    g_8C35AB4C = 0;
    g_8C27CB5D = 0;
    g_8C27CB5E = 0;
    g_8C27CB70 = 2;
    g_8C27CA9C = 0;
    g_8C27CA9D = 0;
    g_8C27CA9E = 0;
    g_8C27CA9F = 0;
    g_8C27CAA1 = 0;
    g_8C27CAA2 = 0;
    g_8C369E1C = 0;
    g_8C27CAA4 = 0;
    for (i = 0; i < 4; i++) {
        g_8C36A464[i] = 255;
        g_8C36A468[i] = 255;
    }
    f_8C0948FC();
    f_8C094E9E();
    return;
}

/* the same, after a screen of its own */
void f_8C0D9E30(void)
{
    long i;

    g_8C35AB4C = 0;
    g_8C27CB5D = 0;
    g_8C27CB5E = 0;
    g_8C27CB64 = 0;
    g_8C27CB70 = 2;
    g_8C27CA9C = 0;
    g_8C27CA9D = 0;
    g_8C27CA9E = 0;
    g_8C27CA9F = 0;
    g_8C27CAA1 = 0;
    g_8C27CAA2 = 0;
    g_8C369E1C = 0;
    for (i = 0; i < 4; i++) {
        g_8C36A464[i] = 255;
        g_8C36A468[i] = 255;
    }
    f_8C0D9C38(0, 0);
    f_8C0948FC();
    f_8C094E9E();
    return;
}

/* the game's settings from the operator's and the board's */
void f_8C0D9F10(void)
{
    SX_SYSTEM_CONFIG c;

    sxConfigGet(&c);
    g_8C369E10 = g_8C189129;
    g_8C369E12 = 1;
    g_8C369E11 = g_8C18912B;
    g_8C369E13 = g_8C18912C;
    switch (g_8C189131) {
    case 0:
        break;
    case 1:
        g_8C369E13 = 4;
        break;
    }
    g_8C369E14 = c.language;
    g_8C369E15 = c.area;
    g_8C369E16 = c.volume;
    g_8C369E17 = g_8C189132;
    g_8C369E18 = g_8C189133;
    g_8C369E19 = 0;
    switch (g_8C18912F) {
    case 0:
        break;
    case 1:
        g_8C369E19 |= 1;
        break;
    }
    switch (g_8C189130) {
    case 0:
        break;
    case 1:
        g_8C369E19 |= 2;
        break;
    }
    switch (g_8C18912D) {
    case 0:
        break;
    case 1:
        g_8C369E19 |= 4;
        break;
    }
    switch (g_8C18912E) {
    case 0:
        break;
    case 1:
        g_8C369E19 |= 8;
        break;
    }
    switch (g_8C18912A) {
    case 0:
        break;
    case 1:
        g_8C369E19 |= 64;
        break;
    }
    switch (c.advertise) {
    case 0:
        g_8C369E19 |= 32;
        break;
    case 1:
        break;
    }
    switch (c.audio) {
    case 1:
        g_8C369E19 |= 16;
        break;
    case 0:
        break;
    }
    g_8C369E1A = 1;
}

/* once a frame: a side that may join or continue does, from whatever is showing */
void f_8C0DA0DC(void)
{
    unsigned char i;
    unsigned char other;
    unsigned char done;
    long unused;
    long r;
    unsigned short kind;
    unsigned short screen;

    done = 0;
    for (i = 0; i < g_8C27CB70; i++) {
        r = f_8C0D4510(i);
        if (!r) {
            continue;
        }
        kind = g_8C27CB64 & 0xFF00;
        screen = g_8C27CB64;
        switch (kind) {
        case 0:
            switch (screen) {
            case 0:
                break;
            case 1:
                break;
            case 2:
                if (done == 1) {
                    break;
                }
                if (r & 1) {
                    f_8C07A118(f_8C0EA218);
                    done = 1;
                } else {
                    f_8C07A118(f_8C0EA078);
                    done = 2;
                }
                if (g_8C27CAA4 != 255) {
                    f_8C095814();
                    f_8C07A134(f_8C0A5F44);
                }
                break;
            case 4:
                if (done == 1) {
                    break;
                }
                if (r & 1) {
                    f_8C07A118(f_8C0EA218);
                    done = 1;
                } else {
                    f_8C07A118(f_8C0EA078);
                    done = 2;
                }
                if (g_8C27CAA4 != 255) {
                    f_8C095814();
                    f_8C07A134(f_8C0EA498);
                }
                break;
            case 5:
            case 6:
            case 7:
                break;
            case 8:
                if (done == 1) {
                    break;
                }
                if (r & 1) {
                    f_8C07A118(f_8C0EA218);
                    done = 1;
                } else {
                    f_8C07A118(f_8C0EA078);
                    done = 2;
                }
                if (g_8C27CAA4 != 255) {
                    f_8C095814();
                    f_8C07A134(f_8C0EACCC);
                }
                break;
            }
            break;
        case 256:
            switch (screen) {
            case 256:
                if (done == 1) {
                    break;
                }
                if (r & 1) {
                    f_8C07A118(f_8C0EA218);
                    done = 1;
                    if (g_8C27CAA4 != 255) {
                        f_8C095814();
                        f_8C07A134(f_8C0E98EC);
                    }
                } else {
                    f_8C07A118(f_8C0EA078);
                    done = 2;
                    if (g_8C27CAA4 != 255) {
                        f_8C095814();
                        f_8C07A134(f_8C0E98EC);
                    }
                }
                break;
            case 260:
                if (done == 1) {
                    break;
                }
                if (r & 1) {
                    f_8C07A118(f_8C0EA218);
                    done = 1;
                    if (g_8C27CAA4 != 255) {
                        g_8C27CB98 = 0;
                        f_8C095814();
                        f_8C07A134(f_8C06CA7C);
                    }
                } else {
                    f_8C07A118(f_8C0EA078);
                    done = 2;
                    if (g_8C27CAA4 != 255) {
                        g_8C27CB98 = 0;
                        f_8C095814();
                        f_8C07A134(f_8C06CA7C);
                    }
                }
                break;
            case 258:
                if (done == 1) {
                    break;
                }
                if (r & 1) {
                    f_8C07A118(f_8C0EA218);
                    done = 1;
                    if (g_8C27CAA4 != 255) {
                        g_8C27CB98 = 0;
                        f_8C095814();
                        f_8C07A134(f_8C0CBBAC);
                    }
                } else {
                    f_8C07A118(f_8C0EA078);
                    done = 2;
                    if (g_8C27CAA4 != 255) {
                        g_8C27CB98 = 0;
                        f_8C095814();
                        f_8C07A134(f_8C0CBBAC);
                    }
                }
                break;
            case 259:
                if (done == 1) {
                    break;
                }
                if (r & 1) {
                    f_8C07A118(f_8C0EA218);
                    done = 1;
                    if (g_8C27CAA4 != 255) {
                        f_8C095814();
                        f_8C07A134(f_8C0D96C6);
                    }
                } else {
                    f_8C07A118(f_8C0EA078);
                    done = 2;
                    if (g_8C27CAA4 != 255) {
                        f_8C095814();
                        f_8C07A134(f_8C0D96C6);
                    }
                }
                break;
            case 261:
                break;
            case 262:
                if (done == 1) {
                    break;
                }
                if (r & 1) {
                    f_8C07A118(f_8C0EA218);
                    done = 1;
                } else {
                    f_8C07A118(f_8C0EA078);
                    done = 2;
                }
                break;
            }
            break;
        case 512:
            switch (screen) {
            case 512:
                if (r & 1) {
                    f_8C07A118(f_8C0EA218);
                    if (g_8C27CAA4 != 255) {
                        f_8C095814();
                        f_8C07A134(f_8C0EA1D0);
                    }
                } else {
                    f_8C0EA068();
                }
                break;
            case 513:
                if (r == 5) {
                    if (!((1 << i) & g_8C27CB5D)) {
                        f_8C0DABC8(i);
                        if (g_8C369E13 == 4) {
                            other = (i + 1) & 1;
                            if (!((1 << other) & g_8C27CB5D)) {
                                f_8C0DACF4(other);
                            }
                        }
                        f_8C07A118(f_8C0668E4);
                        if (g_8C27CAA4 != 255) {
                            f_8C095814();
                            f_8C07A134(f_8C0EA364);
                        }
                    }
                } else {
                    if (r & 1) {
                        f_8C0EA068();
                    } else {
                        f_8C0EA068();
                    }
                }
                break;
            }
            break;
        case 768:
            switch (screen) {
            case 774:
            case 778:
                break;
            case 770:
                if (r == 5) {
                    if (!((1 << i) & g_8C27CB5D)) {
                        f_8C0DABC8(i);
                        f_8C095324(i);
                        g_8C27CB5F = 0;
                        g_8C27CB5F |= 1 << i;
                        f_8C07A118(f_8C06625C);
                        if (g_8C27CAA4 != 255) {
                            g_8C27CB98 = 0;
                            f_8C095814();
                            f_8C07A134(f_8C06CA7C);
                        }
                    }
                }
                break;
            case 771:
                if (r == 5) {
                    if (!((1 << i) & g_8C27CB5D)) {
                        njSetBackColor(0xFF0000, 0xFF0000, 0xFF0000);
                        f_8C0DABC8(i);
                        f_8C095324(i);
                        g_8C27CB5F = 0;
                        g_8C27CB5F |= 1 << i;
                        f_8C07A118(f_8C06625C);
                        if (g_8C27CAA4 != 255) {
                            g_8C27CB98 = 0;
                            f_8C095814();
                            f_8C07A134(f_8C0CBBAC);
                        }
                    }
                }
                break;
            case 775:
                if (r == 5) {
                    switch (g_8C27CA9C) {
                    case 10:
                        if (!((1 << i) & g_8C27CB5D)) {
                            f_8C0DABC8(i);
                            f_8C095324(i);
                            g_8C27CB5F = 0;
                            g_8C27CB5F |= 1 << i;
                            g_8C27CA9C = 8;
                            f_8C07A118(f_8C06625C);
                            if (g_8C27CAA4 != 255) {
                                f_8C095814();
                                f_8C07A134(f_8C0EA618);
                            }
                        }
                        break;
                    case 11:
                        if (!((1 << i) & g_8C27CB5D)) {
                            f_8C0DABC8(i);
                            f_8C095324(i);
                            g_8C27CB5F = 0;
                            g_8C27CB5F |= 1 << i;
                            g_8C27CA9C = 6;
                            f_8C07A118(f_8C06625C);
                            if (g_8C27CAA4 != 255) {
                                f_8C095814();
                                f_8C07A134(f_8C0EA7E0);
                            }
                        }
                        break;
                    case 12:
                        if (!((1 << i) & g_8C27CB5D)) {
                            f_8C0DABC8(i);
                            f_8C095324(i);
                            g_8C27CB5F = 0;
                            g_8C27CB5F |= 1 << i;
                            g_8C27CA9C = 7;
                            f_8C07A118(f_8C06625C);
                            if (g_8C27CAA4 != 255) {
                                f_8C095814();
                                f_8C07A134(f_8C0E9A6C);
                            }
                        }
                        break;
                    case 0:
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                    case 5:
                    case 6:
                    case 7:
                    case 8:
                    case 9:
                    case 13:
                    case 14:
                    case 15:
                    case 16:
                        break;
                    }
                }
                break;
            case 776:
                if (r == 5) {
                    if (!((1 << i) & g_8C27CB5D)) {
                        f_8C0DABC8(i);
                        f_8C095324(i);
                        g_8C27CB98 = 0;
                        g_8C27CB5F = 0;
                        g_8C27CB5F |= 1 << i;
                        f_8C07A118(f_8C06625C);
                        if (g_8C27CAA4 != 255) {
                            f_8C095814();
                            f_8C07A134(f_8C0D1EEC);
                        }
                    }
                }
                break;
            case 779:
                break;
            case 773:
                break;
            case 768:
            case 777:
                if (r == 5) {
                    if (!((1 << i) & g_8C27CB5D)) {
                        f_8C0DABC8(i);
                        f_8C095324(i);
                        f_8C095854();
                    }
                }
                break;
            case 769:
                if (r == 5) {
                    if (!((1 << i) & g_8C27CB5D)) {
                        f_8C0DABC8(i);
                        f_8C095324(i);
                        f_8C095854();
                        f_8C066624();
                    }
                }
                break;
            case 772:
                if (r == 5) {
                    if (!((1 << i) & g_8C27CB5D)) {
                        f_8C0DABC8(i);
                        f_8C095324(i);
                        f_8C09535C(i);
                        f_8C07A118(f_8C0D3930);
                        if (g_8C27CAA4 != 255) {
                            f_8C095814();
                            f_8C07A134(f_8C0D384C);
                        }
                    }
                }
                break;
            case 780:
            case 781:
            case 782:
            case 783:
                break;
            }
            break;
        case 65280:
            switch (screen) {
            case 65280:
                break;
            }
            break;
        }
    }
    f_8C095398();
    f_8C0952DA();
}

/* side joins, taking its credit */
void f_8C0DABC8(unsigned char side)
{
    sxCreditTakeOne(side);
    g_8C27CB5D |= 1 << side;
    g_8C27CB5C |= 1 << side;
    g_8C27CB6C[side] = 1;
    g_8C27CA8C &= ~((1 << (side + 2)) | (1 << side));
    g_8C27CBA4[side].b10 = 1;
    g_8C27CBA4[side].l68 = 0;
    g_8C27CBA4[side].l72 = 0;
    g_8C27CBA4[side].l76 = 0;
    g_8C27CBA4[side].w20 = 0;
    g_8C36A464[side] = 255;
    g_8C36A468[side] = 255;
    f_8C0D9C38(0, 0);
    g_8C27CAA2 = 0;
    f_8C0A1ADC();
}

/* side joins with the other's credit */
void f_8C0DACF4(unsigned char side)
{
    g_8C27CB5D |= 1 << side;
    g_8C27CB5C |= 1 << side;
    g_8C27CB6C[side] = 1;
    g_8C27CA8C &= ~((1 << (side + 2)) | (1 << side));
    g_8C27CBA4[side].b10 = 1;
    g_8C27CBA4[side].l68 = 0;
    g_8C27CBA4[side].l72 = 0;
    g_8C27CBA4[side].l76 = 0;
    g_8C27CBA4[side].w20 = 0;
    g_8C36A464[side] = 255;
    g_8C36A468[side] = 255;
    g_8C27CAA2 = 0;
    f_8C0A1ADC();
}

/* a new credit takes the attract mode to the title */
void f_8C0DADFC(void)
{
    long r;
    unsigned short kind;
    unsigned short screen;
    unsigned char i;

    if (g_8C27CB63) {
        if (!(g_8C27CA89 & 3)) {
            if (g_8C27CAA4 != 255) {
                for (i = 0; i < g_8C27CB70; i++) {
                    r = f_8C0D4720(i);
                    kind = g_8C27CB64 & 0xFF00;
                    screen = g_8C27CB64;
                    switch (kind) {
                    case 0:
                        switch (screen) {
                        case 0:
                            g_8C27CB63 = 0;
                            break;
                        case 1:
                            g_8C27CB63 = 0;
                            break;
                        case 2:
                            if (r & 1) {
                                f_8C07A118(f_8C0EA218);
                            } else {
                                f_8C07A118(f_8C0EA078);
                            }
                            if (g_8C27CAA4 != 255) {
                                f_8C095814();
                                f_8C07A134(f_8C0A5F44);
                            }
                            g_8C27CB63 = 0;
                            break;
                        case 4:
                            if (r & 1) {
                                f_8C07A118(f_8C0EA218);
                            } else {
                                f_8C07A118(f_8C0EA078);
                            }
                            if (g_8C27CAA4 != 255) {
                                f_8C095814();
                                f_8C07A134(f_8C0EA498);
                            }
                            g_8C27CB63 = 0;
                            break;
                        case 5:
                        case 6:
                        case 7:
                            g_8C27CB63 = 0;
                            break;
                        case 8:
                            if (r & 1) {
                                f_8C07A118(f_8C0EA218);
                            } else {
                                f_8C07A118(f_8C0EA078);
                            }
                            if (g_8C27CAA4 != 255) {
                                f_8C095814();
                                f_8C07A134(f_8C0EACCC);
                            }
                            g_8C27CB63 = 0;
                            break;
                        }
                        break;
                    case 256:
                        switch (screen) {
                        case 256:
                            if (r & 1) {
                                f_8C07A118(f_8C0EA218);
                                if (g_8C27CAA4 != 255) {
                                    f_8C095814();
                                    f_8C07A134(f_8C0E98EC);
                                }
                            } else {
                                f_8C07A118(f_8C0EA078);
                                if (g_8C27CAA4 != 255) {
                                    f_8C095814();
                                    f_8C07A134(f_8C0E98EC);
                                }
                            }
                            g_8C27CB63 = 0;
                            break;
                        case 260:
                            if (r & 1) {
                                f_8C07A118(f_8C0EA218);
                                if (g_8C27CAA4 != 255) {
                                    g_8C27CB98 = 0;
                                    f_8C095814();
                                    f_8C07A134(f_8C06CA7C);
                                }
                            } else {
                                f_8C07A118(f_8C0EA078);
                                if (g_8C27CAA4 != 255) {
                                    g_8C27CB98 = 0;
                                    f_8C095814();
                                    f_8C07A134(f_8C06CA7C);
                                }
                            }
                            g_8C27CB63 = 0;
                            break;
                        case 258:
                            if (r & 1) {
                                f_8C07A118(f_8C0EA218);
                                if (g_8C27CAA4 != 255) {
                                    g_8C27CB98 = 0;
                                    f_8C095814();
                                    f_8C07A134(f_8C0CBBAC);
                                }
                            } else {
                                f_8C07A118(f_8C0EA078);
                                if (g_8C27CAA4 != 255) {
                                    g_8C27CB98 = 0;
                                    f_8C095814();
                                    f_8C07A134(f_8C0CBBAC);
                                }
                            }
                            g_8C27CB63 = 0;
                            break;
                        case 259:
                            if (r & 1) {
                                f_8C07A118(f_8C0EA218);
                                if (g_8C27CAA4 != 255) {
                                    f_8C095814();
                                    f_8C07A134(f_8C0D96C6);
                                }
                            } else {
                                f_8C07A118(f_8C0EA078);
                                if (g_8C27CAA4 != 255) {
                                    f_8C095814();
                                    f_8C07A134(f_8C0D96C6);
                                }
                            }
                            g_8C27CB63 = 0;
                            break;
                        case 261:
                            g_8C27CB63 = 0;
                            break;
                        case 262:
                            g_8C27CB63 = 0;
                            break;
                        }
                        g_8C27CB63 = 0;
                        break;
                    case 512:
                        switch (screen) {
                        case 512:
                            g_8C27CB63 = 0;
                            break;
                        case 513:
                            g_8C27CB63 = 0;
                            break;
                        }
                        g_8C27CB63 = 0;
                        break;
                    case 768:
                        switch (screen) {
                        case 768:
                        case 769:
                        case 770:
                        case 771:
                        case 772:
                        case 773:
                        case 774:
                        case 775:
                        case 776:
                        case 777:
                        case 778:
                        case 779:
                        case 780:
                        case 781:
                        case 782:
                        case 783:
                            g_8C27CB63 = 0;
                            break;
                        }
                        g_8C27CB63 = 0;
                        break;
                    case 65280:
                        switch (screen) {
                        case 65280:
                            g_8C27CB63 = 0;
                            break;
                        }
                        g_8C27CB63 = 0;
                        break;
                    }
                }
            }
        }
    }
}
