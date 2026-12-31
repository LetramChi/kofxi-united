/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* later.c - see later.h */
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "later.h"

typedef struct JOB { void (*job)(void *); void *with; struct JOB *next; } JOB;
static JOB *first, *last;
static int works;                       /* the thread is at it */
static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t rests = PTHREAD_COND_INITIALIZER;

static void *all(void *nothing)
{
    for (;;) {
        JOB *t;
        pthread_mutex_lock(&lock);
        if (!(t = first)) works = 0, pthread_cond_broadcast(&rests);
        else first = t->next;
        pthread_mutex_unlock(&lock);
        if (!t) return nothing;
        t->job(t->with), free(t);
    }
}

void later_wait(void)
{
    pthread_mutex_lock(&lock);
    while (works) pthread_cond_wait(&rests, &lock);
    pthread_mutex_unlock(&lock);
}

void later_do(void (*job)(void *), void *with)
{
    static int told;
    JOB *t = calloc(1, sizeof *t);
    pthread_attr_t how;
    pthread_t thread;
    int begins;

    if (!t) { later_wait(), job(with); return; }
    if (!told) told = 1, atexit(later_wait);
    t->job = job, t->with = with;
    pthread_mutex_lock(&lock);
    if (first) last->next = t; else first = t;
    last = t, begins = !works, works = 1;
    pthread_mutex_unlock(&lock);
    if (!begins) return;
    pthread_attr_init(&how);
    pthread_attr_setdetachstate(&how, PTHREAD_CREATE_DETACHED);
    pthread_attr_setstacksize(&how, 262144);
    if (pthread_create(&thread, &how, all, 0)) all(0);              /* there is none: here and now */
    pthread_attr_destroy(&how);
}

typedef struct { char path[200]; void *bytes; int n; volatile int *failed; } WHOLE;
static void whole(void *with)
{
    WHOLE *w = with;
    FILE *f = fopen(w->path, "wb");
    int good = 0;
    if (f) {
        good = fwrite(w->bytes, 1, w->n, f) == (size_t)w->n;
        if (fclose(f)) good = 0;
        if (!good) remove(w->path);
    }
    if (w->failed && !good) *w->failed = 1;
    free(w->bytes), free(w);
}
void later_write(const char *path, void *bytes, int n, volatile int *failed)
{
    WHOLE *w = malloc(sizeof *w);
    if (!w) { free(bytes); if (failed) *failed = 1; return; }
    snprintf(w->path, sizeof w->path, "%s", path);
    w->bytes = bytes, w->n = n, w->failed = failed;
    later_do(whole, w);
}
