// HTTP transfers of the DWC library.
#ifndef DWC_HTTP_H
#define DWC_HTTP_H

#include <types.h>

#ifdef __cplusplus
extern "C" {
#endif

// Data to be sent
typedef struct DWCHttpPost {
    struct GHIPost* mPost; // 0x0
} DWCHttpPost;

typedef void (*DWCHttpProgressCallback)(int state, const char* buffer, int bufferSize, int received, int total,
                                        void* param);
typedef void (*DWCHttpCompletedCallback)(char* buffer, int size, int error, void* param);

int DWC_InitGHTTP(int kind);
int DWC_ShutdownGHTTP(void);
BOOL DWC_ProcessGHTTP(void); // process

// Gets a file and returns the number of the request or an error below 0. The buffer has the given size and is freed
// after the call of "completed" if freeBuffer is set. Without a size the GameSpy SDK allocates the buffer.
int DWC_GetGHTTPDataEx(const char* url, int bufferSize, BOOL freeBuffer, DWCHttpProgressCallback progress,
                       DWCHttpCompletedCallback completed, void* param);
int DWC_GetGHTTPDataEx2(const char* url, int bufferSize, BOOL freeBuffer, const DWCHttpPost* post,
                DWCHttpProgressCallback progress, DWCHttpCompletedCallback completed, void* param);
void DWC_CancelGHTTPRequest(int request); // cancels the request

#ifdef __cplusplus
}
#endif

#endif
