/* Short names for the types, and a way to read a field of a structure not known yet. */
#ifndef GAME_TYPES_H
#define GAME_TYPES_H

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef long s64;   /* 64 bits with mwccps2 */
typedef unsigned long u64;
typedef float f32;
typedef double f64;

#define NULL 0

/* the field of type T at `off` bytes into what p points at */
#define FIELD(p, T, off) (*(T *)((s8 *)(p) + (off)))

#endif
