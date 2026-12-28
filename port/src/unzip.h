/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* unzip.h - what a zip has inside: the arcade's ROMs (cart.c), and a new version of the program (update.c) */
#ifndef PORT_UNZIP_H
#define PORT_UNZIP_H
#include <stdio.h>
unsigned zip_crc32(const unsigned char *p, unsigned n);
int zip_inflate(FILE *f, unsigned packed, unsigned char *out, unsigned size);   /* deflate, from where the file is. 1: it is whole, size bytes */
#endif
