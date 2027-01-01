/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* image.c - the console's memory at its own addresses: 0x100000 to 0x2000000, and after it the scratchpad and the registers
 * some of the code looks at (port.h). In Windows the program itself takes that place (port/windows.ld): nobody else can be there. The data come from the player's executable; where the console has a function, a jump to its code here. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <unistd.h>
#include "port.h"
#ifdef _WIN32
#include <windows.h>
#else
#include <sys/mman.h>
#include <dlfcn.h>
#include <ucontext.h>
#include <execinfo.h>
#endif

extern const struct { unsigned at; void (*code)(void); const char *name; } port_functions[];
extern const int port_function_count;

#define CODE  0x100000u
#define DATA  0x358400u
#define END   0x2020000u

static void take(unsigned at, unsigned size)
{
#ifdef _WIN32
    DWORD old;
    void *p = VirtualProtect((void *)at, size, PAGE_EXECUTE_READWRITE, &old) ? (void *)at : 0;
#else
    void *p = mmap((void *)at, size, PROT_READ | PROT_WRITE | PROT_EXEC, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
#endif
    if (p != (void *)at) port_fail("no memory at %08X", at);
}

const char *port_name(unsigned at)
{
    int a = 0, b = port_function_count - 1;

    while (a < b) {
        int m = (a + b + 1) / 2;
        if (port_functions[m].at <= at) a = m; else b = m - 1;
    }
    return port_functions[a].name;
}

/* the name of the code of the game at an address of this program */
const char *port_where(unsigned at)
{
    int i, best = -1;

    for (i = 0; i < port_function_count; i++) {
        unsigned c = (unsigned)port_functions[i].code;
        if (c <= at && (best < 0 || c > (unsigned)port_functions[best].code)) best = i;
    }
    return best < 0 ? "?" : port_functions[best].name;
}
/* the same, but in a library (the card's, Windows's) it says which: there the nearest function of the game tells nothing */
static const char *where_is(unsigned at)
{
#ifdef _WIN32
    static char s[2][100];
    static int n;
    char file[MAX_PATH] = "";
    HMODULE m = 0;
    if (GetModuleHandleExA(6, (const char *)at, &m) && m != GetModuleHandleA(0) && GetModuleFileNameA(m, file, sizeof file)) {      /* 6: from an address, and not one more user of it */
        const char *name = strrchr(file, '\\');
        n = !n;
        snprintf(s[n], sizeof s[n], "%.60s+%X", name ? name + 1 : file, at - (unsigned)m);
        return s[n];
    }
#else
    static char s[2][100];
    static int n;
    Dl_info is;
    if (at > 0x50000000 && dladdr((void *)at, &is) && is.dli_fname) {
        const char *name = strrchr(is.dli_fname, '/');
        n = !n;
        snprintf(s[n], sizeof s[n], "%.60s+%X", name ? name + 1 : is.dli_fname, at - (unsigned)is.dli_fbase);
        return s[n];
    }
#endif
    return port_where(at);
}

int port_elsewhere;                         /* the arcade version is on */
volatile unsigned port_waited;              /* pictures of the menu and of the pause: with them it is not stuck */

#ifdef _WIN32
__asm__(".section .ps2,\"bwx\"\n.space 0x1F2F000\n.text\n");

/* the calls that seem to be under way */
static void trail(unsigned *s)
{
    int i, n = 0;

    for (i = 0; i < 600 && n < 14; i++) if (s[i] > END + 0x1000 && s[i] < END + 0x900000 && (*(unsigned char *)(s[i] - 5) == 0xE8 || *(unsigned char *)(s[i] - 2) == 0xFF))
        port_log("   %08X %s\n", s[i], port_where(s[i])), n++;
}

/* if no frame comes in ten seconds: the log says where it is */
static HANDLE game;
static DWORD WINAPI watch(void *p)
{
    unsigned was = 0, sum = 0, still = 0;

    for (;;) {
        Sleep(1000);
        if (port_frames + port_waited != sum || !port_frames || port_elsewhere) { sum = port_frames + port_waited, was = port_frames, still = 0; continue; }
        if (++still == 10) {
            CONTEXT c = { CONTEXT_CONTROL };
            if (SuspendThread(game) == (DWORD)-1) continue;
            GetThreadContext(game, &c);
            ResumeThread(game);             /* the log may need what the game holds: a look at the stack while it moves will do */
            port_log("\nframe %u: nothing new for ten seconds; at %08X %s\n", was, (unsigned)c.Eip, where_is(c.Eip));
            trail((unsigned *)c.Esp);
        }
    }
    return 0;
}

static LONG WINAPI crash(EXCEPTION_POINTERS *e)
{
    unsigned ip = e->ContextRecord->Eip, *s = (unsigned *)e->ContextRecord->Esp;
    char text[300];

    if (ip >= CODE && ip < DATA + 1) snprintf(text, sizeof text, "frame %u: func_%08X is not written yet; from %s", port_frames, ip - 1, port_where(s[0]));
    else snprintf(text, sizeof text, "frame %u: error %08lX at %08X in %s (address %08lX)", port_frames, e->ExceptionRecord->ExceptionCode, ip, where_is(ip), (unsigned long)e->ExceptionRecord->ExceptionInformation[1]);
    port_log("\n%s\n", text);
    if (port_elsewhere) port_log("   in the arcade version\n");
    trail(s);
    fflush(stderr);
    if (!port_last_frame) window_crashed(text);
    TerminateProcess(GetCurrentProcess(), 3);           /* not ExitProcess: it asks each library to put things away, and one may be waiting for what was under way */
}
#else
static void crash(int sig, siginfo_t *si, void *u)
{
    ucontext_t *c = u;
    unsigned ip = c->uc_mcontext.gregs[REG_EIP], sp = c->uc_mcontext.gregs[REG_ESP], bp = c->uc_mcontext.gregs[REG_EBP];
    unsigned *s = (unsigned *)sp;
    int i, n = 0;

    if (ip >= CODE && ip < DATA + 1)
        fprintf(stderr, "\nframe %u: func_%08X is not written yet; from %s (%08X)\n", port_frames, ip - 1, port_where(s[0]), s[0]);
    else
        fprintf(stderr, "\nframe %u: signal %d at %08X in %s (address %p)%s\n", port_frames, sig, ip, where_is(ip), si->si_addr, port_elsewhere ? ", in the arcade version" : "");
    for (i = 0; i < 600 && n < 14; i++) if (s[i] > 0x40000000 && s[i] < 0x40000000 + 0x900000) {
        const char *w = port_where(s[i]);
        if (*(unsigned char *)(s[i] - 5) == 0xE8 || *(unsigned char *)(s[i] - 2) == 0xFF) fprintf(stderr, "   %08X %s\n", s[i], w), n++;
    }
    (void)bp;
    _exit(3);
}
#endif

/* The last thing of all when the program ends: it does not go through what each library does then. An Intel card's fell there, with the game already over and everything
 * written, after a match online: this one and the arcade version have had a card each */
int port_ends_with;
#ifdef _WIN32
static void ends(void) { fflush(0); TerminateProcess(GetCurrentProcess(), port_ends_with); }
void port_ends(void) { atexit(ends); }      /* before any other, so that it is the last one */
#elif defined WITH_SDL
static void ends(void) { fflush(0); _exit(port_ends_with); }
void port_ends(void) { atexit(ends); }
#else
void port_ends(void) { }
#endif

/* the memory as it is when the console starts the program */
void image_fill(const unsigned char *elf)
{
    int i;

    memcpy((void *)CODE, elf + 0x100, 0x305700);
    memset((void *)(CODE + 0x305700), 0, END - CODE - 0x305700);
    memset((void *)CODE, 0xCC, DATA - CODE);
    for (i = 0; i < port_function_count; i++) {
        unsigned char *p = (unsigned char *)port_functions[i].at;
        p[0] = 0xE9;
        *(int *)(p + 1) = (int)port_functions[i].code - (int)(p + 5);
    }
}

void image_load(const unsigned char *elf, unsigned size)
{
    take(CODE, END - CODE);
    image_fill(elf);
#ifdef _WIN32
    SetUnhandledExceptionFilter(crash);
    DuplicateHandle(GetCurrentProcess(), GetCurrentThread(), GetCurrentProcess(), &game, 0, FALSE, DUPLICATE_SAME_ACCESS);
    CloseHandle(CreateThread(0, 65536, watch, 0, STACK_SIZE_PARAM_IS_A_RESERVATION, 0));
#else
    {
        static char stack[65536];
        stack_t ss = { stack, 0, sizeof stack };
        struct sigaction a;
        memset(&a, 0, sizeof a);
        a.sa_sigaction = crash;
        a.sa_flags = SA_SIGINFO | SA_ONSTACK;
        sigaltstack(&ss, 0);
        sigaction(SIGSEGV, &a, 0), sigaction(SIGTRAP, &a, 0), sigaction(SIGILL, &a, 0), sigaction(SIGFPE, &a, 0), sigaction(SIGBUS, &a, 0);
    }
#endif
}
