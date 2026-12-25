/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* text.h - the letters the port draws. */
#ifndef PORT_TEXT_H
#define PORT_TEXT_H

extern const unsigned char font[64][7];
void text_draw(void);                   /* what njPrint* was given this frame, over the picture */
void text_begin(void);
int text_any(void);

#endif
