/* 0x31E000-0x31EFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef int __attribute__((mode(TI))) s128_1A0F90;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    s32 kC;
    u8 type;
} E_31E0F0;
typedef struct {
    E_31E0F0 *e;
    f32 z;
} P_31E0F0;
typedef struct {
    s8 p[0x110];
    s32 a;
    void (*f)(void);
} E_208100;
typedef union {
    s128_1A0F90 q;
    s32 w[4];
} QW_20C040;

extern E_208100 g_draws[];
extern QW_20C040 D_01DA2AA0[];
extern const s8 D_003D0950[];
extern s32 *g_packet_at;
extern s32 g_dma_gif;
extern s32 g_draws_count;
extern s32 D_01DA2A00;
extern s32 D_01DA2A04;
extern s32 D_01DA2A08;
extern s32 D_01DA2A0C;
extern s32 D_01DA2A10;
extern s32 D_01DA2A90;
extern s32 D_01DA4780;
extern s32 D_01DA4790;
extern s32 D_01DA4794;
extern s32 D_01DA4798;
extern s32 D_01DA479C;
extern s32 D_01DA47A0;
extern s32 D_700000C0[];
extern s32 D_700000D0[];
extern s32 D_70000710[];
extern s8 *g_font_packet_at;
extern s8 D_01DA2AB0[];
extern s8 D_01DA42C0;
extern volatile u8 g_options_display;

extern u16 fixed_font_symbol(s8);
extern void sceDmaSend(s32, void *);
extern void ps2_FlushCache(s32);
extern void full_picture_draw_task(void);
extern void snow_draw(P_31E0F0 *);
extern void full_picture_add(void);
extern void texture_users_clear_all(void);
extern void fixed_font_packet_begin(void);
extern void fixed_font_packet_send(void);
extern void fixed_font_letter_draw(s8 *);
extern void fixed_font_draw(void);
extern void njSetBackColor(s32, s32, s32);

#ifdef KOFXI_PORT
extern s8 camera_ptr[];
#endif

/* 0x31E0F0 */
void snow_draw(P_31E0F0 *p) {
    s32 n;
    s32 i;
    s32 x;
    f32 z;
    E_31E0F0 *e;
    s32 y;
    s32 sz;
    e = p->e;
    z = p->z;
    n = 0;
    g_packet_at = D_700000D0;
    for (i = 0; i < 100; i++, e++) {
        if (e->z == z) {
            switch (e->type) {
            case 0:
                sz = 1;
                break;
            case 1:
            case 2:
                sz = 2;
                break;
            default:
                sz = 1;
                break;
            }
            x = e->x;
            y = e->y;
#ifdef KOFXI_PORT
            /* the console forgets the camera, and no snow falls in the upper part; as in the arcade */
            x -= ((s16 *)camera_ptr)[8];
            y -= ((s16 *)camera_ptr)[6];
#endif
            if (sz == 2) {
                x--;
                y--;
            }
            ((u64 *)g_packet_at)[0] = (u64)0x8001 | (u64)0x40034000 << 32;
            ((u64 *)g_packet_at)[1] = 0x5151;
            g_packet_at += 4;
            g_packet_at[0] = 0xFF;
            g_packet_at[1] = 0xFF;
            g_packet_at[2] = 0xFF;
            g_packet_at[3] = 0x80;
            g_packet_at += 4;
            g_packet_at[0] = x * 16 + 0x6C00;
            g_packet_at[1] =
                g_options_display ? ((s32)((u32)(y * 16) + 0x7100) - 0x8000) * 448 / 480 + 0x8000 : y * 16 + 0x7100;
            g_packet_at[2] = -0x57CD;
            g_packet_at[3] = 0;
            g_packet_at += 4;
            g_packet_at[0] = 0xFF;
            g_packet_at[1] = 0xFF;
            g_packet_at[2] = 0xFF;
            g_packet_at[3] = 0x80;
            g_packet_at += 4;
            g_packet_at[0] = (x + sz) * 16 + 0x6C00;
            g_packet_at[1] = g_options_display ? ((s32)((u32)((y + sz) * 16) + 0x7100) - 0x8000) * 448 / 480 + 0x8000
                                       : (y + sz) * 16 + 0x7100;
            g_packet_at[2] = -0x57CD;
            g_packet_at[3] = 0;
            g_packet_at += 4;
            n++;
            if (n >= 20) {
                *(s128_1A0F90 *)D_700000C0 = 0;
                D_700000C0[0] = 0x10000064;
                *(s128_1A0F90 *)D_70000710 = 0;
                D_70000710[0] = 0x70000000;
                ps2_FlushCache(0);
                sceDmaSend(g_dma_gif, D_700000C0);
                while (*(volatile s32 *)0x1000A000 & 0x100)
                    ;
                n = 0;
            }
        }
    }
    if (n) {
        i = n * 5;
        *(s128_1A0F90 *)D_700000C0 = 0;
        D_700000C0[0] = i + 0x10000000;
        *(s128_1A0F90 *)&D_700000D0[i * 4] = 0;
        D_700000D0[i * 4] = 0x70000000;
        ps2_FlushCache(0);
        sceDmaSend(g_dma_gif, D_700000C0);
        while (*(volatile s32 *)0x1000A000 & 0x100)
            ;
    }
}

