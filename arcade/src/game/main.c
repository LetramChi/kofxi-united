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
void board_setup(void);
void sxSysInit(void);
void sxIntSetVblankFunc(void (*func)(void));
void main_nothing(void);
void sxInputInit(unsigned char *p, long n);
void sxLongBookUpdate(void);
void syMngFinish(void);
void njExitPrint(void);
void sxSysExit(void);
void njExitTexture(void);
void syCallbackDeleteHandler(long id);

/* an array: SHC loads an element's address before the mask, a plain variable's after it */
extern unsigned long g_debug_bits[];
void pad_read_port3(long n);
unsigned short pad_read3(long n, long m);

extern long g_frame_count;
extern long g_frame_start;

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

void sound_driver_init(void);
void sound_system_start(void);
void texture_queue_clear(void);
void texture_reads_clear(void);
void message_windows_clear(void);
long game_init(void);
void texture_queue2_clear(void);
void texture_reads_forget(void);
void palette_uploads_clear(void);
long game_frame(void);
void texture_reads_do(void);
void texture_queues_run(void);
void palette_uploads_do(void);
void vblank_nothing(void);
void sound_system_stop(void);
void sound_driver_exit(void);

static void system_init(void);
static void system_exit(void);
void *ninja_init(void);
void ninja_exit(void *ok);

/* the file's variables, in the order they have in RAM (8C189020-8C189128) */
NJS_VERTEXBUFFER_INFO g_vertex_buffer;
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

    system_init();
    if ((ok = ninja_init()) != 0) {
        sound_driver_init();
        sound_system_start();
        g_8C189110 = 0;
        g_8C189114 = 1;
        texture_queue_clear();
        texture_reads_clear();
        message_windows_clear();
        if (game_init() == 0) {
            g_frame_start = syTmrGetCount();
            if (sxSysCheckButton() != 0) {
                while (g_8C189110 == 0 || g_8C189114 == 0) {
                    sxInputExec();
                    draw = 1;
                    if (draw) {
                        njStartDraw();
                        sxBackupSrvStart();
                        texture_queue2_clear();
                        texture_reads_forget();
                        palette_uploads_clear();
                        g_frame_count++;
                        if (game_frame() != 0) {
                            g_8C189110 = 1;
                        }
                        texture_reads_do();
                        texture_queues_run();
                        palette_uploads_do();
                        render = njRender();
                        sxSramUtlCommit();
                        njWaitVBlank();
                        g_frame_start = syTmrGetCount();
                    }
                }
            }
        }
        vblank_nothing();
        sound_system_stop();
        sound_driver_exit();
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
    ninja_exit(ok);
    system_exit();
}

static void system_init(void)
{
    sbInitSystemAw();
}

static void system_exit(void)
{
    sbExitSystemAw();
    sxSmMain(g_board_config.type, g_board_config.mode);
}

void *ninja_init(void)
{
    long unk[3];

    g_8C1890FC = 0;
    g_8C189100 = 0;
    g_8C189104 = 0;
    g_8C189108 = 0;
    g_8C18910C = 0;
    g_vertex_buffer.pVertexBuffer = 0;
    njInitDevice();
    switch (sxSysIsCableOk()) {
    case 1:
        g_board_config.mode = 49;
        njInitSystem(g_board_config.mode, 0, 1);
        break;
    case 0:
        njInitSystem(g_board_config.mode, 0, 1);
        break;
    default:
        break;
    }
    g_vertex_buffer.bNoWaitVsync = 0;
    g_vertex_buffer.nNumOfMaxPass = 1;
    g_vertex_buffer.sPassInfo[0].bPreSort = 0;
    g_vertex_buffer.sPassInfo[0].nSize[0] = -1;
    g_vertex_buffer.sPassInfo[0].nSize[1] = 512;
    g_vertex_buffer.sPassInfo[0].nSize[2] = 0x10000;
    g_vertex_buffer.sPassInfo[0].nSize[3] = 512;
    g_vertex_buffer.sPassInfo[0].nSize[4] = 512;
    g_vertex_buffer.nNumOfTextures = 2000;
    g_vertex_buffer.nNumOfSmallVQ = 0;
    g_vertex_buffer.nTextureMemorySize = 0x150000;
    g_vertex_buffer.nVertexBufferSize = njCalcVertexBufferSize(&g_vertex_buffer);
    g_vertex_buffer.pVertexBuffer = syMalloc(g_vertex_buffer.nVertexBufferSize);
    njInitVertexBufferEx(&g_vertex_buffer);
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
    board_setup();
    sxSysInit();
    sxIntSetVblankFunc(main_nothing);
    sxInputInit(g_board_config.type, g_board_config.mode);
    sxLongBookUpdate();
    return g_8C18910C;
}

void ninja_exit(void *ok)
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
    if (g_vertex_buffer.pVertexBuffer) {
        syFree(g_vertex_buffer.pVertexBuffer);
    }
}

void main_nothing(void)
{
}

long debug_board_buttons(void)
{
    long ret = 1;
    unsigned short btn;
    long unused;

    pad_read_port3(0);
    pad_read_port3(1);
    btn = pad_read3(0, 2);
    if (btn & 0x2000) {
        if (g_debug_bits[0] & 0x100) {
            g_debug_bits[0] &= ~0x100;
        } else {
            g_debug_bits[0] |= 0x100;
        }
    }
    if (g_debug_bits[0] & 0x100) {
        btn = pad_read3(1, 2);
        ret = 0;
        if (btn & 0x2000) {
            ret = 1;
        }
    }
    return ret;
}

/* the data */
long g_8C126CA4 = 0;
BOARD_CONFIG g_board_config = { { 1, 1, 1, 1 }, 56 };
long g_8C126CB0 = 0;
