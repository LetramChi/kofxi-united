/*
 * syChain - Shinobi's interrupt chains: handlers hung on a Holly interrupt event, kept in
 * priority order in a pool of 256 entries and called from the level 6/4 interrupt; adding the
 * first handler of an event (or one of priority 16) unmasks the event in Holly's IML registers
 * and points the exception vector at the chain, deleting the last one masks it again. The
 * Atomiswave build of the Dreamcast Shinobi module syChain_ (2.08 against R2.00J's 2.07).
 *
 * Matches KOF XI (0x8C0390A4, 1724 bytes), NGBC and NeoWave, with its constants and data. It is
 * built with -size (syChain.options), and written after the 1.50am version reconstructed in gibletto's
 * mvc2-naomi-dc (https://github.com/gibletto/mvc2-naomi-dc, src/lib/shinobi/syChain_.c, AGPL-3.0), which it follows (direct
 * indexing of sygChainIsrPool, the interrupt registers as words from ISTNRM, USER_VECT). 2.08's
 * only change from R2.00J's 2.07 is the bit mask of IML4 events in syChainDeleteHandler
 * (& 7 instead of & 15). The names are those of the Dreamcast module.
 */
#pragma section SG

typedef unsigned char  Uint8;
typedef signed char    Sint8;
typedef unsigned short Uint16;
typedef signed short   Sint16;
typedef unsigned long  Uint32;
typedef signed long    Sint32;

#include <machine.h>

typedef Sint16 SY_CHAIN_EVENT;
typedef Uint32 SYCHAIN;

typedef struct SYS_CHAIN_ISR {
    void (*func)(void *);
    struct SYS_CHAIN_ISR *next;
    void  *arg;
    Uint8  priority;
    Sint8  used;
    Sint16 event;
} SYS_CHAIN_ISR;

#define SYD_CHAIN_POOL   256
#define SYD_CHAIN_KEYS   0xD0

/* the system bus's interrupt registers, as words from the first */
#define INTBASE          ((Uint32 *)0xA05F6900)
#define HOLLY_ISTNRM     (*(INTBASE + 0))
#define HOLLY_ISTEXT     (*(INTBASE + 1))
#define HOLLY_ISTERR     (*(INTBASE + 2))
#define HOLLY_IML2NRM    (*(INTBASE + 4))
#define HOLLY_IML2EXT    (*(INTBASE + 5))
#define HOLLY_IML2ERR    (*(INTBASE + 6))
#define HOLLY_IML4NRM    (*(INTBASE + 8))
#define HOLLY_IML4EXT    (*(INTBASE + 9))
#define HOLLY_IML4ERR    (*(INTBASE + 10))
#define HOLLY_IML6NRM    (*(INTBASE + 12))
#define HOLLY_IML6EXT    (*(INTBASE + 13))
#define HOLLY_IML6ERR    (*(INTBASE + 14))

#define VBR_IRL6         0x224
#define VBR_IRL4         0x22C
#define VBR_IRL2         0x234
#define USER_VECT(ev)  (*(Uint32 *)((Uint32)get_vbr() + 0x200 + (((ev) - 0x200) >> 3)))
#define SET_VECTOR(off, isr)  (*(void (**)(void))((Uint32)get_vbr() + (off)) = (isr))

void syIntBrkRteRte(void);
Sint32 syChainMasterHandler(SY_CHAIN_EVENT event);
Sint32 syChainClx1Handler(Sint16 code);
void syChainDeleteHandler(SYCHAIN chain);

const Uint16 sygChainVer[2] = { 2, 8 };
const char *sygChainBuild = "\nsyChain Ver 2.08 Build:Oct 24 2000 19:43:44\n";

SYS_CHAIN_ISR  sygChainIsrPool[SYD_CHAIN_POOL];
SYS_CHAIN_ISR *sygChainKeyTbl[SYD_CHAIN_KEYS];

void syChainInit(void)
{
    Uint16 imask;
    Sint32 i;

    imask = get_imask();
    set_imask(15);
    for (i = 0; i < SYD_CHAIN_POOL; i++) {
        sygChainIsrPool[i].priority = 0;
        sygChainIsrPool[i].used = 0;
        sygChainIsrPool[i].event = 0;
    }
    for (i = 0; i < SYD_CHAIN_KEYS; i++) {
        sygChainKeyTbl[i] = 0;
    }
    set_imask(imask);
}

