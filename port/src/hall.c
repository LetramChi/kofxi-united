/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* hall.c - see hall.h. Two threads: one opens the line and hears, the other sends; the game only looks at two lists. A line that goes is opened again. */
#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#include <winhttp.h>
#else
#include <errno.h>
#include <netdb.h>
#include <pthread.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>
#include "secure.h"
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "meet.h"
#include "hall.h"

#ifdef _WIN32
typedef CRITICAL_SECTION LOCK;
#define lock_new InitializeCriticalSection
#define lock(l) EnterCriticalSection(l)
#define unlock(l) LeaveCriticalSection(l)
#define lock_free DeleteCriticalSection
static void rest(int ms) { Sleep(ms); }
#else
typedef pthread_mutex_t LOCK;
static void lock_new(LOCK *l) { pthread_mutex_init(l, 0); }
#define lock(l) pthread_mutex_lock(l)
#define unlock(l) pthread_mutex_unlock(l)
#define lock_free pthread_mutex_destroy
static void rest(int ms) { usleep(ms * 1000); }
#endif

static double clock_ms(void)
{
#ifdef _WIN32
    LARGE_INTEGER t, f;
    QueryPerformanceCounter(&t), QueryPerformanceFrequency(&f);
    return t.QuadPart * 1000.0 / f.QuadPart;
#else
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec * 1000.0 + t.tv_nsec / 1e6;
#endif
}

typedef struct PIECE { struct PIECE *next; int n, words; unsigned char p[]; } PIECE;    /* words: it goes as text: it is for the server itself */
typedef struct {
    LOCK lock;
    int state, leave, threads, status, again;           /* again: how many times it could not be opened */
    unsigned heard, opened;                             /* how many pieces have come; how many times it has been opened */
    char path[400];
    PIECE *in, *out;
#ifdef _WIN32
    HINTERNET all, at, ask, line;
    HANDLE wakes;
#else
    SECURE *line;
    int says;                                           /* it is being written to */
#endif
} WIRE;

/* ---- each system's ---- open: 1, or 0 with the server's answer in status and why; hear: how long, -1 it has ended, with its number in status */
#ifdef _WIN32
enum { WS_BINARY, WS_BINARY_PART, WS_TEXT, WS_TEXT_PART, WS_CLOSE };
#define USES(name) __typeof__(name) *p##name = (void *)GetProcAddress(lib(), #name)
static HMODULE lib(void) { static HMODULE l; if (!l) l = LoadLibraryA("winhttp.dll"); return l; }
static void *sock(const char *name) { return lib() ? (void *)GetProcAddress(lib(), name) : 0; }

