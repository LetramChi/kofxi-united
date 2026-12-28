/* 0x176000-0x176FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 announcer_voice_read_poll(u8, u8);
extern s32 object_set_function(s8 *, void *);
extern s32 message_text_find(s32);
extern s32 demo_tasks_start();
extern void message_wait_read(void *);
extern void message_voice_ask(void *);
extern void message_voice_wait(void *);
extern void message_show();

/* 0x176430 */
void message_wait_read(void *arg0) {
    s32 temp_s0;

    temp_s0 = FIELD(arg0, s32, 0x10);
    demo_tasks_start();
    message_text_find(temp_s0);
    object_set_function((s8 *)message_voice_ask, arg0);
}

/* 0x176540 */
void message_voice_ask(void *arg0) {
    void *temp_v0;

    temp_v0 = FIELD(arg0, void *, 0x10);
    announcer_voice_read_poll(FIELD(temp_v0, u8, 0xBC), FIELD(temp_v0, u8, 0xBD));
    object_set_function((s8 *)message_voice_wait, arg0);
}

/* 0x176580 */
void message_voice_wait(void *arg0) {
    void *temp_v0;

    temp_v0 = FIELD(arg0, void *, 0x10);
    if (announcer_voice_read_poll(FIELD(temp_v0, u8, 0xBC), FIELD(temp_v0, u8, 0xBD)) != 0) {
        object_set_function((s8 *)message_show, arg0);
    }
}
