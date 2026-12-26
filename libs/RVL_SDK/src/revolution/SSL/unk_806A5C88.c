#include <revolution/ssl/SSLInternal.h>

// 0x806A5C88
void fn_806A5C88(OSMutex* mutex) {
    OSInitMutex(mutex);
}

// 0x806A5C8C
void fn_806A5C8C(OSMutex* mutex) {
    OSLockMutex(mutex);
}

// 0x806A5C90
void fn_806A5C90(OSMutex* mutex) {
    OSUnlockMutex(mutex);
}
