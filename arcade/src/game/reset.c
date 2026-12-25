/* reset.c - what every screen does on its way out: stop drawing, stop loading, free it all
 * @base 8C0DB304 */

extern char g_8C12B0AC;
extern char g_8C12BF44;            /* the loader's step */
extern long g_8C12B0A4;
extern long g_8C12B0A8;

void njSetBackColor(unsigned long c1, unsigned long c2, unsigned long c3);
void nuLoadTextureReqStop(void);
void f_8C079850(void);
void f_8C091E38(void);
void f_8C091EA0(void);
void f_8C092A60(void);
void f_8C092CB0(void);
void f_8C0A0906(void);
void f_8C0A2038(void);
void f_8C0A9C54(void);
void f_8C0CFDE6(void);

/* between two screens of the same mode */
void f_8C0DB304(void)
{
    njSetBackColor(0, 0, 0);
    f_8C079850();
    f_8C0A2038();
    f_8C0A0906();
    f_8C0A9C54();
    nuLoadTextureReqStop();
    g_8C12B0AC = 0;
    g_8C12BF44 = 0;
    g_8C12B0A4 = -1;
    g_8C12B0A8 = -1;
    f_8C091E38();
}

/* and leaving the mode: the characters' and the stage's memory too */
void f_8C0DB380(void)
{
    njSetBackColor(0, 0, 0);
    f_8C079850();
    f_8C0A2038();
    f_8C0A0906();
    f_8C0A9C54();
    nuLoadTextureReqStop();
    g_8C12B0AC = 0;
    g_8C12BF44 = 0;
    g_8C12B0A4 = -1;
    g_8C12B0A8 = -1;
    f_8C091E38();
    f_8C091EA0();
    f_8C092A60();
    f_8C0CFDE6();
    f_8C092CB0();
}
