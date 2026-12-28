/* 0x209000-0x209FFF, part 5: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 k[4];
    s32 code;
    s32 z[3];
} ERR_209B70;
typedef struct {
    s8 a[15];
    s8 b[9];
    s8 c[164];
    s32 n;
} USER_209B70;

extern s32 D_003D4300;
extern s8 D_003D4200[];
extern s8 D_003EF860[];
extern s8 D_003EF880[];
extern s8 D_003EF8C0[];
extern s8 D_01C0A020[];
extern s8 D_01C0A040[];

extern s32 func_0021EE90(void);
extern void *strcpy(void *, void *);
extern void network_login_poll(void);
extern void network_login_next(void);
extern void network_error_show(s32, s32, void *);
extern void func_0021EF78(void);
extern void func_0021F018(void *);
extern void func_0021F2C8(void *);
extern void func_00225F58(s8 *, s32, s32, s8 *, ...);
extern void task_set_next(void *);

/* 0x209B70 */
void network_login_poll(void) {
    ERR_209B70 err;
    USER_209B70 u;
    s32 r = func_0021EE90();
    if (r == 1) {
        func_0021F018(&err);
        network_error_show(0xB, err.code, &err);
        func_0021EF78();
    } else if ((r == 0x16) || (r == 0x22)) {
        func_0021F2C8(&u);
        func_00225F58(D_003EF860, 0xBF, 5, D_003EF880, u.a, u.b, u.c, u.n);
        strcpy(D_003D4200, u.c);
        D_003D4300 = u.n;
        strcpy(D_01C0A040, u.a);
        strcpy(D_01C0A020, u.b);
        task_set_next(network_login_next);
    } else if (r) {
        func_00225F58(D_003EF860, 0xCC, 5, D_003EF8C0, r);
    }
}
