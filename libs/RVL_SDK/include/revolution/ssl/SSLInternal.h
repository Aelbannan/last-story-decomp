#ifndef RVL_SDK_SSL_INTERNAL_H
#define RVL_SDK_SSL_INTERNAL_H
#include <types.h>

#include <revolution/OS.h>
#ifdef __cplusplus
extern "C" {
#endif

// Mutex of the certificate buffers: init, lock and unlock
void fn_806A5C88(OSMutex* mutex);
void fn_806A5C8C(OSMutex* mutex);
void fn_806A5C90(OSMutex* mutex);

#ifdef __cplusplus
}
#endif
#endif