static int opens(WIRE *w, const char *server, int *status, char *why, int most)
{
    USES(WinHttpOpen); USES(WinHttpConnect); USES(WinHttpOpenRequest); USES(WinHttpSetTimeouts); USES(WinHttpSendRequest); USES(WinHttpSetOption);
    USES(WinHttpReceiveResponse); USES(WinHttpQueryHeaders); USES(WinHttpReadData); USES(WinHttpCloseHandle);
    HINTERNET (WINAPI *upgrade)(HINTERNET, DWORD_PTR) = sock("WinHttpWebSocketCompleteUpgrade");       /* from Windows 8 on */
    wchar_t host[120], path[400];
    DWORD code = 0, size = sizeof code, got, ever = 0xFFFFFFFF;
    int safe = !strncmp(server, "https://", 8), n = 0, port = safe ? 443 : 80, ok = 0;
    char name[120], *c;
    HINTERNET all, at = 0, ask = 0, line = 0;

    *status = 0, *why = 0;
    if (!pWinHttpOpen || !upgrade) return 0;
    snprintf(name, sizeof name, "%s", strstr(server, "://") ? strstr(server, "://") + 3 : server);
    if ((c = strchr(name, ':'))) *c = 0, port = atoi(c + 1);
    MultiByteToWideChar(CP_UTF8, 0, name, -1, host, 120);
    MultiByteToWideChar(CP_UTF8, 0, w->path, -1, path, 400);
    if (!(all = pWinHttpOpen(L"kofxi-united", WINHTTP_ACCESS_TYPE_DEFAULT_PROXY, 0, 0, 0))) return 0;
    pWinHttpSetTimeouts(all, 6000, 6000, 6000, 10000);
    if ((at = pWinHttpConnect(all, host, port, 0)) && (ask = pWinHttpOpenRequest(at, L"GET", path, 0, 0, 0, safe ? WINHTTP_FLAG_SECURE : 0)) &&
        pWinHttpSetOption(ask, 114 /* WINHTTP_OPTION_UPGRADE_TO_WEB_SOCKET */, 0, 0) && pWinHttpSendRequest(ask, 0, 0, 0, 0, 0, 0) && pWinHttpReceiveResponse(ask, 0)) {
        pWinHttpQueryHeaders(ask, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, 0, &code, &size, 0);
        *status = code;
        if (code == 101) {
            pWinHttpSetOption(ask, WINHTTP_OPTION_RECEIVE_TIMEOUT, &ever, sizeof ever);        /* it may be silent for long */
            line = upgrade(ask, 0);
            if (line) pWinHttpSetOption(line, WINHTTP_OPTION_RECEIVE_TIMEOUT, &ever, sizeof ever);
        } else while (n < most - 1 && pWinHttpReadData(ask, why + n, most - 1 - n, &got) && got) n += got, why[n] = 0;
    }
    if (ask) pWinHttpCloseHandle(ask);
    lock(&w->lock);
    if (line && !w->leave) w->all = all, w->at = at, w->line = line, ok = 1;
    unlock(&w->lock);
    if (!ok) {
        if (line) pWinHttpCloseHandle(line);
        if (at) pWinHttpCloseHandle(at);
        pWinHttpCloseHandle(all);
    }
    return ok;
}
static int hears(WIRE *w, unsigned char *p, int most, int *status)
{
    DWORD (WINAPI *receive)(HINTERNET, void *, DWORD, DWORD *, int *) = sock("WinHttpWebSocketReceive");
    DWORD (WINAPI *query)(HINTERNET, USHORT *, void *, DWORD, DWORD *) = sock("WinHttpWebSocketQueryCloseStatus");
    int n = 0, kind, late = 0;
    DWORD got, wrong;

    *status = 0;
    for (;;) {
        if (!w->line || n == most) return -1;
        wrong = receive(w->line, p + n, most - n, &got, &kind);
        if (wrong == ERROR_WINHTTP_TIMEOUT && ++late < 20 && !w->leave) { rest(200); continue; }
        if (wrong) return -1;
        if (kind == WS_CLOSE) { USHORT s = 0; char why[128]; if (query) query(w->line, &s, why, sizeof why, &got); *status = s; return -1; }
        n += got, late = 0;
        if (kind == WS_BINARY || kind == WS_TEXT) return n;
    }
}
static int says(WIRE *w, const PIECE *k)
{
    DWORD (WINAPI *send)(HINTERNET, int, void *, DWORD) = sock("WinHttpWebSocketSend");
    return w->line && !send(w->line, k->words ? WS_TEXT : WS_BINARY, (void *)k->p, k->n);
}
static void shuts(WIRE *w)              /* with the lock. Whoever is hearing or sending stops */
{
    USES(WinHttpCloseHandle);
    HINTERNET line = w->line;
    w->line = 0;
    if (line) pWinHttpCloseHandle(line), pWinHttpCloseHandle(w->at), pWinHttpCloseHandle(w->all);
}
#else
static int whole(SECURE *k, void *p, int n) { int got = 0, r; while (got < n && (r = secure_read(k, (char *)p + got, n - got)) > 0) got += r; return got == n; }
static int opens(WIRE *w, const char *server, int *status, char *why, int most)
{
    char name[200], s[1400];
    SECURE *k;
    int n = 0, ok = 0;

    *status = 0, *why = 0;
    secure_host(server, name, sizeof name);
    if (!(k = secure_open(server, 6000))) return 0;
    n = snprintf(s, sizeof s, "GET %s HTTP/1.1\r\nHost: %s\r\nUser-Agent: kofxi-united\r\nUpgrade: websocket\r\nConnection: Upgrade\r\nSec-WebSocket-Version: 13\r\nSec-WebSocket-Key: AAAAAAAAAAAAAAAAAAAAAA==\r\n\r\n", w->path, name);
    if (!secure_write(k, s, n)) { secure_close(k); return 0; }
    for (n = 0; n < (int)sizeof s - 1 && secure_read(k, s + n, 1) == 1; ) { s[++n] = 0; if (strstr(s, "\r\n\r\n")) break; }
    sscanf(s, "HTTP/%*s %d", status);
    if (*status != 101) {
        secure_wait(k, 1000);
        for (n = 0; n < most - 1 && secure_read(k, why + n, 1) == 1; ) why[++n] = 0;
        secure_close(k);
        return 0;
    }
    secure_wait(k, 0);                                  /* it may be silent for long */
    lock(&w->lock);
    if (!w->leave) w->line = k, ok = 1;
    unlock(&w->lock);
    if (!ok) secure_close(k);
    return ok;
}
static int hears(WIRE *w, unsigned char *p, int most, int *status)
{
    unsigned char h[10];
    long n;

    *status = 0;
    for (;;) {
        if (!whole(w->line, h, 2)) return -1;
        n = h[1] & 127;
        if (n == 126) { if (!whole(w->line, h + 2, 2)) return -1; n = h[2] << 8 | h[3]; }
        else if (n == 127) { if (!whole(w->line, h + 2, 8)) return -1; n = (long)h[6] << 24 | h[7] << 16 | h[8] << 8 | h[9]; }
        if (n < 0 || n > most || !whole(w->line, p, n)) return -1;
        if ((h[0] & 15) == 8) { *status = n >= 2 ? p[0] << 8 | p[1] : 0; return -1; }
        if ((h[0] & 15) == 9) {                         /* a ping of the server's own: it is answered */
            PIECE *k = malloc(sizeof *k + n);
            if (k) k->n = n, k->words = 2, memcpy(k->p, p, n), lock(&w->lock), k->next = w->out, w->out = k, unlock(&w->lock);
        }
        if ((h[0] & 15) < 3) return n;
    }
}
static int says(WIRE *w, const PIECE *k)
{
    unsigned char *h = malloc(k->n + 14);
    int n = 2, ok;

    if (!h) return 0;
    h[0] = k->words == 2 ? 0x8A : k->words ? 0x81 : 0x82;
    if (k->n < 126) h[1] = 0x80 | k->n;
    else if (k->n < 65536) h[1] = 0x80 | 126, h[2] = k->n >> 8, h[3] = k->n, n = 4;
    else h[1] = 0x80 | 127, memset(h + 2, 0, 4), h[6] = k->n >> 24, h[7] = k->n >> 16, h[8] = k->n >> 8, h[9] = k->n, n = 10;
    memset(h + n, 0, 4), n += 4;                        /* the mask is of zeros */
    memcpy(h + n, k->p, k->n);
    ok = secure_write(w->line, h, n + k->n);
    free(h);
    return ok;
}
static void shuts(WIRE *w) { if (w->line) secure_stop(w->line); }
#endif

