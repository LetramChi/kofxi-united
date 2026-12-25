/*
 * symng - Shinobi's fiber manager (syMng): five fiber levels (timer, user high, main,
 * middleware, user idle), each running the sub-fiber functions registered for it, switched by
 * the vertical blank, the end of a YUV transfer, the end of a channel 2 DMA and a timer. The
 * Atomiswave build of the Dreamcast Shinobi module symng (1.04 against R2.00J's 1.03): the only
 * change is that syMngFinish deletes the fibers it created.
 *
 * Matches KOF XI (0x8C022BEC). The names are those of the Dreamcast module and sg_symng.h.
 */
#pragma section SG

typedef unsigned char  Uint8;
typedef unsigned long  Uint32;
typedef signed long    Sint32;
typedef float          Float;
typedef Sint32         Bool;

#include <machine.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

typedef struct SyFbrS_INFO_tag SYS_FBR_INFO;
typedef SYS_FBR_INFO *SYFBR;

typedef struct {
    Bool (*func)(void *obj);
    void *obj;
} SYS_CBFN;

typedef struct {
    void (*func)(void *obj, char *str);
    void *obj;
} SYS_CBFN_ERR;

typedef struct {
    void (*func)(void *obj);
    void *obj;
} SYS_CBFN_WAITV;

#define SYD_MNG_FLVL_TMR    0
#define SYD_MNG_FLVL_UHIGH  1
#define SYD_MNG_FLVL_MAIN   2
#define SYD_MNG_FLVL_MW     3
#define SYD_MNG_FLVL_UIDL   4
#define SYD_MNG_FLVL_NUM    5

#define SYD_MNG_SFBR_MAX    16
#define SYD_MNG_STACK_SIZE  0x2000

SYFBR syFbrCreateFiber(void *stack, Uint32 size, void (*func)(void *), void *arg);
Sint32 syFbrDeleteFiber(SYFBR fbr);
SYFBR syFbrGetCurrentFiber(void);
void syFbrSwitchToFiber(SYFBR fbr);
void syFbrDelayedSwitchToFiber(SYFBR fbr);
SYFBR syFbrGetMainFiber(void);
Uint32 syTmrGetCount(void);
Uint32 syTmrGenMicroToCount(Uint32 micro, Sint32 clock);
void syTmrInt1Set(Uint32 count, void (*func)(void *), void *arg);
void syTmrInt1Cancel(void);
Uint32 syChainAddHandler(short event, void (*func)(void *), Uint32 priority, void *arg);
void syChainDeleteHandler(Uint32 chain);
void kmSetWaitVblankCallback(void (*func)(void *), void *arg);

void syMngError(char *fmt, ...);
Sint32 syMngGetCurFlvl(void);
Sint32 syMngSwitch(Sint32 flvl);
Sint32 syMngDelayedSwitch(Sint32 flvl);
void syMngSleep(void);
void syMngWaitVsync(void);
void syMngTimer(void *arg);

static SYS_CBFN_ERR syl_mng_cbfn_err;
SYFBR  syg_mng_fbr[SYD_MNG_FLVL_NUM];
Uint8  syg_mng_fstack[4][SYD_MNG_STACK_SIZE];
SYFBR  syg_mng_retfbr[SYD_MNG_FLVL_NUM];
Uint32 syg_mng_exec_cnt[SYD_MNG_FLVL_NUM];
Sint32 syg_mng_sfbr_exec_flag[SYD_MNG_FLVL_NUM];
Sint32 syg_mng_sfbr_clnup_flag[SYD_MNG_FLVL_NUM];
static SYS_CBFN syl_mng_sfbr[SYD_MNG_FLVL_NUM][SYD_MNG_SFBR_MAX];
static char syl_mng_emsg[256];

