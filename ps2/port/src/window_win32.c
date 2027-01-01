/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* window_win32.c - Windows: the window (OpenGL, or GDI where there is none), the controls and the time of each frame */
#ifdef _WIN32
#include <windows.h>
#include <commdlg.h>
#include <mmsystem.h>
#include <GL/gl.h>
#include <stdio.h>
#include <string.h>
#include "lever.h"
#include "port.h"
#include "options.h"
#include "graphics.h"
#include "shots.h"
#include "over.h"
#include "menu.h"
#include "swap.h"
#include "update.h"
#include "pads.h"
#include "window.h"
#include "portraits.h"
#include "curtain.h"
#include "hd.h"
#include "netplay.h"
#include "hall.h"
#include "watch.h"
#include "place.h"
#include "dummy.h"
#include "point.h"
#ifdef WITH_ARCADE
#include "united.h"
#endif

#define TITLE "The King of Fighters XI"
#ifndef GL_CLAMP_TO_EDGE
#define GL_CLAMP_TO_EDGE 0x812F
#endif
#ifndef GL_BGRA
#define GL_BGRA 0x80E1
#endif

extern u32 gs_picture[], gs_width, gs_height;
extern u16 port_pad[2];

typedef struct { WORD buttons; BYTE lt, rt; SHORT lx, ly, rx, ry; } XPAD;
typedef struct { DWORD packet; XPAD pad; } XSTATE;
static DWORD (WINAPI *xinput)(DWORD, XSTATE *);
#define SHAPE(h) (options.wide ? (h) * 16 / 9 : (h) * 4 / 3)
static HWND win;
static HDC dc;
static HGLRC gl;
static GLuint tex;
static volatile int full, closing, menu_shown;
static int sound_gaps, fps_now = -1;
static volatile int keys[16], key_in, key_out;      /* the window's thread writes, the game's reads */
static MOUSE mouse;
static char card_name[180];
static int sdl, chosen, drawing;                    /* Vulkan or Direct3D 12 draws and shows (card_sdl.c); what the option said */
static int holding, released = 1;           /* the game waits; what was pressed in the menu has been let go */
static WINDOWPLACEMENT place = { sizeof place };
static volatile LONG change;                /* to the other version */
#ifdef WITH_ARCADE
static UNITED u;                            /* the arcade version: it draws in this window, with this card */
#define ARCADE_LETS_GO() (u.let_go ? u.let_go() : (void)0)      /* before the card goes: it has things of its own there */
#else
#define ARCADE_LETS_GO()
#endif

static void toggle(void)
{
    DWORD style = GetWindowLongA(win, GWL_STYLE);
    MONITORINFO m = { sizeof m };

    full = !full;
    if (full) {
        GetWindowPlacement(win, &place);
        GetMonitorInfoA(MonitorFromWindow(win, MONITOR_DEFAULTTONEAREST), &m);
        SetWindowLongA(win, GWL_STYLE, style & ~WS_OVERLAPPEDWINDOW);
        SetWindowPos(win, HWND_TOP, m.rcMonitor.left, m.rcMonitor.top, m.rcMonitor.right - m.rcMonitor.left, m.rcMonitor.bottom - m.rcMonitor.top, SWP_NOOWNERZORDER | SWP_FRAMECHANGED);
    } else {
        SetWindowLongA(win, GWL_STYLE, style | WS_OVERLAPPEDWINDOW);
        SetWindowPlacement(win, &place);
        SetWindowPos(win, 0, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOOWNERZORDER | SWP_FRAMECHANGED);
    }
    options.fullscreen = full;
#ifdef WITH_ARCADE
    u.full = full;
#endif
}

/* Another renderer needs another window: Windows does not let one go from Vulkan or Direct3D to OpenGL. So that it is not seen, what is
 * on the screen stays there as a picture until the new one has shown some of its own. */
static HWND cover;
static volatile HWND drawn_in;              /* the window that has had a picture of the game */
static int covered;
static double opened;
double window_clock(void);
static void at_once(HWND w)                 /* it comes and goes without Windows' animation */
{
    static HRESULT (WINAPI *set)(HWND, DWORD, const void *, DWORD);
    BOOL yes = 1;

    if (!set) set = (void *)GetProcAddress(LoadLibraryA("dwmapi.dll"), "DwmSetWindowAttribute");
    if (set) set(w, 3, &yes, sizeof yes);   /* DWMWA_TRANSITIONS_FORCEDISABLED */
}
static void cover_it(HWND w)
{
    RECT r;
    HDC screen = GetDC(0), to = CreateCompatibleDC(screen);
    HBITMAP map;
    HGDIOBJ old;

    GetWindowRect(w, &r);
    r.right -= r.left, r.bottom -= r.top;
    if (!IsIconic(w) && (map = CreateCompatibleBitmap(screen, r.right, r.bottom))) {
        old = SelectObject(to, map);
        BitBlt(to, 0, 0, r.right, r.bottom, screen, r.left, r.top, SRCCOPY);
        SelectObject(to, old);
        cover = CreateWindowExA(WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, "STATIC", 0, WS_POPUP | SS_BITMAP, r.left, r.top, r.right, r.bottom, 0, 0, GetModuleHandleA(0), 0);
        if (cover) {
            at_once(cover);
            SendMessageA(cover, STM_SETIMAGE, IMAGE_BITMAP, (LPARAM)map);
            SetWindowPos(cover, HWND_TOPMOST, r.left, r.top, r.right, r.bottom, SWP_NOACTIVATE | SWP_SHOWWINDOW);
            UpdateWindow(cover);
            SetWindowLongPtrA(cover, GWLP_USERDATA, (LONG_PTR)map);
        } else DeleteObject(map);
    }
    DeleteDC(to), ReleaseDC(0, screen);
}
static void uncover(void)
{
    HBITMAP map;

    if (!cover) return;
    map = (HBITMAP)GetWindowLongPtrA(cover, GWLP_USERDATA);
    DestroyWindow(cover), cover = 0;
    DeleteObject(map);
}

