/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* secure.c - see secure.h. With Mbed TLS (NOTICE.md), and the certificates this system trusts: without them nothing is asked for. */
#ifndef _WIN32
#include <errno.h>
#include <fcntl.h>
#include <netdb.h>
#include <poll.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/socket.h>
#include <time.h>
#include <unistd.h>
#include "secure.h"
#ifdef WITH_TLS
#include <mbedtls/ctr_drbg.h>
#include <mbedtls/entropy.h>
#include <mbedtls/ssl.h>
#include <mbedtls/x509_crt.h>
#include <psa/crypto.h>
#endif

struct SECURE {
    int k, safe, ms;
    volatile int stops;
    pthread_mutex_t lock;                   /* of the TLS, that is not for two at once */
#ifdef WITH_TLS
    mbedtls_ssl_context ssl;
    mbedtls_ssl_config how;
#endif
};

static double clock_ms(void)
{
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec * 1000.0 + t.tv_nsec / 1e6;
}

void secure_host(const char *at, char *name, int room)
{
    const char *p = strstr(at, "://");
    p = p ? p + 3 : at;
    snprintf(name, room, "%.*s", (int)strcspn(p, "/"), p);
}

#ifdef WITH_TLS
static mbedtls_x509_crt trusted;
static mbedtls_entropy_context chance;
static mbedtls_ctr_drbg_context dice;
static pthread_mutex_t dice_lock = PTHREAD_MUTEX_INITIALIZER;
static int ready;                           /* 1: yes; -1: this system has no certificates */
static int rolls(void *nothing, unsigned char *to, size_t n)
{
    int wrong;
    pthread_mutex_lock(&dice_lock);
    wrong = mbedtls_ctr_drbg_random(&dice, to, n);
    pthread_mutex_unlock(&dice_lock);
    return wrong;
}
static void prepare(void)
{
    static const char *const places[] = { "/etc/ssl/certs/ca-certificates.crt", "/etc/pki/tls/certs/ca-bundle.crt", "/etc/ssl/ca-bundle.pem", "/etc/pki/ca-trust/extracted/pem/tls-ca-bundle.pem", "/etc/ssl/cert.pem" };
    const char *own = getenv("SSL_CERT_FILE");
    unsigned i;

    ready = -1;
    mbedtls_x509_crt_init(&trusted), mbedtls_entropy_init(&chance), mbedtls_ctr_drbg_init(&dice);
    if (psa_crypto_init() != PSA_SUCCESS || mbedtls_ctr_drbg_seed(&dice, mbedtls_entropy_func, &chance, (const unsigned char *)"kofxi united", 12)) return;
    if (own && *own && mbedtls_x509_crt_parse_file(&trusted, own) >= 0) ready = 1;      /* more than 0: some that it does not know, and the rest are well */
    for (i = 0; i < sizeof places / sizeof *places && ready < 0; i++) if (!access(places[i], R_OK) && mbedtls_x509_crt_parse_file(&trusted, places[i]) >= 0 && trusted.version) ready = 1;
    if (ready < 0) fprintf(stderr, "this system has no certificates: nothing of internet can be asked for\n");
}
static int sends(void *with, const unsigned char *p, size_t n)
{
    int did = send(((SECURE *)with)->k, p, n, MSG_NOSIGNAL);
    return did >= 0 ? did : errno == EAGAIN || errno == EINTR ? MBEDTLS_ERR_SSL_WANT_WRITE : -1;
}
static int hears(void *with, unsigned char *p, size_t n)
{
    int did = recv(((SECURE *)with)->k, p, n, 0);
    return did >= 0 ? did : errno == EAGAIN || errno == EINTR ? MBEDTLS_ERR_SSL_WANT_READ : -1;
}
#endif

/* until there is something to read, or room to write. 0: too late, or it stops */
static int waits(SECURE *s, int write, double until)
{
    while (!s->stops) {
        struct pollfd p = { s->k, write ? POLLOUT : POLLIN, 0 };
        double left = until ? until - clock_ms() : 200;
        if (until && left <= 0) return 0;
        if (poll(&p, 1, left > 200 ? 200 : (int)left + 1) > 0) return 1;
    }
    return 0;
}

static int connects(const char *name, const char *port, double until)
{
    struct addrinfo how = { 0 }, *all = 0, *a;
    int k = -1;

    how.ai_socktype = SOCK_STREAM;
    if (getaddrinfo(name, port, &how, &all)) return -1;
    for (a = all; a && k < 0; a = a->ai_next) {
        struct pollfd p;
        int wrong = 0, left = until - clock_ms();
        socklen_t size = sizeof wrong;
        if (left < 1) break;
        if ((k = socket(a->ai_family, SOCK_STREAM | SOCK_NONBLOCK | SOCK_CLOEXEC, 0)) < 0) continue;
        p.fd = k, p.events = POLLOUT;
        if (a->ai_next && left > 2000) left = 2000;         /* IPv6 that goes nowhere: the next one */
        if (connect(k, a->ai_addr, a->ai_addrlen) && (errno != EINPROGRESS || poll(&p, 1, left) < 1 || getsockopt(k, SOL_SOCKET, SO_ERROR, &wrong, &size) || wrong)) close(k), k = -1;
    }
    freeaddrinfo(all);
    return k;
}

