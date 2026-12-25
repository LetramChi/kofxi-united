/*
 * syIntChkScif - a polled serial port for the address-check dump (syIntAdrChk): SCIF when its
 * port pin reads 0, SCI otherwise; 9600-style setup, put and get a character, print a string
 * or a long in hex (the loop counters are volatile: they are delays). The Atomiswave build of the Dreamcast Shinobi module syIntChkScif_.
 *
 * Matches KOF XI (0x8C059EEC, 620 bytes). The names are those of the Dreamcast module; the
 * register blocks and the mode variable are named here. The board's version keeps the two
 * register-block addresses as constants; the Dreamcast one sets them in syIntAdrChk_init.
 */
#pragma section SG

typedef unsigned char  Uint8;
typedef signed char    Sint8;
typedef unsigned short Uint16;
typedef unsigned long  Uint32;
typedef signed long    Sint32;

#define STBCR   (*(volatile Uint8 *)0xFFC00004)

/* the SCI (8-bit registers) and the SCIF, by offset */
static volatile Uint8 *const syIntChkSci = (volatile Uint8 *)0xFFE00000;
static volatile Uint8 *const syIntChkScif = (volatile Uint8 *)0xFFE80000;

#define SCI8(o)     (*(volatile Uint8 *)(syIntChkSci + (o)))
#define SCIF8(o)    (*(volatile Uint8 *)(syIntChkScif + (o)))
#define SCIF16(o)   (*(volatile Uint16 *)(syIntChkScif + (o)))
#define SMR     0x00
#define BRR     0x04
#define SCR     0x08
#define TDR     0x0C
#define SSR     0x10
#define RDR     0x14
#define FCR     0x18
#define FDR     0x1C
#define SPTR1   0x1C
#define SPTR2   0x20
#define LSR     0x24

Sint32 syIntChkMode;            /* 0 SCIF, 1 SCI */

Sint32 syIntAdrChk_init(void)
{
    volatile Sint32 k;
    volatile Sint32 j;
    volatile Sint32 i;

    STBCR &= ~1;
    i = STBCR;
    for (i = 0; i < 0x50000; i++) {
    }
    if (SCI8(SPTR1) & 4) {
        syIntChkMode = 0;
    } else {
        syIntChkMode = 1;
    }
    switch (syIntChkMode) {
    case 0:
        SCIF16(SCR) = 0;
        SCIF16(FCR) = 6;
        SCIF16(SCR) = 0;
        SCIF16(SMR) = 0;
        SCIF8(BRR) = 40;
        for (k = 0; k < 0x80000; k++) {
        }
        SCIF16(FCR) = 0x308;
        SCIF16(SCR) = 48;
        break;
    case 1:
    default:
        SCI8(SCR) = 0;
        SCI8(SCR) = 0;
        SCI8(SMR) = 0;
        SCI8(BRR) = 40;
        for (j = 0; j < 0x80000; j++) {
        }
        SCI8(SCR) = 48;
        break;
    }
    return syIntChkMode;
}

void syIntAdrChk_putchar(char c)
{
    char ch = c;

    switch (syIntChkMode) {
    case 0:
        while ((SCIF16(SSR) & 0x20) != 0x20) {
        }
        SCIF8(TDR) = ch;
        SCIF16(SSR) &= 0xFFDF;
        SCIF16(SSR) &= 0xFFBF;
        while ((SCIF16(SSR) & 0x40) != 0x40) {
        }
        break;
    case 1:
        while ((SCI8(SSR) & 0x80) != 0x80) {
        }
        SCI8(TDR) = ch;
        SCI8(SSR) &= 0x7F;
        while ((SCI8(SSR) & 4) != 4) {
        }
        break;
    }
}

Sint8 syIntAdrChk_getchar(void)
{
    Sint8 c;

    switch (syIntChkMode) {
    case 0:
        while ((Uint8)SCIF16(FDR) == 0) {
        }
        c = SCIF8(RDR);
        break;
    case 1:
        if ((SCI8(SPTR1) & 4) == 4) {
            c = 13;
        }
        break;
    }
    return c;
}

void syIntAdrChk_finish(void)
{
    switch (syIntChkMode) {
    case 0:
        SCIF16(SCR) = 0;
        SCIF16(FCR) = 6;
        SCIF16(SMR) = 0;
        SCIF8(BRR) = 0xFF;
        SCIF16(SCR) = 0;
        SCIF16(SSR) = 0;
        SCIF16(FCR) = 0;
        SCIF16(SPTR2) = 0;
        SCIF16(LSR) = 0;
        break;
    case 1:
    default:
        break;
    }
    STBCR |= 1;
}

void syIntAdrChk_prints(char *s)
{
    while (*s) {
        syIntAdrChk_putchar(*s++);
    }
}

void syIntAdrChk_printh(Uint32 v)
{
    Uint8 c;
    Sint32 sh;

    for (sh = 28; sh >= 0; sh -= 4) {
        c = (v >> sh) & 15;
        if (c >= 10) {
            c += 55;
        } else {
            c += 48;
        }
        syIntAdrChk_putchar(c);
    }
}
