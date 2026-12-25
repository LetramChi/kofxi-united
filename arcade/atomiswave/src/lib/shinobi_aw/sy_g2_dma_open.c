/*
 * sy_g2_dma_open - syG2DmaOpen: take G2 DMA channel ch and hand back its request, cleared, with
 * the interrupts held. The Atomiswave build of the Dreamcast Shinobi module sy_g2_dma_open_
 * (Katana R11): the board's version clears the handle first, so a busy channel gives NULL.
 *
 * Matches KOF XI (0x8C058368, 280 bytes). The names are those of the Dreamcast module; the
 * request's fields are named here.
 */
#pragma section SG

typedef unsigned char  Uint8;
typedef unsigned long  Uint32;
typedef signed long    Sint32;

#include <machine.h>

#define SYD_G2_ERR_BUSY  0x00090101

/* a G2 DMA channel's request: 52 bytes */
typedef struct {
    Sint32 no;
    Uint32 g2addr;
    Uint32 sh4addr;
    Uint32 size;
    Uint32 dir;
    Uint32 mode;
    Uint32 unk_18;
    void (*func)(void *);
    void  *arg;
    Uint32 unk_24;
    Sint32 used;
    Uint32 unk_2c;
    Uint32 stat;
} SYS_G2_DMA;

typedef struct {
    Uint32     unk_00;
    SYS_G2_DMA dma[4];
    Sint32     imask;
} SYG_G2_WRK;

extern SYG_G2_WRK *sygG2WrkPtr;

Sint32 syG2DmaOpen(SYS_G2_DMA **hdl, Sint32 ch)
{
    SYS_G2_DMA *dma;
    Sint32 err = 0;
    Sint32 imask;

    imask = get_imask();
    set_imask(15);
    *hdl = 0;
    dma = &sygG2WrkPtr->dma[ch];
    if (dma->used == 1) {
        err = SYD_G2_ERR_BUSY;
    } else {
        sygG2WrkPtr->dma[dma->no].no = dma->no;
        sygG2WrkPtr->dma[dma->no].used = 0;
        sygG2WrkPtr->dma[dma->no].unk_2c = 0;
        sygG2WrkPtr->dma[dma->no].stat = 0;
        sygG2WrkPtr->dma[dma->no].g2addr = 0;
        sygG2WrkPtr->dma[dma->no].sh4addr = 0;
        sygG2WrkPtr->dma[dma->no].size = 0;
        sygG2WrkPtr->dma[dma->no].dir = 0;
        sygG2WrkPtr->dma[dma->no].mode = 0;
        sygG2WrkPtr->dma[dma->no].unk_18 = 3;
        sygG2WrkPtr->dma[dma->no].func = 0;
        sygG2WrkPtr->dma[dma->no].arg = 0;
        dma->used = 1;
        *hdl = dma;
    }
    set_imask(imask);
    return err;
}