/* ---- the two threads ---- */
static void put(PIECE **list, const void *p, int n, int words)          /* with the lock */
{
    PIECE *k = malloc(sizeof *k + n);
    if (!k) return;
    memcpy(k->p, p, n), k->n = n, k->words = words, k->next = 0;
    while (*list) list = &(*list)->next;
    *list = k;
}
static void empties(PIECE **list) { while (*list) { PIECE *k = *list; *list = k->next; free(k); } }

static void done(WIRE *w)               /* of the threads and the game, the last one that leaves takes it all away */
{
    int left;
    lock(&w->lock);
    left = --w->threads;
    unlock(&w->lock);
    if (left) return;
    empties(&w->in), empties(&w->out);
#ifdef _WIN32
    CloseHandle(w->wakes);
#endif
    lock_free(&w->lock);
    free(w);
}
static void wakes(WIRE *w)
{
#ifdef _WIN32
    SetEvent(w->wakes);
#else
    (void)w;
#endif
}

#define THERE_EVERY 40000
#define THERE_WAITS 15000
static void sends(WIRE *w)
{
    double asked = 0;
    unsigned heard = 0, opened = 0;
    int waits = 0;

    for (;;) {
        PIECE *k = 0;
        double now = clock_ms();
        lock(&w->lock);
        if (w->opened != opened) opened = w->opened, asked = now, waits = 0;
        if (w->state == HALL_OPEN && !w->leave) {       /* "are you there?": so that nobody in the middle takes the line for a dead one, and to know if it is. The server answers without waking */
            if (waits && w->heard != heard) waits = 0;
            if (waits && now - asked > THERE_WAITS) waits = 0, asked = now, shuts(w);           /* nobody: it is opened again */
            else if (now - asked > THERE_EVERY) {
                PIECE *p = malloc(sizeof *p + 1);
                if (p) p->n = p->words = 1, *p->p = 'p', p->next = w->out, w->out = p;
                asked = now, heard = w->heard, waits = 1;
            }
        }
        if (w->leave && !w->out) { shuts(w); unlock(&w->lock); break; }
        if (w->state == HALL_OPEN && (k = w->out)) w->out = k->next;
        else if (w->leave) { empties(&w->out); unlock(&w->lock); continue; }
#ifndef _WIN32
        w->says = k != 0;
#endif
        unlock(&w->lock);
        if (k) {
            if (!says(w, k)) { lock(&w->lock); shuts(w); unlock(&w->lock); }
#ifndef _WIN32
            lock(&w->lock), w->says = 0, unlock(&w->lock);
#endif
            free(k);
            continue;
        }
#ifdef _WIN32
        WaitForSingleObject(w->wakes, 200);
#else
        rest(10);
#endif
    }
    done(w);
}

