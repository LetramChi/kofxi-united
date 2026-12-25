/* The memory card at boot (0x2FD030-): its first functions. Working names; see config/symbol_addrs.txt. */

extern char *D_009EB7C0;
extern char *mc_buffer;
extern char *D_01CB0C48;
extern int func_0011E200(void);                  /* Sony's libmc: sceMcInit, by its use here */
extern void printf(const char *, ...);    /* printf */
extern char D_00403060[];                        /* "MC init faild\n" (a literal, once the data is cut) */
extern char D_01CB0C40;
extern char D_01CB0C38;

/* 0x2FD030 */
void func_002FD030(void) {
    char *p = D_009EB7C0;
    mc_buffer = p;
    D_01CB0C48 = p + 0x295B8;
}

/* 0x2FD060: starts libmc; if it fails, says so and stops there (a store to address 1) */
void mc_init(void) {
    if (func_0011E200() < 0) {
        printf(D_00403060);
        *(int *)1 = 1;
    }
    D_01CB0C40 = 0;
    D_01CB0C38 = 0;
}

/* ---- The save in memory: what is copied into the card's buffer, and whether it changed ---- */
extern void memcpy(void *dst, const void *src, int n);
extern int func_003015B0(const void *a, const void *b, int n);      /* 0 when the same (a memcmp of SNK's) */
extern char D_0115F080[];   /* the save as it goes to the card */
extern char D_009CB288[];   /* 1 byte */
extern char D_009BF240[];   /* 0xC000 bytes */
extern char D_009CB280[];   /* 7 bytes */
extern char D_009CB270[];   /* 11 bytes */
extern char D_009CB268[];   /* 4 bytes */
extern char key_setting_1p[]; /* the KEY SETTING of both players, 18 bytes */
extern char D_009E7EC0[];   /* a copy of the KEY SETTING */

/* 0x2FD0B0: the save's parts into the card buffer (the pointer is set inside the first call: written otherwise, the
 * compiler folds it into each address and the code differs) */
void func_002FD0B0(void) {
    char *p;
    memcpy(p = D_0115F080, D_009CB288, 1);
    memcpy(p + 0x1, D_009BF240, 0xC000);
    memcpy(p + 0xC001, D_009CB280, 7);
    memcpy(p + 0xC008, D_009CB270, 0xB);
    memcpy(p + 0xC013, D_009CB268, 4);
    memcpy(p + 0xC017, key_setting_1p, 0x12);
}

/* 0x2FD160: 1 if any part differs from the card buffer */
int func_002FD160(void) {
    char *p = D_0115F080;
    if (func_003015B0(p, D_009CB288, 1)) return 1;
    if (func_003015B0(D_009BF240, p + 0x1, 0xC000)) return 1;
    if (func_003015B0(D_009CB280, p + 0xC001, 7)) return 1;
    if (func_003015B0(D_009CB270, p + 0xC008, 0xB)) return 1;
    if (func_003015B0(D_009CB268, p + 0xC013, 4)) return 1;
    return func_003015B0(key_setting_1p, p + 0xC017, 0x12) != 0;
}

/* 0x2FD260: keeps a copy of the KEY SETTING */
void func_002FD260(void) {
    memcpy(D_009E7EC0, key_setting_1p, 0x12);
}

/* 0x2FD280: 1 if the KEY SETTING changed since the copy */
int func_002FD280(void) {
    int r = func_003015B0(D_009E7EC0, key_setting_1p, 0x12);
    if (r) r = 1;
    return r;
}