SECURE *secure_open(const char *at, int ms)
{
    SECURE *s = calloc(1, sizeof *s);
    double until = clock_ms() + ms;
    char name[200], port[8], *c;

    if (!s) return 0;
    s->safe = strncmp(at, "http://", 7) != 0, s->ms = ms;
    pthread_mutex_init(&s->lock, 0);
    secure_host(at, name, sizeof name);
    snprintf(port, sizeof port, "%d", s->safe ? 443 : 80);
    if ((c = strchr(name, ':'))) *c = 0, snprintf(port, sizeof port, "%.6s", c + 1);
    if ((s->k = connects(name, port, until)) < 0) goto no;
    if (!s->safe) return s;
#ifdef WITH_TLS
    {
        static pthread_once_t once = PTHREAD_ONCE_INIT;
        int is;
        pthread_once(&once, prepare);
        mbedtls_ssl_init(&s->ssl), mbedtls_ssl_config_init(&s->how);
        if (ready < 0 || mbedtls_ssl_config_defaults(&s->how, MBEDTLS_SSL_IS_CLIENT, MBEDTLS_SSL_TRANSPORT_STREAM, MBEDTLS_SSL_PRESET_DEFAULT)) goto no;
        mbedtls_ssl_conf_authmode(&s->how, MBEDTLS_SSL_VERIFY_REQUIRED);
        mbedtls_ssl_conf_ca_chain(&s->how, &trusted, 0);
        mbedtls_ssl_conf_rng(&s->how, rolls, 0);
        if (mbedtls_ssl_setup(&s->ssl, &s->how) || mbedtls_ssl_set_hostname(&s->ssl, name)) goto no;
        mbedtls_ssl_set_bio(&s->ssl, s, sends, hears, 0);
        while ((is = mbedtls_ssl_handshake(&s->ssl))) {
            if (is != MBEDTLS_ERR_SSL_WANT_READ && is != MBEDTLS_ERR_SSL_WANT_WRITE) { fprintf(stderr, "%s: TLS %04X, %X\n", name, -is, (unsigned)mbedtls_ssl_get_verify_result(&s->ssl)); goto no; }
            if (!waits(s, is == MBEDTLS_ERR_SSL_WANT_WRITE, until)) goto no;
        }
        return s;
    }
#endif
no:
    secure_close(s);
    return 0;
}

void secure_wait(SECURE *s, int ms) { s->ms = ms; }

int secure_read(SECURE *s, void *to, int n)
{
    double until = s->ms ? clock_ms() + s->ms : 0;

    while (!s->stops) {
        int is, write = 0;
        if (!s->safe) {
            is = recv(s->k, to, n, 0);
            if (is >= 0) return is;
            if (errno != EAGAIN && errno != EINTR) return 0;
        }
#ifdef WITH_TLS
        else {
            pthread_mutex_lock(&s->lock);
            is = mbedtls_ssl_read(&s->ssl, to, n);
            pthread_mutex_unlock(&s->lock);
            if (is > 0) return is;
            if (is == MBEDTLS_ERR_SSL_RECEIVED_NEW_SESSION_TICKET) continue;
            if (is != MBEDTLS_ERR_SSL_WANT_READ && is != MBEDTLS_ERR_SSL_WANT_WRITE) return 0;
            write = is == MBEDTLS_ERR_SSL_WANT_WRITE;
        }
#endif
        if (!waits(s, write, until)) return 0;
    }
    return 0;
}

int secure_write(SECURE *s, const void *from, int n)
{
    const unsigned char *p = from;
    double until = clock_ms() + 10000;

    while (n > 0 && !s->stops) {
        int is = 0, read = 0;
        if (!s->safe) {
            is = send(s->k, p, n, MSG_NOSIGNAL);
            if (is < 0 && errno != EAGAIN && errno != EINTR) return 0;
        }
#ifdef WITH_TLS
        else {
            pthread_mutex_lock(&s->lock);           /* it wants the same bytes until they are gone: nobody else writes meanwhile */
            is = mbedtls_ssl_write(&s->ssl, p, n);
            pthread_mutex_unlock(&s->lock);
            if (is < 0 && is != MBEDTLS_ERR_SSL_WANT_READ && is != MBEDTLS_ERR_SSL_WANT_WRITE) return 0;
            read = is == MBEDTLS_ERR_SSL_WANT_READ;
        }
#endif
        if (is > 0) p += is, n -= is;
        else if (!waits(s, !read, until)) return 0;
    }
    return n <= 0;
}

void secure_stop(SECURE *s) { s->stops = 1; shutdown(s->k, SHUT_RDWR); }

