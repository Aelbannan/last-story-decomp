// Start and end of the DWC library.
#ifndef DWC_INIT_H
#define DWC_INIT_H

#include "dwc/dwc_alloc.h"
#include <types.h>

#ifdef __cplusplus
extern "C" {
#endif

// The server is 0 for the one of the development.
int fn_806A7150(int server, const char* gameName, u32 gameCode, DWCAllocFunc alloc, DWCFreeFunc free);
void fn_806A7250(void);
// unk_806CF030.c: frees a list when the library ends.
int fn_806CF030(void);

#ifdef __cplusplus
}
#endif

#endif
