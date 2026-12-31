/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* logo.h - the title's logo, four times larger. The same file in both ports: see logo.c */
#ifndef PORT_LOGO_H
#define PORT_LOGO_H

/* a new picture of 64 x 64, 0xAARRGGBB: is it one of the logo's 40 pieces, ten in each row? 1 and which; 0: no. When they have all been seen the large one is made */
int logo_look(unsigned (*dot)(int x, int y));
/* the sheet of hd.h that has the logo, that many times larger; -1: not yet */
int logo_sheet(int times);
/* the small one, in the picture of the signs (HD_SIGNS): is this piece of it one of it? The sheet that has it, moved so much; or -1 */
int logo_small(int times, float x0, float y0, float x1, float y1, float *dx, float *dy);
/* in each frame: so that it is there before the title, if it was made another day */
void logo_early(int times);
#define LOGO_X(piece) (((piece) - 1) % 10 * 64)
#define LOGO_Y(piece) (((piece) - 1) / 10 * 64)

#endif
