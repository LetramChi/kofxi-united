/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* window_win32.c - Windows: a GDI window, the keyboard and XInput gamepads.
 *
 *   The controls are in options.c. F11 or Alt+Enter: full screen; F1: the menu.
 *   F2 and F3: the operator's switches, TEST and SERVICE */
#include <windows.h>
#include <mmsystem.h>
#include <commdlg.h>
#include <stdio.h>
#include <stdlib.h>
#include "system.h"
#include "gfx.h"
#include "window.h"
#include "options.h"
#include "shots.h"
#include "net.h"
#include "talk.h"
#include "chat.h"
#include "gpu.h"
#include "over.h"
#include "report.h"
#include "pads.h"
#include "point.h"
#include "dummy.h"
#include "place.h"
#include "united.h"
#include "keys.h"

typedef struct { WORD buttons; BYTE lt, rt; SHORT lx, ly, rx, ry; } XPAD;
typedef struct { DWORD packet; XPAD pad; DWORD more; } XSTATE;      /* more: only with the GUIDE button */

static HWND win;
static int card_on;                     /* the graphics card shows the picture; if not, Windows does */
#ifdef KOFXI_UNITED
#define full (united->full)             /* the window is the PS2 version's (united.h) */
#else
static int full;
static int win_before;                  /* there has been a window before this one */
static WNDPROC under;                   /* what gets the messages after proc(): SDL's, or Windows' own */
static int proving;                     /* frames until the card is taken for good */
static int replacing;                   /* make() puts a window where another one was */
#endif
static int pads_on;                     /* through SDL; if not, only XInput, here */
#ifdef KOFXI_UNITED
#define CONSOLE 0                       /* the PS2 version has the log */
#else
#define CLASS L"kofxi"
#define CONSOLE 1
#endif
#define STARTING "kofxi-graphics.tmp"    /* guarded_open() */
int window_paused, window_passes;
static WINDOWPLACEMENT place = { sizeof place };       /* where it was before the full screen */
static DWORD (WINAPI *xinput)(DWORD, XSTATE *);

/* in full screen the pointer is only for the menu */
static int menu_up;
#ifndef KOFXI_UNITED
static int pointer = 1;
#endif
static void show_pointer(void)
{
#ifdef KOFXI_UNITED
    united->pointer = menu_up;
    PostMessageW(win, WM_SETCURSOR, (WPARAM)win, HTCLIENT);
#else
    int want = !full || menu_up;
    if (want != pointer) ShowCursor(want);
    pointer = want;
#endif
}

static void toggle_full(void)
{
#ifdef KOFXI_UNITED
    united->full_screen(!full);
    options.fullscreen = full;
#else
    DWORD style = GetWindowLongW(win, GWL_STYLE);
    MONITORINFO m = { sizeof m };

    options.fullscreen = full = !full;
    if (full && (replacing || GetWindowPlacement(win, &place)) && GetMonitorInfoA(MonitorFromWindow(win, MONITOR_DEFAULTTONEAREST), &m)) {
        SetWindowLongW(win, GWL_STYLE, style & ~WS_OVERLAPPEDWINDOW);
        SetWindowPos(win, HWND_TOP, m.rcMonitor.left, m.rcMonitor.top, m.rcMonitor.right - m.rcMonitor.left,
                     m.rcMonitor.bottom - m.rcMonitor.top, SWP_NOOWNERZORDER | SWP_FRAMECHANGED);
    } else {
        options.fullscreen = full = 0;
        SetWindowLongW(win, GWL_STYLE, style | WS_OVERLAPPEDWINDOW);
        SetWindowPlacement(win, &place);
        UINT same = place.showCmd == SW_SHOWMAXIMIZED ? SWP_NOMOVE | SWP_NOSIZE : 0;
        SetWindowPos(win, 0, place.rcNormalPosition.left, place.rcNormalPosition.top,
                     place.rcNormalPosition.right - place.rcNormalPosition.left,
                     place.rcNormalPosition.bottom - place.rcNormalPosition.top,
                     same | SWP_NOZORDER | SWP_NOOWNERZORDER | SWP_FRAMECHANGED);
    }
    show_pointer();
#endif
}

/* a picture of Windows' own, to draw in; dots 0: it could not be */
typedef struct { HDC dc; HBITMAP map; HGDIOBJ was; unsigned long *dots; int w, h; } SHEET;

static int sheet(SHEET *s, HDC like, int w, int h)
{
    BITMAPINFO bi = { { sizeof(BITMAPINFOHEADER), w, -h, 1, 32, BI_RGB } };

    if (s->dots && s->w == w && s->h == h) return 1;
    if (s->dc) {
        SelectObject(s->dc, s->was);
        DeleteObject(s->map);
        DeleteDC(s->dc);
    }
    memset(s, 0, sizeof *s);
    s->w = w; s->h = h;
    if (!(s->dc = CreateCompatibleDC(like))) return 0;
    if (!(s->map = CreateDIBSection(like, &bi, DIB_RGB_COLORS, (void **)&s->dots, 0, 0))) return 0;
    s->was = SelectObject(s->dc, s->map);
    return 1;
}

