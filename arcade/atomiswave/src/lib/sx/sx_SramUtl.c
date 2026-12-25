/*
 * sx_SramUtl - the game's own records in the battery-backed RAM, kept in up to seven blocks.
 *
 * Matches KOF XI (0x8C0F3E4C, 3288 bytes). Every sx... name here is ours.
 *
 * A 96-byte header is kept twice, at 32 and at 128 from the start of the SRAM; the copy
 * with the newer count and a good checksum wins. A block declared with a positive size is
 * also kept twice, one copy after the other, and each save goes to the copy that is not the
 * current one; a negative size means a single copy. Saving a block writes the header to the
 * spare place, and sxSramUtlCommit makes that the current state.
 */
#include "sx_build.h"
typedef unsigned char  Uint8;
typedef unsigned short Uint16;
typedef signed long    Sint32;
typedef unsigned long  Uint32;

Sint32 sxSramReadAbs(Uint32 ofs, void *buf, Sint32 size);
Sint32 sxSramWriteAbs(Uint32 ofs, void *buf, Sint32 size);
Sint32 sxSramVerifyAbs(Uint32 ofs, void *buf, Sint32 size);
Sint32 sxSramRead(Uint32 ofs, void *buf, Sint32 size);
Sint32 sxSramWrite(Uint32 ofs, void *buf, Sint32 size);
Sint32 sxSramVerify(Uint32 ofs, void *buf, Sint32 size);
Sint32 sxSramGetAppSize(void);
Uint32 sxSramCrc(void *data, Sint32 size);

typedef struct {
    Uint32 id;              /* the game's own number */
    Uint8  magic;           /* 0xF8 */
    Uint8  used[7];         /* 0xF0 once a block has been saved */
    struct {
        Uint32 a;           /* checksum of the first copy */
        Uint32 b;           /* and of the second */
    } crc[7];
    Uint32 sum;             /* checksum of everything above */
    Uint8  count;
    struct {
        Uint8 a;
        Uint8 b;
    } turn[7];              /* which copy of each block is newer */
    Uint8  reserve[9];
} SX_SRAM_HEADER;

static const char *const sxSramUtlVer = "\nsx_SramUtl Ver " SXV_SRAMUTL "\n";

Sint32 sxSramUtlNextWhich = 0;
Sint32 sxSramUtlNextCopy[7] = { 0 };

SX_SRAM_HEADER sxSramUtlHeader;
/* sizes as given to sxSramUtlInit, and where each block starts in the game's part of the
 * SRAM. The two tables are one object: the code differs if they are declared apart. */
struct {
    Sint32 size[7];
    Sint32 offset[7];
} sxSramUtlArea;
Sint32 sxSramUtlWhich;
Sint32 sxSramUtlCopy[7];
Sint32 sxSramUtlWhichDone;

/* id: the game's number; size: seven block sizes, ended early by a 0.
 * Returns 1 if the SRAM was empty or another game's and has been set up, 0 if it held this
 * game's records, -3 if the blocks do not fit. */
