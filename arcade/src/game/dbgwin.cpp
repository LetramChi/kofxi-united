/* dbgwin.cpp - opening and closing the debug windows, and doing it again when Nindows2 starts anew
 * @base 8C05FE28 */
#include "dbgwin.h"

/* the file's variables, in the order they have in RAM (8C189270-8C189284) */
extern "C" {
DBGFLAGS *g_debug_flags_window;
DBGBANK *g_debug_bank_window;
DBGMEM *g_debug_memory_window;
int g_debug_windows_shown[2];
}

extern "C" {
extern DBGFLAGS *g_debug_flags_window;
extern DBGBANK *g_debug_bank_window;
extern DBGMEM *g_debug_memory_window;
extern int g_debug_windows_shown[2];

void dbgwin_start_stop(NWCALLBACKCONTEXT when, void *arg);
}

extern "C" void *syMalloc(unsigned long size);

/* nothing calls it */
extern "C" void *dbgwin_take(unsigned long size)
{
    void *p;

    p = syMalloc(size);
    return p;
}

/* Nindows2 ends (0) or starts (1) */
void dbgwin_start_stop(NWCALLBACKCONTEXT when, void *arg)
{
    switch (when) {
    case 0:
        g_debug_windows_shown[0] = g_debug_memory_window->IsVisible();
        g_debug_windows_shown[1] = g_debug_bank_window->IsVisible();
        nwUnregistForm(g_debug_memory_window);
        nwUnregistForm(g_debug_bank_window);
        nwUnregistForm(g_debug_flags_window);
        if (g_debug_memory_window) {
            delete g_debug_memory_window;
            g_debug_memory_window = 0;
        }
        if (g_debug_bank_window) {
            delete g_debug_bank_window;
            g_debug_bank_window = 0;
        }
        if (g_debug_flags_window) {
            delete g_debug_flags_window;
            g_debug_flags_window = 0;
        }
        break;
    case 1:
        g_debug_flags_window = new DBGFLAGS(nwGetDesktop());
        g_debug_bank_window = new DBGBANK(nwGetDesktop());
        g_debug_memory_window = new DBGMEM(nwGetDesktop());
        nwRegistForm(g_debug_flags_window);
        nwRegistForm(g_debug_bank_window);
        nwRegistForm(g_debug_memory_window);
        g_debug_flags_window->Show();
        if (g_debug_windows_shown[1]) {
            g_debug_bank_window->Show();
        } else {
            g_debug_bank_window->Hide();
        }
        if (g_debug_windows_shown[0]) {
            g_debug_memory_window->Show();
        } else {
            g_debug_memory_window->Hide();
        }
        break;
    }
}

extern "C" void dbgwin_init(void)
{
    g_debug_flags_window = new DBGFLAGS(nwGetDesktop());
    g_debug_bank_window = new DBGBANK(nwGetDesktop());
    g_debug_memory_window = new DBGMEM(nwGetDesktop());
    nwRegistForm(g_debug_flags_window);
    nwRegistForm(g_debug_bank_window);
    nwRegistForm(g_debug_memory_window);
    g_debug_flags_window->Hide();
    g_debug_bank_window->Hide();
    g_debug_memory_window->Hide();
    pGlobal->RegistCallback((NWCALLBACKCONTEXT)0, dbgwin_start_stop);
    pGlobal->RegistCallback((NWCALLBACKCONTEXT)1, dbgwin_start_stop);
}

extern "C" void dbgwin_exit(void)
{
    pGlobal->UnregistCallback((NWCALLBACKCONTEXT)0, dbgwin_start_stop);
    pGlobal->UnregistCallback((NWCALLBACKCONTEXT)1, dbgwin_start_stop);
    nwUnregistForm(g_debug_memory_window);
    nwUnregistForm(g_debug_bank_window);
    nwUnregistForm(g_debug_flags_window);
    if (g_debug_memory_window) {
        delete g_debug_memory_window;
        g_debug_memory_window = 0;
    }
    if (g_debug_bank_window) {
        delete g_debug_bank_window;
        g_debug_bank_window = 0;
    }
    if (g_debug_flags_window) {
        delete g_debug_flags_window;
        g_debug_flags_window = 0;
    }
}