/* Windows draws, without a card: all of it in a sheet, and then the sheet in the window */
static void paint(HDC to)
{
    static BITMAPINFO bi = { { sizeof(BITMAPINFOHEADER), 640, -480, 1, 32, BI_RGB } };
    static SHEET all, layers[OVERS];
    BLENDFUNCTION mix = { AC_SRC_OVER, 0, 255, AC_SRC_ALPHA };
    RECT r;
    HDC dc;
    int x, y, w, h, i, k;

    GetClientRect(win, &r);
    if (!r.right || !r.bottom || !sheet(&all, to, r.right, r.bottom)) return;
    dc = all.dc;
    over_frame(r.right, r.bottom);
    over_place(r.right, r.bottom, &x, &y, &w, &h);
    for (i = 0; i < OVERS; i++) {
        LAYER *l = &over[i];
        if (l->dots && sheet(&layers[i], to, l->w, l->h) && l->fresh) {
            GdiFlush();
            for (k = 0; k < l->w * l->h; k++) {         /* it wants the colours already lessened by the alpha */
                unsigned long c = l->dots[k], a = c >> 24;
                if (!a) { layers[i].dots[k] = 0; continue; }
                layers[i].dots[k] = a == 255 ? c : a << 24 | (c >> 16 & 255) * a / 255 << 16 | (c >> 8 & 255) * a / 255 << 8 | (c & 255) * a / 255;
            }
            l->fresh = 0;
        }
        if (i == OVER_ART) {
            if (l->dots && layers[i].dots) BitBlt(dc, 0, 0, l->w, l->h, layers[i].dc, 0, 0, SRCCOPY);
            else FillRect(dc, &r, GetStockObject(BLACK_BRUSH));
            /* whole multiples need no smoothing, which is slow */
            SetStretchBltMode(dc, options.filter > 1 && w % 640 ? HALFTONE : COLORONCOLOR);
            StretchDIBits(dc, x, y, w, h, 0, 0, 640, 480, gfx_screen, &bi, DIB_RGB_COLORS, SRCCOPY);
            SetStretchBltMode(dc, COLORONCOLOR);
        } else if (l->dots && layers[i].dots) {
            int lw = l->w, lh = l->h;                   /* AlphaBlend does nothing with what falls outside */
            AlphaBlend(dc, l->x, l->y, lw * l->times, lh * l->times, layers[i].dc, 0, 0, lw, lh, mix);
        }
    }
#ifdef KOFXI_UNITED
    GdiFlush();
    united->dots(all.dots, r.right, r.bottom);      /* the window may be OpenGL's or the card's, and not for GDI */
#else
    BitBlt(to, 0, 0, r.right, r.bottom, dc, 0, 0, SRCCOPY);
#endif
}

/* overlays/kofxi.png or, without it, the first .png there is, by Windows' own reader. It covers all of it */
int window_png(unsigned long *dots, int w, int h)
{
    struct { UINT32 version; void *a; BOOL b, c; } start = { 1 };
    WIN32_FIND_DATAW found;
    WCHAR name[MAX_PATH + 16] = L"overlays/kofxi.png";
    HANDLE f;
    HMODULE m = LoadLibraryA("gdiplus.dll");
    ULONG_PTR token;
    void *from = 0, *to = 0, *g = 0;
    UINT iw = 0, ih = 0;
    int ok = 0;
#define GDIP(name, ...) int (WINAPI *name)(__VA_ARGS__) = (void *)GetProcAddress(m, #name)

    if (!m) return 0;
    GDIP(GdiplusStartup, ULONG_PTR *, const void *, void *);
    GDIP(GdipCreateBitmapFromFile, const WCHAR *, void **);
    GDIP(GdipGetImageWidth, void *, UINT *);
    GDIP(GdipGetImageHeight, void *, UINT *);
    GDIP(GdipCreateBitmapFromScan0, int, int, int, int, void *, void **);
    GDIP(GdipGetImageGraphicsContext, void *, void **);
    GDIP(GdipSetInterpolationMode, void *, int);
    GDIP(GdipDrawImageRectI, void *, void *, int, int, int, int);
    GDIP(GdipDeleteGraphics, void *);
    GDIP(GdipDisposeImage, void *);
    void (WINAPI *shut)(ULONG_PTR) = (void *)GetProcAddress(m, "GdiplusShutdown");

    if (GetFileAttributesW(name) == INVALID_FILE_ATTRIBUTES) {
        if ((f = FindFirstFileW(L"overlays/*.png", &found)) == INVALID_HANDLE_VALUE) return 0;
        FindClose(f);
        wsprintfW(name, L"overlays/%s", found.cFileName);
    }
    if (!GdiplusStartup || GdiplusStartup(&token, &start, 0)) return 0;
    if (!GdipCreateBitmapFromFile(name, &from) && !GdipGetImageWidth(from, &iw) && !GdipGetImageHeight(from, &ih) && iw && ih &&
        !GdipCreateBitmapFromScan0(w, h, w * 4, 0x22009, dots, &to) && !GdipGetImageGraphicsContext(to, &g)) {         /* RGB, 32 bits */
        int dw = w, dh = (int)((LONGLONG)w * ih / iw);
        if (dh < h) { dh = h; dw = (int)((LONGLONG)h * iw / ih); }
        GdipSetInterpolationMode(g, 7);         /* the best one */
        ok = !GdipDrawImageRectI(g, from, (w - dw) / 2, (h - dh) / 2, dw, dh);
    }
    if (g) GdipDeleteGraphics(g);
    if (to) GdipDisposeImage(to);
    if (from) GdipDisposeImage(from);
    if (shut) shut(token);
    if (!ok) fprintf(stderr, "the picture in overlays cannot be read\n");
    return ok;
}

static MOUSE mouse;
void window_mouse(MOUSE *m) { *m = mouse; mouse.moved = mouse.left = mouse.right = mouse.wheel = 0; }

void window_cursor(int menu) { menu_up = menu; show_pointer(); }

static volatile int keys[16], key_in, key_out;   /* pressed, for the menu */

