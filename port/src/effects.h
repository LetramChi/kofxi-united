/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* effects.h - the sound chip's effects processor. */
#ifndef PORT_EFFECTS_H
#define PORT_EFFECTS_H

/* registers: 768 words, as the chip has them from 0x803000: 128 factors, 64 delays, a gap and 128 steps of 4.
 * ring: its memory, 0 to 3: 8, 16, 32 or 64 K samples. 0 if there is no memory for it */
int effects_program(const unsigned char *registers, int ring);
void effects_none(void);

/* one sample at 44100 a second: what the channels send to its 16 inputs (as 16 bits) and its 16 outputs */
void effects_run(const float in[16], float out[16]);

#endif
