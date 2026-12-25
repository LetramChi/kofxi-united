/*
 * sx_CrossHatch - the CROSS HATCH page of the operator's menu: a white grid of 16-pixel
 * squares (the two middle rows left out), a white band and a white box in the middle, and
 * red dashes 8 pixels in from each edge of the screen; all scaled for the screen type.
 *
 * Matches KOF XI (0x8C103CF8, 1,896 bytes), NGBC (0x8C12EA38) and NeoWave (0x8C21F7AC).
 * Every sx... name here is ours. The unused locals keep the frame as in the original.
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
void njDrawLineExStart(Float r, Uint32 BaseColor, Sint32 Trans);
void njDrawLine2DExSetList(NJS_POINT2 *vtx, Float ooz, Sint32 Count);
void njDrawLineExEnd(void);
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

const SX_MENU_TEXT sxCrossText[] = {
    { 16, 0xFF00C000, LOCATION(5, 1), "CROSS HATCH" },
    { 8, 0xFFC00000, LOCATION(1, 1), "CROSS HATCH" },
    { 8, 0xFFC00000, LOCATION(28, 1), "CROSS HATCH" },
    { 8, 0xFFC00000, LOCATION(1, 28), "CROSS HATCH" },
    { 8, 0xFFC00000, LOCATION(28, 28), "CROSS HATCH" },
};
const Sint32 sxCrossTextCount = 5;

static const char *const sxCrossHatchVer = "\nsx_CrossHatch Ver " SXV_CROSSHATCH "\n";

/* the CROSS HATCH page; returns 0 on EXIT */
Sint32 sxCrossHatchExec(void)
{
    Uint16 i;
    NJS_POLYGON_VTX quad[4];
    Uint32 unusedA[4];
    NJS_POINT2 line[2];
    Uint32 unusedB[2];
    Uint32 color2;
    Uint32 color;
    Uint32 unusedC;

    njSetBackColor(0, 0, 0);
    sxMenuDraw(sxMenuExitText, sxMenuExitTextCount);
    sxMenuDraw(sxCrossText, sxCrossTextCount);

    /* a white band from 96 to 144, one line a pixel */
    color = 0xFFF0F0F0;
    color2 = 0xFFF0F0F0;
    for (i = 0; i < 320; i++) {
        if (sxSysGetScreenType() == 2) {
            line[0].x = i * sxSysGetScreenType() + 0.5f;
            line[1].x = i * sxSysGetScreenType() + 0.5f;
        } else {
            line[0].x = i * 2 + 0.5f;
            line[1].x = i * 2 + 0.5f;
        }
        line[0].y = sxSysGetScreenType() * 96;
        line[1].y = sxSysGetScreenType() * 144;
        njDrawLineExStart(0.5f, color, 0);
        njDrawLine2DExSetList(line, 1.0f, 2);
        njDrawLineExEnd();
    }

    /* the white grid: 20 columns and 13 rows of 16 pixels, with a right and a bottom edge */
    for (i = 0; i < 20; i++) {
        line[0].x = i * sxSysGetScreenType() * 16 + 0.5f;
        line[1].x = i * sxSysGetScreenType() * 16 + 0.5f;
        line[0].y = 0.0f;
        line[1].y = sxSysGetScreenType() * 240;
        njDrawLineExStart(0.5f, color, 0);
        njDrawLine2DExSetList(line, 1.0f, 2);
        njDrawLineExEnd();
    }
    line[0].x = sxSysGetScreenType() * 320 - 1 + 0.5f;
    line[1].x = sxSysGetScreenType() * 320 - 1 + 0.5f;
    njDrawLineExStart(0.5f, color, 0);
    njDrawLine2DExSetList(line, 1.0f, 2);
    njDrawLineExEnd();
    for (i = 0; i < 15; i++) {
        if (i == 7 || i == 8) {
            continue;
        }
        line[0].y = i * sxSysGetScreenType() * 16 + 0.5f;
        line[1].y = i * sxSysGetScreenType() * 16 + 0.5f;
        line[0].x = 0.0f;
        line[1].x = sxSysGetScreenType() * 320;
        njDrawLineExStart(0.5f, color, 0);
        njDrawLine2DExSetList(line, 1.0f, 2);
        njDrawLineExEnd();
    }
    line[0].y = sxSysGetScreenType() * 240 - 2;
    line[1].y = sxSysGetScreenType() * 240 - 2;
    line[0].x = 0.0f;
    line[1].x = sxSysGetScreenType() * 320;
    njDrawLineExStart(0.5f, color, 0);
    njDrawLine2DExSetList(line, 1.0f, 2);
    njDrawLineExEnd();

    /* a white box in the middle */
    quad[0].x = sxSysGetScreenType() * 112.0f;
    quad[0].y = sxSysGetScreenType() * 80.0f;
    quad[0].z = 1.0f;
    quad[0].col = 0xFFFFFFFF;
    quad[1].x = sxSysGetScreenType() * 208.0f;
    quad[1].y = sxSysGetScreenType() * 80.0f;
    quad[1].z = 1.0f;
    quad[1].col = 0xFFFFFFFF;
    quad[2].x = sxSysGetScreenType() * 112.0f;
    quad[2].y = sxSysGetScreenType() * 160.0f;
    quad[2].z = 1.0f;
    quad[2].col = 0xFFFFFFFF;
    quad[3].x = sxSysGetScreenType() * 208.0f;
    quad[3].y = sxSysGetScreenType() * 160.0f;
    quad[3].z = 1.0f;
    quad[3].col = 0xFFFFFFFF;
    njDrawPolygon2DExStart(0);
    njDrawPolygon2DExSetData(quad, 4);
    njDrawPolygon2DExEnd();

    /* red dashes along the top and bottom edges, then the left and right */
    color = 0xFFF00000;
    color2 = 0xFFF00000;
    for (i = 0; i < sxSysGetScreenType() * 304 / 4; i++) {
        line[0].x = sxSysGetScreenType() * 8 + i * 4;
        line[1].x = line[0].x + 2.0f;
        line[0].y = sxSysGetScreenType() * 8 + -0.5f;
        line[1].y = sxSysGetScreenType() * 8 + -0.5f;
        njDrawLineExStart(0.5f, color, 0);
        njDrawLine2DExSetList(line, 1.0f, 2);
        njDrawLineExEnd();
        line[0].y = sxSysGetScreenType() * 232 + 0.5f;
        line[1].y = sxSysGetScreenType() * 232 + 0.5f;
        njDrawLineExStart(0.5f, color, 0);
        njDrawLine2DExSetList(line, 1.0f, 2);
        njDrawLineExEnd();
    }
    for (i = 0; i < sxSysGetScreenType() * 224 / 4; i++) {
        line[0].y = sxSysGetScreenType() * 8 + i * 4;
        line[1].y = line[0].y + 2.0f;
        line[0].x = sxSysGetScreenType() * 8 + -0.5f;
        line[1].x = sxSysGetScreenType() * 8 + -0.5f;
        njDrawLineExStart(0.5f, color, 0);
        njDrawLine2DExSetList(line, 1.0f, 2);
        njDrawLineExEnd();
        line[0].x = sxSysGetScreenType() * 312 + 0.5f;
        line[1].x = sxSysGetScreenType() * 312 + 0.5f;
        njDrawLineExStart(0.5f, color, 0);
        njDrawLine2DExSetList(line, 1.0f, 2);
        njDrawLineExEnd();
    }
    if (sxMenuInput() == 2) {
        return 0;
    } else {
        return 1;
    }
}