#ifdef KOFXI_UNITED
/* what Windows says to the window, in its thread. The full screen, and closing it, are of the PS2 version's file */
static int heard(unsigned msg, unsigned a, long b)
{
    int first = !(b & 0x40000000);

    switch (msg) {
    case WM_SIZE:
        if (!full && a != SIZE_MINIMIZED && LOWORD(b) && HIWORD(b)) {
            options.maximized = a == SIZE_MAXIMIZED;
            if (a == SIZE_RESTORED) { options.window_w = LOWORD(b); options.window_h = HIWORD(b); }
        }
        return 0;
    case WM_KEYDOWN:
        if (a == VK_F11) return 0;
        if (talk_types() && (a == VK_SPACE || (a >= '0' && a <= 'Z') || (a >= VK_NUMPAD0 && a <= VK_DIVIDE) || a >= VK_OEM_1)) return 1;     /* it comes as a letter */
        if (a != VK_F1 && (first || (a >= VK_LEFT && a <= VK_DOWN) || a == VK_F12 || (a == VK_BACK && talk_types()))) {       /* F1: window_input looks at it. These repeat */
            keys[key_in & 15] = a;
            key_in++;
        }
        return 1;
    case WM_SYSKEYDOWN:
        if (a != VK_F10) return 0;
        if (first) { keys[key_in & 15] = a; key_in++; }
        return 1;
    case WM_CHAR:
        if (talk_types() && ((a >= ' ' && a <= '~') || (a > 0xA0 && a < 256))) keys[key_in & 15] = CHAT_TYPED | a, key_in++;
        return 1;
    case WM_MOUSEMOVE:
        if (mouse.x != (short)LOWORD(b) || mouse.y != (short)HIWORD(b)) mouse.moved = 1;
        mouse.x = (short)LOWORD(b); mouse.y = (short)HIWORD(b);
        return 1;
    case WM_LBUTTONDOWN: mouse.left = 1; return 1;
    case WM_RBUTTONDOWN: mouse.right = 1; return 1;
    case WM_MOUSEWHEEL: mouse.wheel += (short)HIWORD(a) > 0 ? 1 : -1; return 1;
    }
    return 0;
}
#else
/* SDL takes a window as it finds it, and it finds a full screen one without its frame: then it takes away what lets
 * the window grow. The frame is this file's: it is put back as it has to be */
static void frame_as_it_is(void)
{
    LONG style = GetWindowLongW(win, GWL_STYLE), want = full ? style & ~WS_OVERLAPPEDWINDOW : style | WS_OVERLAPPEDWINDOW;

    if (style != want) SetWindowLongW(win, GWL_STYLE, want);
}

/* while a side of the window is dragged the game waits, but the picture goes with it */
static void picture_now(void);
static int dragging;
static void sized(WPARAM how, int w, int h)
{
    static int inside;

    if (how == SIZE_MINIMIZED || !w || !h) return;
    if (!full && !replacing) {
        options.maximized = how == SIZE_MAXIMIZED;
        if (how == SIZE_RESTORED) { options.window_w = w; options.window_h = h; }
    }
    if (!dragging || inside) return;
    inside = 1;
    if (card_on) gpu_show(w, h); else picture_now();
    inside = 0;
}

static LRESULT CALLBACK proc(HWND w, UINT msg, WPARAM a, LPARAM b)
{
    PAINTSTRUCT ps;
    LRESULT answer;

    switch (msg) {
    case WM_GETMINMAXINFO: {
        RECT r = { 0, 0, 480, 360 };
        AdjustWindowRect(&r, WS_OVERLAPPEDWINDOW, FALSE);
        answer = DefWindowProcW(w, msg, a, b);
        ((MINMAXINFO *)b)->ptMinTrackSize.x = r.right - r.left;
        ((MINMAXINFO *)b)->ptMinTrackSize.y = r.bottom - r.top;
        return answer;
    }
    case WM_NCCALCSIZE: return DefWindowProcW(w, msg, a, b);
    case WM_WINDOWPOSCHANGED:
        answer = CallWindowProcW(under, w, msg, a, b);
        if (w == win) frame_as_it_is();
        return answer;
    case WM_ENTERSIZEMOVE: dragging = 1; break;
    case WM_EXITSIZEMOVE: dragging = 0; break;
    case WM_SIZE: if (w == win) sized(a, LOWORD(b), HIWORD(b)); break;
    case WM_CLOSE: options_save(); exit(0);
    case WM_KEYDOWN:
        if (a == VK_F1) return 0;       /* window_input looks at it */
        if (a == VK_F11) {
            if (!(b & 0x40000000)) toggle_full();
        } else if (!(b & 0x40000000) || (a >= VK_LEFT && a <= VK_DOWN) || a == VK_F12) {     /* these repeat */
            keys[key_in++ & 15] = a;
        }
        return 0;
    case WM_SYSKEYDOWN:
        if (a == VK_RETURN && !(b & 0x40000000)) { toggle_full(); return 0; }
        if (a == VK_F10 && !(b & 0x40000000)) { keys[key_in++ & 15] = a; return 0; }
        if (a == VK_F10) return 0;
        break;
    case WM_MOUSEMOVE:
        if (mouse.x != (short)LOWORD(b) || mouse.y != (short)HIWORD(b)) mouse.moved = 1;
        mouse.x = (short)LOWORD(b); mouse.y = (short)HIWORD(b);
        break;
    case WM_LBUTTONDOWN: mouse.left = 1; break;
    case WM_RBUTTONDOWN: mouse.right = 1; break;
    case WM_MOUSEWHEEL: mouse.wheel += (short)HIWORD(a) > 0 ? 1 : -1; break;
    case WM_PAINT:
        BeginPaint(w, &ps);
        if (!card_on) paint(ps.hdc);
        EndPaint(w, &ps);
        return 0;
    case WM_ERASEBKGND: return 1;
    }
    return CallWindowProcW(under, w, msg, a, b);
}
#endif

/* ---- sound: a queue of a frame each ---- */
#define QUEUE 16
#define AHEAD 4                         /* frames kept waiting: 67 ms */
static HWAVEOUT volatile wave;       /* 0 until it is ready */
static WAVEHDR head[QUEUE];
static short queue[QUEUE][1024][2];

/* Windows may take more than half a second to wake the sound: it is done while the graphics card is made
 * ready. The thread stays: some drivers close what was opened by one that ends */
