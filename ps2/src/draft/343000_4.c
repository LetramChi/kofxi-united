/* 0x343000-0x343FFF, part 4: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u16 a;
    u16 type;
    u8 b[7];
    s8 err;
    u8 c[4];
} HD_343980;
typedef struct {
    u8 a[0x20];
    s8 name[0x20];
    s32 st;
    s32 b44;
    s32 flags;
    s32 cnt;
} MS_343980;

extern HD_343980 D_01DDFE70;
extern s32 D_01DDEAC8;
extern s32 D_01DDFE58;
extern s32 D_01DDFE60;
extern s32 g_network_area;
extern s32 D_01DFBDC8;
extern s8 D_004050F0[];
extern s8 D_009E9530[];
extern s8 D_009E9570[];
extern u32 g_network_state;
extern u8 g_network_side;
extern u8 g_rival_level;
extern u8 D_01DE4308;
extern u8 D_01DEDDA0[];
extern u8 g_lobby_packet[0x2000];
extern u8 D_01DFBEA8;
extern u8 D_01DFBEA9;
extern u8 D_01DFBEAB;
extern void *D_01DDEAC0;

extern s32 scePrintf(s8 *, ...);
extern s32 lobby_socket_state(void *);
extern s32 lobby_packet_receive(void *, void *, void *, s32);
extern s32 func_002ECE10(s32 *, s32 *);
extern s32 names_differ(void *, void *);
extern s32 network_cable_check(void);
extern s8 *strcpy(s8 *, s8 *);
extern u8 friend_name_not_allowed(s8 *);
extern void *memset(void *, s32, u32);
extern void sceGsSyncV(s32);
extern void music_stop(void);
extern void sounds_cut_all(void);
extern void demo_movie_start_after_round(void);
extern void glyphs_from_sjis(s8 *, s8 *);
extern void func_0020ED98(void *);
extern void func_00210BE0(void *, s32 *, void *, s32);
extern void func_00210D58(void *);
extern void func_002249A0(void);
extern void pause_end(void);
extern void network_game_reset(void);
extern void lobby_refuse_send(s32);
extern void lobby_room_create_reply(void);
extern void lobby_challenge_reply(void);
extern void lobby_packets_receive(void);
extern void network_failure(s32);
extern void match_result_done(void);
extern void room_gone_message(void);
extern void automatch_ask(void);
extern void next_stage_picture_free(void);
extern void match_info_received(void);
extern void match_leave_servers(void);
extern void task_set_next(void (*)(void));

/* 0x343980 */
void lobby_packets_receive(void) {
    u8 buf[0x400];
    s32 err;
    MS_343980 *m;
    s32 k;
    u8 lo;
    u8 hi;
    if (g_network_state == 0) {
        return;
    }
    func_002249A0();
    func_0020ED98(&D_01DDEAC0);
    if (D_01DDEAC0) {
        switch (D_01DDEAC8 = lobby_socket_state(D_01DDEAC0)) {
        case 3:
            memset(&D_01DDFE70, 0, 0x10);
            memset(g_lobby_packet, 0, 0x2000);
            lobby_packet_receive(D_01DDEAC0, &D_01DDFE70, g_lobby_packet, 0x2000);
            func_00210D58(D_01DDEAC0);
            if ((g_network_state & 0x7F0000) && D_01DFBDC8) {
                switch (D_01DDFE70.type) {
                case 0x1111:
                    lobby_challenge_reply();
                    D_01DFBDC8 = 0;
                    break;
                case 0x1141:
                    lobby_room_create_reply();
                    break;
                }
            }
            break;
        case 4:
            memset(&D_01DDFE70, 0, 0x10);
            memset(g_lobby_packet, 0, 0x2000);
            lobby_packet_receive(D_01DDEAC0, &D_01DDFE70, g_lobby_packet, 0x2000);
            func_00210D58(D_01DDEAC0);
            if (D_01DDFE70.err) {
                if (g_network_state & 0x7F0000) {
                    network_failure(14);
                } else {
                    network_failure(15);
                }
            } else if (g_network_state & 0x7F0000) {
                switch (D_01DDFE70.type) {
                case 0x1142:
                    m = g_lobby_packet;
                    if (g_network_side == 0) {
                        if (names_differ(D_01DEDDA0, m)) {
                            if (m->st == 0) {
                                strcpy(D_009E9570, m->name);
                                g_rival_level = m->cnt;
                                if (g_rival_level <= 0) {
                                    g_rival_level = 1;
                                }
                                if (g_network_area && (g_rival_level > 99)) {
                                    g_rival_level = 99;
                                }
                                glyphs_from_sjis(D_009E9530, D_009E9570);
                                k = friend_name_not_allowed(D_009E9530);
                                if (g_network_area && D_01DFBEA9) {
                                    if (((u8)k) & 1) {
                                        lobby_refuse_send(D_01DFBDC8 = 1);
                                        break;
                                    }
                                    if ((D_01DFBEAB == 3) && (!(((u8)k) & 2))) {
                                        lobby_refuse_send(D_01DFBDC8 = 1);
                                        break;
                                    }
                                }
                                D_01DE4308 = D_01DFBEA8;
                                hi = m->flags >> 8;
                                lo = m->flags;
                                if ((g_network_area && (D_01DFBEA9 == 1)) && (hi == 2)) {
                                    D_01DE4308 = lo;
                                }
                                pause_end();
                                sounds_cut_all();
                                music_stop();
                                network_game_reset();
                                task_set_next(demo_movie_start_after_round);
                            }
                        }
                    } else {
                        if (D_01DFBEA9) {
                            switch (m->st) {
                            case 0:
                                task_set_next(next_stage_picture_free);
                                break;
                            default:
                                task_set_next(automatch_ask);
                                break;
                            }
                        } else {
                            if (m->st == 0) {
                                task_set_next(next_stage_picture_free);
                            } else {
                                task_set_next(room_gone_message);
                            }
                        }
                    }
                    break;
                case 0x1152:
                    task_set_next(match_info_received);
                    break;
                case 0x1212:
                    task_set_next(match_leave_servers);
                    break;
                case 0x1162:
                    if (g_network_state & 0x100000) {
                        task_set_next(match_result_done);
                    }
                    break;
                }
            }
            break;
        case -2:
            func_00210BE0(D_01DDEAC0, &err, buf, 0x400);
            func_00210D58(D_01DDEAC0);
            network_failure(13);
            break;
        case 5:
            memset(buf, 0, 0x400);
            func_00210BE0(D_01DDEAC0, &err, buf, 0x400);
            func_00210D58(D_01DDEAC0);
            network_failure(15);
            break;
        case -1:
            memset(buf, 0, 0x400);
            func_00210BE0(D_01DDEAC0, &err, buf, 0x400);
            func_00210D58(D_01DDEAC0);
            network_failure(15);
            break;
        }
    }
    if ((g_network_state & 0x7F0000) && (network_cable_check() < 0)) {
        network_failure(16);
    }
    if (func_002ECE10(&D_01DDFE60, &D_01DDFE58) == 7) {
        for (k = 0; D_01DDFE60 == 7;) {
            k++;
            sceGsSyncV(0);
            func_002249A0();
            func_0020ED98(&D_01DDEAC0);
            func_002ECE10(&D_01DDFE60, &D_01DDFE58);
            scePrintf(D_004050F0, k);
            if (k >= 900) {
                network_failure(9);
                break;
            }
        }
    }
}
