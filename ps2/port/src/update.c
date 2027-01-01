/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* update.c - see update.h.
 *
 * GitHub is asked for the last release of kofxi-united (a draft or a test one is never the last), with its zip's address, size and SHA-256.
 * The zip is brought to memory and has to be exactly that one; its kofxi.exe is written beside this one, as a new file. Then this one, that is
 * running, is moved to `backup/kofxi.exe.old` (Windows lets a program that runs change its name, not be written), and the new one takes its
 * place and its name: only the one before is kept. If anything fails before that, nothing has changed. It is called .old so that nobody opens it by mistake. To go back: that one, in its place and without the .old, by hand.
 *
 * In Linux it is the same with the AppImage, that is one file and is in the release as it is: the one before is `backup/kofxi-united.old`. Without one (who has compiled the
 * program himself) it only says that there is a new version.
 *
 * Nothing else is touched: data, saves, replays and kofxi.ini stay. The program of `make dev` never looks, but with KOFXI_UPDATE_SERVER (tests). */
#if defined _WIN32 || defined WITH_SDL
#ifdef _WIN32
#include <windows.h>
#include <winhttp.h>
#else
#include <fcntl.h>
#include <pthread.h>
#include <sys/stat.h>
#include <unistd.h>
#include "secure.h"
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "port.h"
#include "options.h"
#include "release.h"
#include "unzip.h"
#include "update.h"

#define SERVER "https://api.github.com"
#define ASKED "/repos/LetramChi/kofxi-united/releases/latest"
#define FROM "https://github.com/LetramChi/kofxi-united/releases/download/"
#define MOST (64 << 20)                         /* a zip, or a program, larger than this is not ours */

static volatile int state, percent;
static char version[24], address[300], sum[65], why[60];
static int number, size;
#ifdef _WIN32
static WCHAR me[MAX_PATH];
#else
static char me[1200];                           /* the AppImage, or "" */
#endif

static int now(void) { return __atomic_load_n(&state, __ATOMIC_ACQUIRE); }
static void is(int s) { __atomic_store_n(&state, s, __ATOMIC_RELEASE); }
int update_state(void) { return now(); }
int update_done(void) { return percent; }
const char *update_version(void) { return version; }
int update_number(void) { return number; }
const char *update_why(void) { return why; }

#ifdef _WIN32
const unsigned short *update_program(void) { return me; }
#else
const char *update_file(void) { return *me ? me : "/proc/self/exe"; }
#endif

static const char *tests(void)
{
#ifdef KOFXI_DEV
    const char *s = getenv("KOFXI_UPDATE_SERVER");
    return s && *s ? s : 0;
#else
    return 0;
#endif
}

