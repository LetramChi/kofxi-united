/*
 * sx_ColorTest - the COLOR TEST page of the operator's menu: four bars, red, green, blue and
 * white, of 16 steps each from black up to full (step n is n * 0x11 in each channel), drawn
 * as 8x16 quads from (120, 80), scaled for the screen type.
 *
 * Matches KOF XI (0x8C103ABC, 572 bytes), NGBC (0x8C12E7FC) and NeoWave (0x8C21F570).
 * Every sx... name here is ours. The 52 bytes between the quad and the colour table in the
 * frame are not used by the code; they are kept as an unused array so the frame matches.
 */
#include "sx_build.h"
typedef unsigned char  Uint8;
typedef signed char    Sint8;
typedef unsigned short Uint16;
typedef signed long    Sint32;
typedef unsigned long  Uint32;
typedef float          Float;

typedef struct {
    Float  x;
    Float  y;
    Float  z;
    Uint32 col;
} NJS_POLYGON_VTX;

typedef struct {
    Float x;
    Float y;
} NJS_POINT2;

void njSetBackColor(Uint32 a, Uint32 b, Uint32 c);
void njDrawPolygon2DExStart(Sint32 trans);
void njDrawPolygon2DExSetData(NJS_POLYGON_VTX *p, Sint32 count);
void njDrawPolygon2DExEnd(void);

typedef struct {
    Uint16      size;
    Uint32      color;
    Sint32      loc;
    const char *str;
} SX_MENU_TEXT;

void sxMenuDraw(const void *text, Sint32 count);
Sint8 sxMenuInput(void);
Sint32 sxSysGetScreenType(void);

extern const SX_MENU_TEXT sxMenuExitText[];
extern const Sint32 sxMenuExitTextCount;
#define LOCATION(x, y)  (((x) << 16) | (y))

const SX_MENU_TEXT sxColorText[] = {
    { 16, 0xFF00C000, LOCATION(5, 1), "COLOR TEST" },
    { 8, 0xFFC0C0C0, LOCATION(9, 11), "  RED" },
    { 8, 0xFFC0C0C0, LOCATION(9, 13), "GREEN" },
    { 8, 0xFFC0C0C0, LOCATION(9, 15), " BLUE" },
    { 8, 0xFFC0C0C0, LOCATION(9, 17), "WHITE" },
};
const Sint32 sxColorTextCount = 5;

static const char *const sxColorTestVer = "\nsx_ColorTest Ver " SXV_COLORTEST "\n";

/* the COLOR TEST page: four bars (red, green, blue, white) of 16 steps; returns 0 on EXIT */
Sint32 sxColorTestExec(void)
{
    Sint32 i;
    Sint32 j;
    Sint32 k;
    NJS_POLYGON_VTX vtx[4];
    Uint32 unusedArea[13];
    Uint32 color[4] = { 0x110000, 0x001100, 0x000011, 0x111111 };
    Float y;
    Float x;
    NJS_POINT2 quad[4] = { { 0.0f, 0.0f }, { 8.0f, 0.0f }, { 0.0f, 16.0f }, { 8.0f, 16.0f } };
    Sint32 unused;

    njSetBackColor(0, 0, 0);
    sxMenuDraw(sxMenuExitText, sxMenuExitTextCount);
    sxMenuDraw(sxColorText, sxColorTextCount);
    for (i = 0; i < 4; i++) {
        y = (i * 16 + 80.0f) * sxSysGetScreenType();
        for (j = 0; j < 16; j++) {
            x = (j * 8 + 120.0f) * sxSysGetScreenType();
            for (k = 0; k < 4; k++) {
                vtx[k].x = x + quad[k].x * sxSysGetScreenType();
                vtx[k].y = y + quad[k].y * sxSysGetScreenType();
                vtx[k].z = 1.0f;
                vtx[k].col = color[i] * j | 0xFF000000;
            }
            njDrawPolygon2DExStart(0);
            njDrawPolygon2DExSetData(vtx, 4);
            njDrawPolygon2DExEnd();
        }
    }
    if (sxMenuInput() == 2) {
        return 0;
    } else {
        return 1;
    }
}
