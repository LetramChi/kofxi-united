/* kbd.c - a keyboard on the board's Maple ports, for SNK's debug tools: which port has one, and
 * each key as a bit (now, before, pressed, released), and what SNK's debug keys do with them.
 * @base 8C0602DC */
#include "kofxi.h"

/* Shinobi (sg_pdkbd.h) */
typedef struct {
    unsigned char lang;
    unsigned char type;
    unsigned char led;
    unsigned char led_ctrl;
} PDS_KEYBOARDINFO;

typedef struct {
    unsigned char ctrl;
    unsigned char led;
    unsigned char key[6];
    PDS_KEYBOARDINFO *info;
} PDS_KEYBOARD;

void pdKbdInit(void);
void pdKbdExit(void);
const PDS_KEYBOARD *pdKbdGetData(unsigned long port);
void pdMouseInit(void);
void pdMouseExit(void);

/* 8C189284: the keyboard's state, one struct (its arrays are member arrays: SHC loads the value
 * before the struct's address) */
typedef struct {
    char port;                  /* the keyboard's port, -1 with none */
    unsigned long old[5];       /* the keys before, a bit each */
    unsigned long now[5];       /* the keys now */
    unsigned long press[5];
    unsigned long release[5];
    unsigned char ctrl;         /* the special keys */
    unsigned char led;
} KBD;

/* the file's variables, in the order they have in RAM (8C189284-8C1892DC) */
KBD g_8C189284;

void f_8C0602DC(void)
{
    long i;

    pdMouseInit();
    pdKbdInit();
    g_8C189284.port = -1;
    for (i = 0; i < 5; i++) {
        g_8C189284.old[i] = 0;
        g_8C189284.now[i] = 0;
        g_8C189284.press[i] = 0;
        g_8C189284.release[i] = 0;
        g_8C189284.ctrl = 0;
        g_8C189284.led = 0;
    }
}

void f_8C060368(void)
{
    pdKbdExit();
    pdMouseExit();
}

void f_8C06037C(void)
{
    const PDS_KEYBOARD *kbd;
    unsigned long ports[4] = { 0, 6, 12, 18 };
    long b;
    long a;
    long i;

    g_8C189284.port = -1;
    for (i = 0; i < 4; i++) {
        if ((kbd = pdKbdGetData(ports[i])) != 0) {
            g_8C189284.port = i;
            break;
        }
    }
    for (i = 0; i < 5; i++) {
        g_8C189284.old[i] = g_8C189284.now[i];
        g_8C189284.now[i] = 0;
    }
    g_8C189284.ctrl = 0;
    g_8C189284.led = 0;
    if (kbd) {
        if (kbd->key[0] != 0 && kbd->key[0] != 1) {
            for (i = 0; i < 6; i++) {
                if (kbd->key[i]) {
                    a = kbd->key[i] / 32;
                    b = kbd->key[i] % 32;
                    g_8C189284.now[a] |= 1 << b;
                }
            }
        }
        g_8C189284.ctrl = kbd->ctrl;
        g_8C189284.led = kbd->led;
    }
    for (i = 0; i < 5; i++) {
        g_8C189284.press[i] = (g_8C189284.old[i] ^ g_8C189284.now[i]) & g_8C189284.now[i];
        g_8C189284.release[i] = (g_8C189284.old[i] ^ g_8C189284.now[i]) & g_8C189284.old[i];
    }
}

/* the arrow keys, Z, X, A, S, D and C as the stick and buttons of a pad */
unsigned long f_8C060558(void)
{
    unsigned long ret = 0;

    if (g_8C189284.now[2] & 0x40000) {
        ret |= 1;
    }
    if (g_8C189284.now[2] & 0x20000) {
        ret |= 2;
    }
    if (g_8C189284.now[2] & 0x10000) {
        ret |= 4;
    }
    if (g_8C189284.now[2] & 0x8000) {
        ret |= 8;
    }
    if (g_8C189284.now[0] & 0x40000000) {
        ret |= 16;
    }
    if (g_8C189284.now[0] & 0x80000000) {
        ret |= 32;
    }
    if (g_8C189284.now[1] & 1) {
        ret |= 64;
    }
    if (g_8C189284.now[1] & 2) {
        ret |= 128;
    }
    if (g_8C189284.now[1] & 4) {
        ret |= 0x100;
    }
    if (g_8C189284.now[1] & 0x100) {
        ret |= 0x8000;
    }
    return ret;
}

long f_8C07A3E2(long n);
void f_8C08104C(long obj, long a, long b, long c);