SYCHAIN syChainAddHandler(SY_CHAIN_EVENT event, void (*usrIsr)(void *), Uint32 priority, void *arg)
{
    SYS_CHAIN_ISR *ptr, *oldptr;
    SYCHAIN ret;
    Uint32 i;
    Uint16 imask;

    imask = get_imask();
    set_imask(15);
    switch (event) {
    case 0x900:
        event = 0x930;
        break;
    case 0x910:
        event = 0x940;
        break;
    case 0x920:
        event = 0x950;
        break;
    case 0x930:
        event = 0x900;
        break;
    case 0x940:
        event = 0x910;
        break;
    case 0x950:
        event = 0x920;
        break;
    }
    for (ptr = sygChainKeyTbl[event >> 4], oldptr = ptr;
         (ptr != 0) && (ptr->priority < priority);
         oldptr = ptr, ptr = ptr->next) {
    }
    for (i = 1; i < SYD_CHAIN_POOL; i++) {
        if (sygChainIsrPool[i].used == 0) {
            break;
        }
    }
    if (i < SYD_CHAIN_POOL) {
        if (((ptr == 0) && (oldptr == 0)) || (priority == 16)) {
            if (priority == 16) {
                switch (event >> 8) {
                case 9:
                    if (event >= 0x9C0) {
                        HOLLY_IML6NRM |= 1 << (((event >> 4) & 15) + 7);
                    } else {
                        HOLLY_IML6NRM |= 1 << ((event >> 4) & 15);
                    }
                    USER_VECT(0x320) = (Uint32)syChainClx1Handler;
                    break;
                case 12:
                    HOLLY_IML6ERR |= 1 << ((event >> 4) & 15);
                    USER_VECT(0x320) = (Uint32)syChainClx1Handler;
                    break;
                case 10:
                    HOLLY_IML4NRM |= 1 << (((event & 0x00FF) >> 5) + 12);
                    USER_VECT(0x360) = (Uint32)syChainClx1Handler;
                    break;
                case 11:
                    HOLLY_IML4EXT |= 1 << ((event & 0x00FF) >> 5);
                    USER_VECT(0x360) = (Uint32)syChainClx1Handler;
                    break;
                }
            }
            sygChainKeyTbl[event >> 4] = &sygChainIsrPool[i];
            sygChainIsrPool[i].next = ptr;
            sygChainIsrPool[i].func = usrIsr;
            sygChainIsrPool[i].arg = arg;
            sygChainIsrPool[i].priority = priority;
            sygChainIsrPool[i].used = 1;
            sygChainIsrPool[i].event = event;
        } else if (ptr == sygChainKeyTbl[event >> 4]) {
            sygChainIsrPool[i].next = ptr;
            sygChainKeyTbl[event >> 4] = &sygChainIsrPool[i];
            sygChainIsrPool[i].func = usrIsr;
            sygChainIsrPool[i].arg = arg;
            sygChainIsrPool[i].priority = priority;
            sygChainIsrPool[i].used = 1;
            sygChainIsrPool[i].event = event;
        } else {
            oldptr->next = &sygChainIsrPool[i];
            sygChainIsrPool[i].next = ptr;
            sygChainIsrPool[i].func = usrIsr;
            sygChainIsrPool[i].arg = arg;
            sygChainIsrPool[i].priority = priority;
            sygChainIsrPool[i].used = 1;
            sygChainIsrPool[i].event = event;
        }
        ret = i;
    } else {
        ret = 0;
    }
    set_imask(imask);
    return ret;
}

Sint32 syChainMasterHandler(SY_CHAIN_EVENT event)
{
    SYS_CHAIN_ISR *isr;

    for (isr = sygChainKeyTbl[event >> 4]; isr != 0; isr = isr->next) {
        isr->func(isr->arg);
    }
    return 0;
}

Sint32 syChainClx1Handler(Sint16 code)
{
    Uint32 stat;
    Uint32 i;

    switch (code >> 4) {
    case 0x32:
        set_imask(6);
        stat = HOLLY_ISTERR & HOLLY_IML6ERR;
        if (stat) {
            for (i = 0; i < 8; i++) {
                if (stat & (1 << i)) {
                    syChainMasterHandler(i * 16 + 0xC00);
                }
            }
        }
        stat = HOLLY_ISTNRM & HOLLY_IML6NRM;
        if (stat) {
            for (i = 0; i < 12; i++) {
                if (stat & (1 << i)) {
                    syChainMasterHandler(i * 16 + 0x900);
                }
            }
            for (i = 19; i < 22; i++) {
                if (stat & (1 << i)) {
                    syChainMasterHandler((i - 7) * 16 + 0x900);
                }
            }
        }
        break;
    case 0x36:
        set_imask(4);
        stat = (HOLLY_ISTNRM & HOLLY_IML4NRM) >> 12;
        if (stat) {
            for (i = 0; (1 << i) != 0x80; i++) {
                if (stat & (1 << i)) {
                    syChainMasterHandler(i * 32 + 0xA00);
                }
            }
        } else {
            stat = HOLLY_ISTEXT & HOLLY_IML4EXT;
            for (i = 0; (1 << i) != 0x10; i++) {
                if (stat & (1 << i)) {
                    syChainMasterHandler(i * 32 + 0xB00);
                }
            }
        }
        break;
    case 0x3A:
        break;
    }
    return 0;
}

