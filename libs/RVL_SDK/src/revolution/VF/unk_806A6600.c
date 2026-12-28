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
void VFInitEx(void* heapStart, u32 heapSize) {
    InitMutex();
    Lock();
    if (!sIsInitialized) {
        VFSysInit(heapStart, heapSize);
        VFipdm_init_diskmanager(0, 0);
        VFipf2_init_prfile2(0, NULL);
        dHash_InitHashTable();
        VFSysSetTimeStampCallback(0);
        sIsInitialized = TRUE;
    }
    Unlock();
}

// 0x806A66D0: ends the library
void VFFinalize(void) {
    Lock();
    if (sIsInitialized) {
        VFSysFinalize();
        sIsInitialized = FALSE;
    }
    Unlock();
}

// 0x806A6740
BOOL VFIsAvailable(void) {
    return sIsInitialized != FALSE;
}
