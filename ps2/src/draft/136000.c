/* 0x136000-0x136FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 a[18];
} T18_1369A0;
typedef struct {
    s32 a[6];
} T6_1369A0;
typedef struct {
    s8 p0[5];
    u8 n;
    s8 p6[0x242];
} TM_1369A0;
typedef struct {
    s8 p[0x10];
    void *w;
} TASK_1369A0;
typedef struct {
    s8 side;
    s8 b1;
    s8 p2[2];
    s16 x;
    s16 y;
    f32 z;
} WP_1369A0;
typedef struct {
    s8 side;
    s8 b1;
    s8 p2[2];
    s16 x;
    s16 y;
    f32 z;
    s8 pC[0x84];
    s16 h90;
    s8 b92;
} WB_1369A0;
typedef struct {
    s32 side;
    s32 i;
    s32 w8;
    s32 wC;
    s32 w10;
    s32 w14;
    s32 p18;
    s32 w1C;
    s32 w20;
    s32 p24;
    s16 x;
    s16 y;
    f32 z;
} WC_1369A0;

extern TASK_1369A0 *D_00415C00[];
extern TASK_1369A0 *D_00415C08[];
extern TASK_1369A0 *D_00415C30[][3];
extern TASK_1369A0 *g_leader_portraits[];
extern TM_1369A0 teams[];
extern s8 D_003DC640[];
extern s8 D_003DC650[];
extern s8 D_003DC678[];
extern s8 D_003DC688[];
extern s8 D_004158A0[];
extern s8 g_leader_select_over;
extern s8 g_voice_read_step;
extern s8 g_preload_step;
extern u8 g_leader_select_step;
extern u8 D_009BDB51;
extern u8 D_009BDD99;

extern TASK_1369A0 *task_start(void *, s8 *, s32, s32, s32);
extern s32 clip_is_over(s32, s32);
extern void leader_select_draw_teams(void);
extern void leader_banner_task(void);
extern void leader_arrow_task(void);
extern void leader_member_task(void);
extern void leader_lines_task(void);
extern void join_forbidden_by_mode(void);
extern void clips_reset(void);
extern void clips_stop_all(void);
extern void clip_play(s32, s32, s32);
extern void preload_members_step(void);
extern void njSetBackColor(s32, s32, s32);

/* 0x1369A0 */
void leader_select_draw_teams(void) {
    s32 ax[6][3] = {52, 0, 0, 150, 150, 0, 150, 52, 150, 444, 0, 0, 346, 346, 0, 346, 444, 346};
    s32 ay[6][3] = {137, 0, 0, 32, 241, 0, 32, 137, 241, 137, 0, 0, 32, 241, 0, 32, 137, 241};
    s32 c[2][3] = {2, 3, 4, 31, 32, 33};
    s32 d[2][3] = {69, 73, 73, 75, 79, 79};
    s32 e[2][3][3] = {1, 1, 1, 0, 2, 0, 0, 1, 2, 4, 4, 4, 3, 5, 3, 3, 4, 5};
    s32 i;
    s32 j;
    TM_1369A0 *p;
    s32 m;
    s32 n;
    s32 k;
    s32(*ep)[3][3];
    TASK_1369A0 *t;
    WP_1369A0 *w;
    WB_1369A0 *b;
    WC_1369A0 *q;
    switch (g_leader_select_step) {
    case 0:
        join_forbidden_by_mode();
        njSetBackColor(0xFFFFFF, 0xFFFFFF, 0xFFFFFF);
        clips_reset();
        clip_play(0, 1, 0);
        clip_play(0x3C, 1, 0);
        clip_play(0x51, 1, 0);
        clip_play(c[0][teams[0].n - 1], 1, 0);
        clip_play(c[1][teams[1].n - 1], 1, 0);
        n = D_004158A0[0];
        if (n == 0) {
            clip_play(d[0][teams[0].n - 1], 1, 0);
        }
        if (D_004158A0[1] == 0) {
            clip_play(d[1][teams[1].n - 1], 1, 0);
        }
        g_leader_select_step = 1;
        break;
    case 1:
        if (clip_is_over(c[0][teams[0].n - 1], 0) && clip_is_over(c[1][teams[1].n - 1], 0)) {
            g_leader_select_step++;
        } else {
            break;
        }
    case 2:
        clips_stop_all();
        g_leader_select_step = 0x10;
        g_voice_read_step = 1;
        g_preload_step = 0;
        task_start(preload_members_step, D_003DC640, 13, 0, 0);
    case 0x10:
        clip_play(1, 1, 0);
        clip_play(0x3D, 1, 0);
        clip_play(0x52, 1, 0);
        t = task_start(leader_lines_task, D_003DC640, 12, 0x90, 0);
        w = t->w;
        w->side = 0;
        w->b1 = -1;
        w->x = 0;
        w->y = 0;
        w->z = 10.0f;
        D_00415C00[(u8)w->side] = t;
        t = task_start(leader_lines_task, D_003DC678, 12, 0x90, 0);
        w = t->w;
        w->side = 1;
        w->b1 = -1;
        w->x = 0;
        w->y = 0;
        w->z = 10.0f;
        D_00415C00[(u8)w->side] = t;
        for (i = 0, p = teams, m = 0, ep = e; i < 2; i++, p++, m += 3, ep++) {
            for (j = 0; j < (n = p->n); j++) {
                t = task_start(leader_member_task, D_003DC650, 13, 0xB4, 0);
                q = t->w;
                k = m + (n - 1);
                q->side = i;
                q->i = j;
                q->w8 = i + 1;
                q->wC = -1;
                q->w10 = -1;
                q->w14 = (*ep)[p->n - 1][j];
                q->x = ax[k][j];
                q->y = ay[k][j];
                q->z = 1.2f;
                q->w1C = 0xFF;
                q->w20 = -1;
                D_00415C30[q->side][q->i] = t;
            }
        }
        t = task_start(leader_banner_task, D_003DC688, 14, 0x94, 0);
        b = t->w;
        b->side = 0;
        b->b1 = -1;
        b->x = 3;
        b->y = 0x18F;
        b->z = 15.0f;
        b->b92 = 0;
        b->h90 = 0xF8;
        g_leader_portraits[0] = t;
        t = task_start(leader_banner_task, D_003DC688, 14, 0x94, 0);
        b = t->w;
        b->side = 1;
        b->b1 = -1;
        b->x = 0x185;
        b->y = 0x18F;
        b->z = 15.0f;
        b->b92 = 2;
        b->h90 = 0xF8;
        g_leader_portraits[1] = t;
        t = task_start(leader_arrow_task, D_003DC688, 15, 0x90, 0);
        w = t->w;
        w->side = 0;
        w->b1 = 0;
        w->x = 0xE0;
        w->y = 0x199;
        w->z = 15.0f;
        D_00415C08[(u8)w->side] = t;
        t = task_start(leader_arrow_task, D_003DC688, 15, 0x90, 0);
        w = t->w;
        w->side = 1;
        w->b1 = 0;
        w->x = 0x156;
        w->y = 0x199;
        w->z = 15.0f;
        D_00415C08[(u8)w->side] = t;
        D_009BDB51 = 0xFF;
        D_009BDD99 = 0xFF;
        g_leader_select_step = 0x20;
    case 0x20:
        g_leader_select_over = 1;
        break;
    }
}