void window_quit(void) { port_save_closes(), options_save(); exit(0); }
void window_again(void) { holding = released = 0, port_save_closes(), options_save(), port_restart(); }
/* who started this program (a frontend) goes on when it ends: it stays until the other one does */
static int until_it_ends(HANDLE process)
{
    DWORD code = 1;

    WaitForSingleObject(process, INFINITE);
    GetExitCodeProcess(process, &code);
    return code;
}
void window_other(void)
{
    STARTUPINFOW s = { sizeof s };
    PROCESS_INFORMATION p;

    if (!port_elsewhere) options_save();        /* the arcade version has saved them already, and it knows more of what is of both */
    ini_wait();
    SetEnvironmentVariableA("KOFXI_SAME_LOG", "1");
    if (!CreateProcessW(update_program(), GetCommandLineW(), 0, 0, 0, 0, 0, port_from[0] ? port_from : 0, &s, &p)) { port_log("the new version does not start: %lu\n", GetLastError()); return; }
    fclose(stderr);                             /* the log is the other one's now */
    ShowWindow(win, SW_HIDE);
    ExitProcess(until_it_ends(p.hProcess));
}
static int pointer_seen(void)
{
#ifdef WITH_ARCADE
    if (port_elsewhere) return u.pointer;
#endif
    return menu_shown;
}
static LRESULT CALLBACK proc(HWND w, UINT msg, WPARAM a, LPARAM b)
{
    int first = !(b & 1 << 30);

#ifdef WITH_ARCADE
    if (port_elsewhere && w == win && u.message && u.message(msg, a, b)) return 0;
#endif
    switch (msg) {
    case WM_CLOSE: if (closing++) ExitProcess(0); return 0;     /* the game sees it; if it does not, the second time */
    case WM_APP: SetWindowTextA(w, (char *)b); return 0;
    case WM_APP + 4:                        /* it is seen again. Wine gives no more keys to one in full screen that was hidden, unless its frame changes */
        if (full && GetProcAddress(GetModuleHandleA("ntdll.dll"), "wine_get_version")) toggle(), ShowWindow(w, a), toggle(); else ShowWindow(w, a);
        SetForegroundWindow(w), SetFocus(w);
        return 0;
    case WM_APP + 1: if (full != (int)a) toggle(); return 0;
    case WM_APP + 2: {                      /* its other shape: as high as it is, if the screen lets it */
        RECT r, screen;
        MONITORINFO m = { sizeof m };
        int h, wide, frame_w, frame_h;
        if (IsZoomed(w)) ShowWindow(w, SW_RESTORE);
        GetWindowRect(w, &screen), GetClientRect(w, &r);
        frame_w = screen.right - screen.left - r.right, frame_h = screen.bottom - screen.top - r.bottom, h = r.bottom;
        GetMonitorInfoA(MonitorFromWindow(w, MONITOR_DEFAULTTONEAREST), &m);
        wide = m.rcWork.right - m.rcWork.left - frame_w;
        if (SHAPE(h) > wide) h = options.wide ? wide * 9 / 16 : wide * 3 / 4;
        SetWindowPos(w, 0, screen.left + SHAPE(h) + frame_w > m.rcWork.right ? m.rcWork.right - SHAPE(h) - frame_w : screen.left, screen.top, SHAPE(h) + frame_w, h + frame_h, SWP_NOZORDER);
        return 0;
    }
    case WM_APP + 3: {                      /* another in its place */
        RECT r;
        GetWindowRect(w, &r);
        win = CreateWindowA("kofxi", TITLE, GetWindowLongA(w, GWL_STYLE) & ~WS_VISIBLE, r.left, r.top, r.right - r.left, r.bottom - r.top, 0, 0, GetModuleHandleA(0), 0);
        if (full)                           /* a new window has a frame, whatever it is told */
            SetWindowLongA(win, GWL_STYLE, GetWindowLongA(win, GWL_STYLE) & ~WS_OVERLAPPEDWINDOW),
            SetWindowPos(win, HWND_TOP, r.left, r.top, r.right - r.left, r.bottom - r.top, SWP_NOOWNERZORDER | SWP_FRAMECHANGED);
        at_once(w), at_once(win);
        ShowWindow(win, IsZoomed(w) ? SW_SHOWMAXIMIZED : SW_SHOW), UpdateWindow(win), SetForegroundWindow(win), DestroyWindow(w);
        return 0;
    }
    case WM_APP + 5: if (a) cover_it(w); else uncover(); return 0;
    case WM_ERASEBKGND:                     /* black until there is a picture; Windows would leave it white */
        if (w != drawn_in) { RECT r; GetClientRect(w, &r), FillRect((HDC)a, &r, GetStockObject(BLACK_BRUSH)); }
        return 1;
    case WM_SYSKEYDOWN:
        if (a == VK_RETURN && first) toggle();
        if (a == VK_F4) PostMessageA(w, WM_CLOSE, 0, 0);
        if (a == VK_F10 && first) keys[key_in & 15] = a, key_in++;
        return 0;
    case WM_SYSCHAR: return 0;
    case WM_KEYDOWN:
        if (a == 'V' && GetKeyState(VK_CONTROL) & 0x8000) { if (first) keys[key_in & 15] = KEY_PASTE, key_in++; return 0; }
        if (netplay_types() && (a == VK_SPACE || (a >= '0' && a <= 'Z') || (a >= VK_NUMPAD0 && a <= VK_DIVIDE) || a >= VK_OEM_1)) return 0;     /* it comes as a letter */
        if (a == VK_F11) { if (first) toggle(); }
        else if (first || (a >= VK_LEFT && a <= VK_DOWN) || a == VK_F12 || (a == VK_BACK && netplay_types())) keys[key_in & 15] = a, key_in++;       /* these repeat */
        return 0;
    case WM_CHAR:                           /* what his own keyboard writes: | is not in the same place in all of them */
        if (netplay_types() && ((a >= ' ' && a <= '~') || (a > 0xA0 && a < 256))) keys[key_in & 15] = KEY_TYPED | a, key_in++;
        return 0;
    case WM_SIZE:
        if (!full && a != SIZE_MINIMIZED && LOWORD(b) && HIWORD(b)) {
            options.maximized = a == SIZE_MAXIMIZED;
            if (a == SIZE_RESTORED) options.window_w = LOWORD(b), options.window_h = HIWORD(b);
        }
        break;
    case WM_SETCURSOR: if (LOWORD(b) == HTCLIENT && full && !pointer_seen()) { SetCursor(0); return 1; } break;
    case WM_MOUSEMOVE:
        mouse.x = (short)LOWORD(b), mouse.y = (short)HIWORD(b);
        break;
    case WM_LBUTTONDOWN: mouse.left = 1; break;
    case WM_RBUTTONDOWN: mouse.right = 1; break;
    case WM_MOUSEWHEEL: mouse.wheel += (short)HIWORD(a) > 0 ? 1 : -1; break;
    case WM_SYSCOMMAND: if ((a & 0xFFF0) == SC_SCREENSAVE || (a & 0xFFF0) == SC_MONITORPOWER || (a & 0xFFF0) == SC_KEYMENU) return 0;
    }
    return DefWindowProcA(w, msg, a, b);
}

/* A laptop with two cards: which one. NVIDIA's and AMD's drivers look for these two names in the program, and just finding them is enough
 * for some; Windows, for what its own settings page keeps for each program (Display > Graphics), which may be read as the program
 * starts. A profile for this program in the driver's panel is above it all. */
__declspec(dllexport) DWORD NvOptimusEnablement = 1;
__declspec(dllexport) int AmdPowerXpressRequestHighPerformance = 1;

static void hide_the_names(void)            /* no exports from here on; before opengl32 brings the driver */
{
    char *base = (char *)GetModuleHandleA(0);
    IMAGE_NT_HEADERS *nt = (void *)(base + ((IMAGE_DOS_HEADER *)base)->e_lfanew);
    IMAGE_DATA_DIRECTORY *d = &nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT];
    DWORD old;

    NvOptimusEnablement = AmdPowerXpressRequestHighPerformance = 0;
    if (!VirtualProtect(d, sizeof *d, PAGE_READWRITE, &old)) return;
    d->VirtualAddress = d->Size = 0;
    VirtualProtect(d, sizeof *d, old, &old);
    port_log("the drivers' names are %s\n", GetProcAddress((HMODULE)base, "NvOptimusEnablement") ? "still there" : "hidden");
}

