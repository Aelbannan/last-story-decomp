// The interface of the NHTTP library of RevoEX. The names of the types are descriptive.
#ifndef REVOEX_NHTTP_H
#define REVOEX_NHTTP_H

#include <types.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct NHTTPRequest NHTTPRequest;
typedef struct NHTTPResponse NHTTPResponse;

typedef void* (*NHTTPAllocFunc)(u32 size, int align);
typedef void (*NHTTPFreeFunc)(void* block);
typedef void (*NHTTPCallback)(void);
typedef void (*NHTTPDoneCallback)(int error, NHTTPResponse* response, void* userParam);

int NHTTPStartup(NHTTPAllocFunc alloc, NHTTPFreeFunc free, int priority);
void NHTTPCleanupAsync(NHTTPCallback callback);
int NHTTPSSLGetError(void);

NHTTPRequest* NHTTPCreateRequest(const char* url, int method, char* buffer, u32 bufferSize, NHTTPDoneCallback callback,
                                 void* userParam);
int NHTTPAddHeaderField(NHTTPRequest* request, const char* name, const char* value);
int NHTTPAddPostDataAscii(NHTTPRequest* request, const char* name, const char* value);
int NHTTPAddPostDataBinary(NHTTPRequest* request, const char* name, const char* value, int length);
int NHTTPAddPostDataRaw(NHTTPRequest* request, const char* data, int size);
int NHTTPSetPostDataEncoding(NHTTPRequest* request, int encoding);
int NHTTPSendRequestAsync(NHTTPRequest* request);  // returns the number of the request
int NHTTPCancelRequestAsync(int id);
void NHTTPDestroyResponse(NHTTPResponse* response);
int NHTTPGetBodyAll(NHTTPResponse* response, char** buffer);
int NHTTPGetResultCode(NHTTPResponse* response);
int NHTTPSetVerifyOption(NHTTPRequest* request, u32 verifyOption);
int NHTTPSetProxy(NHTTPRequest* request, const char* host, int port, const char* user, const char* password);
int NHTTPSetProxyDefault(NHTTPRequest* request);
int NHTTPDisableVerifyOptionForDebug(NHTTPRequest* request, u32 verifyOption);
int NHTTPSetRootCADefault(NHTTPRequest* request);
int NHTTPSetClientCertDefault(NHTTPRequest* request);

#ifdef __cplusplus
}
#endif

#endif
