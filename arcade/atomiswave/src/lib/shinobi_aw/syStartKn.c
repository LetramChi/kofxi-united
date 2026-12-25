/*
 * syStartKn - the C start-up of an Atomiswave program, the board's build of the Dreamcast
 * strt2 module (syStart). strt1 sets the stack and jumps to _INIT; _INIT marks the free stack
 * and the gap after the work areas with "SEGA", writes the board's reset code at 0x8C000000,
 * clears and copies the sections (_INITSCT) and runs main. The constructor and destructor
 * routines run the tables the linker gathers between the strt1 section labels.
 *
 * Matches KOF XI (0x8C010268, 564 bytes). The names are those of the Dreamcast strt2 module
 * but for syStartSetResetCode, which it does not have. The section labels (__D_ROM and the
 * rest) are words in strt1's constants that the linker fills in.
 */
#pragma section SG

typedef unsigned char  Uint8;
typedef unsigned long  Uint32;

typedef void (*SY_START_FUNC)(void);

extern Uint8 *_D_ROM, *_D_BGN, *_D_END;
extern Uint32 *_B_BGN, *_B_END;
extern Uint32 *_BGAP_BGN, *_BGAP_END;
extern SY_START_FUNC *_PRESG_BGN, *_PRESG_END, *_POSTSG_BGN, *_POSTSG_END;
extern SY_START_FUNC *_PRE_BGN, *_PRE_END, *_POST_BGN, *_POST_END;
extern Uint8 *_DSG_ROM, *_DSG_BGN, *_DSG_END;
extern Uint8 *_BSG_BGN, *_BSG_END;

void main(void);
void _INITSCT(void);
static void syStartSetResetCode(void);

const char *sygStartBuild = "\nsyStartKn Ver 2.08 Build:Nov 27 2004 09:55:50\n";
Uint32 *_STACK_BOTTOM = (Uint32 *)0x8C00F000;

#define SY_START_FILL   0x41474553      /* "SEGA" */

void _INIT(void)
{
    register Uint32 *p;

    for (p = (Uint32 *)0x8C00C000; p < _STACK_BOTTOM; p++) {
        *p = SY_START_FILL;
    }
    for (p = _BGAP_BGN; p < _BGAP_END; p++) {
        *p = SY_START_FILL;
    }
    syStartSetResetCode();
    _INITSCT();
    main();
    for (;;) {
    }
}

void _INITSCT(void)
{
    Uint32 *p;
    Uint8 *d;
    Uint8 *s;

    for (p = _B_BGN; p < _B_END; p++) {
        *p = 0;
    }
    for (d = _D_BGN, s = _D_ROM; d < _D_END; d++, s++) {
        *d = *s;
    }
    for (d = _BSG_BGN; d < _BSG_END; d++) {
        *d = 0;
    }
    for (d = _DSG_BGN, s = _DSG_ROM; d < _DSG_END; d++, s++) {
        *d = *s;
    }
}

/* the board's reset code at the start of the system area */
static void syStartSetResetCode(void)
{
    Uint32 code[8] = {
        0x00090009, 0x001B0009, 0x0009AFFD, 0x00000000,
        0x00090009, 0x0009002B, 0x00090009, 0x0009000B,
    };
    int i;
    Uint32 *p;

    i = 0;
    for (p = (Uint32 *)0x8C000000; p < (Uint32 *)0x8C000020; p++) {
        *p = code[i++];
    }
    if (*(Uint32 *)0x8C004000 == 0x000B003B) {
        *(Uint32 *)0x8C000010 = 0x002B003B;
        *(Uint32 *)0x8C000018 = 0x402B9401;
        *(Uint32 *)0x8C00001C = 0x0100E501;
    }
}

void syStartGlobalConstructorSegaLib(void)
{
    SY_START_FUNC *f;

    for (f = _PRESG_BGN; f < _PRESG_END; f++) {
        if ((Uint32)*f != 0 && (Uint32)*f != (Uint32)-1) {
            (*f)();
        }
    }
}

void syStartGlobalConstructor(void)
{
    SY_START_FUNC *f;

    syStartGlobalConstructorSegaLib();
    for (f = _PRE_BGN; f < _PRE_END; f++) {
        if ((Uint32)*f != 0 && (Uint32)*f != (Uint32)-1) {
            (*f)();
        }
    }
}

void syStartGlobalDestructorSegaLib(void)
{
    SY_START_FUNC *f;

    for (f = _POSTSG_BGN; f < _POSTSG_END; f++) {
        if ((Uint32)*f != 0 && (Uint32)*f != (Uint32)-1) {
            (*f)();
        }
    }
}

void syStartGlobalDestructor(void)
{
    SY_START_FUNC *f;

    syStartGlobalDestructorSegaLib();
    for (f = _POST_BGN; f < _POST_END; f++) {
        if ((Uint32)*f != 0 && (Uint32)*f != (Uint32)-1) {
            (*f)();
        }
    }
}
