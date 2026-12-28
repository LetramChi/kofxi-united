/* The save on the memory card, through Sony's libmc (0x2FE460-): writing and reading the save's folder and files.
 * Working names. Sony's functions are named after libmc's API, by their arguments here. */

extern int sceMcMkdir(int port, int slot, const char *name);
extern int sceMcChdir(int port, int slot, const char *newDir, char *curDir);
extern int sceMcOpen(int port, int slot, const char *name, int mode);
extern int sceMcWrite(int fd, const void *buf, int size);
extern int sceMcRead(int fd, void *buf, int size);
extern int sceMcClose(int fd);
extern int sceMcSync(int mode, int *cmd, int *result);
extern void *memset(void *dst, int c, int n);
extern int disc_file_read(const char *name, void *dst);   /* reads a file of the disc */

extern char *mc_buffer;
extern char *D_01CB0C48;          /* work buffer for the icon files */
extern char D_00403070[];         /* "/BISLPS-25660SYS" */
extern char D_00403090[];         /* "BISLPS-25660SYS" */
extern char D_004030A0[];         /* "MC\KOF.ICO" (on the disc) */
extern char D_004030B0[];         /* "kof.ico" */
extern char D_004030B8[];         /* "MC/ICON.SYS" (on the disc) */
extern char D_004030C8[];         /* "icon.sys" */
extern char D_004030D8[];         /* "/" */

#define SCE_CREAT 0x0200
#define SCE_WRONLY 0x0002

/* 0x2FE460: writes the save: its folder, the save file, then the icon (kof.ico) and icon.sys from the disc; 1 if all went
 * well (an existing folder, -4, is fine) */
int card_save_write(void) {
    int result;
    int fd;

    sceMcMkdir(0, 0, D_00403070);
    sceMcSync(0, 0, &result);
    if (result < 0 && result != -4) {
        return 0;
    }
    sceMcChdir(0, 0, D_00403070, 0);
    sceMcSync(0, 0, &result);
    if (result < 0) {
        return 0;
    }

    sceMcOpen(0, 0, D_00403090, SCE_CREAT | SCE_WRONLY);
    sceMcSync(0, 0, &result);
    fd = result;
    if (fd < 0) {
        return 0;
    }
    sceMcWrite(fd, mc_buffer, 0x295B8);
    sceMcSync(0, 0, &result);
    if (result < 0) {
        return 0;
    }
    sceMcClose(fd);
    sceMcSync(0, 0, &result);
    if (result < 0) {
        return 0;
    }

    memset(D_01CB0C48, 0, 0x10000);
    disc_file_read(D_004030A0, D_01CB0C48);
    sceMcOpen(0, 0, D_004030B0, SCE_CREAT | SCE_WRONLY);
    sceMcSync(0, 0, &result);
    fd = result;
    if (fd < 0) {
        return 0;
    }
    sceMcWrite(fd, D_01CB0C48, 0xC5F8);
    sceMcSync(0, 0, &result);
    if (result < 0) {
        return 0;
    }
    sceMcClose(fd);
    sceMcSync(0, 0, &result);
    if (result < 0) {
        return 0;
    }

    memset(D_01CB0C48, 0, 0x10000);
    disc_file_read(D_004030B8, D_01CB0C48);
    sceMcOpen(0, 0, D_004030C8, SCE_CREAT | SCE_WRONLY);
    sceMcSync(0, 0, &result);
    fd = result;
    if (fd < 0) {
        return 0;
    }
    sceMcWrite(fd, D_01CB0C48, 0x3C4);
    sceMcSync(0, 0, &result);
    if (result < 0) {
        return 0;
    }
    sceMcClose(fd);
    sceMcSync(0, 0, &result);
    if (result < 0) {
        return 0;
    }

    sceMcChdir(0, 0, D_004030D8, 0);
    sceMcSync(0, 0, &result);
    return result >= 0;
}

#define SCE_RDONLY 0x0001

extern int save_load(void);

/* 0x2FE770: reads the save back: icon.sys and kof.ico (only to see they are whole), then the save file into the card
 * buffer, which save_load takes apart; 0 on any error or short read */
