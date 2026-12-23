#include "revoex/NHTTPPrivate.h"

// Mutex and thread of the NHTTP library. The file name stands in its assertion.

// 0x8069A9B8
void fn_8069A9B8(NHTTPMutexInfo* info) {
    info->isInitialized = FALSE;
}

// 0x8069A9C4
void fn_8069A9C4(NHTTPMutexInfo* info) {
    if (!info->isInitialized) {
        OSInitMutex(&info->mutex);
        info->isInitialized = TRUE;
    }
}

// 0x8069AA04
void fn_8069AA04(void) {}

// 0x8069AA08
void fn_8069AA08(NHTTPMutexInfo* info) {
    OSLockMutex(&info->mutex);
}

// 0x8069AA0C
void fn_8069AA0C(NHTTPMutexInfo* info) {
    OSUnlockMutex(&info->mutex);
}

// 0x8069AA10
BOOL fn_8069AA10(NHTTPThreadInfo* info, int priority, u8* stack) {
    if (!fn_8069D13C(info)) {
        OSInitMessageQueue(&info->queue, info->messages, 3);
        fn_8069D130(info);
    }
    OSCreateThread(&info->thread, fn_8069ABB8, NULL, stack + 0x2000, 0x2000, priority, 0);
    OSResumeThread(&info->thread);
    return TRUE;
}

// 0x8069AAA4
void fn_8069AAA4(NHTTPThreadInfo* info, NHTTPBgnEndInfo* bgnEndInfo) {
    bgnEndInfo->isQuitting = TRUE;
    OSSendMessage(&info->queue, NULL, 0);
    OSJoinThread(&info->thread, NULL);
}

// 0x8069AAEC
void fn_8069AAEC(NHTTPThreadInfo* info) {
    OSMessage message;

    OSReceiveMessage(&info->queue, &message, OS_MSG_BLOCKING);
}

// 0x8069AB14
void fn_8069AB14(NHTTPThreadInfo* info) {
    OSSendMessage(&info->queue, NULL, 0);
}

// 0x8069AB20
void NHTTPi_CheckCurrentThread(NHTTPThreadInfo* info, BOOL isOtherThread) {
    OSThread* current = OSGetCurrentThread();
    OSThread* thread = &info->thread;

    if (current != NULL) {
        if ((!isOtherThread && current != thread) || (isOtherThread && current == thread)) {
            OSReport("%s:illegal thread\n", __FUNCTION__);
            OSPanic("NHTTP_os_RVL.c", 223, "halt\n");
        }
    }
}

// 0x8069ABB8
void* fn_8069ABB8(void* arg) {
    fn_8069FAC4();
    return NULL;
}
