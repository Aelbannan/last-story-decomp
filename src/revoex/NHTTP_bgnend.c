#include "revoex/NHTTPPrivate.h"

// Start and end of the NHTTP library. The file name stands in its assertion.

int NCDGetCurrentIpConfig(NCDIpConfig* config);
int SOClose(int socket);

// 0x8069A0D0
void NHTTPi_InitBgnEndInfo(NHTTPBgnEndInfo* info) {
    info->mUnk7D4 = 0;
    info->error = NHTTP_ERROR_NONE;
    info->alloc = NULL;
    info->free = NULL;
    info->isStarted = FALSE;
    info->socket = -1;
    info->isQuitting = FALSE;
    info->threadStack = NULL;
    info->sslCallback = NULL;
}

// 0x8069A100
void* NHTTPi_alloc(u32 size, int align) {
    NHTTPContext* context = NHTTPi_GetSystemInfoP();

    if (context->bgnEndInfo.alloc) {
        return context->bgnEndInfo.alloc(size, align);
    }
    return NULL;
}

// 0x8069A15C
void NHTTPi_free(void* block) {
    NHTTPContext* context = NHTTPi_GetSystemInfoP();

    if (context->bgnEndInfo.free) {
        context->bgnEndInfo.free(block);
    }
}

// 0x8069A1A0
void NHTTPi_SetError(NHTTPBgnEndInfo* info, int error) {
    info->error = error;
}

// 0x8069A1A8
void NHTTPi_SetSSLError(NHTTPBgnEndInfo* info, int value) {
    info->mUnk7D4 = value;
}

// 0x8069A1B0
int NHTTPi_GetSSLError(NHTTPBgnEndInfo* info) {
    return info->mUnk7D4;
}

// 0x8069A1B8
BOOL NHTTPi_Startup(NHTTPContext* context, NHTTPAllocFunc alloc, NHTTPFreeFunc free, int priority) {
    u8* stack;
    NHTTPBgnEndInfo* info = NHTTPi_GetBgnEndInfoP(context);
    NHTTPListInfo* listInfo = NHTTPi_GetListInfoP(context);
    NHTTPCurrentInfo* currentInfo = NHTTPi_GetReqInfoP(context);
    NHTTPMutexInfo* mutexInfo = NHTTPi_GetMutexInfoP(context);
    NHTTPThreadInfo* threadInfo = NHTTPi_GetThreadInfoP(context);
    int result;
    NHTTPContext* libContext;

    stack = NULL;
    info->alloc = alloc;
    info->free = free;
    info->error = NHTTP_ERROR_NONE;
    info->mUnk7D4 = 0;
    info->isQuitting = FALSE;
    NHTTPi_InitListInfo(listInfo);
    NHTTPi_InitRequestInfo(currentInfo);
    NHTTPi_initLockReqList(mutexInfo);
    NHTTPi_InitConnectionList();
    info->socket = -1;
    libContext = NHTTPi_GetSystemInfoP();
    if (libContext->bgnEndInfo.alloc) {
        stack = (u8*)libContext->bgnEndInfo.alloc(0x2000, 8);
    }
    info->threadStack = stack;
    if (!stack) {
        info->error = NHTTP_ERROR_ALLOC;
        NHTTPi_exitLockReqList();
        return FALSE;
    }
    if (!NHTTPi_createCommThread(threadInfo, priority, stack)) {
        info->error = NHTTP_ERROR_SYSTEM;
        NHTTPi_free(info->threadStack);
        info->threadStack = NULL;
        NHTTPi_exitLockReqList();
        return FALSE;
    }
    result = NCDGetCurrentIpConfig(&info->ipConfig);
    if (result < 0) {
        OSReport("NCDGetCurrentIpConfig err = %d\n", result);
        OSPanic("NHTTP_bgnend.c", 230, "NCDGetCurrentIpConfig");
    }
    info->isStarted = TRUE;
    return TRUE;
}

// 0x8069A348
void NHTTPi_CleanupAsync(NHTTPContext* context, NHTTPCallback callback) {
    NHTTPBgnEndInfo* info = NHTTPi_GetBgnEndInfoP(context);
    NHTTPThreadInfo* threadInfo = NHTTPi_GetThreadInfoP(context);
    int count;

    NHTTPi_CheckCurrentThread(threadInfo, TRUE);
    NHTTPi_cancelAllRequests(context);
    NHTTPi_destroyCommThread(threadInfo, info);
    NHTTPi_free(info->threadStack);
    info->threadStack = NULL;
    NHTTPi_exitLockReqList();
    info->isStarted = FALSE;
    if (callback) {
        callback();
    }
    count = NHTTPi_GetConnectionListLength();
    if (count != 0) {
        printf("*warning: %d connections rests! Please free connections.\n", count);
    }
    if (info->socket >= 0) {
        SOClose(info->socket);
        info->socket = -1;
    }
}
