#include "revoex/NHTTPPrivate.h"

// Start and end of the NHTTP library. The file name stands in its assertion.

int NCDGetCurrentIpConfig(NCDIpConfig* config);
int fn_806A39B8(int socket);

// 0x8069A0D0
void fn_8069A0D0(NHTTPBgnEndInfo* info) {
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
void* fn_8069A100(u32 size, int align) {
    NHTTPContext* context = fn_806A11D4();

    if (context->bgnEndInfo.alloc != NULL) {
        return context->bgnEndInfo.alloc(size, align);
    }
    return NULL;
}

// 0x8069A15C
void fn_8069A15C(void* block) {
    NHTTPContext* context = fn_806A11D4();

    if (context->bgnEndInfo.free != NULL) {
        context->bgnEndInfo.free(block);
    }
}

// 0x8069A1A0
void fn_8069A1A0(NHTTPBgnEndInfo* info, int error) {
    info->error = error;
}

// 0x8069A1A8
void fn_8069A1A8(NHTTPBgnEndInfo* info, int value) {
    info->mUnk7D4 = value;
}

// 0x8069A1B0
int fn_8069A1B0(NHTTPBgnEndInfo* info) {
    return info->mUnk7D4;
}

// 0x8069A1B8
BOOL fn_8069A1B8(NHTTPContext* context, NHTTPAllocFunc alloc, NHTTPFreeFunc free, int priority) {
    u8* stack;
    NHTTPBgnEndInfo* info = fn_806A123C(context);
    NHTTPListInfo* listInfo = fn_806A1240(context);
    NHTTPCurrentInfo* currentInfo = fn_806A1248(context);
    NHTTPMutexInfo* mutexInfo = fn_806A1258(context);
    NHTTPThreadInfo* threadInfo = fn_806A1250(context);
    int result;
    NHTTPContext* libContext;

    stack = NULL;
    info->alloc = alloc;
    info->free = free;
    info->error = NHTTP_ERROR_NONE;
    info->mUnk7D4 = 0;
    info->isQuitting = FALSE;
    fn_8069A768(listInfo);
    fn_8069B278(currentInfo);
    fn_8069A9C4(mutexInfo);
    fn_806A1288();
    info->socket = -1;
    libContext = fn_806A11D4();
    if (libContext->bgnEndInfo.alloc != NULL) {
        stack = (u8*)libContext->bgnEndInfo.alloc(0x2000, 8);
    }
    info->threadStack = stack;
    if (stack == NULL) {
        info->error = NHTTP_ERROR_ALLOC;
        fn_8069AA04();
        return FALSE;
    }
    if (!fn_8069AA10(threadInfo, priority, stack)) {
        info->error = NHTTP_ERROR_SYSTEM;
        fn_8069A15C(info->threadStack);
        info->threadStack = NULL;
        fn_8069AA04();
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
void fn_8069A348(NHTTPContext* context, NHTTPCallback callback) {
    NHTTPBgnEndInfo* info = fn_806A123C(context);
    NHTTPThreadInfo* threadInfo = fn_806A1250(context);
    int count;

    NHTTPi_CheckCurrentThread(threadInfo, TRUE);
    fn_8069BC0C(context);
    fn_8069AAA4(threadInfo, info);
    fn_8069A15C(info->threadStack);
    info->threadStack = NULL;
    fn_8069AA04();
    info->isStarted = FALSE;
    if (callback != NULL) {
        callback();
    }
    count = fn_806A0E44();
    if (count != 0) {
        printf("*warning: %d connections rests! Please free connections.\n", count);
    }
    if (info->socket >= 0) {
        fn_806A39B8(info->socket);
        info->socket = -1;
    }
}