/* ---- SHA-256 (FIPS 180-4) ---- */
#define R(x, n) ((x) >> (n) | (x) << (32 - (n)))
static void block(unsigned h[8], const unsigned char *p)
{
    static const unsigned k[64] = {
        0x428a2f98,0x71374491,0xb5c0fbcf,0xe9b5dba5,0x3956c25b,0x59f111f1,0x923f82a4,0xab1c5ed5,0xd807aa98,0x12835b01,0x243185be,0x550c7dc3,0x72be5d74,0x80deb1fe,0x9bdc06a7,0xc19bf174,
        0xe49b69c1,0xefbe4786,0x0fc19dc6,0x240ca1cc,0x2de92c6f,0x4a7484aa,0x5cb0a9dc,0x76f988da,0x983e5152,0xa831c66d,0xb00327c8,0xbf597fc7,0xc6e00bf3,0xd5a79147,0x06ca6351,0x14292967,
        0x27b70a85,0x2e1b2138,0x4d2c6dfc,0x53380d13,0x650a7354,0x766a0abb,0x81c2c92e,0x92722c85,0xa2bfe8a1,0xa81a664b,0xc24b8b70,0xc76c51a3,0xd192e819,0xd6990624,0xf40e3585,0x106aa070,
        0x19a4c116,0x1e376c08,0x2748774c,0x34b0bcb5,0x391c0cb3,0x4ed8aa4a,0x5b9cca4f,0x682e6ff3,0x748f82ee,0x78a5636f,0x84c87814,0x8cc70208,0x90befffa,0xa4506ceb,0xbef9a3f7,0xc67178f2 };
    unsigned w[64], v[8], a, b;
    int i;

    for (i = 0; i < 16; i++, p += 4) w[i] = (unsigned)p[0] << 24 | p[1] << 16 | p[2] << 8 | p[3];
    for (; i < 64; i++) w[i] = w[i - 16] + (R(w[i - 15], 7) ^ R(w[i - 15], 18) ^ w[i - 15] >> 3) + w[i - 7] + (R(w[i - 2], 17) ^ R(w[i - 2], 19) ^ w[i - 2] >> 10);
    memcpy(v, h, sizeof v);
    for (i = 0; i < 64; i++) {
        a = v[7] + (R(v[4], 6) ^ R(v[4], 11) ^ R(v[4], 25)) + ((v[4] & v[5]) ^ (~v[4] & v[6])) + k[i] + w[i];
        b = (R(v[0], 2) ^ R(v[0], 13) ^ R(v[0], 22)) + ((v[0] & v[1]) ^ (v[0] & v[2]) ^ (v[1] & v[2]));
        memmove(v + 1, v, 7 * sizeof *v);
        v[4] += a, v[0] = a + b;
    }
    for (i = 0; i < 8; i++) h[i] += v[i];
}
static void sha256(const unsigned char *p, int n, char *hex)
{
    unsigned h[8] = { 0x6a09e667,0xbb67ae85,0x3c6ef372,0xa54ff53a,0x510e527f,0x9b05688c,0x1f83d9ab,0x5be0cd19 };
    unsigned char end[128] = { 0 };
    int i, left = n % 64, whole = left < 56 ? 64 : 128;

    for (i = 0; i + 64 <= n; i += 64) block(h, p + i);
    memcpy(end, p + i, left), end[left] = 0x80;
    for (i = 0; i < 4; i++) end[whole - 1 - i] = (unsigned)n * 8u >> 8 * i;
    end[whole - 5] = (unsigned)n >> 29;
    for (i = 0; i < whole; i += 64) block(h, end + i);
    for (i = 0; i < 8; i++) sprintf(hex + 8 * i, "%08x", h[i]);
}

