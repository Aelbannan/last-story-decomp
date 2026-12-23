// Queue of reliable messages that GT2 could not take at once.
#ifndef DWC_QUEUE_H
#define DWC_QUEUE_H

#include "gt2.h"
#include <types.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef GT2Result (*DWCSendFunction)(GT2Connection connection, const GT2Byte* message, int size, GT2Bool reliable);

void fn_806CD540(void); // init
void fn_806CD560(void); // clear
BOOL fn_806CD5E0(void); // TRUE if there is room for more

// Send what is queued. TRUE if the queue is empty afterwards.
BOOL fn_806CD610(void);
BOOL fn_806CD620(DWCSendFunction send);

// Adds a message. FALSE if there is no memory or no room for it.
BOOL fn_806CD740(GT2Connection connection, const void* data, int size);

#ifdef __cplusplus
}
#endif

#endif
