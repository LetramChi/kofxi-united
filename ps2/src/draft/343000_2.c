/* 0x343000-0x343FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u8 n[32];
    u8 on;
    u8 q;
} E_3431F0;
typedef struct {
    s32 a;
    s32 b;
    s32 c;
    s8 d[0x48];
} B_343740;

extern E_3431F0 g_refused_list[];
extern E_3431F0 g_friends_list[];
extern f32 g_fade_level;
extern s32 g_room;
extern s32 g_network_state;
extern s32 D_009E9590;
extern s32 D_009E9598;
extern s32 g_lobby_socket;
extern s32 g_network_slide;
extern s32 g_network_area;
extern s32 D_01DFBE9C;
extern s32 D_01DFBEA0;
extern s8 D_01DDFE80[];
extern s8 D_01DE00E0[];
extern s8 D_01DEFDC0[];
extern s8 D_01DFBEA8[];
extern u32 D_01DDFE40;
extern u32 D_01DDFE48;
extern void (*next_task)(void);
extern void *g_network_interface;

extern s16 network_cable_check(void);
extern s8 network_cable_connected(void);
extern void *memset(void *, s32, u32);
extern void task_set_with_next(s32, s32);
extern void func_0020ED00(s32, s32);
extern void lobby_packet_send(s32, s32, void *, s32);
extern void func_00220150(s32, s32, s32, s32, s32, s32);
extern void func_00224798(void);
extern void func_00225EF8(s32);
extern void func_002EB928(s32, s32, void *, s32);
extern void network_state_clear(void);
extern void network_fade_in_step(void);
extern void network_fade_out_step(void);
extern void network_fade_out_slow_step(void);
extern void network_return_tasks_run(void);
extern void lobby_refuse_send(s32);
extern void task_set_next(void (*)(void));

/* 0x343100 */
s16 network_cable_check(void) {
    s32 temp_v1;
    s32 temp_v1_2;

    temp_v1 = D_01DDFE48 + 1;
    D_01DDFE48 = (s32)(1 + D_01DDFE48);
    if (temp_v1 > 180) {
        if (!(network_cable_connected())) {
            temp_v1_2 = 1 + (s32)D_01DDFE40;
            D_01DDFE40 = temp_v1_2;
            if (temp_v1_2 > 3) {
                return -1;
            }
            goto block_5;
        }
        D_01DDFE40 = 0;
    block_5:
        D_01DDFE48 = 0;
        goto block_6;
    }
block_6:
    return 0;
}

/* 0x3431F0 */
void network_state_clear(void) {
    s32 i;
    g_network_state = 0;
    D_009E9598 = 0;
    D_009E9590 = 0;
    g_network_area = 0;
    memset(g_network_interface, 0, 0x44);
    memset(D_01DE00E0, 0, 0x41E0);
    memset(D_01DDFE80, 0, 0x210);
    memset(D_01DFBEA8, 0, 4);
    for (i = 0; i < 20; i++) {
        memset(g_friends_list[i].n, 0xFF, 0x20);
        g_friends_list[i].on = 0;
        memset(g_refused_list[i].n, 0xFF, 0x20);
        g_refused_list[i].on = 0;
    }
    func_00225EF8(0);
    func_00220150(0, 30, 34, 0, 0, 0);
    func_00224798();
    func_0020ED00(17, 1);
    func_002EB928(2, 2, D_01DEFDC0, 0xA000);
}

/* 0x343480 */
void network_fade_in_step(void) {
    g_network_slide--;
    if (g_fade_level > 0.0f) {
        g_fade_level -= 0.05f;
        if (g_fade_level < 0.0f) {
            g_fade_level = 0.0f;
        }
    }
    if (g_network_slide <= 0) {
        g_fade_level = 0.0f;
        task_set_next(next_task);
    }
}

/* 0x3435A0 */
void network_fade_out_step(void) {
    g_network_slide--;
    g_fade_level += 0.05f;
    if (g_fade_level > 1.0f) {
        g_fade_level = 1.0f;
        task_set_next(next_task);
    }
    if (g_network_slide < -39) {
        task_set_next(next_task);
    }
}

/* 0x343650 */
void network_fade_out_slow_step(void) {
    g_network_slide--;
    g_fade_level += 0.01f;
    if (g_fade_level > 1.0f) {
        g_fade_level = 1.0f;
        task_set_next(next_task);
    }
    if (g_network_slide < -39) {
        g_network_slide = -40;
    }
}

/* 0x343720 */
void network_return_tasks_run(void) {
    task_set_with_next(D_01DFBE9C, D_01DFBEA0);
}

/* 0x343740 */
void lobby_refuse_send(s32 n) {
    B_343740 b;
    memset(&b, 0, 0x54);
    b.b = n;
    b.a = g_room;
    b.c = 1;
    lobby_packet_send(g_lobby_socket, 0x1140, &b, 0x54);
}