static HANDLE asked_for;
static volatile unsigned put_in, given;     /* frames: the ones asked for, and the ones that Windows has */
static DWORD WINAPI sound_open(void *p)
{
    HWAVEOUT w;
    WAVEFORMATEX f = { WAVE_FORMAT_PCM, 2, 44100, 44100 * 4, 4, 16, 0 };
    int i;

    if (waveOutOpen(&w, WAVE_MAPPER, &f, 0, 0, CALLBACK_NULL)) return 0;
    for (i = 0; i < QUEUE; i++) {
        head[i].lpData = (char *)queue[i];
        head[i].dwBufferLength = sizeof queue[i];
        waveOutPrepareHeader(w, &head[i], sizeof head[i]);
        head[i].dwFlags |= WHDR_DONE;
    }
    if (!(asked_for = CreateEventA(0, 0, 0, 0))) return 0;
    MemoryBarrier();
    wave = w;
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_HIGHEST);
    for (;;) {                          /* and it is the one who gives them to Windows: with headphones that are plugged in waveOutWrite took 144 ms, and the fight waited, in both PCs */
        WaitForSingleObject(asked_for, INFINITE);
        while (given != put_in) {
            WAVEHDR *h = &head[given % QUEUE];
            if (waveOutWrite(w, h, sizeof *h)) h->dwFlags |= WHDR_DONE;     /* the device is gone */
            given++;
        }
    }
    return 0;
}

static void sound_put(const short *data, int n)
{
    WAVEHDR *h = &head[put_in % QUEUE];

    if (!(h->dwFlags & WHDR_DONE)) return;
    if (data) memcpy(h->lpData, data, n * 4); else memset(h->lpData, 0, n * 4);
    h->dwBufferLength = n * 4;
    h->dwFlags &= ~WHDR_DONE;
    MemoryBarrier();
    put_in++;
    SetEvent(asked_for);
}

/* The sound card's clock is not the one that paces the frames: the answer is how many samples more
 * or fewer the next frame should have to keep the queue as long as it should be. */
int window_sound(const short *data, int n)
{
    int i, waiting = 0;

    if (!wave || n > 1024) return 0;
    for (i = 0; i < QUEUE; i++) if (!(head[i].dwFlags & WHDR_DONE)) waiting++;
    if (!waiting) for (i = 0; i < AHEAD - 1; i++) sound_put(0, n);
    if (waiting < AHEAD * 2 + 2) sound_put(data, n);
    return waiting && waiting < AHEAD - 1 ? 2 : waiting > AHEAD + 1 ? -2 : 0;
}

/* ---- the PC, for the log ---- */
static void registry(const char *key, const char *name, char *s, DWORD size)
{
    HKEY k;

    *s = 0;
    if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, key, 0, KEY_READ | 0x100, &k)) return;        /* 0x100: as the 64-bit programs see it */
    if (RegQueryValueExA(k, name, 0, 0, (BYTE *)s, &size)) *s = 0;
    RegCloseKey(k);
}

void window_system(char *s, int size)
{
    char name[80], build[20], cpu[80], *c;
    MEMORYSTATUSEX m = { sizeof m };
    SYSTEM_INFO i;
    SYSTEM_POWER_STATUS p;
    DEVMODEA d = { .dmSize = sizeof d };

    registry("SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion", "ProductName", name, sizeof name - 1);
    registry("SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion", "CurrentBuildNumber", build, sizeof build - 1);
    registry("HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0", "ProcessorNameString", cpu, sizeof cpu - 1);
    if (atoi(build) >= 22000 && (c = strstr(name, "Windows 10"))) c[9] = '1';   /* Windows 11 still says 10 there */
    for (c = cpu; *c == ' '; c++) {}
    GlobalMemoryStatusEx(&m);
    GetSystemInfo(&i);
    GetSystemPowerStatus(&p);
    EnumDisplaySettingsA(0, ENUM_CURRENT_SETTINGS, &d);
    snprintf(s, size, "%s (%s), %s, %lu threads, %lu MB of memory, %lu free; screen %lu x %lu at %lu Hz; %s", name, build, c, i.dwNumberOfProcessors,
             (unsigned long)(m.ullTotalPhys >> 20), (unsigned long)(m.ullAvailPhys >> 20), d.dmPelsWidth, d.dmPelsHeight, d.dmDisplayFrequency,
             p.ACLineStatus == 0 ? "on battery" : "plugged in");
}

/* ---- if the game crashes: kofxi-crash.txt says where, and a message says so ---- */
static LONG WINAPI crash(EXCEPTION_POINTERS *e)
{
    static char text[4096];
    CONTEXT *c = e->ContextRecord;
    unsigned long base = (unsigned long)GetModuleHandleA(0), *sp = (unsigned long *)c->Esp, end;
    MEMORY_BASIC_INFORMATION m;
    HANDLE f;
    DWORD done;
    int n, i;

    n = wsprintfA(text, "code %08lX at %08lX (program at %08lX), frame %lu\r\naccess %08lX\r\n"
                  "eax %08lX ebx %08lX ecx %08lX edx %08lX esi %08lX edi %08lX ebp %08lX esp %08lX\r\nstack",
                  e->ExceptionRecord->ExceptionCode, c->Eip, base, port_frames,
                  (unsigned long)e->ExceptionRecord->ExceptionInformation[1],
                  c->Eax, c->Ebx, c->Ecx, c->Edx, c->Esi, c->Edi, c->Ebp, c->Esp);
    if (VirtualQuery(sp, &m, sizeof m) && m.State == MEM_COMMIT) {
        end = (unsigned long)m.BaseAddress + m.RegionSize;
        for (i = 0; i < 300 && (unsigned long)(sp + i) < end && n < 4000; i++)
            if (sp[i] - base < 0x800000) n += wsprintfA(text + n, " %08lX", sp[i]);     /* maybe a return address */
    }
    f = CreateFileA("kofxi-crash.txt", GENERIC_WRITE, 0, 0, CREATE_ALWAYS, 0, 0);
    if (f != INVALID_HANDLE_VALUE) {
        WriteFile(f, text, n, &done, 0);
        CloseHandle(f);
    }
    if (full) ShowWindow(win, SW_MINIMIZE);
    MessageBoxA(0, "The game has crashed. The details are in kofxi-crash.txt.", "The King of Fighters XI", MB_ICONERROR);
    return EXCEPTION_EXECUTE_HANDLER;
}

