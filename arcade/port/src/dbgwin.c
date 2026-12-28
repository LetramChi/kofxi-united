/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* dbgwin.c - in place of SNK's debug windows (dbgflags, dbgbank, dbgmem and dbgwin.cpp), which need
 * Sega's Nindows. The variables stay so that the ones after them keep their place. */
void *g_debug_flags_window;
void *g_debug_bank_window;
void *g_debug_memory_window;
int g_debug_windows_shown[2];