/* keys straight into the game: four rows of five keys, each a (group, bit) */
void f_8C060640(long n)
{
    long obj;

    obj = f_8C07A3E2(n);
    if (g_8C189284.now[0] & 0x100000) {
        f_8C08104C(obj, 57, 0x100, 1);
    }
    if (g_8C189284.now[0] & 0x4000000) {
        f_8C08104C(obj, 57, 0x200, 1);
    }
    if (g_8C189284.now[0] & 0x100) {
        f_8C08104C(obj, 57, 0x400, 1);
    }
    if (g_8C189284.now[0] & 0x200000) {
        f_8C08104C(obj, 57, 0x800, 1);
    }
    if (g_8C189284.now[0] & 0x800000) {
        f_8C08104C(obj, 57, 0x1000, 1);
    }
    if (g_8C189284.now[0] & 0x10) {
        f_8C08104C(obj, 58, 0x100, 1);
    }
    if (g_8C189284.now[0] & 0x400000) {
        f_8C08104C(obj, 58, 0x200, 1);
    }
    if (g_8C189284.now[0] & 0x80) {
        f_8C08104C(obj, 58, 0x400, 1);
    }
    if (g_8C189284.now[0] & 0x200) {
        f_8C08104C(obj, 58, 0x800, 1);
    }
    if (g_8C189284.now[0] & 0x400) {
        f_8C08104C(obj, 58, 0x1000, 1);
    }
    if (g_8C189284.now[0] & 0x20000000) {
        f_8C08104C(obj, 51, 0x100, 1);
    }
    if (g_8C189284.now[0] & 0x8000000) {
        f_8C08104C(obj, 51, 0x200, 1);
    }
    if (g_8C189284.now[0] & 0x40) {
        f_8C08104C(obj, 51, 0x400, 1);
    }
    if (g_8C189284.now[0] & 0x2000000) {
        f_8C08104C(obj, 51, 0x800, 1);
    }
    if (g_8C189284.now[0] & 0x20) {
        f_8C08104C(obj, 51, 0x1000, 1);
    }
    if (g_8C189284.now[0] & 0x10000000) {
        f_8C08104C(obj, 52, 0x100, 1);
    }
    if (g_8C189284.now[0] & 0x1000000) {
        f_8C08104C(obj, 52, 0x200, 1);
    }
    if (g_8C189284.now[0] & 0x1000) {
        f_8C08104C(obj, 52, 0x400, 1);
    }
    if (g_8C189284.now[0] & 0x40000) {
        f_8C08104C(obj, 52, 0x800, 1);
    }
    if (g_8C189284.now[0] & 0x80000) {
        f_8C08104C(obj, 52, 0x800, 1);
    }
    return;
}

extern unsigned long g_8C35AB38[];

/* two keys turn the debug flag (bit 8 of g_8C35AB38[0], the one main.c's button also toggles)
 * on and off. Returns 1 when the game may run a frame: always without the flag, and with it
 * only while one of two keys is pressed or held (frame by frame) */
long f_8C0608B0(void)
{
    long ret = 1;

    if (g_8C189284.now[1] & 0x400000) {
        g_8C35AB38[0] |= 0x100;
    }
    if (g_8C189284.now[1] & 0x800000) {
        g_8C35AB38[0] &= ~0x100;
    }
    if (g_8C35AB38[0] & 0x100) {
        ret = 0;
        if (g_8C189284.press[1] & 0x1000000) {
            ret = 1;
        }
        if (g_8C189284.now[4] & 0x80) {
            ret = 1;
        }
    }
    return ret;
}

/* with the special key 8 held, F1 to F12 as 0 to 11; -1 with none */
long f_8C060934(void)
{
    long n = -1;

    if (g_8C189284.ctrl & 8) {
        if (g_8C189284.now[1] & 0x4000000) {
            n = 0;
        }
        if (g_8C189284.now[1] & 0x8000000) {
            n = 1;
        }
        if (g_8C189284.now[1] & 0x10000000) {
            n = 2;
        }
        if (g_8C189284.now[1] & 0x20000000) {
            n = 3;
        }
        if (g_8C189284.now[1] & 0x40000000) {
            n = 4;
        }
        if (g_8C189284.now[1] & 0x80000000) {
            n = 5;
        }
        if (g_8C189284.now[2] & 1) {
            n = 6;
        }
        if (g_8C189284.now[2] & 2) {
            n = 7;
        }
        if (g_8C189284.now[2] & 4) {
            n = 8;
        }
        if (g_8C189284.now[2] & 8) {
            n = 9;
        }
        if (g_8C189284.now[2] & 0x10) {
            n = 10;
        }
        if (g_8C189284.now[2] & 0x20) {
            n = 11;
        }
    }
    return n;
}

extern short g_8C27CB78[3];

long f_8C060A1C(void)
{
    if (g_8C189284.press[0] & 0x20000) {
        g_8C27CB78[0] = 0;
        g_8C27CB78[1] = 0;
        g_8C27CB78[2] = 0;
    }
    if (g_8C189284.press[0] & 0x10000) {
        g_8C27CB78[0] -= 10;
    }
    return 0;
}

/* the digit of n at position pos (0 the units) */
long f_8C060A6C(long n, long pos)
{
    long pow10[10] = { 1, 10, 100, 1000, 10000, 100000, 1000000, 10000000, 100000000, 1000000000 };

    return n / pow10[pos] % 10;
}
