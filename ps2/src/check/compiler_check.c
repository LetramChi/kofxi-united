/* Three of SNK's functions written in C, used to find the compiler build and options (tools/fmatch.py, make compiler-check).
 * Names are working names: what each one is, is still to be found out. Addresses of the original executable. */

/* 0x2FD030 */
extern char *D_009EB7C0;
extern char *mc_buffer;
extern char *D_01CB0C48;
void card_buffer_set(void) {
    char *p = D_009EB7C0;
    mc_buffer = p;
    D_01CB0C48 = p + 0x295B8;
}

/* 0x2FDFA0: stores its argument, sets a state to 2 and goes on to the task at 0x2FDA90 */
extern void func_0031E7F0(int, int, int);
extern void task_set_next(void (*)(void));
extern void card_blank_wait(void);
extern int g_task_shared;
extern short g_task_count;
void card_blank_then(int a) {
    func_0031E7F0(0, 0, 0);
    g_task_shared = a;
    g_task_count = 2;
    task_set_next(card_blank_wait);
}

/* 0x301110: the entry i of an offset table at the start of a block */
extern int *g_message_picture;
char *card_message_data(unsigned short i) {
    int *t = g_message_picture;
    return (char *)t + t[i];
}
