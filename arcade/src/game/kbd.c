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
KBD g_keyboard;

void keyboard_init(void)
{
    long i;

    pdMouseInit();
    pdKbdInit();
    g_keyboard.port = -1;
    for (i = 0; i < 5; i++) {
        g_keyboard.old[i] = 0;
        g_keyboard.now[i] = 0;
        g_keyboard.press[i] = 0;
        g_keyboard.release[i] = 0;
        g_keyboard.ctrl = 0;
        g_keyboard.led = 0;
    }
}

void keyboard_exit(void)
{
    pdKbdExit();
    pdMouseExit();
}

void keyboard_read(void)
{
    const PDS_KEYBOARD *kbd;
    unsigned long ports[4] = { 0, 6, 12, 18 };
    long b;
    long a;
    long i;

    g_keyboard.port = -1;
    for (i = 0; i < 4; i++) {
        if ((kbd = pdKbdGetData(ports[i])) != 0) {
            g_keyboard.port = i;
            break;
        }
    }
    for (i = 0; i < 5; i++) {
        g_keyboard.old[i] = g_keyboard.now[i];
        g_keyboard.now[i] = 0;
    }
    g_keyboard.ctrl = 0;
    g_keyboard.led = 0;
    if (kbd) {
        if (kbd->key[0] != 0 && kbd->key[0] != 1) {
            for (i = 0; i < 6; i++) {
                if (kbd->key[i]) {
                    a = kbd->key[i] / 32;
                    b = kbd->key[i] % 32;
                    g_keyboard.now[a] |= 1 << b;
                }
            }
        }
        g_keyboard.ctrl = kbd->ctrl;
        g_keyboard.led = kbd->led;
    }
    for (i = 0; i < 5; i++) {
        g_keyboard.press[i] = (g_keyboard.old[i] ^ g_keyboard.now[i]) & g_keyboard.now[i];
        g_keyboard.release[i] = (g_keyboard.old[i] ^ g_keyboard.now[i]) & g_keyboard.old[i];
    }
}

/* the arrow keys, Z, X, A, S, D and C as the stick and buttons of a pad */
unsigned long keyboard_as_pad(void)
{
    unsigned long ret = 0;

    if (g_keyboard.now[2] & 0x40000) {
        ret |= 1;
    }
    if (g_keyboard.now[2] & 0x20000) {
        ret |= 2;
    }
    if (g_keyboard.now[2] & 0x10000) {
        ret |= 4;
    }
    if (g_keyboard.now[2] & 0x8000) {
        ret |= 8;
    }
    if (g_keyboard.now[0] & 0x40000000) {
        ret |= 16;
    }
    if (g_keyboard.now[0] & 0x80000000) {
        ret |= 32;
    }
    if (g_keyboard.now[1] & 1) {
        ret |= 64;
    }
    if (g_keyboard.now[1] & 2) {
        ret |= 128;
    }
    if (g_keyboard.now[1] & 4) {
        ret |= 0x100;
    }
    if (g_keyboard.now[1] & 0x100) {
        ret |= 0x8000;
    }
    return ret;
}

long pad_of(long n);
void motion_feed(long obj, long a, long b, long c);