Sint32 sxSramUtlInit(Uint32 id, Sint32 *size)
{
    Sint32 i;
    Sint32 more;
    Sint32 offset;
    Sint32 total;
    Uint32 sumA;
    Uint32 sumB;
    Sint32 fresh;
    SX_SRAM_HEADER headB;
    SX_SRAM_HEADER headA;
    Uint8 countA;
    Uint8 countB;
    Sint32 newerA;
    Sint32 goodA;
    Sint32 goodB;
    Uint8 which;

    more = 1;
    fresh = 0;
    countA = headA.count;
    countB = headB.count;
    newerA = 1;
    goodA = 0;
    goodB = 0;
    which = 2;
    offset = 0;
    total = sxSramGetAppSize();
    for (i = 0; i < 7; i++) {
        if (more && size[i]) {
            sxSramUtlArea.size[i] = size[i];
        } else {
            sxSramUtlArea.size[i] = 0;
            more = 0;
        }
        if (size[i] == 0) {
            sxSramUtlArea.offset[i] = 0;
        } else if (size[i] > 0) {
            sxSramUtlArea.offset[i] = offset;
            offset += size[i] * 2;
        } else {
            sxSramUtlArea.offset[i] = offset;
            offset -= size[i];
        }
        if (offset >= total) {
            return -3;
        }
    }
    do {
        sxSramReadAbs(32, &headA, 96);
    } while (sxSramVerifyAbs(32, &headA, 96));
    sumA = sxSramCrc(&headA, (Uint8 *)&headA.sum - (Uint8 *)&headA);
    do {
        sxSramReadAbs(128, &headB, 96);
    } while (sxSramVerifyAbs(128, &headB, 96));
    sumB = sxSramCrc(&headB, (Uint8 *)&headB.sum - (Uint8 *)&headB);
    countA = headA.count;
    countB = headB.count;
    if (countA > countB) {
    } else if (countA == 0 && countB == 0xFF) {
        newerA = 1;
    } else {
        newerA = 0;
    }
    if (sumA == headA.sum) {
        goodA = 1;
    }
    if (sumB == headB.sum) {
        goodB = 1;
    }
    if (newerA) {
        if (goodA) {
            which = 0;
        } else if (goodB) {
            which = 1;
        }
    } else {
        if (goodB) {
            which = 1;
        } else if (goodA) {
            which = 0;
        }
    }
    switch (which) {
    case 0:
        sxSramUtlHeader = headA;
        sxSramUtlWhich = 0;
        sxSramUtlWhichDone = sxSramUtlWhich;
        break;
    case 1:
        sxSramUtlHeader = headB;
        sxSramUtlWhich = 1;
        sxSramUtlWhichDone = sxSramUtlWhich;
        break;
    case 2:
        fresh = 1;
        sxSramUtlWhich = 0;
        sxSramUtlWhichDone = sxSramUtlWhich;
        break;
    }
    for (i = 0; i < 7; i++) {
        if (sxSramUtlHeader.turn[i].a > sxSramUtlHeader.turn[i].b) {
            if (sxSramUtlHeader.turn[i].a == 0xFF && sxSramUtlHeader.turn[i].b == 0) {
                sxSramUtlCopy[i] = 1;
                sxSramUtlNextCopy[i] = 1;
            } else {
                sxSramUtlCopy[i] = 0;
                sxSramUtlNextCopy[i] = 0;
            }
        } else {
            if (sxSramUtlHeader.turn[i].a == 0 && sxSramUtlHeader.turn[i].b == 0xFF) {
                sxSramUtlCopy[i] = 0;
                sxSramUtlNextCopy[i] = 0;
            } else {
                sxSramUtlCopy[i] = 1;
                sxSramUtlNextCopy[i] = 1;
            }
        }
    }
    if (sxSramUtlHeader.magic != 0xF8 || sxSramUtlHeader.id != id || fresh == 1) {
        for (i = 0; i < 7; i++) {
            sxSramUtlHeader.crc[i].a = 0;
            sxSramUtlHeader.crc[i].b = 0;
            sxSramUtlHeader.used[i] = 0;
            sxSramUtlHeader.turn[i].a = 0;
            sxSramUtlHeader.turn[i].b = 0;
            sxSramUtlCopy[i] = 0;
            sxSramUtlNextCopy[i] = 0;
        }
        sxSramUtlHeader.magic = 0xF8;
        sxSramUtlHeader.id = id;
        sxSramUtlHeader.count = 0;
        sxSramUtlWhich = 0;
        sxSramUtlWhichDone = sxSramUtlWhich;
        sxSramUtlHeader.sum = sxSramCrc(&sxSramUtlHeader, 68);
        do {
            sxSramWriteAbs(32, &sxSramUtlHeader, 96);
        } while (sxSramVerifyAbs(32, &sxSramUtlHeader, 96));
        sxSramUtlHeader.count++;
        sxSramUtlHeader.sum = sxSramCrc(&sxSramUtlHeader, 68);
        do {
            sxSramWriteAbs(128, &sxSramUtlHeader, 96);
        } while (sxSramVerifyAbs(128, &sxSramUtlHeader, 96));
        return 1;
    }
    return 0;
}

void sxSramUtlNop(void)
{
}

/* returns 0, or -4 bad block number, -5 never saved, -3 too long, -6 no good copy */
Sint32 sxSramUtlLoad(Sint32 no, void *buf, Sint32 size)
{
    Sint32 err;
    Sint32 len;
    Uint32 sum;

    if (no < 0 || no >= 7) {
        return -4;
    }
    if (sxSramUtlHeader.used[no] == 0) {
        return -5;
    }
    len = sxSramUtlArea.size[no];
    if (len == 0) {
        return -4;
    }
    if (len < 0) {
        len = -len;
    }
    if (size > len) {
        return -3;
    }
    if (sxSramUtlArea.size[no] > 0) {
        if (sxSramUtlCopy[no] == 0) {
            do {
                sxSramRead(sxSramUtlArea.offset[no], buf, size);
                err = sxSramVerify(sxSramUtlArea.offset[no], buf, size);
            } while (err);
            sum = sxSramCrc(buf, size);
            if (sxSramUtlHeader.crc[no].a == sum) {
                return 0;
            }
            do {
                sxSramRead(sxSramUtlArea.offset[no] + len, buf, size);
                err = sxSramVerify(sxSramUtlArea.offset[no] + len, buf, size);
            } while (err);
            sum = sxSramCrc(buf, size);
            if (sxSramUtlHeader.crc[no].b == sum) {
                sxSramUtlNextCopy[no] = 1;
                return 0;
            }
        } else {
            do {
                sxSramRead(sxSramUtlArea.offset[no] + len, buf, size);
                err = sxSramVerify(sxSramUtlArea.offset[no] + len, buf, size);
            } while (err);
            sum = sxSramCrc(buf, size);
            if (sxSramUtlHeader.crc[no].b == sum) {
                return 0;
            }
            do {
                sxSramRead(sxSramUtlArea.offset[no], buf, size);
                err = sxSramVerify(sxSramUtlArea.offset[no], buf, size);
            } while (err);
            sum = sxSramCrc(buf, size);
            if (sxSramUtlHeader.crc[no].a == sum) {
                sxSramUtlNextCopy[no] = 0;
                return 0;
            }
        }
    } else {
        do {
            sxSramRead(sxSramUtlArea.offset[no], buf, size);
            err = sxSramVerify(sxSramUtlArea.offset[no], buf, size);
        } while (err);
        sum = sxSramCrc(buf, size);
        if (sxSramUtlHeader.crc[no].a == sum) {
            return 0;
        }
    }
    return -6;
}