/* ---- what is asked for by HTTPS. 0, and why, if it did not come ---- */
#ifndef _WIN32
static unsigned char *get(const char *url, int most, int *n)
{
    int status;
    unsigned char *to = secure_get(url, 0, most, n, &status, &percent);

    strcpy(why, "NO INTERNET, OR GITHUB DOES NOT ANSWER");
    if (to && status != 200) snprintf(why, sizeof why, "GITHUB ANSWERS %d", status), free(to), to = 0;
    return to;
}
#else
static unsigned char *get(const char *url, int most, int *n)
{
    static HMODULE lib;
#define USES(name) __typeof__(name) *p##name = (void *)GetProcAddress(lib, #name)
    if (!lib) lib = LoadLibraryA("winhttp.dll");
    if (!lib) return 0;
    USES(WinHttpOpen); USES(WinHttpConnect); USES(WinHttpOpenRequest); USES(WinHttpSetTimeouts); USES(WinHttpSendRequest);
    USES(WinHttpReceiveResponse); USES(WinHttpQueryHeaders); USES(WinHttpReadData); USES(WinHttpCloseHandle);
    WCHAR host[120], path[400];
    HINTERNET all, at = 0, ask = 0;
    DWORD status = 0, is_long = sizeof status, got = 0, length = 0;
    int safe = !strncmp(url, "https://", 8), port = safe ? 443 : 80, room = 1 << 16;
    char name[120], *c;
    const char *rest = strstr(url, "://") + 3;
    unsigned char *to = 0, *more;

    snprintf(name, sizeof name, "%.*s", (int)strcspn(rest, "/"), rest);
    rest += strcspn(rest, "/");
    if ((c = strchr(name, ':'))) *c = 0, port = atoi(c + 1);
    MultiByteToWideChar(CP_UTF8, 0, name, -1, host, 120);
    MultiByteToWideChar(CP_UTF8, 0, rest, -1, path, 400);
    *n = 0;
    strcpy(why, "NO INTERNET, OR GITHUB DOES NOT ANSWER");
    if (!pWinHttpOpen || !(all = pWinHttpOpen(L"kofxi-united", WINHTTP_ACCESS_TYPE_DEFAULT_PROXY, 0, 0, 0))) return 0;
    pWinHttpSetTimeouts(all, 8000, 8000, 8000, 15000);
    if ((at = pWinHttpConnect(all, host, port, 0)) && (ask = pWinHttpOpenRequest(at, L"GET", path, 0, 0, 0, safe ? WINHTTP_FLAG_SECURE : 0)) &&
        pWinHttpSendRequest(ask, 0, 0, 0, 0, 0, 0) && pWinHttpReceiveResponse(ask, 0)) {
        pWinHttpQueryHeaders(ask, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, 0, &status, &is_long, 0);
        is_long = sizeof length;
        if (!pWinHttpQueryHeaders(ask, WINHTTP_QUERY_CONTENT_LENGTH | WINHTTP_QUERY_FLAG_NUMBER, 0, &length, &is_long, 0)) length = 0;
        if (status == 200 && length < (DWORD)most) {
            if ((int)length >= room) room = length + 1;
            to = malloc(room);
            while (to) {
                if (*n == room - 1) {
                    if (room >= most || !(more = realloc(to, room *= 2))) { free(to), to = 0; break; }
                    to = more;
                }
                if (!pWinHttpReadData(ask, to + *n, room - 1 - *n, &got)) { free(to), to = 0; break; }
                if (!got) break;
                *n += got;
                if (length) percent = (int)(*n * 100.0 / length);
            }
            if (to && length && *n != (int)length) free(to), to = 0;
            if (to) to[*n] = 0;
        } else snprintf(why, sizeof why, "GITHUB ANSWERS %d", (int)status);
    }
    if (ask) pWinHttpCloseHandle(ask);
    if (at) pWinHttpCloseHandle(at);
    pWinHttpCloseHandle(all);
    return to;
}
#endif

/* ---- is there a new one? ---- */
static int in_one(const char *s, int *all)      /* "0.2.10": 0, 2 and 10, and nothing after */
{
    int a, b, c, n = 0;
    if (sscanf(s, "%d.%d.%d%n", &a, &b, &c, &n) != 3 || s[n] || a < 0 || b < 0 || c < 0 || a > 99 || b > 99 || c > 99) return 0;
    *all = a * 10000 + b * 100 + c;
    return 1;
}

/* the text of "name":"..." from there on; where it was, or 0 */
static const char *text(const char *from, const char *name, char *to, int room)
{
    char mark[40];
    const char *s;
    int n = 0;

    snprintf(mark, sizeof mark, "\"%s\":", name);
    if (!(s = strstr(from, mark))) return 0;
    for (from = s, s += strlen(mark); *s == ' '; s++) {}
    if (*s++ != '"') return 0;
    while (*s && *s != '"' && n < room - 1) to[n++] = *s++;
    to[n] = 0;
    return *s == '"' ? from : 0;
}