/* keys straight into the game: four rows of five keys, each a (group, bit) */
void keyboard_to_motions(long n)
{
    long obj;

    obj = pad_of(n);
    if (g_keyboard.now[0] & 0x100000) {
        motion_feed(obj, 57, 0x100, 1);
    }
    if (g_keyboard.now[0] & 0x4000000) {
        motion_feed(obj, 57, 0x200, 1);
    }
    if (g_keyboard.now[0] & 0x100) {
        motion_feed(obj, 57, 0x400, 1);
    }
    if (g_keyboard.now[0] & 0x200000) {
        motion_feed(obj, 57, 0x800, 1);
    }
    if (g_keyboard.now[0] & 0x800000) {
        motion_feed(obj, 57, 0x1000, 1);
    }
    if (g_keyboard.now[0] & 0x10) {
        motion_feed(obj, 58, 0x100, 1);
    }
    if (g_keyboard.now[0] & 0x400000) {
        motion_feed(obj, 58, 0x200, 1);
    }
    if (g_keyboard.now[0] & 0x80) {
        motion_feed(obj, 58, 0x400, 1);
    }
    if (g_keyboard.now[0] & 0x200) {
        motion_feed(obj, 58, 0x800, 1);
    }
    if (g_keyboard.now[0] & 0x400) {
        motion_feed(obj, 58, 0x1000, 1);
    }
    if (g_keyboard.now[0] & 0x20000000) {
        motion_feed(obj, 51, 0x100, 1);
    }
    if (g_keyboard.now[0] & 0x8000000) {
        motion_feed(obj, 51, 0x200, 1);
    }
    if (g_keyboard.now[0] & 0x40) {
        motion_feed(obj, 51, 0x400, 1);
    }
    if (g_keyboard.now[0] & 0x2000000) {
        motion_feed(obj, 51, 0x800, 1);
    }
    if (g_keyboard.now[0] & 0x20) {
        motion_feed(obj, 51, 0x1000, 1);
    }
    if (g_keyboard.now[0] & 0x10000000) {
        motion_feed(obj, 52, 0x100, 1);
    }
    if (g_keyboard.now[0] & 0x1000000) {
        motion_feed(obj, 52, 0x200, 1);
    }
    if (g_keyboard.now[0] & 0x1000) {
        motion_feed(obj, 52, 0x400, 1);
    }
    if (g_keyboard.now[0] & 0x40000) {
        motion_feed(obj, 52, 0x800, 1);
    }
    if (g_keyboard.now[0] & 0x80000) {
        motion_feed(obj, 52, 0x800, 1);
    }
    return;
}

extern unsigned long g_debug_bits[];

/* two keys turn the debug flag (bit 8 of g_debug_bits[0], the one main.c's button also toggles)
 * on and off. Returns 1 when the game may run a frame: always without the flag, and with it
 * only while one of two keys is pressed or held (frame by frame) */
long keyboard_debug_flag(void)
{
    long ret = 1;

    if (g_keyboard.now[1] & 0x400000) {
        g_debug_bits[0] |= 0x100;
    }
    if (g_keyboard.now[1] & 0x800000) {
        g_debug_bits[0] &= ~0x100;
    }
    if (g_debug_bits[0] & 0x100) {
        ret = 0;
        if (g_keyboard.press[1] & 0x1000000) {
            ret = 1;
        }
        if (g_keyboard.now[4] & 0x80) {
            ret = 1;
        }
    }
    return ret;
}

/* with the special key 8 held, F1 to F12 as 0 to 11; -1 with none */
long keyboard_function_key(void)
{
    long n = -1;

    if (g_keyboard.ctrl & 8) {
        if (g_keyboard.now[1] & 0x4000000) {
            n = 0;
        }
        if (g_keyboard.now[1] & 0x8000000) {
            n = 1;
        }
        if (g_keyboard.now[1] & 0x10000000) {
            n = 2;
        }
        if (g_keyboard.now[1] & 0x20000000) {
            n = 3;
        }
        if (g_keyboard.now[1] & 0x40000000) {
            n = 4;
        }
        if (g_keyboard.now[1] & 0x80000000) {
            n = 5;
        }
        if (g_keyboard.now[2] & 1) {
            n = 6;
        }
        if (g_keyboard.now[2] & 2) {
            n = 7;
        }
        if (g_keyboard.now[2] & 4) {
            n = 8;
        }
        if (g_keyboard.now[2] & 8) {
            n = 9;
        }
        if (g_keyboard.now[2] & 0x10) {
            n = 10;
        }
        if (g_keyboard.now[2] & 0x20) {
            n = 11;
        }
    }
    return n;
}

extern short g_round_timer[3];

long keyboard_timer_keys(void)
{
    if (g_keyboard.press[0] & 0x20000) {
        g_round_timer[0] = 0;
        g_round_timer[1] = 0;
        g_round_timer[2] = 0;
    }
    if (g_keyboard.press[0] & 0x10000) {
        g_round_timer[0] -= 10;
    }
    return 0;
}

/* the digit of n at position pos (0 the units) */
long digit_of(long n, long pos)
{
    long pow10[10] = { 1, 10, 100, 1000, 10000, 100000, 1000000, 10000000, 100000000, 1000000000 };

    return n / pow10[pos] % 10;
}
