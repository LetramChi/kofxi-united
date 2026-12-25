/* sx_build.h - the version and build date each game carries for each sx module, picked by
 * SXD_GAME_FOTNS (Hokuto no Ken) or SXD_GAME_ISUKA (Guilty Gear Isuka); without either, the
 * build the file was first matched against (KOF XI for most). Each module writes its string as "\nsx_Name Ver " SXV_NAME "\n". */
#ifndef SX_BUILD_H
#define SX_BUILD_H

/* sx_AwLogo */
#if defined(SXD_GAME_ISUKA)
#define SXV_AWLOGO "0.90 Build:Dec 01 2003 13:45:33"
#else
#define SXV_AWLOGO "0.90 Build:Jun 18 2004 09:08:37"
#endif

/* sx_BackupSrv */
#if defined(SXD_GAME_FOTNS)
#define SXV_BACKUPSRV "0.90 Build:Feb 13 2004 15:48:16"
#elif defined(SXD_GAME_ISUKA)
#define SXV_BACKUPSRV "0.90 Build:Dec 01 2003 13:46:16"
#else
#define SXV_BACKUPSRV "0.90 Build:Mar 04 2004 17:16:16"
#endif

/* sx_Bookkeeping */
#if defined(SXD_GAME_FOTNS)
#define SXV_BOOKKEEPING "0.90 Build:Jan 24 2005 12:12:29"
#elif defined(SXD_GAME_ISUKA)
#define SXV_BOOKKEEPING "0.90 Build:Dec 01 2003 13:45:59"
#else
#define SXV_BOOKKEEPING "0.90 Build:Feb 22 2005 13:55:20"
#endif

/* sx_ClearMenu */
#if defined(SXD_GAME_FOTNS)
#define SXV_CLEARMENU "0.90 Build:Jan 24 2005 12:12:34"
#elif defined(SXD_GAME_ISUKA)
#define SXV_CLEARMENU "0.90 Build:Dec 01 2003 13:46:04"
#else
#define SXV_CLEARMENU "0.90 Build:Feb 22 2005 13:55:30"
#endif

/* sx_ClockSetting */
#if defined(SXD_GAME_FOTNS)
#define SXV_CLOCKSETTING "0.90 Build:Jan 24 2005 12:12:19"
#elif defined(SXD_GAME_ISUKA)
#define SXV_CLOCKSETTING "0.90 Build:Dec 01 2003 13:45:47"
#else
#define SXV_CLOCKSETTING "0.90 Build:Feb 22 2005 13:55:05"
#endif

/* sx_Coin */
#if defined(SXD_GAME_FOTNS)
#define SXV_COIN "0.91 Build:Dec 24 2004 10:12:24"
#elif defined(SXD_GAME_ISUKA)
#define SXV_COIN "0.91 Build:Dec 01 2003 13:45:22"
#else
#define SXV_COIN "0.91 Build:Apr 08 2005 16:40:24"
#endif

/* sx_CoinSetting */
#if defined(SXD_GAME_FOTNS)
#define SXV_COINSETTING "0.90 Build:Feb 22 2005 15:01:06"
#elif defined(SXD_GAME_ISUKA)
#define SXV_COINSETTING "0.90 Build:Dec 01 2003 13:45:57"
#else
#define SXV_COINSETTING "0.90 Build:Feb 22 2005 14:23:19"
#endif

/* sx_ColorTest */
#if defined(SXD_GAME_FOTNS)
#define SXV_COLORTEST "0.90 Build:Jan 24 2005 12:12:20"
#elif defined(SXD_GAME_ISUKA)
#define SXV_COLORTEST "0.90 Build:Dec 01 2003 13:45:49"
#else
#define SXV_COLORTEST "0.90 Build:Feb 22 2005 13:55:07"
#endif

/* sx_ConfigMenu */
#if defined(SXD_GAME_FOTNS)
#define SXV_CONFIGMENU "0.90 Build:Jan 24 2005 12:12:33"
#elif defined(SXD_GAME_ISUKA)
#define SXV_CONFIGMENU "0.90 Build:Dec 01 2003 13:46:02"
#else
#define SXV_CONFIGMENU "0.90 Build:Feb 22 2005 13:55:27"
#endif

/* sx_Credit */
#if defined(SXD_GAME_FOTNS)
#define SXV_CREDIT "0.90 Build:Jan 24 2005 12:12:07"
#elif defined(SXD_GAME_ISUKA)
#define SXV_CREDIT "0.90 Build:Dec 01 2003 13:45:24"
#else
#define SXV_CREDIT "0.90 Build:Apr 08 2005 16:40:25"
#endif

/* sx_CrossHatch */
#if defined(SXD_GAME_FOTNS)
#define SXV_CROSSHATCH "0.90 Build:Jan 24 2005 12:12:22"
#elif defined(SXD_GAME_ISUKA)
#define SXV_CROSSHATCH "0.90 Build:Dec 01 2003 13:45:51"
#else
#define SXV_CROSSHATCH "0.90 Build:Feb 22 2005 13:55:08"
#endif

/* sx_FlashRom */
#if defined(SXD_GAME_ISUKA)
#define SXV_FLASHROM "0.91 Build:Dec 05 2003 16:08:09"
#else
#define SXV_FLASHROM "0.91 Build:Mar 04 2004 17:16:25"
#endif

/* sx_Gun */
#if defined(SXD_GAME_FOTNS)
#define SXV_GUN "0.90 Build:Dec 07 2004 12:39:01"
#elif defined(SXD_GAME_ISUKA)
#define SXV_GUN "0.90 Build:Dec 01 2003 13:45:27"
#else
#define SXV_GUN "0.90 Build:Apr 08 2005 16:40:26"
#endif