void syChainDeleteHandler(SYCHAIN chainId)
{
    Uint32 i;
    Uint16 imask;
    Sint8 priority;
    Sint8 last;

    imask = get_imask();
    set_imask(15);
    for (i = 1; i < SYD_CHAIN_POOL; i++) {
        if ((sygChainIsrPool[i].next == &sygChainIsrPool[chainId]) &&
            (sygChainIsrPool[i].used == 1)) {
            break;
        }
    }
    if (i != SYD_CHAIN_POOL) {
        last = 0;
        sygChainIsrPool[i].next = sygChainIsrPool[chainId].next;
        priority = sygChainIsrPool[chainId].priority;
        sygChainIsrPool[chainId].used = 0;
    } else {
        i = sygChainIsrPool[chainId].event >> 4;
        sygChainKeyTbl[i] = sygChainIsrPool[chainId].next;
        priority = sygChainIsrPool[chainId].priority;
        sygChainIsrPool[chainId].used = 0;
        if (sygChainKeyTbl[i] == 0) {
            last = 1;
        }
    }
    if ((priority == 16) || (last == 1)) {
        SY_CHAIN_EVENT event;

        event = i << 4;
        switch (event >> 8) {
        case 9:
            if (event >= 0x9C0) {
                HOLLY_IML6NRM &= ~(1 << (((event >> 4) & 15) + 7));
            } else {
                HOLLY_IML6NRM &= ~(1 << ((event >> 4) & 15));
            }
            if ((HOLLY_IML6NRM == 0) && (HOLLY_IML6ERR == 0) && (HOLLY_IML6EXT == 0)) {
                USER_VECT(0x320) = (Uint32)&syIntBrkRteRte;
            }
            break;
        case 12:
            HOLLY_IML6ERR &= ~(1 << ((event >> 4) & 15));
            if ((HOLLY_IML6NRM == 0) && (HOLLY_IML6ERR == 0) && (HOLLY_IML6EXT == 0)) {
                USER_VECT(0x320) = (Uint32)&syIntBrkRteRte;
            }
            break;
        case 10:
            HOLLY_IML4NRM &= ~(1 << (((event >> 5) & 7) + 12));
            if ((HOLLY_IML4NRM == 0) && (HOLLY_IML4ERR == 0) && (HOLLY_IML4EXT == 0)) {
                USER_VECT(0x360) = (Uint32)&syIntBrkRteRte;
            }
            break;
        case 11:
            HOLLY_IML4EXT &= ~(1 << ((event >> 5) & 7));
            if ((HOLLY_IML4NRM == 0) && (HOLLY_IML4ERR == 0) && (HOLLY_IML4EXT == 0)) {
                USER_VECT(0x360) = (Uint32)&syIntBrkRteRte;
            }
            break;
        }
    }
    if (i == SYD_CHAIN_KEYS) {
        /* unknown handler: the debug build reports it here */
    }
    set_imask(imask);
}

void syChainFinish(void)
{
    Sint32 i;

    HOLLY_ISTNRM = 0xFFFFFFFF;
    HOLLY_ISTERR = 0xFFFFFFFF;
    HOLLY_IML6NRM = 0;
    HOLLY_IML6ERR = 0;
    HOLLY_IML6EXT = 0;
    HOLLY_IML4NRM = 0;
    HOLLY_IML4ERR = 0;
    HOLLY_IML4EXT = 0;
    HOLLY_IML2NRM = 0;
    HOLLY_IML2ERR = 0;
    HOLLY_IML2EXT = 0;
    for (i = 0; i < SYD_CHAIN_POOL; i++) {
        if (sygChainIsrPool[i].used == 1) {
            syChainDeleteHandler(i);
        }
    }
    SET_VECTOR(VBR_IRL6, syIntBrkRteRte);
    SET_VECTOR(VBR_IRL4, syIntBrkRteRte);
    SET_VECTOR(VBR_IRL2, syIntBrkRteRte);
    for (i = 0; i < SYD_CHAIN_POOL; i++) {
        sygChainIsrPool[i].priority = 0;
        sygChainIsrPool[i].used = 0;
        sygChainIsrPool[i].event = 0;
    }
    for (i = 0; i < SYD_CHAIN_KEYS; i++) {
        sygChainKeyTbl[i] = 0;
    }
}