static int why_not(int status, const char *why)
{
    return status == 404 || status == 410 ? HALL_NO_ROOM : strstr(why, "error=version") ? HALL_VERSION : strstr(why, "error=busy") ? HALL_FULL : strstr(why, "error=shut") ? HALL_SHUT :
           strstr(why, "error=removed") ? HALL_REMOVED : HALL_NO_NET;
}
static void works(WIRE *w)
{
    static const char *(*const server)(void) = meet_server;
    unsigned char *p = malloc(HALL_LONG + 16);
    char why[300];
    int n, status, was, next;

    while (p && !w->leave) {
        if (!opens(w, server(), &status, why, sizeof why)) {
            next = why_not(status, why);
            was = w->state;
            if (next == HALL_NO_NET && (was == HALL_LOST ? ++w->again < 12 : ++w->again < 2)) { for (n = 0; n < 25 && !w->leave; n++) rest(100); continue; }
            lock(&w->lock), w->state = next, w->status = status, unlock(&w->lock);
            break;
        }
        lock(&w->lock), w->state = HALL_OPEN, w->again = w->status = 0, w->opened++, unlock(&w->lock);
        wakes(w);
        while ((n = hears(w, p, HALL_LONG + 16, &status)) >= 0) {
            lock(&w->lock), w->heard++;
            if (n != 1 || *p != 'q') put(&w->in, p, n, 0);
            unlock(&w->lock);
        }
        lock(&w->lock);
        shuts(w);
#ifndef _WIN32
        while (w->says) unlock(&w->lock), rest(1), lock(&w->lock);      /* the other thread may be at it */
        secure_close(w->line), w->line = 0;
#endif
        w->status = status;
        w->state = status == 4001 ? HALL_REMOVED : status == 4002 ? HALL_ENDED : status == 4003 ? HALL_SHUT : HALL_LOST;
        unlock(&w->lock);
        if (w->state != HALL_LOST) break;
        for (n = 0; n < 20 && !w->leave; n++) rest(100);
    }
    free(p);
    done(w);
}
#ifdef _WIN32
static DWORD WINAPI worker(void *w) { works(w); return 0; }
static DWORD WINAPI sender(void *w) { sends(w); return 0; }
static int thread(DWORD (WINAPI *run)(void *), WIRE *w) { HANDLE t = CreateThread(0, 1 << 18, run, w, STACK_SIZE_PARAM_IS_A_RESERVATION, 0); if (t) CloseHandle(t); return t != 0; }
#else
static void *worker(void *w) { works(w); return 0; }
static void *sender(void *w) { sends(w); return 0; }
static int thread(void *(*run)(void *), WIRE *w) { pthread_t t; if (pthread_create(&t, 0, run, w)) return 0; pthread_detach(t); return 1; }
#endif

