/*
 * sbInitAw - sbInitSystemAw / sbExitSystemAw: the start-up and shut-down of the Shinobi system
 * as the board builds link it, in place of the sbInitSystem of the Dreamcast samples (sbinit.c).
 * Before the cartridge file system is started it calls sbInitRomBoard (sbRomBoard.c). Unlike the
 * Dreamcast version it does not call pdInitPeripheral.
 *
 * KOF XI 0x8C05A8FC-0x8C05AA3C (328 bytes with its literal pool), built with the folder options (-optimize=0); code
 * identical to the ROM. The stacks and the gdFs work areas it passes are declared extern here.
 * KOF NeoWave and NGBC link the same shut-down routine. The names are ours, but for the Shinobi
 * calls.
 */

typedef unsigned char  Uint8;
typedef unsigned short Uint16;
typedef unsigned long  Uint32;
typedef signed long    Sint32;

#include <machine.h>

#define SB_P1AREA       0x80000000
#define SB_WORK_END     0x8D000000
#define SB_HEAP_AREA    ((void *)((((Uint32)_BSS_END | SB_P1AREA) + 31) & 0xFFFFFFE0))
#define SB_HEAP_SIZE    (SB_WORK_END - (Uint32)SB_HEAP_AREA)

#define SB_MAX_OPEN     8
#define SB_MAX_DIRENT   0x800

extern Uint8 *_BSS_END;      /* strt1: the end of every work area (_BSS_END), where the heap starts */

Uint8 sbgGdFsWork[37880];
Uint8 sbgGdFsDirBuf[135464];
Uint8 sbgFbrStack[128];

void syVideoWaitVBlankSetBorderColor(Uint32 color);
void syHwInit(void *stackptr);
void syHwFinish(void);
void syMallocInit(void *heap, Uint32 size);
void syMallocFinish(void);
void *syFbrInitEx(void *, Sint32, void *, void *);
Sint32 syFbrExit(void);
void syCallbackInit(void);
void syCallbackFinish(void);
void pdExitPeripheral(void);
void syStartGlobalConstructor(void);
void syStartGlobalDestructor(void);
void gdFsInit2(Sint32 max_open, void *gdfs_work, Sint32 max_dirent, void *dirbuf);
void gdFsFinish(void);
void syFsInit(void);
void syFsFinish(void);

void sbInitRomBoard(void);
static void sbInitGlobalCtor(void);
static void sbExitGlobalDtor(void);

void sbInitSystemAw(void)
{
    set_imask(15);
    syVideoWaitVBlankSetBorderColor(0);
    syHwInit((sbgGdFsDirBuf + 135464));
    syMallocInit(SB_HEAP_AREA, SB_HEAP_SIZE);
    sbInitGlobalCtor();
    syFbrInitEx(sbgFbrStack, 16, (sbgGdFsDirBuf + 135464), 0);
    syCallbackInit();
    set_imask(0);
    sbInitRomBoard();
    gdFsInit2(SB_MAX_OPEN, (void *)(((Uint32)sbgGdFsWork + 31) & 0xFFFFFFE0), SB_MAX_DIRENT,
              (void *)(((Uint32)sbgGdFsDirBuf + 31) & 0xFFFFFFE0));
    syFsInit();
}

void sbExitSystemAw(void)
{
    syFsFinish();
    gdFsFinish();
    syCallbackFinish();
    pdExitPeripheral();
    syFbrExit();
    sbExitGlobalDtor();
    syMallocFinish();
    syHwFinish();
    set_imask(15);
}

static void sbInitGlobalCtor(void)
{
    syStartGlobalConstructor();
}

static void sbExitGlobalDtor(void)
{
    syStartGlobalDestructor();
}
