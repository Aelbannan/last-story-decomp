#include "dwc/dwc_common.h"
#include "dwc/dwc_http.h"

// The library reports each of these errors on its own.
#define GHTTP_EXTENDEDERROR
#include "ghttp.h"

#define KIND_HTTP 6
#define ERROR_CODE_BASE -98000

typedef struct DWCHttpParam {
    void* mParam;                         // 0x00
    DWCHttpCompletedCallback mCompleted; // 0x04
    DWCHttpProgressCallback mProgress;   // 0x08
    int mUnk0C;                           // 0x0C
    BOOL mFreeBuffer;                     // 0x10
} DWCHttpParam;

typedef struct DWCHttpRequest {
    DWCHttpParam mParam;            // 0x00
    char* mBuffer;                  // 0x14
    int mRequest;                   // 0x18
    struct DWCHttpRequest* mNext; // 0x1C
} DWCHttpRequest;

static DWCHttpRequest* sRequests = NULL;
static int sInitCount = 0;

static int DWCi_HandleGHTTPError(int error);
static void DWCi_RemoveDWCGHTTPParamEntry(DWCHttpRequest* request);

int DWC_InitGHTTP(int kind) {
    DWC_Printf(DWC_DEBUG, "DWC_InitGHTTP\n");
    ghttpStartup();
    sInitCount++;
    return 1;
}

static inline void DWCi_FreeRequestBuffer(DWCHttpRequest* request) {
    if (request->mBuffer != NULL) {
        DWC_Free(KIND_HTTP, request->mBuffer, 0);
    }
}

static inline void DWCi_FreeRequests(void) {
    DWCHttpRequest* request = sRequests;
    DWCHttpRequest* current;

    while (request != NULL) {
        current = request;
        request = request->mNext;
        DWCi_FreeRequestBuffer(current);
        DWC_Free(KIND_HTTP, current, 0);
    }
    sRequests = NULL;
}

int DWC_ShutdownGHTTP(void) {
    DWC_Printf(DWC_DEBUG, "DWC_ShutdownGHTTP\n");
    if (sInitCount <= 0) {
        return 1;
    }

    ghttpCleanup();
    if (--sInitCount == 0) {
        DWCi_FreeRequests();
    }
    return 1;
}

BOOL DWC_ProcessGHTTP(void) {
    if (DWCi_IsError()) {
        return FALSE;
    }

    ghttpThink();
    return TRUE;
}

// 0x806A7B50
static GHTTPBool GHTTPCompletedCallback(GHTTPRequest request, GHTTPResult result, char* buffer, GHTTPByteCount bufferLen,
                             void* param) {
    DWCHttpRequest* entry = param;
    DWCHttpCompletedCallback completed = entry->mParam.mCompleted;
    BOOL freeBuffer = entry->mParam.mFreeBuffer;

    DWC_Printf(DWC_DEBUG, "GHTTPCompleteCallback result : %d\n", result);

    if (completed != NULL) {
        if (result == GHTTPSuccess) {
            completed(buffer, bufferLen, result, entry->mParam.mParam);
        } else if (result == GHTTPRequestCancelled) {
            completed(NULL, 0, result, entry->mParam.mParam);
        } else {
            DWCi_HandleGHTTPError(result);
            completed(NULL, 0, result, entry->mParam.mParam);
        }
    } else {
        DWC_Printf(DWC_DEBUG, "Callback is NULL\n");
    }

    if (result != GHTTPSuccess || freeBuffer == TRUE) {
        if (entry != NULL && entry->mBuffer != NULL) {
            DWC_Free(KIND_HTTP, entry->mBuffer, 0);
        } else {
            // The buffer is the one of the GameSpy SDK.
            freeBuffer = TRUE;
        }
    }
    DWCi_RemoveDWCGHTTPParamEntry(entry);

    return freeBuffer ? GHTTPTrue : GHTTPFalse;
}

// 0x806A7C90
static void GHTTPProgressCallback(GHTTPRequest request, GHTTPState state, const char* buffer, GHTTPByteCount bufferLen,
                        GHTTPByteCount bytesReceived, GHTTPByteCount totalSize, void* param) {
    DWCHttpRequest* entry = param;

    if (entry->mParam.mProgress != NULL) {
        entry->mParam.mProgress(state, buffer, bufferLen, bytesReceived, totalSize, entry->mParam.mParam);
    }
}

// Inlined at both uses. Its text lies before the one of DWC_GetGHTTPDataEx, so it is a normal function at this
// place. The name is descriptive.
void DWCi_FailMemory(DWCHttpCompletedCallback completed, void* param) {
    DWCi_HandleGHTTPError(GHTTPInsufficientMemory);
    DWC_Printf(DWC_DEBUG, "DWC_Alloc Error\n");
    completed(NULL, 0, GHTTPInsufficientMemory, param);
}

int DWC_GetGHTTPDataEx(const char* url, int bufferSize, BOOL freeBuffer, DWCHttpProgressCallback progress,
                       DWCHttpCompletedCallback completed, void* param) {
    DWC_Printf(DWC_DEBUG, "DWC_GetGHTTPDataEx\n");
    return DWC_GetGHTTPDataEx2(url, bufferSize, freeBuffer, NULL, progress, completed, param);
}