/* ---- the game's side ---- */
static WIRE *wire;
static struct { int id; char name[32]; } people[HALL_MOST];
static int people_n, new_one[HALL_MOST * 2], new_n, lets = 1, plays, was_open, hosts, said_state, tells_it;

static char opens_was[80], score_was[16];
static int listed, was_listed;
static int ended;                       /* the server has said that the room is over */
static int framed;                      /* each piece that comes has in front who sends it, and each one that goes, whom it is for */
static HALL_LINE line;
static char address[900];
static char my_key[20];

static void begin(const char *path)
{
    WIRE *w;

    hall_close();
    if (!(w = calloc(1, sizeof *w))) return;
    lock_new(&w->lock);
#ifdef _WIN32
    w->wakes = CreateEventA(0, 0, 0, 0);
#endif
    snprintf(w->path, sizeof w->path, "%s", path);
    w->state = HALL_ASKS, w->threads = 3;
    wire = w;
    if (!thread(worker, w)) w->state = HALL_NO_NET, done(w);
    if (!thread(sender, w)) done(w);
}
static void coded(char *to, int room, const char *from)
{
    int n = 0;
    for (; *from && n < room - 7; from++)
        if (*from & 0x80) n += sprintf(to + n, "%%%02X%%%02X", 0xC0 | (unsigned char)*from >> 6, 0x80 | (*from & 0x3F));      /* the server talks UTF-8 */
        else if ((*from >= 'a' && *from <= 'z') || (*from >= 'A' && *from <= 'Z') || (*from >= '0' && *from <= '9')) to[n++] = *from;
        else n += sprintf(to + n, "%%%02X", (unsigned char)*from);
    to[n] = 0;
}
void hall_host(const char *code, const char *token, const char *version)
{
    char s[300], v[120];
    coded(v, sizeof v, version);
    snprintf(s, sizeof s, "/v1/hall?code=%s&token=%s&ver=%s&tells=1", code, token, v);
    begin(s);
    hosts = framed = 1;
}
static const char *key_now(void)        /* to come back to the same place, if the line is lost */
{
    unsigned char d[8];
    seal_random(d, sizeof d);
    for (int i = 0; i < 8; i++) sprintf(my_key + 2 * i, "%02x", d[i]);
    return my_key;
}
void hall_line_host(const char *code, const char *token, const char *name, const char *version, int set)
{
    char s[400], v[120], who[120];
    coded(v, sizeof v, version), coded(who, sizeof who, name);
    snprintf(s, sizeof s, "/v1/hall?code=%s&token=%s&name=%s&ver=%s&tells=1&line=1&set=%d&key=%s", code, token, who, v, set, key_now());
    begin(s);
    hosts = framed = 1;
}
void hall_line_join(const char *code, const char *name, const char *version, int play)
{
    char s[400], v[120], who[120];
    coded(v, sizeof v, version), coded(who, sizeof who, name);
    snprintf(s, sizeof s, "/v1/hall?code=%s&name=%s&ver=%s&line=1&play=%d&key=%s", code, who, v, play, key_now());
    begin(s);
    framed = 1;
}
void hall_watch(const char *code, const char *name, const char *version)
{
    char s[400], v[120], who[120];
    coded(v, sizeof v, version), coded(who, sizeof who, name);
    snprintf(s, sizeof s, "/v1/hall?code=%s&name=%s&ver=%s", code, who, v);
    begin(s);
}
static void tell(const char *s)
{
    if (!wire) return;
    lock(&wire->lock), put(&wire->out, s, strlen(s), 1), unlock(&wire->lock);
    wakes(wire);
}
void hall_tell(const char *words) { tell(words); }
void hall_close(void)
{
    WIRE *w = wire;
    if (w) { wire = 0; lock(&w->lock), w->leave = 1, unlock(&w->lock); wakes(w); done(w); }
    if (hosts) meet_told(0);
    people_n = new_n = plays = was_open = hosts = said_state = tells_it = 0, lets = 1;
    *opens_was = *score_was = *address = 0, listed = LISTED_NOT, was_listed = framed = ended = 0;
    memset(&line, 0, sizeof line);
}
void hall_send(int to, const void *p, int n)
{
    PIECE *k;
    if (!wire || n > HALL_LONG || !(k = malloc(sizeof *k + n + 1))) return;
    k->next = 0, k->words = 0, k->n = n + framed, k->p[0] = to;
    memcpy(k->p + framed, p, n);
    lock(&wire->lock);
    { PIECE **list = &wire->out; while (*list) list = &(*list)->next; *list = k; }
    unlock(&wire->lock);
    wakes(wire);
}
void hall_remove(int id) { char s[16]; sprintf(s, "X%d", id); tell(s); }
void hall_lets(int yes) { lets = yes; tell(yes ? "S1" : "S0"); }
void hall_plays(int yes) { *score_was = 0, plays = yes; tell(yes ? "P1" : "P0"); }