/* 0x31E4E0 */
void full_picture_add(void) {
    E_208100 *e;
    if (g_draws_count >= 400) {
        *(s32 *)1 = 1;
    }
    e = &g_draws[g_draws_count++];
    e->a = 0;
    e->f = full_picture_draw_task;
}

/* 0x31E550 */
void texture_users_clear_all(void) {
    D_01DA47A0 = 0;
    D_01DA479C = 0;
    D_01DA4798 = 0;
    D_01DA4794 = 0;
    D_01DA4790 = 0;
    D_01DA4780 = 0;
}

/* 0x31E7F0 */
void njSetBackColor(s32 arg0, s32 arg1, s32 arg2) {
    D_01DA2A00 = arg0;
    D_01DA2A04 = arg1;
    D_01DA2A08 = arg2;
    D_01DA2A0C = arg2;
}

/* 0x31EA20 */
u16 fixed_font_symbol(s8 c) {
    u16 i;
    const s8 *p;
    for (i = 0, p = D_003D0950; i < 64; i++) {
        if (c == *p++) {
            return i;
        }
    }
    return 0;
}

/* 0x31EA70 */
void fixed_font_packet_begin(void) {
    g_font_packet_at = D_01DA2AB0;
    D_01DA2A90 = 0;
}

/* 0x31EA90 */
void fixed_font_packet_send(void) {
    (&D_01DA2AA0[0])->q = 0;
    (&D_01DA2AA0[0])->w[0] = (D_01DA2A90 * 12) + 0x10000000;
    (&D_01DA2AA0[(D_01DA2A90 * 12) + 1])->q = 0;
    (&D_01DA2AA0[(D_01DA2A90 * 12) + 1])->w[0] = 0x70000000;
    ps2_FlushCache(0);
    sceDmaSend(g_dma_gif, &D_01DA2AA0[0]);
    while ((*((volatile s32 *)0x1000A000)) & 0x100) {
    }
}

/* 0x31EEB0 */
void fixed_font_draw(void) {
    s32 temp_a0;
    s8 *var_s0;

    if (D_01DA2A10 != 0) {
        fixed_font_packet_begin();
        var_s0 = &D_01DA42C0;
        if (D_01DA2A10 != 0) {
            do {
                fixed_font_letter_draw(var_s0);
                var_s0 += 6;
                if (D_01DA2A90 >= 0x20) {
                    fixed_font_packet_send();
                    fixed_font_packet_begin();
                }
                temp_a0 = D_01DA2A10 - 1;
                D_01DA2A10 = temp_a0;
            } while (temp_a0 != 0);
        }
        if (D_01DA2A90 != 0) {
            fixed_font_packet_send();
        }
    }
}
