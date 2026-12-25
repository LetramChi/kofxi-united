/* sx_BackupSrv Ver 0.90, build of Mar 04 2004 17:16:16 (Atomiswave board library).
 *
 * Starts the five background services of the backup system, each only once: a handle of -1
 * means "not started yet". The start is done between a lock that is retried until it is
 * granted and its release.
 *
 * Every name here is ours. In KOF XI: sxSysLock 0x8C03F000, sxSysUnlock 0x8C03F04C, the five
 * start routines 0x8C1028C0, 0x8C10253C, 0x8C102FE4, 0x8C1012DC and 0x8C100DE4, and the
 * handles 0x8C38DC10, 0x8C38DC0C, 0x8C38DC08, 0x8C38DB00 and 0x8C38DB04. */
#include "sx_build.h"
typedef signed long Sint32;

Sint32 sxSysLock(void);
void sxSysUnlock(void);

/* the three savers of sx_SystemBackup take (offset, copy); this file passes only the offset */
Sint32 sxBackupSaveTime(Sint32 size);
Sint32 sxBackupSaveBook(Sint32 size);
Sint32 sxBackupSaveCredit(Sint32 size);
void sxBookCheck(void);
void sxBookAddTime(void);

extern Sint32 sxBackupResultTime;
extern Sint32 sxBackupResultBook;
extern Sint32 sxBackupResultCredit;
extern Sint32 sxBookWriteResult;
extern Sint32 sxBookWriteError;

static const char *const sxBackupSrvVer = "\nsx_BackupSrv Ver " SXV_BACKUPSRV "\n";

void sxBackupSrvStart(void)
{
    if (sxBackupResultTime == -1) {
        while (1) {
            if (sxSysLock() == 1) {
                break;
            }
        }
        sxBackupResultTime = sxBackupSaveTime(0xE0);
        sxSysUnlock();
    }
    if (sxBackupResultBook == -1) {
        while (1) {
            if (sxSysLock() == 1) {
                break;
            }
        }
        sxBackupResultBook = sxBackupSaveBook(0x2C0);
        sxSysUnlock();
    }
    if (sxBackupResultCredit == -1) {
        while (1) {
            if (sxSysLock() == 1) {
                break;
            }
        }
        sxBackupResultCredit = sxBackupSaveCredit(0x1C0);
        sxSysUnlock();
    }
    if (sxBookWriteResult == -1) {
        while (1) {
            if (sxSysLock() == 1) {
                break;
            }
        }
        sxBookCheck();
        sxSysUnlock();
    }
    if (sxBookWriteError == -1) {
        while (1) {
            if (sxSysLock() == 1) {
                break;
            }
        }
        sxBookAddTime();
        sxSysUnlock();
    }
}
