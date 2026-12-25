/* main.c - el punto de entrada de KOF XI. @base 8C05AA44 */
#include "kofxi.h"

typedef struct {
    long a, b, c, d;
} MAIN_INIT;

/* Ninja (NjSystem.h) */
typedef struct {
    long bPreSort;
    long nSize[5];
} NJS_PASS_INFO;

typedef struct {
    void *pVertexBuffer;            /* 0x00 */
    unsigned long nVertexBufferSize; /* 0x04 */
    unsigned long nTextureMemorySize; /* 0x08 */
    long bNoWaitVsync;              /* 0x0C */
    long nNumOfMaxPass;             /* 0x10 */
    long nNumOfTextures;            /* 0x14 */
    long nNumOfSmallVQ;             /* 0x18 */
    NJS_PASS_INFO sPassInfo[8];     /* 0x1C */
} NJS_VERTEXBUFFER_INFO;

extern long g_8C126CA4;

void njInitDevice(void);
long sxSysIsCableOk(void);
void njInitSystem(long mode, long a, long b);
unsigned long njCalcVertexBufferSize(NJS_VERTEXBUFFER_INFO *vb);
void *syMalloc(long size);
void syFree(void *p);
void njInitVertexBufferEx(NJS_VERTEXBUFFER_INFO *vb);
long gdFsIsTrayOpen(void);
void njInitMatrix(void *buf, long n);
void njInit3D(void *buf, long n);
void nuInitTextureBuffer(void *buf, long n);
void njInitTextureEx(void *a, long n, void *b, long m);
void syMngInit(void);
void f_8C05B098(void);
void sxSysInit(void);
void sxIntSetVblankFunc(void (*func)(void));
void f_8C05AFF4(void);
void sxInputInit(unsigned char *p, long n);
void sxLongBookUpdate(void);
void syMngFinish(void);
void njExitPrint(void);
void sxSysExit(void);
void njExitTexture(void);
void syCallbackDeleteHandler(long id);

/* an array: SHC loads an element's address before the mask, a plain variable's after it */
extern unsigned long g_8C35AB38[];
void f_8C07C620(long n);
unsigned short f_8C07C7C2(long n, long m);

extern long g_8C27CB84;
extern long g_8C27CB94;

void sbInitSystemAw(void);
void sbExitSystemAw(void);
void sxSmMain(unsigned char *p, long n);

long sxSysCheckButton(void);
void sxInputExec(void);
void njStartDraw(void);
void sxBackupSrvStart(void);
long njRender(void);
void sxSramUtlCommit(void);
void njWaitVBlank(void);
long njGetRenderStatus(long id);

void f_8C09EC24(void);
void f_8C0A0118(void);
void f_8C091EA0(void);
void f_8C092A60(void);
void f_8C081530(void);
long f_8C05B18C(void);
void f_8C091F0C(void);
void f_8C092AB0(void);
void f_8C0CFDE6(void);
long f_8C05B40E(void);
void f_8C092B80(void);
void f_8C092A46(void);
void f_8C0CFF44(void);
void f_8C05B404(void);
void f_8C0A03F8(void);
void f_8C09ECD8(void);

static void f_8C05AC40(void);
static void f_8C05AC54(void);
void *f_8C05AC6E(void);
void f_8C05AF20(void *ok);

/* the file's variables, in the order they have in RAM (8C189020-8C189128) */
NJS_VERTEXBUFFER_INFO g_8C189020;
void *g_8C1890FC;
void *g_8C189100;
void *g_8C189104;
void *g_8C189108;
void *g_8C18910C;
long g_8C189110;
long g_8C189114;
unsigned char g_8C189118[16];           /* nothing refers to it */

void main(void)
{
    long render = 0;
    void *ok;
    long status;
    char unk_5C[8];
    short draw;
    char unk_10[74];
    MAIN_INIT init = { 0, 6, 12, 18 };

    f_8C05AC40();
    if ((ok = f_8C05AC6E()) != 0) {
        f_8C09EC24();
        f_8C0A0118();
        g_8C189110 = 0;
        g_8C189114 = 1;
        f_8C091EA0();
        f_8C092A60();
        f_8C081530();
        if (f_8C05B18C() == 0) {
            g_8C27CB94 = syTmrGetCount();
            if (sxSysCheckButton() != 0) {
                while (g_8C189110 == 0 || g_8C189114 == 0) {
                    sxInputExec();
                    draw = 1;
                    if (draw) {
                        njStartDraw();
                        sxBackupSrvStart();
                        f_8C091F0C();
                        f_8C092AB0();
                        f_8C0CFDE6();
                        g_8C27CB84++;
                        if (f_8C05B40E() != 0) {
                            g_8C189110 = 1;
                        }
                        f_8C092B80();
                        f_8C092A46();
                        f_8C0CFF44();
                        render = njRender();
                        sxSramUtlCommit();
                        njWaitVBlank();
                        g_8C27CB94 = syTmrGetCount();
                    }
                }
            }
        }
        f_8C05B404();
        f_8C0A03F8();
        f_8C09ECD8();
    }
    sxInputExec();
    njStartDraw();
    sxBackupSrvStart();
    render = njRender();
    sxSramUtlCommit();
    while (1) {
        if ((status = njGetRenderStatus(render)) == 105) {
            break;
        }
    }
    f_8C05AF20(ok);
    f_8C05AC54();
}