static inline DWCHttpRequest* DWCi_AddRequest(const DWCHttpParam* param) {
    DWCHttpRequest* request = DWC_Alloc(KIND_HTTP, sizeof(DWCHttpRequest));

    if (request == NULL) {
        return NULL;
    }

    request->mParam = *param;
    request->mNext = NULL;
    request->mBuffer = NULL;
    if (sRequests == NULL) {
        sRequests = request;
        return request;
    } else {
        request->mNext = sRequests;
        sRequests = request;
        return request;
    }
}

// 0x806A7D40: DWC_GetGHTTPDataEx with data to be sent
int DWC_GetGHTTPDataEx2(const char* url, int bufferSize, BOOL freeBuffer, const DWCHttpPost* post,
                DWCHttpProgressCallback progress, DWCHttpCompletedCallback completed, void* param) {
    DWCHttpParam arg;
    DWCHttpRequest* entry;
    char* buffer = NULL;
    int request;

    DWC_Printf(DWC_DEBUG, "DWC_GetGHTTPDataEx\n");
    if (DWCi_IsError()) {
        return GHTTPUnspecifiedError;
    }

    arg.mParam = param;
    arg.mCompleted = completed;
    arg.mProgress = progress;
    arg.mFreeBuffer = freeBuffer;
    entry = DWCi_AddRequest(&arg);
    if (entry == NULL) {
        DWCi_FailMemory(completed, param);
        return GHTTPInsufficientMemory;
    }

    if (bufferSize > 0) {
        buffer = DWC_Alloc(KIND_HTTP, bufferSize);
        if (buffer == NULL) {
            DWCi_FailMemory(completed, param);
            DWCi_RemoveDWCGHTTPParamEntry(entry);
            return GHTTPInsufficientMemory;
        }
        entry->mBuffer = buffer;
    }

    request = ghttpGetEx(url, NULL, buffer, bufferSize, post == NULL ? NULL : post->mPost, GHTTPFalse, GHTTPFalse,
                         progress == NULL ? NULL : GHTTPProgressCallback, GHTTPCompletedCallback, entry);
    if (request < 0) {
        DWCi_HandleGHTTPError(request);
        completed(NULL, 0, request, param);
        DWCi_FreeRequestBuffer(entry);
        DWCi_RemoveDWCGHTTPParamEntry(entry);
    }
    entry->mRequest = request;
    ghttpSetMaxRecvTime(request, 1);

    return request;
}

static inline DWCHttpRequest* DWCi_FindRequest(int request) {
    DWCHttpRequest* entry = sRequests;

    while (entry != NULL && entry->mRequest != request) {
        entry = entry->mNext;
    }

    return entry;
}

void DWC_CancelGHTTPRequest(int request) {
    DWCHttpRequest* entry;

    ghttpCancelRequest(request);
    entry = DWCi_FindRequest(request);
    if (entry != NULL) {
        DWCi_FreeRequestBuffer(entry);
        DWCi_RemoveDWCGHTTPParamEntry(entry);
    }
}

// 0x806A8030: sets the error of the library
static int DWCi_HandleGHTTPError(int error) {
    int code = ERROR_CODE_BASE;
    int dwcError = 7;

    if (error == GHTTPSuccess) {
        return 0;
    }

    DWC_Printf(DWC_ERROR, "Main, DWCGHTTP error %d\n", error);

    switch (error) {
        case GHTTPFailedToOpenFile:
            code -= 800;
            break;
        case GHTTPInvalidPost:
            code -= 810;
            break;
        case GHTTPInsufficientMemory:
            code -= 840;
            break;
        case GHTTPInvalidFileName:
        case GHTTPInvalidBufferSize:
        case GHTTPInvalidURL:
            code -= 820;
            break;
        case GHTTPUnspecifiedError:
            code -= 830;
            break;
        case GHTTPOutOfMemory:
        case 20:
            dwcError = 9;
            code -= 1;
            break;
        case GHTTPBufferOverflow:
            code -= 840;
            break;
        case GHTTPParseURLFailed:
            code -= 850;
            break;
        case GHTTPHostLookupFailed:
            code -= 30;
            break;
        case GHTTPSocketFailed:
            code -= 50;
            break;
        case GHTTPConnectFailed:
        case GHTTPFileNotFound:
        case GHTTPServerError:
            code -= 20;
            break;
        case GHTTPBadResponse:
            code -= 860;
            break;
        case GHTTPRequestRejected:
        case GHTTPUnauthorized:
        case GHTTPForbidden:
            code -= 870;
            break;
        case GHTTPFileWriteFailed:
        case GHTTPFileReadFailed:
            code -= 880;
            break;
        case GHTTPFileIncomplete:
            code -= 890;
            break;
        case GHTTPFileToBig:
            code -= 900;
            break;
        case GHTTPEncryptionError:
            code -= 910;
            break;
        default:
            break;
    }

    DWCi_SetError(dwcError, code);
    return error;
}

// 0x806A8160: removes the request from the list
static void DWCi_RemoveDWCGHTTPParamEntry(DWCHttpRequest* request) {
    DWCHttpRequest* current = sRequests;
    DWCHttpRequest* previous;
    DWCHttpRequest* next;

    if (current == NULL) {
        return;
    }

    if (current == request) {
        next = current->mNext;
        DWC_Free(KIND_HTTP, current, 0);
        sRequests = next;
        return;
    }

    previous = current;
    while ((current = previous->mNext) != NULL) {
        if (current != request) {
            previous = current;
        } else {
            previous->mNext = current->mNext;
            DWC_Free(KIND_HTTP, current, 0);
            return;
        }
    }
}
