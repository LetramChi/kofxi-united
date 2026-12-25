/* What the game uses of the C library. */
#ifndef GAME_LIB_H
#define GAME_LIB_H
float sinf(float);
float cosf(float);
float sqrtf(float);
float fabsf(float);
float game_fabsf(float);
float atan2f(float, float);
#ifdef KOFXI_PORT
typedef __builtin_va_list va_list;
#define va_start(ap, last) __builtin_va_start(ap, last)
#define va_arg(ap, type) __builtin_va_arg(ap, type)
#define va_end(ap)
#else
/* Metrowerks' <stdarg.h> for the PS2: every register the arguments may come in is saved, 8 bytes each, below the stack
 * arguments; __builtin_args_info(2) is how many of the 8 the named ones took. */
typedef char *va_list;
#define va_start(ap, last)                                                                                             \
    (ap = (char *)__builtin_next_arg(last) - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8))
#define va_arg(ap, type) (*(type *)((ap += 8) - 8))
#define va_end(ap)
#endif
#endif
