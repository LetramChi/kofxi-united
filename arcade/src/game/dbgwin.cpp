/* dbgwin.cpp - opening and closing the debug windows, and doing it again when Nindows2 starts anew
 * @base 8C05FE28 */
#include "dbgwin.h"

/* the file's variables, in the order they have in RAM (8C189270-8C189284) */
extern "C" {
DBGFLAGS *g_8C189270;
DBGBANK *g_8C189274;
DBGMEM *g_8C189278;
int g_8C18927C[2];
}

extern "C" {
extern DBGFLAGS *g_8C189270;
extern DBGBANK *g_8C189274;
extern DBGMEM *g_8C189278;
extern int g_8C18927C[2];

void f_8C05FE70(NWCALLBACKCONTEXT when, void *arg);
}

extern "C" void *syMalloc(unsigned long size);

/* nothing calls it */
extern "C" void *f_8C05FE46(unsigned long size)
{
    void *p;

    p = syMalloc(size);
    return p;
}

/* Nindows2 ends (0) or starts (1) */
void f_8C05FE70(NWCALLBACKCONTEXT when, void *arg)
{
    switch (when) {
    case 0:
        g_8C18927C[0] = g_8C189278->IsVisible();
        g_8C18927C[1] = g_8C189274->IsVisible();
        nwUnregistForm(g_8C189278);
        nwUnregistForm(g_8C189274);
        nwUnregistForm(g_8C189270);
        if (g_8C189278) {
            delete g_8C189278;
            g_8C189278 = 0;
        }
        if (g_8C189274) {
            delete g_8C189274;
            g_8C189274 = 0;
        }
        if (g_8C189270) {
            delete g_8C189270;
            g_8C189270 = 0;
        }
        break;
    case 1:
        g_8C189270 = new DBGFLAGS(nwGetDesktop());
        g_8C189274 = new DBGBANK(nwGetDesktop());
        g_8C189278 = new DBGMEM(nwGetDesktop());
        nwRegistForm(g_8C189270);
        nwRegistForm(g_8C189274);
        nwRegistForm(g_8C189278);
        g_8C189270->Show();
        if (g_8C18927C[1]) {
            g_8C189274->Show();
        } else {
            g_8C189274->Hide();
        }
        if (g_8C18927C[0]) {
            g_8C189278->Show();
        } else {
            g_8C189278->Hide();
        }
        break;
    }
}

extern "C" void f_8C0600B4(void)
{
    g_8C189270 = new DBGFLAGS(nwGetDesktop());
    g_8C189274 = new DBGBANK(nwGetDesktop());
    g_8C189278 = new DBGMEM(nwGetDesktop());
    nwRegistForm(g_8C189270);
    nwRegistForm(g_8C189274);
    nwRegistForm(g_8C189278);
    g_8C189270->Hide();
    g_8C189274->Hide();
    g_8C189278->Hide();
    pGlobal->RegistCallback((NWCALLBACKCONTEXT)0, f_8C05FE70);
    pGlobal->RegistCallback((NWCALLBACKCONTEXT)1, f_8C05FE70);
}

extern "C" void f_8C0601D0(void)
{
    pGlobal->UnregistCallback((NWCALLBACKCONTEXT)0, f_8C05FE70);
    pGlobal->UnregistCallback((NWCALLBACKCONTEXT)1, f_8C05FE70);
    nwUnregistForm(g_8C189278);
    nwUnregistForm(g_8C189274);
    nwUnregistForm(g_8C189270);
    if (g_8C189278) {
        delete g_8C189278;
        g_8C189278 = 0;
    }
    if (g_8C189274) {
        delete g_8C189274;
        g_8C189274 = 0;
    }
    if (g_8C189270) {
        delete g_8C189270;
        g_8C189270 = 0;
    }
}
