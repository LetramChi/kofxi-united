/* 0x34D000-0x34DFFF, part 5: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 a[12];
    s8 n[0x40];
    s32 v;
} J_34B300;

extern J_34B300 g_lobby_packet;
extern s32 D_003D4520;
extern s8 D_003D4420[];

extern s8 *strcpy(s8 *, s8 *);
extern void rematch_room_server_set(void);
extern void rematch_connect_room(void);
extern void task_set_next(void (*)(void));

/* 0x34DB50 */
void rematch_room_server_set(void) {
    J_34B300 *j = (J_34B300 *)(s32)&g_lobby_packet;
    strcpy(D_003D4420, j->n);
    D_003D4520 = j->v;
    task_set_next(rematch_connect_room);
}