void hall_opens(int yes, int set, int two, const char *from)
{
    char s[80] = "O0";
    int n = 0;

    if (!was_open || (line.on ? line.host != line.me : !hosts)) return;
    if (yes) {
        for (n = sprintf(s, "O1\t%d\t%d\t", set, two); *from && n < (int)sizeof s - 3; from++) {
            if (*from & 0x80) s[n++] = 0xC0 | (unsigned char)*from >> 6, s[n++] = 0x80 | (*from & 0x3F);
            else s[n++] = *from;
        }
        s[n] = 0;
    }
    if (!strcmp(s, *opens_was ? opens_was : was_listed ? "" : "O0")) return;
    was_listed = 0;
    strcpy(opens_was, s);
    listed = yes && listed != LISTED ? LISTED_ASKS : listed;
    tell(s);
}
int hall_listed(void) { return *opens_was && opens_was[1] == '1' ? listed : LISTED_NOT; }
void hall_score(int a, int b, int w)
{
    char s[16];
    if (!plays || !was_open || (!line.on && (!hosts || hall_listed() != LISTED))) return;
    if (line.on) snprintf(s, sizeof s, "C%d %d %d", a % 100, b % 100, w); else snprintf(s, sizeof s, "C%d %d", a % 100, b % 100);
    if (strcmp(s, *score_was ? score_was : line.on ? "C0 0 -1" : "C0 0")) strcpy(score_was, s), tell(s);
}

