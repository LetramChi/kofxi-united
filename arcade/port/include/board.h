/* board.h - included before every file of the board's library when it is built for a PC. */
#include <stdarg.h>
#undef va_arg                           /* its lists carry only bytes, which here travel as int */
#define va_arg(ap, t) ((t)__builtin_va_arg(ap, int))

/* the chips of the board (port/src/board.c), in place of their addresses */
extern unsigned char board_sram[], board_flash[], board_port[], board_dma[], board_ram[];