/* the window's size, borders included, for the option; smaller if the screen is */
static void size(RECT *r)
{
    static const int heights[5] = { 480, 720, 960, 1080, 1440 };
    int k = options.scale;
#define WIDTH(h) (options.wide ? (h) * 16 / 9 : (h) * 4 / 3)

    while (k > 0 && (heights[k] + 90 > GetSystemMetrics(SM_CYSCREEN) || WIDTH(heights[k]) > GetSystemMetrics(SM_CXSCREEN))) k--;
    r->left = r->top = 0;
    r->right = WIDTH(heights[k]);
    r->bottom = heights[k];
    if (options.window_w >= 480 && options.window_h >= 360 && options.window_w <= GetSystemMetrics(SM_CXSCREEN) &&
        options.window_h <= GetSystemMetrics(SM_CYSCREEN)) {
        r->right = options.window_w;
        r->bottom = options.window_h;
    }
    AdjustWindowRect(r, WS_OVERLAPPEDWINDOW, FALSE);
}

/* the program has no console (it is linked with -mwindows): the messages go to kofxi.log, or to a
 * console opened for them if the option says so */
static void console_apply(void)
{
    static int now = -1;
    static const char *mode = "w";
    int first = now < 0;

    if (!CONSOLE) { if (first) { now = 0; report_start(); } return; }
    if (now == options.console) return;
    now = options.console;
    if (now && (GetConsoleWindow() || AllocConsole())) {
        SetConsoleTitleA("The King of Fighters XI - messages");
        freopen("CONOUT$", "w", stderr);
        SetForegroundWindow(win);
    } else {
        if (*mode == 'w') {             /* the time before is kept */
            remove("kofxi-before.log");
            rename("kofxi.log", "kofxi-before.log");
        }
        freopen("kofxi.log", mode, stderr);
        mode = "a";
        if (GetConsoleWindow()) FreeConsole();
    }
    setvbuf(stderr, 0, _IONBF, 0);
    if (first) report_start();
}

int window_can_pick;

FILE *window_pick(int what)
{
    static WCHAR name[1024];
    OPENFILENAMEW o = { sizeof o };

    if (!win) return 0;                 /* a test, without a window */
    name[0] = 0;
    o.hwndOwner = win;
    o.lpstrFilter = what == PICK_ROM ? L"ROM set (kofxi.zip)\0*.zip\0All files\0*.*\0" : L"Disc image (*.iso)\0*.iso\0All files\0*.*\0";
    o.lpstrFile = name;
    o.nMaxFile = sizeof name / sizeof name[0];
    o.lpstrTitle = what == PICK_ROM ? L"Choose your ROM set: kofxi.zip" : L"Choose your PS2 disc image: The King of Fighters XI, Japan (SLPS-25660)";
#ifdef KOFXI_UNITED
    if (what == PICK_ROM && united->only_ready) {       /* NETPLAY asks */
        o.lpstrFilter = L"Zip files\0*.zip\0All files\0*.*\0";
        o.lpstrTitle = L"Choose your copy of the game: The King of Fighters XI, Atomiswave";
    }
#endif
    o.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_HIDEREADONLY | OFN_NOCHANGEDIR;
    return GetOpenFileNameW(&o) ? _wfopen(name, L"rb") : 0;
}

void window_rest(void) { Sleep(1); }
int window_ask(const char *text) { return MessageBoxA(win, text, "The King of Fighters XI", MB_YESNO | MB_ICONQUESTION) == IDYES; }
void window_error(const char *text) { MessageBoxA(win, text, "The King of Fighters XI", MB_ICONERROR); }

#ifdef KOFXI_UNITED
static void picture_now(void)
{
    HDC dc = GetDC(win);
    paint(dc);
    ReleaseDC(win, dc);
}

/* the card goes: what was made in it goes first */
static void let_go(void)
{
    gpu_close();
    card_on = 0;
}

/* this one draws with the PS2 version's card, in its window. If it cannot, the processor draws it, and the other shows it */
static void make(int with_card)
{
    int i;

    win = united->window;
    let_go();
    for (i = 0; i < OVERS; i++) over[i].fresh = 1;
    card_on = with_card && united->drawing != DRAW_SOFTWARE && gpu_open(win);
    if (!card_on) gfx_here();
}

/* the options say another card, or the one there was has stopped */
static void another_card(int stopped)
{
    let_go();
    if (stopped && united->drawing == DRAW_OPENGL) { make(0); return; }     /* there is none after it */
    united->again(stopped, options.renderer, options.card);         /* said here: online, kofxi.ini is not written */
    make(1);
}

static int fresh_here;                  /* frames in which what was pressed in the other version may be held still */
void window_hide(void)
{
    if (pads_on) { pads_close(); pads_on = 0; }
    menu_up = 0;
}

void window_again(void)
{
    void gl_here(void);
    int i;

    options.fullscreen = full;
    fresh_here = 3;
    key_out = key_in;
    memset(&mouse, 0, sizeof mouse);
    if (!card_on || win != united->window) make(1);
    gl_here();
    gpu_present();                      /* the v-sync is the window's: the other version may have left its own */
    for (i = 0; i < OVERS; i++) over[i].fresh = 1;
    show_pointer();
    window_apply();
}
#else
/* A graphics driver may bring the program down when it starts, every time. While it starts there is a file
 * that says so: if it is there at the beginning, it did, and the processor shows the picture. */
static void leaving(void) { if (proving) remove(STARTING); }

static int guarded_open(void)
{
    FILE *f;
    int ok;

    if (options.renderer == DRAW_SOFTWARE) return 0;
    if (!win_before && (f = fopen(STARTING, "r"))) {
        fclose(f);
        remove(STARTING);
        fprintf(stderr, "the graphics card brought the game down when it started: SOFTWARE from now on\n");
        options.renderer = DRAW_SOFTWARE;
        options_save();
        return 0;
    }
    if (!win_before) atexit(leaving);
    if ((f = fopen(STARTING, "w"))) fclose(f);
    ok = gpu_open(win);
    proving = ok ? 30 : 0;
    if (!ok) remove(STARTING);
    return ok;
}