static void which_card(void)
{
    static const char *names[] = { "auto (the best)", "integrated", "dedicated" };
    const WCHAR *want = options.card == 1 ? L"GpuPreference=1;" : L"GpuPreference=2;";
    WCHAR exe[MAX_PATH], now[64] = L"";
    DWORD n = GetModuleFileNameW(0, exe, MAX_PATH), size = sizeof now - 2, kind = 0, i;
    DISPLAY_DEVICEA d = { sizeof d };
    char seen[8][128];
    int cards = 0, c, changed = 0;
    HKEY k;

    if (n && n < MAX_PATH && !RegCreateKeyExW(HKEY_CURRENT_USER, L"Software\\Microsoft\\DirectX\\UserGpuPreferences", 0, 0, 0, KEY_SET_VALUE | KEY_QUERY_VALUE, 0, &k, 0)) {
        if (RegQueryValueExW(k, exe, 0, &kind, (BYTE *)now, &size) || kind != REG_SZ || wcscmp(now, want))
            changed = !RegSetValueExW(k, exe, 0, REG_SZ, (const BYTE *)want, (wcslen(want) + 1) * sizeof(WCHAR));
        RegCloseKey(k);
    }
    if (changed && options.renderer == BY_OPENGL && !GetEnvironmentVariableA("KOFXI_AGAIN", 0, 0)) {     /* once more, to start with it */
        STARTUPINFOW s = { sizeof s };
        PROCESS_INFORMATION p;
        SetEnvironmentVariableA("KOFXI_AGAIN", "1");
        SetEnvironmentVariableA("KOFXI_SAME_LOG", "1");
        if (CreateProcessW(exe, GetCommandLineW(), 0, 0, 0, 0, 0, port_from[0] ? port_from : 0, &s, &p)) fclose(stderr), ExitProcess(until_it_ends(p.hProcess));
    }
    port_log("graphics card: %s%s\n", names[options.card], GetEnvironmentVariableA("KOFXI_AGAIN", 0, 0) ? ", just changed" : "");
    SetEnvironmentVariableA("KOFXI_AGAIN", 0);
    for (i = 0; EnumDisplayDevicesA(0, i, &d, 0) && cards < 8; i++) {
        int screen = !!(d.StateFlags & DISPLAY_DEVICE_ATTACHED_TO_DESKTOP);
        for (c = 0; c < cards && strcmp(seen[c], d.DeviceString); c++) {}
        if (c < cards && !screen) continue;
        if (c == cards) strcpy(seen[cards++], d.DeviceString);
        port_log("   there is %s%s\n", d.DeviceString, screen ? ", with a screen" : "");
    }
    if (options.card == 1) hide_the_names();
}

/* the window there is cannot be drawn on by anybody else once a card has: another one in its place (in its thread, WM_APP + 3) */
static void another_window(void)
{
    ReleaseDC(win, dc);
    SendMessageA(win, WM_APP + 3, 0, 0);
    dc = GetDC(win);
}

static int with_gl(int draw)                /* OpenGL draws the game, or only shows what the processor has drawn */
{
    PIXELFORMATDESCRIPTOR p = { sizeof p, 1, PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER, PFD_TYPE_RGBA, 24 };
    int n = ChoosePixelFormat(dc, &p);

    static HGLRC kept;                      /* it stays when another card draws: it has all that is made only once */
    int before = kept != 0;

    if (!n || !SetPixelFormat(dc, n, &p) || (!kept && !(kept = wglCreateContext(dc)))) return 0;
    if (!wglMakeCurrent(dc, kept)) {
        if (!before) wglDeleteContext(kept), kept = 0;
        return 0;
    }
    gl = kept;
    if (!tex) glGenTextures(1, &tex);
    glBindTexture(GL_TEXTURE_2D, tex);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, 1024, 512, 0, GL_RGBA, GL_UNSIGNED_BYTE, 0);
    while (glGetError()) {}
    gs_card = draw && gl_open(options.resolution ? options.resolution : 1);
    if (draw && !gs_card) port_log("OpenGL cannot draw the game: error %u\n", (unsigned)glGetError());
    if (gs_card) snprintf(card_name, sizeof card_name, "OPENGL: %s", (const char *)glGetString(GL_RENDERER));
    port_log("%s by OpenGL %s: %s\n", gs_card ? "drawn" : "shown", (const char *)glGetString(GL_VERSION), (const char *)glGetString(GL_RENDERER));
    return 1;
}

/* A graphics driver may bring the program down when it starts, every time. While it starts there is a file that says so: if it is there at
 * the beginning, it did, and from then on another one draws. */
#define STARTING "kofxi-ps2.tmp"
static int proving;                         /* frames until the card is taken for good */
static void leaving(void) { if (proving) remove(STARTING); }
static void prove(int who)
{
    FILE *f = fopen(STARTING, "w");
    if (f) fprintf(f, "%d\n", who), fclose(f), proving = 30;
}

int window_renderer(void) { return chosen; }
static int card_was;                        /* options.card, of the one that draws */
static void card(int stopped)               /* who draws and shows. stopped: Vulkan or Direct3D 12 did, in the middle */
{
    FILE *f;
    int i, want;

    if (!stopped && (f = fopen(STARTING, "r"))) {
        int who = BY_AUTO;
        if (fscanf(f, "%d", &who) != 1) who = BY_AUTO;
        fclose(f), remove(STARTING);
        if (options.renderer == BY_AUTO || options.renderer == who) {
            options.renderer = who < BY_OPENGL ? BY_OPENGL : BY_SOFTWARE;
            port_log("the graphics card brought the game down when it started: from now on, %s\n", options.renderer == BY_OPENGL ? "OPENGL" : "SOFTWARE");
            options_save();
        }
    }
    { static int said; if (!said++) atexit(leaving); }
    want = chosen = options.renderer, card_was = options.card;
    for (i = BY_VULKAN; !stopped && i <= BY_DIRECT3D && !sdl; i++) if (want == BY_AUTO || want == i) {
        prove(i);
        sdl = sdl_open(win, i == BY_DIRECT3D, want == i, options.resolution ? options.resolution : 1);
        if (sdl) drawing = i;
        else if (sdl_took) another_window();
    }
    if (!sdl && want != BY_SOFTWARE) prove(BY_OPENGL);
    if (sdl) gs_card = 1, snprintf(card_name, sizeof card_name, "%s", sdl_name), port_log("drawn by %s\n", card_name);
    else if (!with_gl(want != BY_SOFTWARE)) port_log("no OpenGL: shown by Windows\n");
    if (!sdl) drawing = gs_card ? BY_OPENGL : BY_SOFTWARE;
    if (gs_card) gs_card_new();
    else if (proving) proving = 0, remove(STARTING);
}

static void another_card(void)
{
    int i;

    SendMessageA(win, WM_APP + 5, 1, 0), covered = 4;
    if (proving) proving = 0, remove(STARTING);         /* the one that goes did start */
    ARCADE_LETS_GO();
    if (sdl) sdl_none(), sdl = 0;
    if (gl) wglMakeCurrent(0, 0), gl = 0;
    gs_card = 0;
    another_window();
    card(0);
    for (i = 0; i < OVERS; i++) over[i].fresh = 1;
}
static void card_stopped(void)              /* Vulkan or Direct3D 12, in the middle */
{
    int i;

    port_log("the graphics card has stopped\n");
    ARCADE_LETS_GO();
    sdl_none(), sdl = gs_card = 0;
    another_window();
    card(1);
    for (i = 0; i < OVERS; i++) over[i].fresh = 1;
}
int window_restart(void)                    /* the option RENDERER, if it is another one now. 1: all that the card had is new */
{
    if (options.renderer == drawing || (options.renderer == BY_AUTO && drawing == BY_VULKAN)) chosen = options.renderer;     /* it is what draws now */
    if (options.renderer == chosen) return 0;
    another_card();
    return 1;
}

/* ---- the sound: a queue with a frame in each place ---- */
#define QUEUE 16
#define AHEAD 4                             /* frames kept waiting: 67 ms */
static HWAVEOUT volatile wave;               /* 0 until it is ready */
static WAVEHDR head[QUEUE];
static short queue[QUEUE][SOUND_MOST][2];

/* Windows may take more than half a second to wake the sound: it is done while the graphics card is made ready. The thread stays: some
 * drivers close what was opened by one that ends */