int card_save_read(void) {
    int result;
    int fd;
    int bad = 0;

    sceMcChdir(0, 0, D_00403070, 0);
    sceMcSync(0, 0, &result);
    if (result < 0) {
        return 0;
    }

    sceMcOpen(0, 0, D_004030C8, SCE_RDONLY);
    sceMcSync(0, 0, &result);
    fd = result;
    if (fd < 0) {
        return 0;
    }
    sceMcRead(fd, D_01CB0C48, 0x3C4);
    sceMcSync(0, 0, &result);
    if (result < 0) {
        bad = 1;
    }
    if (result != 0x3C4) {
        bad = 1;
    }
    sceMcClose(fd);
    sceMcSync(0, 0, &result);
    if (result < 0) {
        return 0;
    }
    if (bad) {
        return 0;
    }

    sceMcOpen(0, 0, D_004030B0, SCE_RDONLY);
    sceMcSync(0, 0, &result);
    fd = result;
    if (fd < 0) {
        return 0;
    }
    sceMcRead(fd, D_01CB0C48, 0xC5F8);
    sceMcSync(0, 0, &result);
    if (result < 0) {
        bad = 1;
    }
    if (result != 0xC5F8) {
        bad = 1;
    }
    sceMcClose(fd);
    sceMcSync(0, 0, &result);
    if (result < 0) {
        return 0;
    }
    if (bad) {
        return 0;
    }

    sceMcOpen(0, 0, D_00403090, SCE_RDONLY);
    sceMcSync(0, 0, &result);
    fd = result;
    if (fd < 0) {
        return 0;
    }
    memset(mc_buffer, 0, 0x295B8);
    sceMcRead(fd, mc_buffer, 0x295B8);
    sceMcSync(0, 0, &result);
    if (result < 0) {
        bad = 1;
    }
    if (result != 0x295B8) {
        bad = 1;
    }
    sceMcClose(fd);
    sceMcSync(0, 0, &result);
    if (result < 0) {
        return 0;
    }
    if (bad) {
        return 0;
    }

    sceMcChdir(0, 0, D_004030D8, 0);
    sceMcSync(0, 0, &result);
    if (result < 0) {
        return 0;
    }
    return save_load();
}

typedef struct {
    unsigned char created[8];
    unsigned char modified[8];
    unsigned int size;          /* +0x10 FileSizeByte */
    unsigned short attr;
    unsigned short reserved1;
    unsigned int reserved2;
    unsigned int pda_app;
    unsigned char name[32];
} McDirEntry __attribute__((aligned(64)));   /* sceMcTblGetDir, 0x40 bytes, aligned on 64 as Sony declares it */

extern int sceMcGetDir(int port, int slot, const char *name, unsigned mode, int maxent, McDirEntry *table);
extern char D_004030E0[];         /* "/BISLPS-25660SYS/BISLPS-25660SYS" */
extern char D_00403110[];         /* "/BISLPS-25660SYS/icon.sys" */
extern char D_00403130[];         /* "/BISLPS-25660SYS/kof.ico" */

/* 0x2FEA80: the space the save needs on the card, in KB, beyond what its files already take: each file found takes its
 * size rounded up to 1 KB, the folder 1 or 2 more; -1 when all three files are there with their right sizes */
int card_save_space_needed(void) {
    McDirEntry entry;
    int result;
    int kb = 0;
    int found = 0;
    int right = 0;

    sceMcGetDir(0, 0, D_004030E0, 0, 1, &entry);
    sceMcSync(0, 0, &result);
    if (result > 0) {
        if (entry.size == 0x295B8) {
            right++;
        }
        found++;
        kb += (entry.size + 0x3FF) >> 10;
    }
    sceMcGetDir(0, 0, D_00403110, 0, 1, &entry);
    sceMcSync(0, 0, &result);
    if (result > 0) {
        if (entry.size == 0x3C4) {
            right++;
        }
        found++;
        kb += (entry.size + 0x3FF) >> 10;
    }
    sceMcGetDir(0, 0, D_00403130, 0, 1, &entry);
    sceMcSync(0, 0, &result);
    if (result > 0) {
        if (entry.size == 0xC5F8) {
            right++;
        }
        found++;
        kb += (entry.size + 0x3FF) >> 10;
    }
    if (found > 2) {
        kb += 2;
    } else if (found != 0) {
        kb += 1;
    }
    if (right == 3) {
        return -1;
    }
    return kb;
}