const char *syg_mng_build = "\nsyMng Ver.1.04 Build:Oct 17 2000 14:22:27\n";
Uint32 syg_mng_chain_vbi = 0;
Uint32 syg_mng_chain_yuv = 0;
Uint32 syg_mng_chain_dmach2 = 0;
Sint32 syg_mng_init_level = 0;
Sint32 syg_mng_kmwaitcb_flag = 1;
SYS_CBFN_WAITV syg_mng_cbfn_waitv = { 0, 0 };
Float  syg_mng_tmr_dur = 0.0f;
Uint32 syg_mng_tmr_cnt = 0;
Sint32 syg_mng_ch2dma_mw_flag = 0;
Sint32 syg_mng_eotyuv_mw_flag = 0;
Sint32 syg_mng_top_flvl = SYD_MNG_FLVL_MAIN;
Sint32 syg_mng_cur_flvl = SYD_MNG_FLVL_MAIN;

void sylMngLockCs(Uint32 *imask)
{
    *imask = get_imask();
    set_imask(15);
}

void sylMngUnlockCs(Uint32 *imask)
{
    set_imask(*imask);
}

void syMngSetCh2DmaMwFlag(Sint32 sw)
{
    syg_mng_ch2dma_mw_flag = sw;
}

void syMngSetEotYuvMwFlag(Sint32 sw)
{
    syg_mng_eotyuv_mw_flag = sw;
}

SYFBR syMngGetFbr(Sint32 flvl)
{
    return syg_mng_fbr[flvl];
}

void syMngEntryErrFn(void (*errfn)(void *obj, char *emsg), void *obj)
{
    Uint32 imask;
    SYS_CBFN_ERR *cbfn;

    sylMngLockCs(&imask);
    cbfn = &syl_mng_cbfn_err;
    cbfn->func = errfn;
    cbfn->obj = obj;
    sylMngUnlockCs(&imask);
}

void syMngError(char *fmt, ...)
{
    SYS_CBFN_ERR *cbfn;
    va_list ap;

    memset(syl_mng_emsg, 0, sizeof(syl_mng_emsg));
    va_start(ap, fmt);
    vsprintf(syl_mng_emsg, fmt, ap);
    cbfn = &syl_mng_cbfn_err;
    if (cbfn->func != 0) {
        cbfn->func(cbfn->obj, syl_mng_emsg);
    }
}

void syMngEntryWaitVsyncCallback(void (*func)(void *obj), void *obj)
{
    syg_mng_cbfn_waitv.func = func;
    syg_mng_cbfn_waitv.obj = obj;
}

void syMngEntrySfbrFunc(Sint32 flvl, Bool (*func)(void *obj), void *obj)
{
    Uint32 imask;
    SYS_CBFN *cbfn;
    Sint32 i;

    sylMngLockCs(&imask);
    for (i = 0; i < SYD_MNG_SFBR_MAX; i++) {
        cbfn = &syl_mng_sfbr[flvl][i];
        if (cbfn->func != 0) {
            continue;
        }
        cbfn->func = func;
        cbfn->obj = obj;
        break;
    }
    if (i == SYD_MNG_SFBR_MAX) {
        syMngError("syMng:too many libarary");
    }
    sylMngUnlockCs(&imask);
}

void syMngDeleteSfbrFunc(Sint32 flvl, Bool (*func)(void *obj))
{
    Uint32 imask;
    SYS_CBFN *cbfn;
    Sint32 i;

    sylMngLockCs(&imask);
    for (i = 0; i < SYD_MNG_SFBR_MAX; i++) {
        cbfn = &syl_mng_sfbr[flvl][i];
        if (cbfn->func != func) {
            continue;
        }
        cbfn->func = 0;
        cbfn->obj = 0;
    }
    sylMngUnlockCs(&imask);
}

Bool syMngExecSfbrFunc(Sint32 flvl)
{
    SYS_CBFN *cbfn;
    Sint32 i;
    Bool ret;

    ret = 0;
    for (i = 0; i < SYD_MNG_SFBR_MAX; i++) {
        cbfn = &syl_mng_sfbr[flvl][i];
        if (cbfn->func == 0) {
            continue;
        }
        ret |= cbfn->func(cbfn->obj);
    }
    return ret;
}

Bool syMngExecSfbrFuncMw(void)
{
    SYS_CBFN *cbfn;
    Sint32 i;
    Bool ret;

    ret = 0;
    for (i = 0; i < SYD_MNG_SFBR_MAX; i++) {
        cbfn = &syl_mng_sfbr[SYD_MNG_FLVL_MW][i];
        if (cbfn->func == 0) {
            continue;
        }
        ret |= cbfn->func(cbfn->obj);
    }
    return ret;
}

