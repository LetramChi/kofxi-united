/* The save's checksums (0x2FD2C0-0x2FD4A0): 4 bytes at its start, each the byte sum (mod 256) of a quarter of the rest
 * (4 x 0xA56D bytes; ATG documented the format). */

/* 0x2FD2C0: writes them */
void save_checksums_write(unsigned char *save) {
    int i;
    int j;
    unsigned char *p;
    unsigned char *q;
    unsigned char sum;

    p = save + 4;
    q = save;
    for (i = 0; i < 4; i++) {
        sum = 0;
        for (j = 0; j < 0xA56D; j++) {
            sum += *p++;
        }
        *q++ = sum;
    }
}

/* 0x2FD3A0: 1 if they are right */
int save_checksums_ok(unsigned char *save) {
    int i;
    int j;
    unsigned char *p;
    unsigned char *q;
    unsigned char sum;

    p = save + 4;
    q = save;
    for (i = 0; i < 4; i++) {
        sum = 0;
        for (j = 0; j < 0xA56D; j++) {
            sum += *p++;
        }
        if (*q++ != sum) {
            return 0;
        }
    }
    return 1;
}