static int looks(void)
{
    static const int mine[] = { RELEASE_NUMBERS };
    char url[200], tag[24], a[300], d[90], name[60];
    unsigned char *all;
    const char *s, *t, *u;
    int n, found = 0;

    snprintf(url, sizeof url, "%s%s", tests() ? tests() : SERVER, ASKED);
    if (!(all = get(url, 1 << 20, &n))) return UPDATE_FAILED;
    strcpy(why, "GITHUB'S ANSWER IS NOT UNDERSTOOD");
    if (!text((char *)all, "tag_name", tag, sizeof tag) || *tag != 'v' || !in_one(tag + 1, &number)) { free(all); return UPDATE_FAILED; }
    strcpy(version, tag + 1);
#ifdef _WIN32
    snprintf(name, sizeof name, "/kofxi-united-%s.zip", version);
#else
    snprintf(name, sizeof name, "/kofxi-united-%s-linux.AppImage", version);
#endif
    for (s = (char *)all; !found && (t = text(s, "browser_download_url", a, sizeof a)); s = t + 1) {
        if (strlen(a) < strlen(name) || strcmp(a + strlen(a) - strlen(name), name) || (!tests() && strncmp(a, FROM, sizeof FROM - 1))) continue;
        *d = 0;                                 /* its sum is before it, and after the one of any other file */
        for (u = s; (u = text(u, "digest", d, sizeof d)) && u < t; u++) if (!strncmp(d, "sha256:", 7) && strlen(d) == 71) strcpy(sum, d + 7), found = 1;
        if ((u = strstr(s, "\"size\":")) && u < t) size = atoi(u + 7);
        strcpy(address, a);
    }
    free(all);
    if (number <= mine[0] * 10000 + mine[1] * 100 + mine[2]) return UPDATE_LATEST;
    if (!found) { strcpy(why, "THE NEW VERSION HAS NO FILE"); return UPDATE_FAILED; }
#ifndef _WIN32
    if (!*me) { strcpy(why, "ONLY THE APPIMAGE GETS IT BY ITSELF"); return UPDATE_FAILED; }
#endif
    return UPDATE_THERE;
}

/* ---- the new one, in the place of this one ---- */
#ifndef _WIN32
static int loads(void)
{
    char folder[1100], fresh[1200], before[1200], hex[65], *c;
    unsigned char *all;
    int n, f, ok;

    percent = 0;
    if (!*me || !(all = get(address, MOST, &n))) return UPDATE_FAILED;
    sha256(all, n, hex);
    strcpy(why, "WHAT CAME IS NOT WHAT GITHUB SAYS");
    if ((size && n != size) || strcmp(hex, sum) || n < 1 << 20 || memcmp(all, "\177ELF", 4)) { free(all); return UPDATE_FAILED; }
    strcpy(why, "THIS FOLDER CANNOT BE WRITTEN");
    snprintf(folder, sizeof folder, "%s", me);
    if ((c = strrchr(folder, '/'))) *c = 0;
    snprintf(fresh, sizeof fresh, "%s/kofxi-update.new", folder);
    snprintf(before, sizeof before, "%s/backup", folder), mkdir(before, 0755);
    snprintf(before, sizeof before, "%s/backup/kofxi-united.old", folder);
    f = open(fresh, O_WRONLY | O_CREAT | O_TRUNC | O_CLOEXEC, 0755);
    ok = f >= 0 && write(f, all, n) == n && !fsync(f);
    if (f >= 0 && close(f)) ok = 0;
    free(all);
    if (ok) ok = !rename(me, before);
    if (ok && rename(fresh, me)) rename(before, me), ok = 0;       /* what runs goes on: it is the same file with another name */
    if (!ok) unlink(fresh);
    return ok ? UPDATE_READY : UPDATE_FAILED;
}
#else
static unsigned word(const unsigned char *p) { return p[0] | p[1] << 8; }
static unsigned whole(const unsigned char *p) { return word(p) | word(p + 2) << 16; }

