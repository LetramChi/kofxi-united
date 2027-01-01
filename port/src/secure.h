/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* secure.h - Linux: a line to a server of internet, closed with TLS or, for tests with one in this PC, open. Windows has its own (winhttp).
 * One thread may read while another one writes. */
#ifndef PORT_SECURE_H
#define PORT_SECURE_H

typedef struct SECURE SECURE;
/* at: "https://name", "http://name:port", and whatever comes after a / is not looked at. ms: to connect, and to wait for each piece until secure_wait says another. 0: it could not be */
SECURE *secure_open(const char *at, int ms);
void secure_wait(SECURE *s, int ms);                    /* 0: for ever */
int secure_read(SECURE *s, void *to, int n);            /* how many bytes; 0, it has ended or nobody answers */
int secure_write(SECURE *s, const void *from, int n);   /* 1: all of it */
void secure_stop(SECURE *s);                            /* whoever is reading or writing stops */
void secure_close(SECURE *s);
void secure_host(const char *at, char *name, int room); /* "name" or "name:port", for the server */

/* GET or, with a body, POST. What it answers, in memory that is the caller's, with a 0 after it; 0: it did not come, or it is larger than `most`.
 * It goes where it is sent (GitHub's files are in another place). done: of 100, as it comes */
unsigned char *secure_get(const char *url, const char *body, int most, int *n, int *status, volatile int *done);

#endif
