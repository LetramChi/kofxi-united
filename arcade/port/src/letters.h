/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* letters.h - the letters of the event mode's screen: from '!' to '_', in two sizes. */
#ifndef PORT_LETTERS_H
#define PORT_LETTERS_H

typedef struct { unsigned long at; unsigned char w; } LETTER;    /* its first dot, and its width: the picture has 2 more */
extern const unsigned char letters_height[2];
extern const LETTER letters[2][63];
extern const unsigned char letters_dots[];                  /* two dots a byte, the first one above */

#endif