Bool syMngExecSfbrFuncUidl(void)
{
    SYS_CBFN *cbfn;
    Sint32 i;
    Bool ret;

    ret = 0;
    for (i = 0; i < SYD_MNG_SFBR_MAX; i++) {
        cbfn = &syl_mng_sfbr[SYD_MNG_FLVL_UIDL][i];
        if (cbfn->func == 0) {
            continue;
        }
        ret |= cbfn->func(cbfn->obj);
    }
    return ret;
}

void syMngCleanUpSfbrFunc(Sint32 flvl)
{
    syg_mng_retfbr[flvl] = syFbrGetCurrentFiber();
    syg_mng_sfbr_clnup_flag[flvl] = 1;
    while (syg_mng_sfbr_exec_flag[flvl] == 1) {
        syFbrSwitchToFiber(syg_mng_fbr[flvl]);
    }
    syg_mng_sfbr_clnup_flag[flvl] = 0;
}

void syMngConfigUsingKmWaitVsyncCb(Sint32 flag)
{
    syg_mng_kmwaitcb_flag = flag;
}

void syMngSetTmrDur(Float time)
{
    syg_mng_tmr_dur = time;
    syg_mng_tmr_cnt = syTmrGenMicroToCount((Uint32)(time * 1000.0f), 2);
}

void syMngSetSfbrTopLvl(Sint32 flvl)
{
    syg_mng_top_flvl = flvl;
}

Sint32 syMngGetCurFlvl(void)
{
    return syg_mng_cur_flvl;
}

Sint32 syMngSwitch(Sint32 flvl)
{
    if (flvl == SYD_MNG_FLVL_TMR && syg_mng_tmr_cnt > 0) {
        syTmrInt1Set(syg_mng_tmr_cnt, syMngTimer, 0);
    }
    syg_mng_cur_flvl = flvl;
    syg_mng_exec_cnt[flvl] = syTmrGetCount();
    syFbrSwitchToFiber(syg_mng_fbr[flvl]);
}

Sint32 syMngDelayedSwitch(Sint32 flvl)
{
    if (flvl == SYD_MNG_FLVL_TMR && syg_mng_tmr_cnt > 0) {
        syTmrInt1Set(syg_mng_tmr_cnt, syMngTimer, 0);
    }
    syg_mng_cur_flvl = flvl;
    syg_mng_exec_cnt[flvl] = syTmrGetCount();
    syFbrDelayedSwitchToFiber(syg_mng_fbr[flvl]);
}

void syMngSleep(void)
{
    Uint32 imask;
    Sint32 flvl;

    sylMngLockCs(&imask);
    flvl = syMngGetCurFlvl();
    if (flvl < SYD_MNG_FLVL_UIDL) {
        flvl++;
    }
    sylMngUnlockCs(&imask);
    syMngSwitch(flvl);
}

void syMngWaitVsync(void)
{
    if (syg_mng_cbfn_waitv.func != 0) {
        syg_mng_cbfn_waitv.func(syg_mng_cbfn_waitv.obj);
    }
    syMngSleep();
}

void syMngEotYuv(void *arg)
{
    Sint32 dummy;

    if (syg_mng_eotyuv_mw_flag == 1 && syg_mng_cur_flvl >= SYD_MNG_FLVL_MW) {
        syMngDelayedSwitch(SYD_MNG_FLVL_MAIN);
    }
}

void syMngEndOfCh2Dma(void *arg)
{
    Sint32 dummy;

    if (syg_mng_ch2dma_mw_flag == 1 && syg_mng_cur_flvl >= SYD_MNG_FLVL_MW) {
        syMngDelayedSwitch(SYD_MNG_FLVL_MAIN);
    }
}

void syMngVsync(void *arg)
{
    syMngDelayedSwitch(syg_mng_top_flvl);
}