/* who shows the picture in the window there is. SDL puts itself in the way of the messages: proc() goes
 * before it. It wants them with wide text, so this window's are. */
static void who_shows(int with_card)
{
    int i;

    gpu_close();
    under = DefWindowProcW;
    SetWindowLongPtrW(win, GWLP_WNDPROC, (LONG_PTR)DefWindowProcW);
    for (i = 0; i < OVERS; i++) over[i].fresh = 1;
    SetWindowLongW(win, GWL_STYLE, GetWindowLongW(win, GWL_STYLE) | WS_OVERLAPPEDWINDOW);       /* what SDL has to find */
    card_on = with_card && guarded_open();
    frame_as_it_is();
    if (!card_on) gfx_here();
    win_before = 1;
    under = (WNDPROC)SetWindowLongPtrW(win, GWLP_WNDPROC, (LONG_PTR)proc);
}

/* the window: the first one, or another in its place */
static void new_window(void)
{
    HINSTANCE h = GetModuleHandleA(0);
    RECT r;

    size(&r);
    win = CreateWindowW(CLASS, L"The King of Fighters XI", WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT,
                        r.right - r.left, r.bottom - r.top, 0, 0, h, 0);
    if (!win) return;
    /* the small icon, for the title bar: drawn for its size */
    SendMessageA(win, WM_SETICON, ICON_SMALL, (LPARAM)LoadImageA(h, MAKEINTRESOURCEA(1), IMAGE_ICON,
                 GetSystemMetrics(SM_CXSMICON), GetSystemMetrics(SM_CYSMICON), 0));
}

static void picture_now(void)
{
    HDC dc = GetDC(win);
    paint(dc);
    ReleaseDC(win, dc);
}

/* another window in the place of the one there is, without the animations of one that opens and one that
 * closes. It gives the old one, to be destroyed when the new one has its picture */
static HWND replace_window(void)
{
    typedef HRESULT (WINAPI *SETDWM)(HWND, DWORD, const void *, DWORD);
    HMODULE dwm;
    SETDWM set;
    HWND old = win;
    BOOL yes = TRUE;
    int was_full = full;

    if (!full) GetWindowPlacement(win, &place);
    new_window();
    if (!win) { win = old; return 0; }
    if ((dwm = LoadLibraryA("dwmapi.dll")) && (set = (SETDWM)(void *)GetProcAddress(dwm, "DwmSetWindowAttribute"))) {
        set(old, 3, &yes, sizeof yes);          /* DWMWA_TRANSITIONS_FORCEDISABLED */
        set(win, 3, &yes, sizeof yes);
    }
    SetWindowPlacement(win, &place);
    if (was_full) {
        full = 0;
        replacing = 1;
        toggle_full();
        replacing = 0;
    }
    ShowWindow(win, SW_SHOW);
    gpu_took = 0;
    return old;
}

/* Changes who shows the picture. The window stays if it can: what SDL, OpenGL or Windows has drawn in is of
 * no use to the others. */
static void make(int with_card)
{
    HWND old;

    if (!win) {
        new_window();
        if (!win) return;
        if (options.fullscreen) {       /* before it is seen, not to open as a window first */
            toggle_full();
            place.showCmd = options.maximized ? SW_SHOWMAXIMIZED : SW_SHOWNORMAL;
        }
        ShowWindow(win, options.maximized && !full ? SW_SHOWMAXIMIZED : SW_SHOW);
        SetForegroundWindow(win);
    }
    who_shows(with_card);
    while (!card_on && gpu_took) {
        with_card = with_card && gpu_again;
        if (!(old = replace_window())) return;
        who_shows(with_card);
        if (card_on) {
            RECT r;
            GetClientRect(win, &r);
            gpu_show(r.right, r.bottom);
        } else {
            picture_now();
        }
        SetForegroundWindow(win);
        DestroyWindow(old);
    }
}
#endif

#ifdef KOFXI_UNITED
void window_apply(void)
{
    static int started, renderer, card, present, wide;

    if (started && !fresh_here) {       /* and not what was changed in the other version */
        if (renderer != options.renderer || card != options.card) another_card(0);
        if (present != options.present) united->present(options.present), gpu_present();
        if (wide != options.wide) united->shape(options.wide);
    }
    started = 1;
    renderer = options.renderer; card = options.card; present = options.present; wide = options.wide;
    if (options.fullscreen != full) toggle_full();
}

int window_open(void)
{
    HMODULE x;

    CloseHandle(CreateThread(0, 65536, sound_open, 0, STACK_SIZE_PARAM_IS_A_RESERVATION, 0));
    if (!(x = LoadLibraryA("xinput1_4.dll")) && !(x = LoadLibraryA("xinput1_3.dll"))) x = LoadLibraryA("xinput9_1_0.dll");
    /* the one that also tells the GUIDE button has a number but no name */
    if (x && !(xinput = (void *)GetProcAddress(x, (LPCSTR)100))) xinput = (void *)GetProcAddress(x, "XInputGetState");
    timeBeginPeriod(1);
    united->message = heard;
    united->let_go = let_go;
    window_again();
    window_can_pick = 1;
    return 1;
}
#else
void window_apply(void)
{
    static int before = -1, started, renderer, card, present;
    RECT r;

    console_apply();
    if (started && (renderer != options.renderer || (card_on && card != options.card))) make(1);
    else if (card_on && present != options.present) gpu_present();
    started = 1;
    renderer = options.renderer; card = options.card; present = options.present;
    if (options.fullscreen != full) toggle_full();
    if (before >= 0 && before != options.scale * 2 + options.wide && !full) {
        if (IsZoomed(win)) ShowWindow(win, SW_RESTORE);
        options.window_w = options.window_h = options.maximized = 0;
        size(&r);
        SetWindowPos(win, 0, 0, 0, r.right - r.left, r.bottom - r.top, SWP_NOMOVE | SWP_NOZORDER);
    }
    if (!full) before = options.scale * 2 + options.wide;
}

