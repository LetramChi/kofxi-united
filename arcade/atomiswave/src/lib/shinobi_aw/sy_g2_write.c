/*
 * sy_g2_write - syG2Write: copy to the G2 bus a byte, word or long at a time, with the G2 DMAs
 * held, waiting for the bus FIFO every 8 writes (and for the AICA's when the address is in its
 * range). The Atomiswave build of the Dreamcast Shinobi module sy_g2_write_ (Katana R11): the
 * AICA's address range is 0x00700000-0x01000000 on the board.
 *
 * Matches KOF XI (0x8C03A60C, 532 bytes). What places g2 and width in the ROM's stack slots is
 * the layout of the 2001 Shinobi source: a result local returned at the end, and the six width
 * pointers declared at the top of the function rather than in each case. That layout was found
 * in the matching Sonic Adventure 2 decompilation (https://github.com/reshaped/sonic-adventure-2,
 * sdk/shinobi/sy_g2_write.c); this file is written for the board and copies none of its text.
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

Sint32 syG2Write(void *mem, void *g2, Sint32 width, Sint32 count, Sint32 memmode, Sint32 g2mode)
{
    Sint32 result = 0;
    Sint32 imask;
    Sint32 memstep;
    Sint32 g2step;
    Sint32 i;
    Uint32 adr;
    Uint8 *d8;
    Uint8 *s8;
    Uint16 *d16;
    Uint16 *s16;
    Uint32 *d32;
    Uint32 *s32;

    if (sygG2WrkPtr->imask == 1) {
        imask = get_imask();
        set_imask(15);
    }
    switch (memmode) {
    case 0: memstep = 0; break;
    case 1: memstep = 1; break;
    case 2: memstep = -1; break;
    }
    switch (g2mode) {
    case 0: g2step = 0; break;
    case 1: g2step = 1; break;
    case 2: g2step = -1; break;
    }
    syG2DmaSuspendAll();
    syG2FifoWaitEmpty();
    switch (width) {
    case 1:
        d8 = g2;
        s8 = mem;
        for (i = 0; i < count; i++) {
            if ((i & 7) == 0) {
                adr = (Uint32)d8 & 0x1FFFFFFF;
                syG2FifoWaitEmpty();
                if (adr >= AICA_BGN && adr <= AICA_END) {
                    syG2AicaFifoWaitEmpty();
                }
            }
            *d8 = *s8;
            s8 += memstep;
            d8 += g2step;
        }
        break;
    case 2:
        d16 = g2;
        s16 = mem;
        for (i = 0; i < count; i++) {
            if ((i & 7) == 0) {
                adr = (Uint32)d16 & 0x1FFFFFFF;
                syG2FifoWaitEmpty();
                if (adr >= AICA_BGN && adr <= AICA_END) {
                    syG2AicaFifoWaitEmpty();
                }
            }
            *d16 = *s16;
            s16 += memstep;
            d16 += g2step;
        }
        break;
    case 4:
        d32 = g2;
        s32 = mem;
        for (i = 0; i < count; i++) {
            if ((i & 7) == 0) {
                adr = (Uint32)d32 & 0x1FFFFFFF;
                syG2FifoWaitEmpty();
                if (adr >= AICA_BGN && adr <= AICA_END) {
                    syG2AicaFifoWaitEmpty();
                }
            }
            *d32 = *s32;
            s32 += memstep;
            d32 += g2step;
        }
        break;
    }
    syG2DmaResumeAll();
    if (sygG2WrkPtr->imask == 1) {
        set_imask(imask);
    }
    return result;
}