static HANDLE asked_for;
static volatile unsigned put_in, given;     /* frames: the ones asked for, and the ones that Windows has */
static DWORD WINAPI sound_open(void *p)
{
    HWAVEOUT w;
    double from = window_clock();
    WAVEFORMATEX f = { WAVE_FORMAT_PCM, 2, SOUND_RATE, SOUND_RATE * 4, 4, 16, 0 };
    int i;

    if (waveOutOpen(&w, WAVE_MAPPER, &f, 0, 0, CALLBACK_NULL)) return port_log("no sound card\n"), 0;
    for (i = 0; i < QUEUE; i++) {
        head[i].lpData = (char *)queue[i], head[i].dwBufferLength = sizeof queue[i];
        waveOutPrepareHeader(w, &head[i], sizeof head[i]);
        head[i].dwFlags |= WHDR_DONE;
    }
    if (!(asked_for = CreateEventA(0, 0, 0, 0))) return 0;
    MemoryBarrier();
    wave = w;
    port_log("the sound was ready in %.0f ms\n", window_clock() - from);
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
    h->dwBufferLength = n * 4, h->dwFlags &= ~WHDR_DONE;
    MemoryBarrier();
    put_in++;
    SetEvent(asked_for);
}
int window_sound(const short *data, int n)
{
    int i, waiting = 0;

    if (!wave || n > SOUND_MOST || placing || port_frames < port_fast || port_to_menu) return 0;
    if (options.speed) data = 0;            /* slower, there is not enough for all the time there is */
    if (data && curtain > 0 && !change) {   /* back from the other version: the music comes with the picture */
        static short low[SOUND_MOST][2];
        for (i = 0; i < n * 2; i++) low[0][i] = data[i] * (curtain < 1 ? 1 - curtain : 0);
        data = low[0];
    }
    for (i = 0; i < QUEUE; i++) if (!(head[i].dwFlags & WHDR_DONE)) waiting++;
    if (!waiting) for (i = 0, sound_gaps++; i < AHEAD - 1; i++) sound_put(0, n);
    if (waiting < AHEAD * 2 + 2) sound_put(data, n);
    /* a computer that cannot keep up: longer frames of sound, so that it goes on without gaps */
    return waiting < 2 ? SOUND_MOST - 802 : waiting < 3 ? 100 : waiting < AHEAD - 1 ? 2 : waiting > AHEAD + 1 ? -2 : 0;
}

static void computer(void)                  /* for the log */
{
    char name[100] = "?";
    DWORD size = sizeof name;
    HKEY k;
    MEMORYSTATUSEX m = { sizeof m };
    SYSTEM_INFO s;

    if (!RegOpenKeyExA(HKEY_LOCAL_MACHINE, "HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0", 0, KEY_READ, &k)) {
        if (RegQueryValueExA(k, "ProcessorNameString", 0, 0, (BYTE *)name, &size)) strcpy(name, "?");
        RegCloseKey(k);
    }
    name[sizeof name - 1] = 0;
    GlobalMemoryStatusEx(&m), GetSystemInfo(&s);
    port_log("%s, %lu threads, %u MB; screen %dx%d\n", name, s.dwNumberOfProcessors, (unsigned)(m.ullTotalPhys >> 20), GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN));
}

/* The window lives in a thread of its own: while somebody moves it, or just holds its title, Windows does not come back. */
static DWORD WINAPI window_life(void *ready)
{
    WNDCLASSA c = { CS_OWNDC, proc, 0, 0, GetModuleHandleA(0), LoadIconA(GetModuleHandleA(0), (char *)1), LoadCursorA(0, (char *)IDC_ARROW), 0, 0, "kofxi" };
    RECT r = { 0, 0, options.window_w >= 320 && options.window_h >= 240 ? options.window_w : SHAPE(720), options.window_w >= 320 && options.window_h >= 240 ? options.window_h : 720 };
    MSG m;

    RegisterClassA(&c);
    AdjustWindowRect(&r, WS_OVERLAPPEDWINDOW, 0);
    win = CreateWindowA("kofxi", TITLE, WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, r.right - r.left, r.bottom - r.top, 0, 0, c.hInstance, 0);
    if (win && (port_full >= 0 ? port_full : options.fullscreen)) {     /* before it is seen, not to open as a window first */
        at_once(win), toggle();
        place.showCmd = options.maximized ? SW_SHOWMAXIMIZED : SW_SHOWNORMAL;
        ShowWindow(win, SW_SHOW);
    } else if (win) ShowWindow(win, options.maximized ? SW_SHOWMAXIMIZED : SW_SHOW);
    if (win) UpdateWindow(win), SetForegroundWindow(win);
    SetEvent(ready);
    while (win && GetMessageA(&m, 0, 0, 0) > 0) TranslateMessage(&m), DispatchMessageA(&m);
    return 0;
}

/* for the log: what each part of the start takes */
void window_took(const char *what)
{
    static double before;
    double now = window_clock();

    if (!before) before = opened;
    if (now - before > 20) port_log("   %.0f ms: %s\n", now - before, what);
    before = now;
}

int window_open(void)
{
    HMODULE user = GetModuleHandleA("user32.dll");
    BOOL (WINAPI *aware)(void);
    HANDLE ready = CreateEventA(0, 0, 0, 0);

    *(FARPROC *)&aware = GetProcAddress(user, "SetProcessDPIAware");
    if (aware) aware();
    computer();
    which_card();
    CloseHandle(CreateThread(0, 65536, sound_open, 0, STACK_SIZE_PARAM_IS_A_RESERVATION, 0));
    {
        static const char *dlls[] = { "xinput1_4.dll", "xinput1_3.dll", "xinput9_1_0.dll" };
        HMODULE m;
        int i;
        for (i = 0; i < 3 && !xinput; i++) if ((m = LoadLibraryA(dlls[i]))) *(FARPROC *)&xinput = GetProcAddress(m, "XInputGetState");
    }
    timeBeginPeriod(1);
    CloseHandle(CreateThread(0, 262144, window_life, ready, STACK_SIZE_PARAM_IS_A_RESERVATION, 0));
    WaitForSingleObject(ready, INFINITE);
    if (!win) return 0;
    opened = window_clock();
    dc = GetDC(win);
    card(0);
    window_took("the graphics card");
    return 1;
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
    if (!ok) port_log("the picture in overlays cannot be read (%s)\n", !from ? "opening it" : !iw || !ih ? "its size" : !to ? "making room" : !g ? "to draw" : "drawing");
    return ok;
}

/* the menu and the rest, over the game; and the art, behind it */
static void layers(int from, int to, int sw, int sh)
{
    static GLuint text[OVERS];
    int i;

    for (i = from; i < to; i++) {
        LAYER *l = &over[i];
        int w = l->w * l->times, h = l->h * l->times;
        if (!l->dots) { l->fresh = 0; continue; }
        if (gl) {
            if (!text[i]) glGenTextures(1, &text[i]);
            glBindTexture(GL_TEXTURE_2D, text[i]);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST), glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
            if (l->fresh) glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, l->w, l->h, 0, GL_BGRA, GL_UNSIGNED_BYTE, l->dots);
            glEnable(GL_BLEND), glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            glViewport(l->x, sh - l->y - h, w, h);
            glBegin(GL_QUADS);
            glTexCoord2f(0, 1), glVertex2f(-1, -1), glTexCoord2f(1, 1), glVertex2f(1, -1), glTexCoord2f(1, 0), glVertex2f(1, 1), glTexCoord2f(0, 0), glVertex2f(-1, 1);
            glEnd();
            glDisable(GL_BLEND);
        } else {
            BITMAPINFO b = { { sizeof b.bmiHeader, l->w, -l->h, 1, 32, BI_RGB } };
            SetStretchBltMode(dc, COLORONCOLOR);
            StretchDIBits(dc, l->x, l->y, w, h, 0, 0, l->w, l->h, l->dots, &b, DIB_RGB_COLORS, SRCCOPY);
        }
        l->fresh = 0;
    }
}

static void swap(void) { swap_picture(dc, options.present, 0); }