static void who_is(const char *s)               /* "id\tname\n" of each one */
{
    int i, id, was_n = people_n, was[HALL_MOST];
    for (i = 0; i < was_n; i++) was[i] = people[i].id;
    for (people_n = 0; *s && people_n < HALL_MOST; s = strchr(s, '\n') ? strchr(s, '\n') + 1 : s + strlen(s)) {
        const char *t = strchr(s, '\t');
        if (!t || (id = atoi(s)) < 1) continue;
        people[people_n].id = id;
        for (i = 0, t++; *t && *t != '\n' && i < 24; t++) people[people_n].name[i++] = (*t & 0xFC) == 0xC0 && t[1] ? t++, (char)((t[-1] & 3) << 6 | (*t & 0x3F)) : *t;
        people[people_n].name[i] = 0;
        for (i = 0; i < was_n && was[i] != id; i++) {}
        if (i == was_n && new_n < HALL_MOST * 2) new_one[new_n++] = id;
        people_n++;
    }
}
static int name_of(char *to, const char *s, int room)          /* from UTF-8, until a tab or the end of the line */
{
    int i = 0;
    for (; *s && *s != '\n' && *s != '\t' && i < room; s++) to[i++] = (*s & 0xFC) == 0xC0 && s[1] ? s++, (char)((s[-1] & 3) << 6 | (*s & 0x3F)) : *s;
    to[i] = 0;
    return i;
}
/* whose turn it is, and all the others. Who watches the fight are those that do not play: for 1P they are as the people of any other hall */
static void line_is(const char *s)
{
    HALL_LINE l = { 1 };
    char rule = 'W';
    int i, k, id, was_n = people_n, was[HALL_MOST + 2];
    const char *t;

    l.number = line.number + 1;
    if (sscanf(s, "%d\t%c\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%7s", &l.set, &rule, &l.plays, &l.pair, &l.me, &l.won[0], &l.won[1], &l.host, &l.open, l.code) < 9) return;
    l.host_stays = rule == 'H';
    while ((s = strchr(s, '\n')) && *++s && l.n < 10) {
        HALL_ONE *o = &l.who[l.n];
        if (sscanf(s, "%d\t%d\t%d", &o->id, &o->role, &o->is) != 3) break;
        for (i = 0, t = s; i < 3 && t; i++) if ((t = strchr(t, '\t'))) t++;
        if (!t) break;
        name_of(o->name, t, 24), l.n++;
    }
    if (l.host == l.me && line.on && line.host != l.me) *opens_was = 0, listed = l.open ? LISTED : LISTED_NOT, was_listed = l.open;      /* the room is his now, as it was */
    line = l;
    for (i = 0; i < was_n; i++) was[i] = people[i].id;
    for (people_n = i = 0; i < l.n && people_n < HALL_MOST; i++) {
        if (l.who[i].role == ROLE_1P || l.who[i].role == ROLE_2P) continue;
        people[people_n].id = id = l.who[i].id, strcpy(people[people_n].name, l.who[i].name);
        for (k = 0; k < was_n && was[k] != id; k++) {}
        if (k == was_n && new_n < HALL_MOST * 2) new_one[new_n++] = id;
        people_n++;
    }
}
const HALL_LINE *hall_line(void) { return &line; }
const HALL_ONE *hall_role(int role) { int i; for (i = 0; i < line.n; i++) if (line.who[i].role == role) return &line.who[i]; return 0; }
const HALL_ONE *hall_me(void) { int i; for (i = 0; i < line.n; i++) if (line.who[i].id == line.me) return &line.who[i]; return 0; }
int hall_waiting(void) { int i, n = 0; for (i = 0; i < line.n; i++) n += line.who[i].role >= ROLE_LINE; return n; }
const char *hall_address(void) { static char s[sizeof address]; if (!*address) return 0; strcpy(s, address), *address = 0; return s; }