/* sx_Input */
#if defined(SXD_GAME_FOTNS)
#define SXV_INPUT "0.90 Build:Mar 24 2005 15:08:27"
#elif defined(SXD_GAME_ISUKA)
#define SXV_INPUT "0.90 Build:Dec 01 2003 13:45:29"
#else
#define SXV_INPUT "0.90 Build:Apr 08 2005 16:40:26"
#endif

/* sx_Int */
#if defined(SXD_GAME_FOTNS)
#define SXV_INT "0.91 Build:Dec 17 2004 17:01:17"
#elif defined(SXD_GAME_ISUKA)
#define SXV_INT "0.91 Build:Dec 01 2003 13:45:31"
#else
#define SXV_INT "0.91 Build:Apr 08 2005 16:40:26"
#endif

/* sx_LongBook */
#if defined(SXD_GAME_FOTNS)
#define SXV_LONGBOOK "0.90 Build:Dec 01 2003 13:46:18"
#else
#define SXV_LONGBOOK "0.90 Build:Dec 08 2003 15:55:19"
#endif

/* sx_MemoryTest */
#if defined(SXD_GAME_FOTNS)
#define SXV_MEMORYTEST "0.90 Build:Jan 24 2005 12:12:31"
#elif defined(SXD_GAME_ISUKA)
#define SXV_MEMORYTEST "0.90 Build:Dec 01 2003 13:46:01"
#else
#define SXV_MEMORYTEST "0.90 Build:Feb 22 2005 13:55:23"
#endif

/* sx_NetworkSettings */
#if defined(SXD_GAME_ISUKA)
#define SXV_NETWORKSETTINGS "0.00 Build:Jan 14 2004 10:08:18"
#else
#define SXV_NETWORKSETTINGS "0.00 Build:Jul 09 2004 15:07:09"
#endif

/* sx_Output */
#if defined(SXD_GAME_FOTNS)
#define SXV_OUTPUT "0.90 Build:May 18 2004 17:51:00"
#elif defined(SXD_GAME_ISUKA)
#define SXV_OUTPUT "0.90 Build:Dec 01 2003 13:45:35"
#else
#define SXV_OUTPUT "0.90 Build:Apr 08 2005 16:40:27"
#endif

/* sx_SM_System */
#if defined(SXD_GAME_FOTNS)
#define SXV_SM_SYSTEM "0.90 Build:Feb 22 2005 15:01:03"
#elif defined(SXD_GAME_ISUKA)
#define SXV_SM_SYSTEM "0.90 Build:Dec 01 2003 13:45:42"
#else
#define SXV_SM_SYSTEM "0.90 Build:Feb 22 2005 13:55:01"
#endif

/* sx_SoundTest */
#if defined(SXD_GAME_FOTNS)
#define SXV_SOUNDTEST "0.90 Build:Jan 24 2005 12:12:25"
#elif defined(SXD_GAME_ISUKA)
#define SXV_SOUNDTEST "0.90 Build:Dec 01 2003 13:45:54"
#else
#define SXV_SOUNDTEST "0.90 Build:Feb 22 2005 13:55:11"
#endif

/* sx_Sram */
#if defined(SXD_GAME_FOTNS)
#define SXV_SRAM "0.90 Build:May 18 2004 17:51:01"
#elif defined(SXD_GAME_ISUKA)
#define SXV_SRAM "0.90 Build:Dec 01 2003 13:45:38"
#else
#define SXV_SRAM "0.90 Build:Jun 10 2005 15:09:46"
#endif

/* sx_SramUtl */
#if defined(SXD_GAME_FOTNS)
#define SXV_SRAMUTL "0.90 Build:May 18 2004 17:51:02"
#elif defined(SXD_GAME_ISUKA)
#define SXV_SRAMUTL "0.90 Build:Dec 01 2003 13:45:40"
#else
#define SXV_SRAMUTL "0.90 Build:Jun 10 2005 15:09:48"
#endif

/* sx_SystemBackup */
#if defined(SXD_GAME_FOTNS)
#define SXV_SYSTEMBACKUP "0.90 Build:May 18 2004 17:51:15"
#elif defined(SXD_GAME_ISUKA)
#define SXV_SYSTEMBACKUP "0.90 Build:Dec 01 2003 13:46:10"
#else
#define SXV_SYSTEMBACKUP "0.90 Build:Apr 08 2005 16:40:37"
#endif

/* sx_SystemMenu */
#if defined(SXD_GAME_FOTNS)
#define SXV_SYSTEMMENU "0.90 Build:Jan 24 2005 12:12:17"
#elif defined(SXD_GAME_ISUKA)
#define SXV_SYSTEMMENU "0.90 Build:Dec 01 2003 13:45:46"
#else
#define SXV_SYSTEMMENU "0.90 Build:Feb 22 2005 13:55:03"
#endif

/* sx_SystemSetting */
#if defined(SXD_GAME_FOTNS)
#define SXV_SYSTEMSETTING "0.90 Build:Jan 24 2005 12:12:15"
#elif defined(SXD_GAME_ISUKA)
#define SXV_SYSTEMSETTING "0.90 Build:Dec 01 2003 13:45:44"
#else
#define SXV_SYSTEMSETTING "0.90 Build:Feb 22 2005 13:55:02"
#endif

/* sx_TestMenu */
#if defined(SXD_GAME_FOTNS)
#define SXV_TESTMENU "0.90 Build:Jan 24 2005 12:12:26"
#elif defined(SXD_GAME_ISUKA)
#define SXV_TESTMENU "0.90 Build:Dec 01 2003 13:45:56"
#else
#define SXV_TESTMENU "0.90 Build:Feb 22 2005 13:55:13"
#endif

#endif