/* 4:3, as wide or as high as the window lets it */
static void show(void)
{
    RECT r;
    int w, h, x, y;
    static int lost;

    GetClientRect(win, &r);
    if (!r.right || !r.bottom || !gs_width) return;
    if (!menu_shown && !holding && window_restart()) lost = 2;      /* RENDERER was changed: as the menu goes, for the reason below */
    if (r.right * 3 > r.bottom * 4) h = r.bottom, w = h * 4 / 3; else w = r.right, h = w * 3 / 4;
    x = (r.right - w) / 2, y = (r.bottom - h) / 2;
    over_frame(r.right, r.bottom, options.show_fps && full ? fps_now : -1);
    menu_draw(r.right, r.bottom);
    if (gs_card) {
        static int seen;
        int n = options.resolution ? options.resolution : (h + 479) / 480;
        card_flush();
        n = n < 1 ? 1 : !options.resolution && n > graphics_most() ? graphics_most() : n;
        if (!menu_shown && !holding && n != card_times()) {      /* it loses the pictures: not while the game waits, and the last one stays on the screen until there are new ones */
            if (seen) lost = 2;
            card_size(n);
        }
        seen = 1;
    }
    if (lost) { lost--; return; }
    if (sdl) {
        if (sdl_show(r.right, r.bottom, x, y, w, h)) return;
        card_stopped();
        return;
    }
    if (gl) {
        float wide = gs_card ? 640 : 1024, high = gs_card ? 480 : 512, at[4] = { gs_view[0] / wide, gs_view[1] / high, gs_view[2] / wide, gs_view[3] / high };
        unsigned picture = gs_card ? gl_picture() : tex;
        glViewport(0, 0, r.right, r.bottom);
        glClear(GL_COLOR_BUFFER_BIT);
        glEnable(GL_TEXTURE_2D);
        glColor4f(1, 1, 1, 1);
        layers(OVER_ART, OVER_ART + 1, r.right, r.bottom);
        glBindTexture(GL_TEXTURE_2D, picture);
        glViewport(x, y, w, h);
        if (!gs_card) glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, gs_width, gs_height > 512 ? 512 : gs_height, GL_RGBA, GL_UNSIGNED_BYTE, gs_picture);
        show_picture(w, h, gs_view[2] * (gs_card ? card_times() : 1), gs_view[3] * (gs_card ? card_times() : 1), at, gs_card ? card_times() : 1);
        layers(OVER_ART + 1, OVERS, r.right, r.bottom);
        swap();
    } else {
        struct { BITMAPINFOHEADER h; DWORD c[3]; } b = { { sizeof b.h, gs_width, -(LONG)gs_height, 1, 32, BI_BITFIELDS }, { 0xFF, 0xFF00, 0xFF0000 } };
        if (over[OVER_ART].dots) ExcludeClipRect(dc, x, y, x + w, y + h), layers(OVER_ART, OVER_ART + 1, r.right, r.bottom), SelectClipRgn(dc, 0);
        else PatBlt(dc, 0, 0, x, r.bottom, BLACKNESS), PatBlt(dc, x + w, 0, r.right - x - w, r.bottom, BLACKNESS);
        if (!over[OVER_ART].dots) PatBlt(dc, 0, 0, r.right, y, BLACKNESS), PatBlt(dc, 0, y + h, r.right, r.bottom - y - h, BLACKNESS);
        SetStretchBltMode(dc, options.filter > 1 ? HALFTONE : COLORONCOLOR);
        StretchDIBits(dc, x, y, w, h, gs_view[0], gs_view[1], gs_view[2], gs_view[3], gs_picture, (BITMAPINFO *)&b, DIB_RGB_COLORS, SRCCOPY);
        layers(OVER_ART + 1, OVERS, r.right, r.bottom);
    }
}

/* ---- keys, mouse and gamepads ---- */
void window_copy(const char *text)
{
    HGLOBAL g = GlobalAlloc(GMEM_MOVEABLE, strlen(text) + 1);
    if (!g) return;
    strcpy(GlobalLock(g), text);
    GlobalUnlock(g);
    if (!OpenClipboard(0)) { GlobalFree(g); return; }
    EmptyClipboard();
    if (!SetClipboardData(CF_TEXT, g)) GlobalFree(g);
    CloseClipboard();
}
int window_paste(char *text, int size)
{
    HGLOBAL g;
    const char *s;
    *text = 0;
    if (!OpenClipboard(0)) return 0;
    if ((g = GetClipboardData(CF_TEXT)) && (s = GlobalLock(g))) snprintf(text, size, "%s", s), GlobalUnlock(g);
    CloseClipboard();
    return *text != 0;
}
int window_key(void) { return key_out != key_in ? key_in - key_out > 16 ? (key_out = key_in, 0) : keys[key_out++ & 15] : 0; }
void window_mouse(MOUSE *m) { *m = mouse; mouse.left = mouse.right = mouse.wheel = 0; }
void window_cursor(int menu) { menu_shown = menu; PostMessageA(win, WM_SETCURSOR, (WPARAM)win, HTCLIENT); }
void window_apply(void)
{
    static int before = -1, present;

    if (sdl && present != options.present) sdl_present();
    present = options.present;
    if (options.fullscreen != full) PostMessageA(win, WM_APP + 1, options.fullscreen, 0);
    if (before >= 0 && before != options.wide && !options.fullscreen) PostMessageA(win, WM_APP + 2, 0, 0);
    before = options.wide;
}
const char *window_card(void) { return gs_card ? card_name : 0; }
double window_clock(void)
{
    LARGE_INTEGER t, f;
    QueryPerformanceCounter(&t), QueryPerformanceFrequency(&f);
    return t.QuadPart * 1000.0 / f.QuadPart;
}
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

static int pads_on;                         /* through SDL; if not, only XInput, here */

