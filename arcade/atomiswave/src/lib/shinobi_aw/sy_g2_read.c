/*
 * sy_g2_read - syG2Read: copy from the G2 bus (AICA, modem, expansion) a byte, word or long at
 * a time, with the G2 DMAs held and the bus FIFO empty. The Atomiswave build of the Dreamcast
 * Shinobi module sy_g2_read_ (Katana R11): the AICA's address range is 0x00700000-0x01000000 on
 * the board, where the Dreamcast library tests 0x07000000-0x08800000.
 *
 * Matches KOF XI (0x8C03A4A0, 364 bytes). The names are those of the Dreamcast module.
 */
#pragma section SG

typedef unsigned char  Uint8;
typedef unsigned short Uint16;
typedef unsigned long  Uint32;
typedef signed long    Sint32;

#include <machine.h>

typedef struct {
    Uint8  unk_00[0xD4];
    Sint32 imask;               /* 1: hold the interrupts during the copy */
} SYG_G2_WRK;

extern SYG_G2_WRK *sygG2WrkPtr;
void syG2DmaSuspendAll(void);
void syG2DmaResumeAll(void);
void syG2FifoWaitEmpty(void);
void syG2AicaFifoWaitEmpty(void);

#define AICA_BGN    0x00700000
#define AICA_END    0x01000000

Sint32 syG2Read(void *g2, void *mem, Sint32 width, Sint32 count, Sint32 g2mode, Sint32 memmode)
{
    Sint32 imask;
    Sint32 g2step;
    Sint32 memstep;
    Sint32 i;

    if (sygG2WrkPtr->imask == 1) {
        imask = get_imask();
        set_imask(15);
    }
    switch (g2mode) {
    case 0:
        g2step = 0;
        break;
    case 1:
        g2step = 1;
        break;
    case 2:
        g2step = -1;
        break;
    }
    switch (memmode) {
    case 0:
        memstep = 0;
        break;
    case 1:
        memstep = 1;
        break;
    case 2:
        memstep = -1;
        break;
    }
    syG2DmaSuspendAll();
    syG2FifoWaitEmpty();
    if (((Uint32)g2 & 0x1FFFFFFF) >= AICA_BGN && ((Uint32)g2 & 0x1FFFFFFF) <= AICA_END) {
        syG2AicaFifoWaitEmpty();
    }
    switch (width) {
    case 1:
        {
            Uint8 *d = mem;
            Uint8 *s = g2;

            for (i = 0; i < count; i++) {
                *d = *s;
                s += g2step;
                d += memstep;
            }
        }
        break;
    case 2:
        {
            Uint16 *d = mem;
            Uint16 *s = g2;

            for (i = 0; i < count; i++) {
                *d = *s;
                s += g2step;
                d += memstep;
            }
        }
        break;
    case 4:
        {
            Uint32 *d = mem;
            Uint32 *s = g2;

            for (i = 0; i < count; i++) {
                *d = *s;
                s += g2step;
                d += memstep;
            }
        }
        break;
    }
    syG2DmaResumeAll();
    if (sygG2WrkPtr->imask == 1) {
        set_imask(imask);
    }
    return 0;
}
