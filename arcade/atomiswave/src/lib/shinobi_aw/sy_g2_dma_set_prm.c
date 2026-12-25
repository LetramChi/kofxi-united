/*
 * sy_g2_dma_set_prm - syG2DmaSetPrm: fill in a G2 DMA channel's request (addresses, length,
 * direction, mode bits, end callback) with the interrupts held. The Atomiswave build of the
 * Dreamcast Shinobi module sy_g2_dma_set_prm_ (Katana R11): the two mode flags are bits 0 and 2
 * of the control word, where the Dreamcast library uses bits 1 and 0.
 *
 * Matches KOF XI (0x8C058598, 152 bytes). The names are those of the Dreamcast module; the
 * request's fields are named here.
 */
#pragma section SG

typedef unsigned long  Uint32;
typedef signed long    Sint32;

#include <machine.h>

typedef struct {
    Uint32 unk_00;
    Uint32 g2addr;
    Uint32 sh4addr;
    Uint32 size;            /* bit 31: start on the request */
    Uint32 dir;
    Uint32 mode;
    Uint32 unk_18;
    void (*func)(void *);
    void  *arg;
    Uint32 unk_24[3];
    Uint32 stat;
} SYS_G2_DMA;

Sint32 syG2DmaSetPrm(SYS_G2_DMA *dma, Uint32 g2addr, Uint32 sh4addr, Uint32 size, Uint32 dir,
                     Sint32 suspend, Sint32 trigger, void (*func)(void *), void *arg)
{
    Sint32 imask;

    imask = get_imask();
    set_imask(15);
    dma->g2addr = g2addr & 0x1FFFFFE0;
    dma->sh4addr = sh4addr & 0x1FFFFFE0;
    dma->size = (size & 0x01FFFFE0) | 0x80000000;
    dma->dir = dir & 1;
    if (suspend == 1) {
        dma->mode |= 1;
    } else {
        dma->mode &= ~1;
    }
    if (trigger == 1) {
        dma->mode |= 4;
    } else {
        dma->mode &= ~4;
    }
    dma->mode &= 7;
    dma->func = func;
    dma->arg = arg;
    dma->stat = 0;
    set_imask(imask);
    return 0;
}
