/* kofxi.h - what SNK's files share: the board's settings and the sx_ library as KOF XI calls it.
 * The sx_ types are atomiswave's (src/lib/sx), copied here as the game sees them. */
#ifndef KOFXI_H
#define KOFXI_H

/* SNK left some functions that must return something without a return: the caller gets what is
 * left in r0. PORT_ONLY writes down what that is; SHC does not see it, as its code would change. */
#ifdef KOFXI_PORT
#define PORT_ONLY(x) x
#else
#define PORT_ONLY(x)
#define PORT_HOST(n) (n)
#endif

/* 8C126CA8: what sxInputInit/sxSmMain get. type[] = { 1, 1, 1, 1 } (four sticks),
 * mode = 0x38 is the Ninja screen mode, set to 49 when sxSysIsCableOk() returns 1. */
typedef struct {
    unsigned char type[4];
    long mode;
} BOARD_CONFIG;

extern BOARD_CONFIG g_board_config;

/* a line of text on a menu page: sx_'s SX_MENU_TEXT, which SNK's own menus use too */
#define WHITE 0xFFC0C0C0
#define GREEN 0xFF00C000
#define LOC(x, y) (((y) << 16) | (x))

typedef struct {
    unsigned short size;
    unsigned long color;
    long loc;
    const char *str;
} SX_MENU_TEXT;

void sxMenuDraw(const SX_MENU_TEXT *text, long count);
/* sx_SystemSetting's own copy of sxMenuDraw (0x8C0F8E74). atomiswave has it static; KOF XI calls
 * it from its GAME SETTINGS pages, so the board's library exports it. */
void sxSettingDraw(const SX_MENU_TEXT *text, long count);
extern const SX_MENU_TEXT sxMenuFrameA[];
extern const long sxMenuFrameACount;
extern const SX_MENU_TEXT sxMenuFrameB[];
extern const long sxMenuFrameBCount;
extern const SX_MENU_TEXT sxMenuExitText[];
extern const long sxMenuExitTextCount;

/* sx_SystemSetting: the SYSTEM SETTINGS page's values */
typedef struct {
    unsigned char advertise;
    unsigned char area;
    unsigned char language;
    unsigned char audio;
    unsigned char volume;
} SX_SYSTEM_CONFIG;

void sxConfigGet(SX_SYSTEM_CONFIG *out);
unsigned long *sxSysGetTime(void);
long sxSramUtlLoad(long no, void *buf, long size);
long sxSramUtlSave(long no, void *buf, long size);

/* sx_Input.c: every input record starts with these four words */
typedef struct {
    unsigned long on;
    unsigned long off;
    unsigned long press;
    unsigned long release;
} SX_BUTTONS;

typedef struct {
    unsigned char meter;
    unsigned long on;
    unsigned long off;
    unsigned long press;
    unsigned long release;
} SX_INPUT_SYSTEM;

SX_INPUT_SYSTEM *sxInputGetSystem(void);
SX_BUTTONS *sxInputGetPlayer(long no);
/* KOF XI takes sxCoinGetSwitch as a byte (atomiswave: Sint32) */
unsigned char sxCoinGetSwitch(unsigned char chute);
signed char sxMenuInput(void);
long sxSysGetScreenType(void);

/* sx_SM_System.c. KOF XI passes SX_SM_COIN as 7 bytes (its copy to the stack is 7 long);
 * atomiswave's has 5 (type, row, value, chute[2]). The last two bytes are not known: the game
 * leaves them unset. */
typedef struct {
    unsigned char type;
    unsigned char row;
    unsigned char value;
    unsigned char chute[2];
    unsigned char unk5[2];
} SX_SM_COIN;

typedef struct {
    unsigned char a;
    unsigned char b;
    unsigned char c;
} SX_SM_GAME;

long sxSmSetGame(SX_SM_GAME game);
long sxSmSetCoin(SX_SM_COIN coin);
long sxConfigSetLanguages(unsigned char area, unsigned char count, ...);
void sxSysSetVideoMode(long mode);
void sxConfigMenuClearUser(void);
long sxConfigSetAreas(unsigned char count, ...);
void sxClearMenuSetHighScore(void (*func)(void));
void sxConfigMenuSetGameSetting(long (*func)(void));
void sxMenuClearKeys(void);
void sxMenuSetKeyNext(unsigned long key);
void sxMenuSetKeyEnter(unsigned long key);
void sxTestMenuSetIoTest(long (*func)(void));
long sxSramUtlInit(unsigned long id, long *size);
void sxCoinSettingSetNoContinue(unsigned char on);
long sxSysCheckTest(void);

/* Ninja (NjSystem.h, NjDebug.h) */
void njSetBackColor(unsigned long col1, unsigned long col2, unsigned long col3);
void njPrintSize(unsigned short size);
void njPrintColor(unsigned long c);
void njPrintC(long loc, const char *s);

typedef struct {
    float x, y, z;
    unsigned long col;
} NJS_POLYGON_VTX;

void njDrawPolygon(NJS_POLYGON_VTX *polygon, long count, long trans);

/* Ninja (NjChunk.h) */
void njControl3D(unsigned long flag);
void njSetConstantAttr(unsigned long and_attr, unsigned long or_attr);

/* Shinobi */
unsigned long syTmrGetCount(void);

/* the C library (sh4nlfzn; KOF XI's srand at 0x8C0FC970 is another build than R2.00J's) */
void srand(unsigned int seed);

/* backup block 1: the game settings, 12 bytes. Separate members, not an array: SHC loads the
 * value before a member's address, but an array element's address first. s0 is also the page
 * the GAME SETTINGS menu is on. */
typedef struct {
    unsigned char s0, s1, s2, s3, s4, s5, s6, s7, s8, s9, s10, s11;
} BACKUP_SETTINGS;

/* backup blocks 3 and 4: the two score tables, 10 entries each */
typedef struct {
    unsigned short chr[3];      /* the team */
    char name[4];
    long score;
} SCORE16;

typedef struct {
    unsigned short chr[3];
    char name[4];
    short wins;
} SCORE12;

/* 8C189128: what the game keeps in the backup memory, one struct. Block 2 (btn: the shot of
 * each button) is a member array: SHC loads its element's value before the struct's address,
 * as the ROM does, and a plain array's after. */
typedef struct {
    BACKUP_SETTINGS set;        /* block 1 */
    unsigned short btn[5];      /* block 2 */
    SCORE16 score16[10];        /* block 3 */
    SCORE12 score12[10];        /* block 4 */
} BACKUP;

extern BACKUP g_backup;

/* a clip of a movie (14 bytes): where its picture is in the texture, or (a = 1) a picture of
 * its own, c its number, cut in u x v textures */
typedef struct {
    short a, b, c;
    short u, v;                 /* 6 */
    short w, h;                 /* 10 */
} CLIPDEF;

#endif