unsigned long window_pad(int n)
{
    static int absent[4];                   /* asking for a gamepad that is not there is slow: once a second */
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

/* of two opposite directions, what the game gets: as the arcade port */
static unsigned lever(int player, unsigned b)
{
    static const unsigned both[2] = { 0x50, 0xA0 };
    static unsigned before[2], last[2];     /* last: of each pair, the one that came last */
    static LEVER levers[2];
    unsigned was = before[player], fresh = b & ~was;
    int i;

    before[player] = b & 0xF0;
    for (i = 0; i < 2; i++) {
        unsigned pair = both[i];
        if ((fresh & pair) == pair) last[player] &= ~pair;      /* both in the same frame: neither */
        else if (fresh & pair) last[player] = (last[player] & ~pair) | (fresh & pair);
        if ((b & pair) != pair) continue;
        b &= ~pair;
        if (options.socd == 1 && !i) b |= 0x10;
        if (options.socd == 2) b |= last[player] & pair;
    }
    return lever_passes(&levers[player], b, 0x40, 0x80, 0x20);
}

unsigned window_pressed[2];
unsigned char window_slots[2];

static void controls(void)
{
    /* the console's bits. A square, B cross, C triangle, D circle, E R1: as the game has them */
    static const u16 bits[DO_COUNT] = { 0x10, 0x40, 0x80, 0x20, 0x8000, 0x4000, 0x1000, 0x2000, 0x800, 8, 1, 0x400, 0x100, 0x200, 0, 0, 0 };
    static const u8 ways[4] = { 0x10, 0x40, 0x80, 0x20 };       /* up, down, left, right */
    static int failed, enter = 1;
    int here = GetForegroundWindow() == win && !(GetAsyncKeyState(VK_MENU) & 0x8000), i, k, any = 0, esc;

    if (pads_on == options.only_xinput) {
        if (pads_on) pads_close(), pads_on = 0;
        else if (!failed && !(pads_on = pads_open())) failed = 1;
    }
    if (pads_on && !pads_read()) pads_on = 0, failed = 1;
    for (enter = 1, i = 0; i < 2; i++) for (k = 0; k < DO_COUNT; k++) if (options.key[i][k] == VK_RETURN) enter = 0;
    dummy_held = place_held = point_held = 0;
    for (i = 0; i < 2; i++) {
        unsigned long p = window_pad(!i && netplay_checks() ? shot_device() : options.device[i] - 1);
        unsigned b = 0;

        for (k = 0; k < 4; k++) if (p >> k & 1) b |= ways[k];
        for (k = 0; k < DO_COUNT; k++)
            if ((k >= DO_A && p & options.pad[i][k]) || (here && options.key[i][k] && GetAsyncKeyState(options.key[i][k]) & 0x8000)) b |= bits[k];
        if (p & options.pad[i][DO_POINT]) point_held = 1;
        if (p & options.pad[i][DO_TAPE]) dummy_held = 1;
        if (p & options.pad[i][DO_PLACE]) place_held = 1;
        b = lever(i, b);
        any |= b, window_pressed[i] = b;
        for (window_slots[i] = k = 0; k < SLOTS; k++) if (b & bits[shot_slots[k]]) window_slots[i] |= 1 << k;
        port_pad[i] = port_confirm(i, b);
        if (i) continue;
        enter = enter && here && GetAsyncKeyState(VK_RETURN) & 0x8000, esc = here && GetAsyncKeyState(VK_ESCAPE) & 0x8000;      /* what one tries first */
        if (enter) window_pressed[0] |= 8;
        any |= enter | esc;
        port_pad[0] = port_keyboard(port_pad[0], enter, esc);
    }
    /* what was pressed in the menu is not for the game: not until all is let go */
    if (holding) released = 0; else if (!any) released = 1;
    if (curtain > 0.5f) released = 0;       /* nor what was pressed in the other version: a gamepad opened again takes a while to say that it is held */
    if (netplay_checks()) port_pad[0] = port_pad[1] = 0;    /* what is tried is not for the game, that goes on behind */
    if (!released) port_pad[0] = port_pad[1] = dummy_held = place_held = point_held = 0;
}

/* The arcade version (`arcade/`) is in this same program: its whole port in one object, made by its own Makefile, with sound and gamepads of its
 * own. It draws in this window, with this card's device (or, with OpenGL, a context of its own), and this game waits meanwhile, as it was. */
void window_arcade(void) { netplay_forget(); change = 1; }
int window_alone;                           /* --arcade */
static struct { NETLINE line; char name[28], file[60]; int set, now, ready, replay, watch, begins_n; void *begins; HALL_IS room; } match;      /* a player waits, the files are asked for, or a fight is to be seen: one that is kept, or one that is being played */
#ifdef WITH_ARCADE
void window_match(const NETLINE *line, const char *name, int set)
{
    match.line = *line;
    snprintf(match.name, sizeof match.name, "%s", name);
    match.set = set, match.now = 1;
    change = 1;
}
int window_match_begins(void) { return match.now && change; }
void window_match_ready(void) { match.ready = 1; change = 1; }
void window_replay(const char *file)
{
    snprintf(match.file, sizeof match.file, "replays/%s", file);
    match.replay = change = 1;
}
void window_watch(const void *begins, int n, const void *room)
{
    free(match.begins);
    if (!(match.begins = malloc(n))) return;
    memcpy(match.begins, begins, n), match.begins_n = n;
    memcpy(&match.room, room, sizeof match.room);
    match.watch = change = 1;
}
static int is_file(const char *name) { return GetFileAttributesA(name) != INVALID_FILE_ATTRIBUTES; }
int window_match_there(void) { return is_file("data/atomiswave") && is_file("data/atomiswave/guest"); }
static int with_files = 1;                  /* the PS2 version's are there */
static void whose(void)                     /* what it draws with */
{
    u.window = win, u.full = full, u.drawing = drawing;
    u.device = sdl ? sdl_device() : 0, u.sdl = sdl ? sdl_window() : 0;
}
static void arcade_full(int yes) { SendMessageA(win, WM_APP + 1, yes, 0); }
static void arcade_shape(int wide) { options.wide = wide; if (!full) SendMessageA(win, WM_APP + 2, 0, 0); }
static void arcade_title(const char *text) { PostMessageA(win, WM_APP, 0, (LPARAM)text); }
static int arcade_closing(void) { return closing; }
static void arcade_present(int how) { options.present = how; if (sdl) sdl_present(); }
static void arcade_shown(void)
{
    drawn_in = win;
    if (proving && !--proving) remove(STARTING);
    if (covered && !--covered) SendMessageA(win, WM_APP + 5, 0, 0);
}
static void arcade_again(int stopped, int renderer, int which)
{
    options.renderer = renderer, options.card = which;
    if (gl) wglMakeCurrent(dc, gl);
    if (stopped && sdl) card_stopped();
    else if (!stopped && which == card_was && (renderer == drawing || (renderer == BY_AUTO && drawing == BY_VULKAN))) chosen = renderer;      /* it is what draws now */
    else another_card();
    whose();
}
/* what the processor has drawn, all of the window; the first line first */
static void arcade_dots(const unsigned long *dots, int w, int h)
{
    BITMAPINFO b = { { sizeof b.bmiHeader, w, -h, 1, 32, BI_RGB } };

    if (sdl) { sdl_dots((const u32 *)dots, w, h); return; }
    if (!gl) { SetDIBitsToDevice(dc, 0, 0, w, h, 0, 0, 0, h, dots, &b, DIB_RGB_COLORS); return; }
    wglMakeCurrent(dc, gl);
    if (gs_card) { void (APIENTRY *use)(GLuint); if ((*(PROC *)&use = wglGetProcAddress("glUseProgram"))) use(0); }
    glViewport(0, 0, w, h), glDisable(GL_TEXTURE_2D), glDisable(GL_BLEND), glDisable(GL_DEPTH_TEST);
    glPixelZoom(1, -1), glRasterPos2f(-1, 1), glDrawPixels(w, h, GL_BGRA, GL_UNSIGNED_BYTE, dots), glPixelZoom(1, 1);
    swap();
}
static const char *match_said(void) { return u.said; }
/* 0: he comes back from it; otherwise why he could not go */
static const char *window_arcade_go(void)
{
    const char *wrong;

    port_save_closes();                     /* the program may end there */
    window_restart();                       /* chosen in the menu just before: the arcade version takes the one that draws */
    if (pads_on) pads_close(), pads_on = 0;
    u.net = match.now ? &match.line : 0, u.name = match.name, u.set = match.set, u.only_ready = match.ready, u.alone = window_alone, u.replay = match.replay ? match.file : 0, u.said[0] = 0;
    u.hall = &hall_here, u.begins = match.watch ? match.begins : 0, u.begins_n = match.begins_n, u.room = &match.room;
    u.full_screen = arcade_full, u.shape = arcade_shape, u.title = arcade_title, u.closing = arcade_closing, u.present = arcade_present, u.sized = sdl_sized, u.shown = arcade_shown;
    u.again = arcade_again, u.dots = arcade_dots, u.pointer = 0, whose();
    u.find = disc_place, u.read = disc_as_it_was, u.people = with_files, u.save = ini_save, u.saved = ini_wait, u.news = menu_news, u.news_go = menu_news_go, u.start_new = window_other;
    options_save();
    port_log("to the arcade version\n");
    if (gs_card && !proving) prove(drawing);        /* it brings the driver work it has not done yet */
    port_elsewhere = portraits_rest = 1;    /* and nothing of this version's works behind the other */
    wrong = (ini_wait(), atomiswave_run(&u));
    port_elsewhere = portraits_rest = 0;
    port_log("back from the arcade version%s%s\n", wrong && *wrong ? ": " : "", wrong ? wrong : "");
    if (gl) wglMakeCurrent(dc, gl), swap_again();
    return wrong;
}
/* The window has the arcade's last picture, all black, until this one shows its own */
static void window_arcade_back(const char *wrong)
{
    options_load();
    port_buttons_loaded();
    options.fullscreen = full;
    window_cursor(menu_shown);
    window_apply();
    if (wrong && *wrong) window_error(wrong);
}
int window_arcade_first(void)
{
    with_files = 0;
    window_arcade_back(window_arcade_go());
    with_files = 1;
    return !closing;
}
#else
int window_arcade_first(void) { return 0; }
void window_match(const NETLINE *line, const char *name, int set) { NETLINE l = *line; line_close(&l.doors); netplay_back("THIS BUILD DOES NOT HAVE THE ARCADE VERSION", 0); }
void window_watch(const void *begins, int n, const void *room) { netplay_watched("THIS BUILD DOES NOT HAVE THE ARCADE VERSION"); }
int window_match_begins(void) { return 0; }
void window_match_ready(void) { }
void window_replay(const char *file) { watch_back("THIS BUILD DOES NOT HAVE THE ARCADE VERSION"); }
int window_match_there(void) { return 1; }
static const char *match_said(void) { return ""; }
static const char *window_arcade_go(void) { return "This build does not have the arcade version."; }
static void window_arcade_back(const char *wrong) { window_error(wrong); }
#endif

#define DARK_MOST 45
static double seen_from;                /* coming from the arcade version, for the log */
static int dark;                        /* frames it may still be in black: a few until the game has drawn, and then until the HD that it asks for is there */
static void window_seen_again(const char *wrong)
{
    seen_from = window_clock();
    curtain = 1;                        /* the arcade version has left in black: this one comes from it. It was left in black too (one_frame): Windows shows what it had until there is another picture */
    dark = DARK_MOST;
    window_arcade_back(wrong);
    show();
}

/* a frame that is much longer than the others is seen: where its time went, for the log. before: with Windows and what is pressed, since the last one was shown */
static void stood(double before, double game, double shows)
{
    static int lines;
    double all = before + game + shows;

    if (all > 45 && drawn_in && curtain < 1 && port_frames > 60 && !options.speed && lines < 200) {
        lines++;
        port_log("SLOW, frame %u, scene %03X%s: %.0f ms. The game %.0f (files %.0f, HD texts to the card %.0f), to show it %.0f, Windows and the controls %.0f\n", port_frames, *(volatile u16 *)0x9BDAB0,
                 holding ? ", in the menu" : netplay_on() ? ", in NETPLAY" : "", all, game, port_files_ms, gs_hd_ms, shows, before);
        if (lines == 200) port_log("no more slow frames will be written\n");
    }
    port_files_ms = gs_hd_ms = 0;
}

static void one_frame(void)
{
    static LONGLONG next, second, tick, began, ended, work, worst, showing, away;
    static int shown, seconds;
    LARGE_INTEGER t, f, t0;
    static char title[80];

    QueryPerformanceCounter(&t0);
    if (port_frames <= 1 && !drawn_in) window_took("the game, to its first frame");
    show();
    if (gs_width && gs_height) {
        if (!drawn_in) port_log("the first picture: frame %u, %.0f ms after the window\n", port_frames, window_clock() - opened);
        drawn_in = win;
    }
    if (proving && !--proving) remove(STARTING);
    if (covered && !--covered) SendMessageA(win, WM_APP + 5, 0, 0);
    QueryPerformanceFrequency(&f);
    tick = f.QuadPart * 1001 / 60000 * 4 / (4 - options.speed);      /* 59.94 a second, or slower */
    QueryPerformanceCounter(&t);
    if (began) work += t0.QuadPart - began, showing += t.QuadPart - t0.QuadPart;
    if (began && t.QuadPart - began > worst) worst = t.QuadPart - began;
    if (began) stood((ended ? began - ended : 0) * 1000.0 / f.QuadPart, (t0.QuadPart - began) * 1000.0 / f.QuadPart, (t.QuadPart - t0.QuadPart) * 1000.0 / f.QuadPart);
    if (t.QuadPart - next > tick * 4 || next - t.QuadPart > tick * 4) next = t.QuadPart;
    if (!gs_width || !gs_height) next = t.QuadPart;         /* the console starts and has no picture yet: nothing to wait for */
    while (t.QuadPart < next) {
        if (next - t.QuadPart > f.QuadPart / 400) Sleep(1);
        QueryPerformanceCounter(&t);
    }
    next += tick;
    shown++;
    ended = t.QuadPart;
    if (t.QuadPart - second >= f.QuadPart) {
        int fps = (shown * f.QuadPart + (t.QuadPart - second) / 2) / (t.QuadPart - second);
        double ms = 1000.0 / f.QuadPart;
        fps_now = fps;
        snprintf(title, sizeof title, options.show_fps ? TITLE " - %d fps" : TITLE, fps);
        PostMessageA(win, WM_APP, 0, (LPARAM)title);
        if (gs_card && !holding && graphics_second(fps, work * ms / shown, showing * ms / shown)) port_log("the picture is drawn %d times the console's at most\n", graphics_most());     /* too much for this card */
        if ((fps < 59 && !options.speed) || seconds++ % 10 == 0) {      /* for the log: where the time goes */
            MEMORYSTATUSEX m = { sizeof m };
            port_log("frame %u: %d fps; %.1f ms to draw, %.1f to show, the worst %.1f; %d gaps in the sound; %.0f ms with Windows\n", port_frames, fps, work * ms / shown, showing * ms / shown, worst * ms, sound_gaps, away * ms);
            {                           /* is it this program, or another one? */
                static ULONGLONG was[3];
                FILETIME idle, kernel, user, mine[4];
#define TIME_OF(x) ((ULONGLONG)(x).dwHighDateTime << 32 | (x).dwLowDateTime)
                if (GetSystemTimes(&idle, &kernel, &user) && GetProcessTimes(GetCurrentProcess(), &mine[0], &mine[1], &mine[2], &mine[3])) {
                    ULONGLONG now[3] = { TIME_OF(kernel) + TIME_OF(user), TIME_OF(idle), TIME_OF(mine[2]) + TIME_OF(mine[3]) }, all = now[0] - was[0];
                    if (was[0] && all) port_log("   the processor: %d%% used, %d%% by the game; %d faces being made\n", (int)(100 - (now[1] - was[1]) * 100 / all), (int)((now[2] - was[2]) * 100 / all), portraits_making());
                    memcpy(was, now, sizeof was);
                }
            }
            if (GlobalMemoryStatusEx(&m)) port_log("   memory: %u of %u MB left to the program\n", (unsigned)(m.ullAvailVirtual >> 20), (unsigned)(m.ullTotalVirtual >> 20));
        }
        if (gs_card && (fps < 59 || seconds % 10 == 1)) port_log("   each frame: %u batches, %u new textures of %u thousand dots; %d times the console's\n", card_count[0] / shown, card_count[1] / shown, card_count[2] / shown / 1000, card_times());
        memset(card_count, 0, sizeof card_count);
        away = 0;
        work = showing = worst = 0;
        second = t.QuadPart, shown = 0;
    }
    QueryPerformanceCounter(&t0);
    if (closing) port_save_closes(), options_save(), exit(0);
#ifdef WITH_ARCADE
    if (change && !u.left) u.left = window_clock();
#endif
    if (change && gs_width && port_frames > 1 && curtain < 1) {     /* first to black: the game goes on under it, with its sound. A match or a replay is not kept waiting by its menu: only the picture */
        do {
            curtain += 1 / 12.0f;
            if (curtain > 0.99f) curtain = 1;
            if (curtain == 1 || match.now || match.ready || match.replay || match.watch) show();
            if (match.now || match.ready || match.replay || match.watch) window_sound(0, SOUND_RATE / 60), Sleep(16);
        } while (curtain < 1 && (match.now || match.ready || match.replay || match.watch));
    }
    if (change && (curtain >= 1 || !gs_width || port_frames <= 1)) {        /* to the other version, and back: nothing of the time between is this one's */
        const char *wrong;
        char why[160] = "";
        change = 0;
        wrong = window_arcade_go();
#ifdef WITH_ARCADE
        u.left = 0;
#endif
        sound_effects_end();                /* the one of choosing it was cut as this one stopped: its end is not to be heard now */
        released = 0, next = second = began = ended = work = showing = worst = shown = 0;
        if (match.now || match.replay || match.watch) snprintf(why, sizeof why, "%s", wrong && *wrong ? wrong : match_said());
        if (match.now || match.ready || match.replay || match.watch) wrong = 0, match.ready = 0;        /* netplay.c says it */
        if (!wrong && *(volatile u16 *)0x9BDAB0 != 0x202) port_to_menu = 1, port_restart();         /* the main menu: black until it is ready */
        window_seen_again(wrong);
        if (match.now) match.now = 0, netplay_back(why, &match.line);
        if (match.watch) match.watch = 0, netplay_watched(why);
        if (match.replay) match.replay = 0, watch_back(why);
    }
    controls();
    if (change) port_pad[0] = port_pad[1] = 0, released = 0;
    QueryPerformanceCounter(&t), began = t.QuadPart;
    if (t.QuadPart - t0.QuadPart > away) away = t.QuadPart - t0.QuadPart;
}

void window_text(const char *text)
{
    DWORD n;

    if (AttachConsole(ATTACH_PARENT_PROCESS)) {
        HANDLE c = CreateFileA("CONOUT$", GENERIC_WRITE, FILE_SHARE_WRITE, 0, OPEN_EXISTING, 0, 0);
        if (c != INVALID_HANDLE_VALUE) { WriteFile(c, "\n", 1, &n, 0), WriteFile(c, text, strlen(text), &n, 0), WriteFile(c, "\n", 1, &n, 0); return; }
    }
    MessageBoxA(0, text, TITLE, MB_ICONINFORMATION);
}
/* the only thing on the screen before the game: its files are being taken */
int window_progress(int percent)
{
    static HFONT font;
    static HDC mem;
    static HBITMAP map;
    static int had_w, had_h;
    static const char *const text[] = { "Taking the game's files from your disc image", "This is done only once: afterwards the image is not needed" };
    char number[20];
    RECT r, box;
    int w, h, i;

    if (closing) return 0;
    GetClientRect(win, &r), w = r.right, h = r.bottom;
    if (!w || !h) return 1;
    if (!mem) mem = CreateCompatibleDC(dc);
    if (!map || w != had_w || h != had_h) {
        BITMAPINFO b = { { sizeof b.bmiHeader, w, h, 1, 32, BI_RGB } };
        void *dots;
        HBITMAP old = map;
        map = CreateDIBSection(mem, &b, DIB_RGB_COLORS, &dots, 0, 0);
        SelectObject(mem, map);
        if (old) DeleteObject(old);
        if (font) DeleteObject(font);
        font = CreateFontA(-h / 26, 0, 0, 0, FW_NORMAL, 0, 0, 0, ANSI_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, "Segoe UI");
        SelectObject(mem, font), SetBkMode(mem, TRANSPARENT), SetTextColor(mem, 0xF0F0F0);
        had_w = w, had_h = h;
    }
    FillRect(mem, &r, GetStockObject(BLACK_BRUSH));
    for (i = 0; i < 2; i++) { SetRect(&box, 0, h * (i ? 60 : 36) / 100, w, h); SetTextColor(mem, i ? 0xA0A0A0 : 0xF0F0F0); DrawTextA(mem, text[i], -1, &box, DT_CENTER | DT_SINGLELINE | DT_NOPREFIX); }
    SetRect(&box, w / 5, h * 48 / 100, w * 4 / 5, h * 51 / 100);
    { HBRUSH back = CreateSolidBrush(0x303030), done = CreateSolidBrush(0x3C50E0); FillRect(mem, &box, back); box.right = box.left + (box.right - box.left) * percent / 100; FillRect(mem, &box, done); DeleteObject(back), DeleteObject(done); }
    snprintf(number, sizeof number, "%d %%", percent);
    SetTextColor(mem, 0xF0F0F0), SetRect(&box, 0, h * 52 / 100, w, h), DrawTextA(mem, number, -1, &box, DT_CENTER | DT_SINGLELINE | DT_NOPREFIX);
    GdiFlush();
    if (gl) {                               /* a window of OpenGL's is not for GDI any more */
        BITMAP b;
        GetObjectA(map, sizeof b, &b);
        glViewport(0, 0, w, h), glBindTexture(GL_TEXTURE_2D, 0), glDisable(GL_TEXTURE_2D);
        glRasterPos2f(-1, -1), glDrawPixels(w, h, GL_BGRA, GL_UNSIGNED_BYTE, b.bmBits);
        SwapBuffers(dc);
    } else if (sdl) {
        static u32 *up;
        BITMAP b;
        int y;
        GetObjectA(map, sizeof b, &b), up = realloc(up, w * h * 4);
        for (y = 0; y < h; y++) memcpy(up + y * w, (u32 *)b.bmBits + (h - 1 - y) * w, w * 4);
        sdl_dots(up, w, h);
    } else BitBlt(dc, 0, 0, w, h, mem, 0, 0, SRCCOPY);
    return 1;
}
void window_frame(void)
{
    if (port_to_menu && *(volatile u16 *)0x9BDAB0 == 0x202 && ++port_to_menu > 30) {      /* it has come in: from here on it is seen */
        port_to_menu = 0;
        if (gs_card) card_flush();
        window_seen_again(0);
    }
    if (placing || port_to_menu || port_frames < port_fast) {                        /* on the way to the start positions: as fast as it can, and nothing is shown */
        if (gs_card) card_flush();
        port_pad[0] = port_pad[1] = 0;
        if (closing) port_save_closes(), options_save(), exit(0);
        return;
    }
    if (change) {}                          /* it goes to black: one_frame */
    else if (curtain >= 1 && dark > 0 && (dark > DARK_MOST - 3 || hd_busy() || gs_hd_waits())) dark--;
    else if (curtain > 0 && curtain == 1 && seen_from) port_log("from the arcade version to the first picture: %.0f ms\n", window_clock() - seen_from), seen_from = 0, curtain -= 1 / 60.0f;
    else if (curtain > 0) curtain -= curtain > 0.9f ? 1 / 60.0f : 1 / 30.0f;           /* softly: some 0.6 s */
    one_frame();
    while (menu_frame()) {                  /* the game waits here: in the menu or in the pause */
        if (netplay_wakes()) menu_shut();
        static double rest;
        int n = (int)(rest += SOUND_RATE * 1001 / 60000.0);
        rest -= n, holding = 1;
        window_sound(0, n);
        one_frame();
        port_waited++;
    }
    holding = 0;
}

int window_ask(const char *text) { return MessageBoxA(win, text, TITLE, MB_YESNO | MB_ICONQUESTION) == IDYES; }
void window_error(const char *text) { MessageBoxA(win, text, TITLE, MB_ICONERROR); }
static BOOL CALLBACK hide_ours(HWND w, LPARAM process)
{
    DWORD whose = 0;
    GetWindowThreadProcessId(w, &whose);
    if (whose == (DWORD)process && IsWindowVisible(w)) ShowWindowAsync(w, SW_HIDE);
    return 1;
}
/* the game is over: only this is seen, and neither its window nor the arcade version's */
void window_crashed(const char *text)
{
    EnumWindows(hide_ours, GetCurrentProcessId());
    MessageBoxA(0, text, TITLE, MB_ICONERROR | MB_SETFOREGROUND | MB_TOPMOST);
}

/* the player says which one is the disc */
int window_pick(char *path, int size)
{
    OPENFILENAMEA o = { sizeof o };

    path[0] = 0;
    o.hwndOwner = win, o.lpstrFilter = "Disc image (*.iso)\0*.iso\0All files\0*.*\0", o.lpstrFile = path, o.nMaxFile = size;
    o.lpstrTitle = "Choose your disc image of The King of Fighters XI (PlayStation 2, Japan): the game's files are taken from it, once";
    o.Flags = OFN_FILEMUSTEXIST | OFN_HIDEREADONLY | OFN_NOCHANGEDIR;
    return GetOpenFileNameA(&o);
}
#endif
