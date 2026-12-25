/* kbd.c - a keyboard on the board's Maple ports, for SNK's debug tools: which port has one, and
 * each key as a bit (now, before, pressed, released), and what SNK's debug keys do with them.
 * From kofxi-atomiswave's src/game/kbd.c, the same game on another board. */
#include "game/kofxi.h"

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
const PDS_KEYBOARD *pdKbdGetData(unsigned int port);
void pdMouseInit(void);
void pdMouseExit(void);

/* 8C189284: the keyboard's state, one struct (its arrays are member arrays: SHC loads the value
 * before the struct's address) */
typedef struct {
    char port;                  /* the keyboard's port, -1 with none */
    unsigned int old[5];       /* the keys before, a bit each */
    unsigned int now[5];       /* the keys now */
    unsigned int press[5];
    unsigned int release[5];
    unsigned char ctrl;         /* the special keys */
    unsigned char led;
} KBD;

#ifdef NON_MATCHING
/* probably 0x163C50, not matching yet */
void f_8C060368(void)
{
    pdKbdExit();
    pdMouseExit();
}
#endif

int func_00171AB0(int n);
void func_0016A220(int obj, int a, int b, int c);

extern unsigned int D_009BA208[];

extern short D_009BDA60[3];

/* the digit of n at position pos (0 the units) */
int func_00321EC0(int n, int pos)
{
    int pow10[10] = { 1, 10, 100, 1000, 10000, 100000, 1000000, 10000000, 100000000, 1000000000 };

    return n / pow10[pos] % 10;
}
