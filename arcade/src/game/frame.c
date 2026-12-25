/* frame.c - what main() calls once a frame (f_8C05B40E: the game's systems, then whether to
 * leave for the test menu) and on the way out (f_8C05B404, which does nothing). @base 8C05B404 */
#include "kofxi.h"

/* the game's mode; in 0, 1, 0x30E and 0x30F the test switch is not looked at */
extern unsigned short g_8C27CB64;

void f_8C07AB78(void);
void f_8C0D4784(void);
void f_8C0DA0DC(void);
void f_8C0DADFC(void);
void f_8C092CB0(void);
void f_8C079C62(void);
void f_8C079B80(void);
void f_8C092DEE(void);
void f_8C086B16(void);
void f_8C0CF4DA(void);
void f_8C08D900(void);
void f_8C07AEFA(void);

long f_8C05B404(void)
{
    return 0;
}

long f_8C05B40E(void)
{
    long ret;
    long unused[4];

    f_8C07AB78();
    f_8C0D4784();
    f_8C0DA0DC();
    f_8C0DADFC();
    f_8C092CB0();
    f_8C079C62();
    f_8C079B80();
    f_8C092DEE();
    f_8C086B16();
    f_8C0CF4DA();
    f_8C08D900();
    f_8C07AEFA();
    ret = 0;
    if (g_8C27CB64 != 0 && g_8C27CB64 != 1 && g_8C27CB64 != 0x30E && g_8C27CB64 != 0x30F) {
        ret = sxSysCheckTest();
    }
    return ret;
}
