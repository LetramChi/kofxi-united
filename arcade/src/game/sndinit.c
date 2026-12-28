/* sndinit.c - starting and stopping the sound library with the driver built into it. Nothing
 * in the game calls either: the ADX side (sound.c) starts it its own way
 * @base 8C0DB424 */

typedef void *SDMEMBLK;

void sdLibInit(void *a, long b, long c);
long sdDrvGetBuildinImage(void **drv, long *size, unsigned long *ver);
long sdMemBlkCreate(SDMEMBLK *h);
long sdMemBlkSetPrm(SDMEMBLK h, void *src, long size, void *func, void *arg);
long sdDrvInit(SDMEMBLK h);
long sdMemBlkDestroy(SDMEMBLK h);
long sdMemBlkDestroyAll(void);
long sdSndStopAll(void);
long sdSndClearFxPrg(void);
long sdMidiCloseAll(void);
long sdPstmCloseAll(void);
long sdShotCloseAll(void);
long sdSysFinish(void);
void *syMalloc(unsigned long size);
void syFree(void *p);
void *memcpy(void *d, const void *s, unsigned long n);

void sound_library_init(void)
{
    SDMEMBLK h = 0;
    void *buf;
    void *drv = 0;
    long size = 0;
    unsigned long ver;

    sdLibInit(0, 0, 0);
    sdDrvGetBuildinImage(&drv, &size, &ver);
    buf = syMalloc(size + 32);
    memcpy(buf, drv, size);
    sdMemBlkCreate(&h);
    sdMemBlkSetPrm(h, buf, size, (void *)-1, 0);
    sdDrvInit(h);
    sdMemBlkDestroy(h);
    syFree(buf);
}

void sound_library_exit(void)
{
    sdSndStopAll();
    sdSndClearFxPrg();
    sdMidiCloseAll();
    sdPstmCloseAll();
    sdShotCloseAll();
    sdMemBlkDestroyAll();
    sdSysFinish();
}
