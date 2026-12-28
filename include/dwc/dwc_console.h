#ifndef DWC_CONSOLE_H
#define DWC_CONSOLE_H

#include <types.h>

#ifdef __cplusplus
extern "C" {
#endif

// Friend code of the console, 0 if it cannot be read.
u64 DWCi_Np_GetConsoleId(void);

// Name of the console and of the game.
const char* DWCi_Np_GetConsoleName(void);
const char* DWCi_Np_GetAppGameName(void);

#ifdef __cplusplus
}
#endif

#endif