#define ITS(c) ((c) == 'W' || (c) == 'G' || (c) == 'O' || (c) == 'L' || (c) == 'A' || (c) == 'C' || (c) == 'Z')
static int about_them(PIECE *k)                 /* the server says who there is */
{
    char s[HALL_MOST * 40 + 1];
    if (!framed || k->n < 2 || k->p[0] || !ITS(k->p[1])) return 0;
    if (k->p[1] == 'L' || k->p[1] == 'A') {
        char *t = malloc(k->n);
        if (!t) return 1;
        memcpy(t, k->p + 2, k->n - 2), t[k->n - 2] = 0;
        if (k->p[1] == 'L') line_is(t); else snprintf(address, sizeof address, "%s", t);
        free(t);
        return 1;
    }
    if (k->p[1] == 'Z') { ended = 1; return 1; }
    if (k->p[1] == 'C') { if (k->n > 2 && new_n < HALL_MOST * 2) new_one[new_n++] = k->p[2]; return 1; }
    if (k->p[1] == 'O') { if (k->n > 2) listed = k->p[2] & 3; return 1; }
    if (k->p[1] == 'G') { tells_it = 1, meet_told(2); return 1; }        /* somebody has come to play, or it says that it will tell */
    snprintf(s, sizeof s, "%.*s", k->n - 2, (char *)k->p + 2);
    who_is(s);
    return 1;
}
static void who_are(void)                       /* it does not wait for what they have written, that nobody reads in a fight */
{
    PIECE **k, *it, *some = 0, **end = &some;
    lock(&wire->lock);
    for (k = &wire->in; (it = *k); )
        if (it->n >= 2 && !it->p[0] && ITS(it->p[1])) *k = it->next, it->next = 0, *end = it, end = &it->next;
        else k = &it->next;
    unlock(&wire->lock);
    while ((it = some)) some = it->next, about_them(it), free(it);
}
void (*hall_note)(const char *line);
static void tells(int s, int status)            /* for the log: what has changed */
{
    static const char *const what[] = { "", "asking", "open", "lost, trying again", "it cannot be reached, or this Windows has no WebSocket", "no such room", "another version", "no place for one more",
                                        "the host does not let anybody watch", "taken out by the host", "the room is closed" };
    char t[200];
    if (s == said_state) return;
    said_state = s;
    if (!hall_note || s == HALL_ASKS) return;
    snprintf(t, sizeof t, "%s: %s (%d)", hosts ? "spectators, the host's line" : "watching", what[s], status);
    hall_note(t);
}
int hall_frame(void)
{
    int s, status;
    if (!wire) return HALL_OFF;
    lock(&wire->lock), s = wire->state, status = wire->status, unlock(&wire->lock);
    tells(s, status);
    if (hosts && s == HALL_OPEN && !was_open) {         /* again after it was lost: what the server has to know */
        if (!lets) hall_lets(0);
        if (plays) hall_plays(1);
        if (*opens_was) tell(opens_was);
    } else if (framed && s == HALL_OPEN && !was_open && plays) hall_plays(1);
    was_open = s == HALL_OPEN;
    if (framed) who_are();
    if (hosts && s != HALL_OPEN) tells_it = 0;
    if (hosts && s != HALL_OPEN && !line.on) people_n = 0;
    if (hosts) meet_told(tells_it);
    return ended ? HALL_ENDED : s;
}
int hall_people(void) { return people_n; }
const char *hall_person(int i, int *id) { if (i < 0 || i >= people_n) return 0; if (id) *id = people[i].id; return people[i].name; }
int hall_came(void) { int id = new_n ? *new_one : 0; if (new_n) memmove(new_one, new_one + 1, --new_n * sizeof *new_one); return id; }
int hall_next(int *from, void *p, int most)
{
    PIECE *k;
    int n;

    for (;;) {
        if (!wire) return -1;
        lock(&wire->lock);
        if ((k = wire->in)) wire->in = k->next;
        unlock(&wire->lock);
        if (!k) return -1;
        if (about_them(k)) { free(k); continue; }
        n = k->n - framed;
        if (n < 1 || n > most) { free(k); continue; }
        if (from) *from = framed ? k->p[0] : 0;
        memcpy(p, k->p + framed, n), free(k);
        return n;
    }
}
void hall_back(const void *p, int n)
{
    PIECE *k;
    if (!wire || !(k = malloc(sizeof *k + n + 1))) return;
    k->p[0] = 1, memcpy(k->p + framed, p, n), k->n = n + framed, k->words = 0;
    lock(&wire->lock), k->next = wire->in, wire->in = k, unlock(&wire->lock);
}
const HALL hall_here = { hall_people, hall_came, hall_send, hall_next, hall_frame, hall_person, hall_back, hall_score, hall_waiting };