/* a file of the zip, out of it; its size, or 0 */
static int out_of(const unsigned char *zip, int n, FILE *f, const char *name, unsigned char **to)
{
    int end, at, left, len = strlen(name);

    for (end = n - 22; end >= 0 && end > n - 65558 && whole(zip + end) != 0x06054B50; end--) {}
    if (end < 0 || whole(zip + end) != 0x06054B50) return 0;
    for (at = whole(zip + end + 16), left = word(zip + end + 10); left-- && at >= 0 && at + 46 <= end && whole(zip + at) == 0x02014B50;
         at += 46 + word(zip + at + 28) + word(zip + at + 30) + word(zip + at + 32)) {
        unsigned how = word(zip + at + 10), crc = whole(zip + at + 16), packed = whole(zip + at + 20), out = whole(zip + at + 24), from = whole(zip + at + 42);
        if ((int)word(zip + at + 28) != len || at + 46 + len > end || memcmp(zip + at + 46, name, len)) continue;
        if (!out || out > MOST || packed > (unsigned)n || from > (unsigned)n - 30) return 0;
        from += 30 + word(zip + from + 26) + word(zip + from + 28);
        if (from > (unsigned)n || packed > (unsigned)n - from || (how != 0 && how != 8) || (!how && packed != out) || !(*to = malloc(out))) return 0;
        if (!how) memcpy(*to, zip + from, out);
        else if (fseek(f, from, SEEK_SET) || !zip_inflate(f, packed, *to, out)) return free(*to), 0;
        if (zip_crc32(*to, out) != crc) return free(*to), 0;
        return out;
    }
    return 0;
}