int window_open(void)
{
    WNDCLASSW c = { 0 };
    HMODULE x;
    HMODULE user = GetModuleHandleA("user32.dll");
    BOOL (WINAPI *aware)(void) = (void *)GetProcAddress(user, "SetProcessDPIAware");


    if (aware) aware();
    c.lpfnWndProc = DefWindowProcW;
    c.hbrBackground = GetStockObject(BLACK_BRUSH);
    c.hInstance = GetModuleHandleA(0);
    c.hCursor = LoadCursorA(0, (LPCSTR)IDC_ARROW);
    c.hIcon = LoadIconA(c.hInstance, MAKEINTRESOURCEA(1));      /* res/kofxi.rc */
    c.lpszClassName = CLASS;
    RegisterClassW(&c);
    console_apply();                    /* what the card says goes to it */
    CloseHandle(CreateThread(0, 65536, sound_open, 0, STACK_SIZE_PARAM_IS_A_RESERVATION, 0));
    make(1);
    if (!(x = LoadLibraryA("xinput1_4.dll")) && !(x = LoadLibraryA("xinput1_3.dll"))) x = LoadLibraryA("xinput9_1_0.dll");
    /* the one that also tells the GUIDE button has a number but no name */
    if (x && !(xinput = (void *)GetProcAddress(x, (LPCSTR)100))) xinput = (void *)GetProcAddress(x, "XInputGetState");
    timeBeginPeriod(1);
    window_can_pick = win != 0;
    window_apply();
    if (CONSOLE) SetUnhandledExceptionFilter(crash);
    return win != 0;
}
#endif

void window_show(void)
{
    static LARGE_INTEGER hz, next, second;
    static int frames, fps = -1, ping = -1, slow;
    LARGE_INTEGER now;
    double from;
    RECT r;

    GetClientRect(win, &r);
    over_fps = options.show_fps && full ? fps : -1, over_ping = ping;
    from = report_clock();
#ifdef KOFXI_UNITED
    if (card_on && r.right && r.bottom && !gpu_show(r.right, r.bottom)) another_card(1);        /* minimized, there is nothing to show */
    if (!card_on) picture_now();
    united->shown();
#else
    if (card_on && !gpu_show(r.right, r.bottom)) make(0);
    if (proving && !--proving) remove(STARTING);
    if (!card_on) picture_now();
#endif
    report_spent(SPENT_CARD, from);
    if (!hz.QuadPart) {
        QueryPerformanceFrequency(&hz);
        QueryPerformanceCounter(&next);
    }
    frames++;
    QueryPerformanceCounter(&now);
    if (now.QuadPart - second.QuadPart >= hz.QuadPart) {
        static char title[80];
        if (second.QuadPart) {
            fps = (int)((frames * hz.QuadPart + (now.QuadPart - second.QuadPart) / 2) / (now.QuadPart - second.QuadPart));
            ping = net_ping();
            if (*net_says() && !net_plays()) snprintf(title, sizeof title, "The King of Fighters XI - %s", net_says());
            else if (!options.show_fps || full) snprintf(title, sizeof title, "The King of Fighters XI");
            else if (ping < 0) snprintf(title, sizeof title, "The King of Fighters XI - %d fps", fps);
            else snprintf(title, sizeof title, "The King of Fighters XI - %d fps, ping %d ms", fps, ping);
#ifdef KOFXI_UNITED
            united->title(title);
#else
            SetWindowTextA(win, title);
#endif
            if (card_on && !options.resolution && !options.speed && !window_paused && fps < 57 && gpu_most > 1) {     /* too much for this card */
                if (++slow >= 3) gpu_most--, slow = 0, fprintf(stderr, "the picture is drawn %d times the board's at most\n", gpu_most);
            } else slow = 0;
        }
        second = now;
        frames = 0;
    }
    next.QuadPart += (LONGLONG)(hz.QuadPart / 59.94 * net_pace());
    for (;;) {
        LONGLONG left;
        QueryPerformanceCounter(&now);
        left = next.QuadPart - now.QuadPart;
        if (left <= 0) break;
        if (left > hz.QuadPart / 500) Sleep(1);
    }
    if (now.QuadPart - next.QuadPart > hz.QuadPart / 10) next = now;    /* far behind: do not rush */
}

int window_key(void) { return key_out < key_in ? keys[key_out++ & 15] : 0; }

void window_key_name(int key, char *s, int size)
{
    static const struct { int key; const char *name; } names[] = {
        { VK_UP, "UP" }, { VK_DOWN, "DOWN" }, { VK_LEFT, "LEFT" }, { VK_RIGHT, "RIGHT" }, { VK_RETURN, "ENTER" },
        { VK_SPACE, "SPACE" }, { VK_TAB, "TAB" }, { VK_BACK, "BACKSPACE" }, { VK_SHIFT, "SHIFT" }, { VK_CONTROL, "CTRL" },
        { VK_INSERT, "INSERT" }, { VK_DELETE, "DELETE" }, { VK_HOME, "HOME" }, { VK_END, "END" }, { VK_PRIOR, "PAGE UP" },
        { VK_NEXT, "PAGE DOWN" }, { VK_CAPITAL, "CAPS LOCK" }, { VK_MULTIPLY, "NUM *" }, { VK_ADD, "NUM +" },
        { VK_SUBTRACT, "NUM -" }, { VK_DECIMAL, "NUM ." }, { VK_DIVIDE, "NUM /" }
    };
    int i;

    snprintf(s, size, "KEY %d", key);
    if ((key >= 'A' && key <= 'Z') || (key >= '0' && key <= '9')) snprintf(s, size, "%c", key);
    if (key >= VK_NUMPAD0 && key <= VK_NUMPAD9) snprintf(s, size, "NUM %d", key - VK_NUMPAD0);
    if (key >= VK_F1 && key <= VK_F24) snprintf(s, size, "F%d", key - VK_F1 + 1);
    for (i = 0; i < (int)(sizeof names / sizeof names[0]); i++) if (names[i].key == key) snprintf(s, size, "%s", names[i].name);
}