void syMngTimer(void *arg)
{
    Uint32 imask;
    Sint32 flvl;

    syTmrInt1Cancel();
    sylMngLockCs(&imask);
    flvl = syMngGetCurFlvl();
    if (flvl < SYD_MNG_FLVL_UIDL) {
        flvl++;
    }
    sylMngUnlockCs(&imask);
    syMngDelayedSwitch(flvl);
}

void syMngSubFbrProc(void *arg)
{
    Sint32 flvl;
    Bool ret;

    flvl = (Sint32)arg;
    for (;;) {
        syg_mng_sfbr_exec_flag[flvl] = 1;
        if (flvl == SYD_MNG_FLVL_MW) {
            ret = syMngExecSfbrFuncMw();
        } else if (flvl == SYD_MNG_FLVL_UIDL) {
            ret = syMngExecSfbrFuncUidl();
        } else {
            ret = syMngExecSfbrFunc(flvl);
        }
        syg_mng_sfbr_exec_flag[flvl] = 0;
        if (syg_mng_sfbr_clnup_flag[flvl] == 1) {
            syFbrSwitchToFiber(syg_mng_retfbr[flvl]);
        } else if (ret == 0) {
            syMngSleep();
        }
        if (syg_mng_sfbr_clnup_flag[flvl] == 1) {
            syFbrSwitchToFiber(syg_mng_retfbr[flvl]);
        }
    }
}

void syMngSetWaiyVsync(void)
{
    kmSetWaitVblankCallback((void (*)(void *))syMngWaitVsync, 0);
}

void syMngInit(void)
{
    Sint32 i;

    if (syg_mng_init_level == 0) {
        memset(syg_mng_sfbr_exec_flag, 0, sizeof(syg_mng_sfbr_exec_flag));
        memset(syg_mng_sfbr_clnup_flag, 0, sizeof(syg_mng_sfbr_clnup_flag));
        memset(&syl_mng_cbfn_err, 0, sizeof(syl_mng_cbfn_err));
        memset(syg_mng_fstack, 0x7A, sizeof(syg_mng_fstack));
        for (i = 0; i < SYD_MNG_FLVL_MAIN; i++) {
            syg_mng_fbr[i] = syFbrCreateFiber(syg_mng_fstack[i], SYD_MNG_STACK_SIZE, syMngSubFbrProc, (void *)i);
        }
        syg_mng_fbr[SYD_MNG_FLVL_MAIN] = syFbrGetMainFiber();
        for (i++; i <= SYD_MNG_FLVL_UIDL; i++) {
            syg_mng_fbr[i] = syFbrCreateFiber(syg_mng_fstack[i - 1], SYD_MNG_STACK_SIZE, syMngSubFbrProc, (void *)i);
        }
        if (syg_mng_kmwaitcb_flag) {
            kmSetWaitVblankCallback((void (*)(void *))syMngWaitVsync, 0);
        }
        syg_mng_chain_vbi = syChainAddHandler(0x900, syMngVsync, 0x70, 0);
        syg_mng_chain_yuv = syChainAddHandler(0x960, syMngEotYuv, 0xFF, 0);
        syg_mng_chain_dmach2 = syChainAddHandler(0x9C0, syMngEndOfCh2Dma, 0xFF, 0);
    }
    syg_mng_init_level++;
}

void syMngFinish(void)
{
    Sint32 i;

    if (--syg_mng_init_level == 0) {
        if (syg_mng_chain_vbi) {
            syChainDeleteHandler(syg_mng_chain_vbi);
            syg_mng_chain_vbi = 0;
        }
        if (syg_mng_chain_yuv) {
            syChainDeleteHandler(syg_mng_chain_yuv);
            syg_mng_chain_yuv = 0;
        }
        if (syg_mng_chain_dmach2) {
            syChainDeleteHandler(syg_mng_chain_dmach2);
            syg_mng_chain_dmach2 = 0;
        }
        if (syg_mng_kmwaitcb_flag) {
            kmSetWaitVblankCallback(0, 0);
        }
        for (i = 0; i < SYD_MNG_FLVL_MAIN; i++) {
            syFbrDeleteFiber(syg_mng_fbr[i]);
        }
        for (i++; i <= SYD_MNG_FLVL_UIDL; i++) {
            syFbrDeleteFiber(syg_mng_fbr[i]);
        }
    }
}
