#include <revolution/OS.h>
#include <revolution/VF/VFInternal.h>

static BOOL sIsMutexInitialized;
static BOOL sIsInitialized;
static OSMutex sMutex;

static inline void InitMutex(void) {
    if (!sIsMutexInitialized) {
        OSInitMutex(&sMutex);
        sIsMutexInitialized = TRUE;
    }
}

static inline void Lock(void) {
    if (sIsMutexInitialized) {
        OSLockMutex(&sMutex);
    }
}

static inline void Unlock(void) {
    if (sIsMutexInitialized) {
        OSUnlockMutex(&sMutex);
    }
}

// 0x806A6600: starts the library. The heap is optional.
void fn_806A6600(void* heapStart, u32 heapSize) {
    InitMutex();
    Lock();
    if (!sIsInitialized) {
        VFSysInit(heapStart, heapSize);
        fn_806A5DC0(0, 0);
        VFipf2_init_prfile2(0, NULL);
        dHash_InitHashTable();
        fn_806A6A80(0);
        sIsInitialized = TRUE;
    }
    Unlock();
}

// 0x806A66D0: ends the library
void fn_806A66D0(void) {
    Lock();
    if (sIsInitialized) {
        fn_806A68F0();
        sIsInitialized = FALSE;
    }
    Unlock();
}

// 0x806A6740
BOOL fn_806A6740(void) {
    return sIsInitialized != FALSE;
}
