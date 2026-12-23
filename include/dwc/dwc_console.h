#ifndef DWC_CONSOLE_H
#define DWC_CONSOLE_H

#include <types.h>

#ifdef __cplusplus
extern "C" {
#endif

// Friend code of the console, 0 if it cannot be read.
u64 fn_806AA690(void);

// Name of the console and of the game.
const char* fn_806AA7C0(void);
const char* fn_806AA7D0(void);

#ifdef __cplusplus
}
#endif

#endif
