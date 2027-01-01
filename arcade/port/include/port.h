/* port.h - included before every file of the game when it is built for a PC (-include port.h).
 *
 * The game is built as 32-bit code: its structures keep pointers in long members, and its files
 * see one same address with different types. */
#ifndef PORT_H
#define PORT_H

/* SHC ran with -fpu=single: its double is a float, and so are the functions of math.h */
#include <math.h>
#undef ceil
#undef sin
#undef cos
#undef atan
#define ceil ceilf
#define sin port_sin                    /* port/src/angles.c: the same in every PC */
#define cos port_cos
#define atan port_atanf
/* said here, for all the game's files: without it C takes them for int, silently (-w). So it was with the arc tangent: what goes after somebody (angle_of, record.c) did not
 * know where he was, and each time left a float in the x87's stack */
#ifdef __cplusplus
extern "C" {
#endif
float port_sin(float x);
float port_cos(float x);
float port_atanf(float x);
#ifdef __cplusplus
}
#endif

/* guest.c: a character from outside the cartridge takes the place of one of its own */
#ifndef __cplusplus
int port_ps2(void);
long port_pictures(void);
void port_select(void *grid, void *textures);
long port_pick(long unused);
long port_face(long n, long first);
long port_winner(long i, long ch);
long port_won(long i, long ch);
long port_name(long i);
void port_winner_frames(short *frames, long size, short *grids, short *sizes);
void port_winner_movie(void *movie);
long port_beaten(long i, long ch);
void port_speakers(unsigned char *ch, unsigned char *vs);
long port_lift(const char *phrases, long n);
unsigned long port_sound(unsigned long id, long ch, unsigned motion);
unsigned port_sound_row(unsigned long id, long ch);
unsigned long port_kind(long ch);
long port_theme(long ch);
long port_rank(long id, long frame);
void *port_rank_frame(void *frames, long n);
void port_rank_picture(void *picture);
void *port_colours(void *file, long ch);
long port_host(long ch);                /* and back: for the tables that end with the cartridge's 40 */
#define PORT_HOST(n) port_host(n)
#endif

/* the variables of a file start at a multiple of 4, as SHC's linker leaves them: the game reads
 * some of them as one structure across files */
__asm__(".data\n\t.balign 4\n\t.bss\n\t.balign 4\n\t.text");

/* the game takes short, char and float arguments out of a variable list. Here they travel as int
 * and double */
#include <stdarg.h>
#undef va_arg
#ifndef __cplusplus
#define PORT_IS(t, u) __builtin_types_compatible_p(t, u)
#define va_arg(ap, t)                                                                    \
    __builtin_choose_expr(PORT_IS(t, float), (float)__builtin_va_arg(ap, double),        \
    __builtin_choose_expr(PORT_IS(t, short), (short)__builtin_va_arg(ap, int),           \
    __builtin_choose_expr(PORT_IS(t, char), (char)__builtin_va_arg(ap, int),             \
        __builtin_va_arg(ap, __typeof__(__builtin_choose_expr(                           \
            PORT_IS(t, float) || PORT_IS(t, short) || PORT_IS(t, char), 0, (t)0))))))
#else
#define va_arg __builtin_va_arg
#endif

#endif