#define WRITE_HEADER() \
    if (sxSramUtlWhich == 0) { \
        do { \
            sxSramWriteAbs(128, &sxSramUtlHeader, 96); \
        } while (sxSramVerifyAbs(128, &sxSramUtlHeader, 96)); \
        sxSramUtlNextWhich = 1; \
    } else { \
        do { \
            sxSramWriteAbs(32, &sxSramUtlHeader, 96); \
        } while (sxSramVerifyAbs(32, &sxSramUtlHeader, 96)); \
        sxSramUtlNextWhich = 0; \
    }

/* returns 0, or -4 bad block number, -3 too long */
Sint32 sxSramUtlSave(Sint32 no, void *buf, Sint32 size)
{
    Sint32 err;
    Sint32 len;
    Uint32 sum;

    if (no < 0 || no >= 7) {
        return -4;
    }
    len = sxSramUtlArea.size[no];
    if (len == 0) {
        return -4;
    }
    if (len < 0) {
        len = -len;
    }
    if (size > len) {
        return -3;
    }
    if (sxSramUtlArea.size[no] > 0) {
        if (sxSramUtlCopy[no] == 0) {
            sxSramUtlHeader.turn[no].b = sxSramUtlHeader.turn[no].a + 1;
            do {
                sxSramWrite(sxSramUtlArea.offset[no] + len, buf, size);
                err = sxSramVerify(sxSramUtlArea.offset[no] + len, buf, size);
            } while (err);
            sxSramUtlNextCopy[no] = 1;
            sum = sxSramCrc(buf, size);
            sxSramUtlHeader.crc[no].b = sum;
            sxSramUtlHeader.used[no] = 0xF0;
            sxSramUtlHeader.sum = sxSramCrc(&sxSramUtlHeader, 68);
            WRITE_HEADER()
        } else {
            sxSramUtlHeader.turn[no].a = sxSramUtlHeader.turn[no].b + 1;
            do {
                sxSramWrite(sxSramUtlArea.offset[no], buf, size);
                err = sxSramVerify(sxSramUtlArea.offset[no], buf, size);
            } while (err);
            sxSramUtlNextCopy[no] = 0;
            sum = sxSramCrc(buf, size);
            sxSramUtlHeader.crc[no].a = sum;
            sxSramUtlHeader.used[no] = 0xF0;
            sxSramUtlHeader.sum = sxSramCrc(&sxSramUtlHeader, 68);
            WRITE_HEADER()
        }
    } else {
        do {
            sxSramWrite(sxSramUtlArea.offset[no], buf, size);
            err = sxSramVerify(sxSramUtlArea.offset[no], buf, size);
        } while (err);
        sum = sxSramCrc(buf, size);
        sxSramUtlHeader.crc[no].a = sum;
        sxSramUtlHeader.used[no] = 0xF0;
        sxSramUtlHeader.sum = sxSramCrc(&sxSramUtlHeader, 68);
        WRITE_HEADER()
    }
    return 0;
}

Sint32 sxSramUtlGetSize(Sint32 no)
{
    return sxSramUtlArea.size[no];
}

/* what the last saves wrote becomes the current state */
void sxSramUtlCommit(void)
{
    Uint8 i;

    sxSramUtlWhich = sxSramUtlNextWhich;
    if (sxSramUtlWhichDone != sxSramUtlWhich) {
        sxSramUtlHeader.count++;
        sxSramUtlWhichDone = sxSramUtlWhich;
    }
    for (i = 0; i < 7; i++) {
        sxSramUtlCopy[i] = sxSramUtlNextCopy[i];
    }
}
