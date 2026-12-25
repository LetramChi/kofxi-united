/* reset.c - what every screen does on its way out: stop drawing, stop loading, free it all
 * From kofxi-atomiswave's src/game/reset.c, the same game on another board. */

extern char D_009BD9A8;
extern char D_009BD3A8;            /* the loader's step */
extern int D_003663C0;
extern int D_003663C8;

void njSetBackColor(unsigned int c1, unsigned int c2, unsigned int c3);
void nuLoadTextureReqStop(void);
void func_00155A10(void);
void func_00303640(void);
void func_003036C0(void);
void func_003036E0(void);
void func_00303750(void);
void func_0014D1F0(void);
void func_0014CC60(void);
void func_00197F80(void);
void func_0012F670(void);

/* between two screens of the same mode */
void func_001558C0(void)
{
    njSetBackColor(0, 0, 0);
    func_00155A10();
    func_0014CC60();
    func_0014D1F0();
    func_00197F80();
    nuLoadTextureReqStop();
    D_009BD9A8 = 0;
    D_009BD3A8 = 0;
    D_003663C0 = -1;
    D_003663C8 = -1;
    func_00303640();
}

/* and leaving the mode: the characters' and the stage's memory too */
void func_00155940(void)
{
    njSetBackColor(0, 0, 0);
    func_00155A10();
    func_0014CC60();
    func_0014D1F0();
    func_00197F80();
    nuLoadTextureReqStop();
    D_009BD9A8 = 0;
    D_009BD3A8 = 0;
    D_003663C0 = -1;
    D_003663C8 = -1;
    func_00303640();
    func_003036C0();
    func_003036E0();
    func_0012F670();
    func_00303750();
}