void secure_close(SECURE *s)
{
    if (!s) return;
#ifdef WITH_TLS
    if (s->safe && s->k >= 0 && ready) mbedtls_ssl_free(&s->ssl), mbedtls_ssl_config_free(&s->how);
#endif
    if (s->k >= 0) close(s->k);
    pthread_mutex_destroy(&s->lock);
    free(s);
}

/* ---- a file, or a question ---- */
typedef struct { SECURE *s; unsigned char p[8192]; int at, n; } FLOW;
static int more_of(FLOW *f) { if (f->at == f->n) f->n = secure_read(f->s, f->p, sizeof f->p), f->at = 0; if (f->n < 0) f->n = 0; return f->n > f->at; }
static int one(FLOW *f) { return more_of(f) ? f->p[f->at++] : -1; }
static int some(FLOW *f, unsigned char *to, int n)
{
    if (!more_of(f)) return 0;
    if (n > f->n - f->at) n = f->n - f->at;
    memcpy(to, f->p + f->at, n), f->at += n;
    return n;
}
static int a_line(FLOW *f, char *to, int room)      /* without its end. 0: there are no more */
{
    int n = 0, c;
    while ((c = one(f)) >= 0 && c != '\n') if (n < room - 1 && c != '\r') to[n++] = c;
    to[n] = 0;
    return c >= 0;
}

static unsigned char *asks(const char *url, const char *body, int most, int *n, int *status, volatile int *done, char *next, int next_room)
{
    static const char kind[] = "Content-Type: application/x-www-form-urlencoded\r\n";
    FLOW *f = calloc(1, sizeof *f);
    char s[1400], host[220], ask[2400];
    const char *path = strstr(url, "://");
    unsigned char *to = 0, *more;
    int size, length = -1, pieces = 0, room, got, left;

    path = path ? strchr(path + 3, '/') : 0;
    secure_host(url, host, sizeof host);
    if (!f || !(f->s = secure_open(url, 8000))) { free(f); return 0; }
    size = snprintf(ask, sizeof ask, "%s %s HTTP/1.1\r\nHost: %s\r\nUser-Agent: kofxi-united\r\nAccept: */*\r\nConnection: close\r\n", body ? "POST" : "GET", path ? path : "/", host);
    if (body) size += snprintf(ask + size, sizeof ask - size, "%sContent-Length: %d\r\n", kind, (int)strlen(body));
    size += snprintf(ask + size, sizeof ask - size, "\r\n");
    if (size >= (int)sizeof ask || !secure_write(f->s, ask, size) || (body && !secure_write(f->s, body, strlen(body)))) goto end;
    secure_wait(f->s, 15000);
    if (!a_line(f, s, sizeof s) || sscanf(s, "HTTP/%*s %d", status) != 1) goto end;
    while (a_line(f, s, sizeof s) && *s) {
        if (!strncasecmp(s, "Content-Length:", 15)) length = atoi(s + 15);
        if (!strncasecmp(s, "Transfer-Encoding:", 18) && strstr(s, "chunked")) pieces = 1;
        if (!strncasecmp(s, "Location:", 9)) snprintf(next, next_room, "%s", s + 9 + strspn(s + 9, " "));
    }
    if (length >= most) goto end;
    room = (length > 0 ? length : 16384) + 1;
    if (!(to = malloc(room))) goto end;
    for (*n = 0, left = pieces ? 0 : length < 0 ? most : length; ; left -= got) {
        if (!left && pieces) {
            if (*n && !a_line(f, s, sizeof s)) goto bad;            /* the end of the one before */
            if (!a_line(f, s, sizeof s)) goto bad;
            if (!(left = (int)strtoul(s, 0, 16))) break;
            if (left < 0 || left >= most) goto bad;
        }
        if (!left) break;
        if (*n >= most - 1) goto bad;
        if (*n == room - 1) { if (!(more = realloc(to, room = room * 2 > most ? most : room * 2))) goto bad; to = more; }
        if (!(got = some(f, to + *n, left < room - 1 - *n ? left : room - 1 - *n))) { if (!pieces && length < 0) break; goto bad; }
        *n += got;
        if (done && length > 0) *done = (int)(*n * 100.0 / length);
    }
    to[*n] = 0;
    goto end;
bad:
    free(to), to = 0;
end:
    secure_close(f->s), free(f);
    return to;
}

unsigned char *secure_get(const char *url, const char *body, int most, int *n, int *status, volatile int *done)
{
    char now[1400], next[1400];
    unsigned char *p = 0;
    int times;

    snprintf(now, sizeof now, "%s", url);
    for (times = 0; times < 5; times++) {
        *n = *status = 0, *next = 0;
        p = asks(now, body, most, n, status, done, next, sizeof next);
        if (*status < 301 || *status > 308 || !*next || (!strncmp(now, "https", 5) && strncmp(next, "https://", 8))) break;
        free(p), p = 0;
        snprintf(now, sizeof now, "%s", next);
    }
    return p;
}
#endif