unsigned long window_pad(int n)
{
    static int absent[4];               /* asking for a gamepad that is not there is slow: once a second */
    XSTATE s;
    unsigned long b;

    if (pads_on) {
        int slot = pads_slot(n);
        if (slot < 0 || !xinput) return pads_held(n);
        n = slot;
    }
    if (!xinput || n < 0 || n > 3) return 0;
    if (absent[n] && --absent[n]) return 0;
    if (xinput(n, &s)) { absent[n] = 60 + n; return 0; }
    b = s.pad.buttons;
    if (s.pad.ly > STICK_GOES) b |= PAD_UP;
    if (s.pad.ly < -STICK_GOES) b |= PAD_DOWN;
    if (s.pad.lx < -STICK_GOES) b |= PAD_LEFT;
    if (s.pad.lx > STICK_GOES) b |= PAD_RIGHT;
    if (s.pad.lt > 100) b |= PAD_LT;
    if (s.pad.rt > 100) b |= PAD_RT;
    return b;
}

unsigned long window_pressed[2];
unsigned char window_slots[2];

extern unsigned short g_scene_number;       /* 0x303: the fight */
void window_input(void)
{
    /* the board's bits. Its buttons are SHOT 1 to 5; the game's setup has A, C, E on the first row
     * and B, D on the second. And what each thing of the console's KEY SETTING is here (shots.h) */
    enum { A = 0x10, B = 0x80, C = 0x20, D = 0x100, E = 0x40, START = 0x8000 };
    static const unsigned long ways[4] = { 1, 2, 4, 8 };
    static const unsigned long shots[DOES_COUNT] = { 0, A, B, C, D, 0, E, A | B, A | C, B | D, C | D | E, C | E, 0 };
    static int before[2], released = 1;
    MSG m;
    int i, k, here, enter, any = 0;

    while (PeekMessageW(&m, 0, 0, 0, PM_REMOVE)) {
        TranslateMessage(&m);
        DispatchMessageW(&m);
    }
#ifdef KOFXI_UNITED
    if (united->closing()) { options_save(); exit(0); }
#endif
    static int failed;
    if (pads_on == options.only_xinput) {
        if (pads_on) { pads_close(); pads_on = 0; }
        else if (!failed && !(pads_on = pads_open())) failed = 1;
    }
    if (pads_on && !pads_read()) { pads_on = 0; failed = 1; }
    here = GetForegroundWindow() == win;
    {                                       /* what is written to the others is not for the game, nor the key that ends it */
        static int writing;
        if (talk_types()) writing = 1;
        else if (writing && !((GetAsyncKeyState(VK_RETURN) | GetAsyncKeyState(VK_ESCAPE)) & 0x8000)) writing = 0;
        if (writing) here = 0;
    }
    {                                       /* F1 always opens the menu, whichever window Windows sends the keys to */
        static int f1;
        int now = GetAsyncKeyState(VK_F1);
        if (!here) now = 0;
#ifdef KOFXI_UNITED
        if (fresh_here) fresh_here--, now &= 0x8000, f1 = 1;     /* what was pressed in the other version is not for this one */
#endif
        if (now && !f1) keys[key_in++ & 15] = VK_F1;
        f1 = (now & 0x8000) != 0;
    }
    point_held = dummy_held = place_held = 0;
    enter = here && GetAsyncKeyState(VK_RETURN) & 0x8000 && !(GetAsyncKeyState(VK_MENU) & 0x8000);
    for (i = 0; i < 2; i++) for (k = 0; k < DO_COUNT; k++) if (options.key[i][k] == VK_RETURN) enter = 0;
    for (i = 0; i < 2; i++) {
        unsigned long p = window_pad(!i && net_on() ? shot_device() : options.device[i] - 1), b = p & 15;
        int coin = 0, taunt = 0, slots = 0;

        for (k = 0; k < DO_COUNT; k++) {
            if (k == DO_POINT) { if (p & options.pad[i][k]) point_held = 1; continue; }
            if (k == DO_PLACE) { if (p & options.pad[i][k]) place_held = 1; continue; }
            if (k == DO_TAPE) { if (p & options.pad[i][k]) dummy_held = 1; continue; }
            if ((k >= DO_A && p & options.pad[i][k]) ||
                (here && options.key[i][k] && GetAsyncKeyState(options.key[i][k]) & 0x8000)) {
                if (k < DO_A) b |= ways[k];
                else if (k == DO_START) b |= START;
                else if (k == DO_COIN) { coin = 1; b |= 0x10000; }
                else for (int slot = 0; slot < SLOTS; slot++) if (shot_slots[slot] == k) {
                    b |= shots[options.does[i][slot]], slots |= 1 << slot;
                    if (options.does[i][slot] == DOES_TAUNT) taunt = 1;
                }
            }
        }
        if (!i && enter) b |= enter_picks(0) ? A : START;           /* what one tries first */
        b = window_lever(i, b);
        if (b || coin || taunt) any = 1;
        if (released && coin && !before[i] && port_coin[i] < 9) port_coin[i]++;
        before[i] = coin;
        port_pad[i] = window_pressed[i] = b, window_slots[i] = slots;
        if (taunt && g_scene_number == 0x303 && (net_on() || training_people() >> i & 1)) port_pad[i] |= START;     /* in the fight START is that; anywhere else it would be START */
    }
    /* what was pressed in the menu is not for the game: not until all is let go */
    if (window_passes) released = 1, window_passes = 0;
    else if (window_paused) released = 0;
    else if (!any) released = 1;
    port_switch = 0;
    if (here && GetAsyncKeyState(VK_F2) & 0x8000) port_switch |= SWITCH_TEST;
    if (here && GetAsyncKeyState(VK_F3) & 0x8000) port_switch |= SWITCH_SERVICE;
    if (!released) port_pad[0] = port_pad[1] = port_switch = 0;
}