static int written(const WCHAR *name, const void *p, int n)
{
    HANDLE h = CreateFileW(name, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    DWORD did = 0;
    int ok;

    if (h == INVALID_HANDLE_VALUE) return 0;
    ok = WriteFile(h, p, n, &did, 0) && (int)did == n && FlushFileBuffers(h);
    CloseHandle(h);
    if (!ok) DeleteFileW(name);
    return ok;
}

static void beside(WCHAR *to, const WCHAR *name)        /* in the program's folder */
{
    lstrcpynW(to, me, MAX_PATH);
    WCHAR *c = wcsrchr(to, L'\\');
    if (c) c[1] = 0; else *to = 0;
    lstrcpynW(to + lstrlenW(to), name, MAX_PATH - lstrlenW(to));
}

static int loads(void)
{
    static const char *const files[] = { "kofxi.exe", "README.txt" };
    WCHAR fresh[MAX_PATH], packed[MAX_PATH], before[MAX_PATH], away[MAX_PATH], folder[MAX_PATH], readme[MAX_PATH], temp[60];
    unsigned char *zip, *exe = 0, *read = 0;
    char hex[65];
    int n, big, about;
    FILE *f;

    percent = 0;
    if (!(zip = get(address, MOST, &n))) return UPDATE_FAILED;
    sha256(zip, n, hex);
    strcpy(why, "WHAT CAME IS NOT WHAT GITHUB SAYS");
    if ((size && n != size) || strcmp(hex, sum)) { free(zip); return UPDATE_FAILED; }
    strcpy(why, "THIS FOLDER CANNOT BE WRITTEN");
    beside(packed, L"kofxi-update.tmp"), beside(fresh, L"kofxi-update.new"), beside(folder, L"backup"), beside(before, L"backup\\kofxi.exe.old"), beside(readme, L"README.txt");
    if (!written(packed, zip, n) || !(f = _wfopen(packed, L"rb"))) { free(zip); return UPDATE_FAILED; }
    big = out_of(zip, n, f, files[0], &exe), about = out_of(zip, n, f, files[1], &read);
    fclose(f), DeleteFileW(packed), free(zip);
    if (big < 1 << 20 || exe[0] != 'M' || exe[1] != 'Z') { strcpy(why, "THE NEW VERSION'S ZIP HAS NO PROGRAM"); if (big) free(exe); if (about) free(read); return UPDATE_FAILED; }
    n = written(fresh, exe, big);
    free(exe);
    if (n) {
        CreateDirectoryW(folder, 0);
        if (!MoveFileExW(me, before, MOVEFILE_REPLACE_EXISTING)) {     /* the one there is may be running: the one that started this */
            swprintf(temp, 60, L"backup\\%lu.tmp", (unsigned long)GetTickCount());
            beside(away, temp);
            MoveFileExW(before, away, 0);
            n = MoveFileExW(me, before, MOVEFILE_REPLACE_EXISTING) != 0;
        }
        if (n && !MoveFileExW(fresh, me, 0)) MoveFileExW(before, me, 0), n = 0;
        if (!n) DeleteFileW(fresh);
        else if (about) written(readme, read, about);
    }
    if (about) free(read);
    return n ? UPDATE_READY : UPDATE_FAILED;
}
#endif

/* ---- the thread ---- */
#ifdef _WIN32
#define KEPT "backup/kofxi.exe.old"
static DWORD WINAPI thread(void *load)
#else
#define KEPT "backup/kofxi-united.old"
static void *thread(void *load)
#endif
{
    int s = load ? loads() : looks();

    if (s == UPDATE_FAILED) port_log("a new version: %s\n", why);
    else port_log("versions: the last one is %s%s\n", version, s == UPDATE_LATEST ? "" : s == UPDATE_THERE ? ", newer than this one" : ". It is in its place, and this one is " KEPT);
    if (s == UPDATE_THERE && options.updates == UPDATES_AUTOMATIC) is(UPDATE_LOADS), s = loads(), port_log("%s\n", s == UPDATE_READY ? "it is in its place, and this one is " KEPT : why);
    is(s);
    return 0;
}
static void begins(int s)
{
    is(s);
#ifdef _WIN32
    HANDLE t;
    if ((t = CreateThread(0, 1 << 18, thread, s == UPDATE_LOADS ? &state : 0, STACK_SIZE_PARAM_IS_A_RESERVATION, 0))) CloseHandle(t);
#else
    pthread_t t;
    if (!pthread_create(&t, 0, thread, s == UPDATE_LOADS ? (void *)&state : 0)) pthread_detach(t);
#endif
    else strcpy(why, "THIS PC HAS NO MEMORY LEFT"), is(UPDATE_FAILED);
}

void update_look(void)
{
    int s = now();
    if (s == UPDATE_ASKS || s == UPDATE_LOADS || s == UPDATE_READY) return;
#ifdef KOFXI_DEV
    if (!tests()) { strcpy(why, "THIS ONE IS FOR TESTS: IT DOES NOT LOOK"), is(UPDATE_FAILED); return; }
#endif
    begins(UPDATE_ASKS);
}
int update_newer(void)
{
    static const int mine[] = { RELEASE_NUMBERS };
    int s = now();
    return s == UPDATE_THERE || s == UPDATE_LOADS || s == UPDATE_READY || (s == UPDATE_FAILED && *address && number > mine[0] * 10000 + mine[1] * 100 + mine[2]);
}
void update_netplay(void)
{
    static time_t last;
    time_t t = time(0);
    if (update_newer() || now() == UPDATE_ASKS || (last && t - last < 600)) return;
    last = t, update_look();
}
void update_load(void) { if (now() == UPDATE_THERE || (now() == UPDATE_FAILED && *address)) begins(UPDATE_LOADS); }

void update_begin(void)
{
    static int once;

    if (once++) return;                         /* RESTART GAME comes here too */
#ifdef _WIN32
    WIN32_FIND_DATAW d;
    HANDLE h;
    WCHAR all[MAX_PATH], one[MAX_PATH], name[MAX_PATH + 8];
    GetModuleFileNameW(0, me, MAX_PATH);        /* its name of now: once it is in backup Windows gives that one */
    beside(all, L"backup\\*.tmp");
    if ((h = FindFirstFileW(all, &d)) != INVALID_HANDLE_VALUE) {
        do swprintf(name, MAX_PATH + 8, L"backup\\%ls", d.cFileName), beside(one, name), DeleteFileW(one); while (FindNextFileW(h, &d));
        FindClose(h);
    }
#else
    if (getenv("APPIMAGE")) snprintf(me, sizeof me, "%s", getenv("APPIMAGE"));
#endif
#ifdef KOFXI_DEV
    if (!tests()) return;
#endif
    if (options.updates != UPDATES_OFF) update_look();
}
#endif