static void f_8C05AC40(void)
{
    sbInitSystemAw();
}

static void f_8C05AC54(void)
{
    sbExitSystemAw();
    sxSmMain(g_8C126CA8.type, g_8C126CA8.mode);
}

void *f_8C05AC6E(void)
{
    long unk[3];

    g_8C1890FC = 0;
    g_8C189100 = 0;
    g_8C189104 = 0;
    g_8C189108 = 0;
    g_8C18910C = 0;
    g_8C189020.pVertexBuffer = 0;
    njInitDevice();
    switch (sxSysIsCableOk()) {
    case 1:
        g_8C126CA8.mode = 49;
        njInitSystem(g_8C126CA8.mode, 0, 1);
        break;
    case 0:
        njInitSystem(g_8C126CA8.mode, 0, 1);
        break;
    default:
        break;
    }
    g_8C189020.bNoWaitVsync = 0;
    g_8C189020.nNumOfMaxPass = 1;
    g_8C189020.sPassInfo[0].bPreSort = 0;
    g_8C189020.sPassInfo[0].nSize[0] = -1;
    g_8C189020.sPassInfo[0].nSize[1] = 512;
    g_8C189020.sPassInfo[0].nSize[2] = 0x10000;
    g_8C189020.sPassInfo[0].nSize[3] = 512;
    g_8C189020.sPassInfo[0].nSize[4] = 512;
    g_8C189020.nNumOfTextures = 2000;
    g_8C189020.nNumOfSmallVQ = 0;
    g_8C189020.nTextureMemorySize = 0x150000;
    g_8C189020.nVertexBufferSize = njCalcVertexBufferSize(&g_8C189020);
    g_8C189020.pVertexBuffer = syMalloc(g_8C189020.nVertexBufferSize);
    njInitVertexBufferEx(&g_8C189020);
    if ((g_8C1890FC = syMalloc(2048)) == 0) {
        return 0;
    }
    if ((g_8C189100 = syMalloc(0x10000)) == 0) {
        return 0;
    }
    if ((g_8C189104 = syMalloc(0xBB80)) == 0) {
        return 0;
    }
    if ((g_8C189108 = syMalloc(0x13880)) == 0) {
        return 0;
    }
    if ((g_8C18910C = syMalloc(2048)) == 0) {
        return 0;
    }
    if (gdFsIsTrayOpen() != 0) {
        return 0;
    }
    njInitMatrix(g_8C1890FC, 32);
    njInit3D(g_8C189100, 1024);
    nuInitTextureBuffer(g_8C18910C, 2048);
    njInitTextureEx(g_8C189104, 2000, g_8C189108, 2000);
    syMngInit();
    f_8C05B098();
    sxSysInit();
    sxIntSetVblankFunc(f_8C05AFF4);
    sxInputInit(g_8C126CA8.type, g_8C126CA8.mode);
    sxLongBookUpdate();
    return g_8C18910C;
}

void f_8C05AF20(void *ok)
{
    if (ok) {
        syMngFinish();
        njExitPrint();
    }
    sxSysExit();
    njExitTexture();
    if (g_8C126CA4) {
        syCallbackDeleteHandler(g_8C126CA4);
    }
    if (g_8C18910C) {
        syFree(g_8C18910C);
    }
    if (g_8C189104) {
        syFree(g_8C189104);
    }
    if (g_8C189108) {
        syFree(g_8C189108);
    }
    if (g_8C189100) {
        syFree(g_8C189100);
    }
    if (g_8C1890FC) {
        syFree(g_8C1890FC);
    }
    if (g_8C189020.pVertexBuffer) {
        syFree(g_8C189020.pVertexBuffer);
    }
}

void f_8C05AFF4(void)
{
}

long f_8C05AFF8(void)
{
    long ret = 1;
    unsigned short btn;
    long unused;

    f_8C07C620(0);
    f_8C07C620(1);
    btn = f_8C07C7C2(0, 2);
    if (btn & 0x2000) {
        if (g_8C35AB38[0] & 0x100) {
            g_8C35AB38[0] &= ~0x100;
        } else {
            g_8C35AB38[0] |= 0x100;
        }
    }
    if (g_8C35AB38[0] & 0x100) {
        btn = f_8C07C7C2(1, 2);
        ret = 0;
        if (btn & 0x2000) {
            ret = 1;
        }
    }
    return ret;
}

/* the data */
long g_8C126CA4 = 0;
BOARD_CONFIG g_8C126CA8 = { { 1, 1, 1, 1 }, 56 };
long g_8C126CB0 = 0;
