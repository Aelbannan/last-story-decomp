#ifndef REVOEX_NHTTP_PRIVATE_H
#define REVOEX_NHTTP_PRIVATE_H
#include <revolution/OS.h>

// Private parts of the NHTTP library of RevoEX. The names of the types and members are descriptive.

// Null is a pointer in this library, as in DWC: only that gives the compares of NHTTP_connection.c.
#undef NULL
#define NULL ((void*)0)

int printf(const char* format, ...);

typedef void* (*NHTTPAllocFunc)(u32 size, int align);
typedef void (*NHTTPFreeFunc)(void* block);
typedef void (*NHTTPCallback)(void);
typedef void (*NHTTPSslCallback)(int ssl, int param);

typedef enum NHTTPError {
    NHTTP_ERROR_NONE = 0,
    NHTTP_ERROR_ALLOC = 1,
    NHTTP_ERROR_NO_SOCKET = 3,
    NHTTP_ERROR_ADDRESS = 4,
    NHTTP_ERROR_CONNECT = 5,
    NHTTP_ERROR_BUFFER_FULL = 6,
    NHTTP_ERROR_HEADER = 7,
    NHTTP_ERROR_CANCELED = 8,
    NHTTP_ERROR_SYSTEM = 9,
    NHTTP_ERROR_SOCKET = 10,
    NHTTP_ERROR_REQUEST = 11,
    NHTTP_ERROR_PROXY_ADDRESS = 12,
    NHTTP_ERROR_PROXY_CONNECT = 13,
    NHTTP_ERROR_SSL = 14,
    NHTTP_ERROR_NOT_FINISHED = 15,
    NHTTP_ERROR_ROOT_CA = 16,
    NHTTP_ERROR_CLIENT_CERT = 17
} NHTTPError;

// How far a connection is, descriptive names.
typedef enum NHTTPStep {
    NHTTP_STEP_NONE = 0,
    NHTTP_STEP_WAITING = 1,
    NHTTP_STEP_SEND = 2,
    NHTTP_STEP_HEADER = 3,
    NHTTP_STEP_BODY = 4,
    NHTTP_STEP_DONE = 5
} NHTTPStep;

#define NHTTP_SEND_BUFFER_SIZE 0x100

// How the values of a POST are sent.
enum {
    ENCODING_NONE = 0,
    ENCODING_BINARY = 1,
    ENCODING_URL = 2
};

enum {
    SEND_OK = 0,
    SEND_ERROR = 1,
    SEND_RECONNECT = 2,
    SEND_CALLBACK_ERROR = 3
};

// A proxy in the settings of the console.
typedef struct NCDProxyConfig {
    u8 isUsed;          // +0x000
    u8 hasUser;         // +0x001
    u8 mUnk02[2];       // +0x002
    char host[0x100];   // +0x004
    u16 port;           // +0x104
    char user[0x21];    // +0x106
    char password[0x21];  // +0x127
} NCDProxyConfig;

typedef struct NCDIpConfig {
    u8 mUnk000[0x28];           // +0x000
    NCDProxyConfig httpProxy;   // +0x028
    NCDProxyConfig httpsProxy;  // +0x170
    u8 mUnk2B8[0x50C];          // +0x2B8
} NCDIpConfig;

// State of the library. Returned by NHTTPi_GetBgnEndInfoP, the first member of the context.
typedef struct NHTTPBgnEndInfo {
    NCDIpConfig ipConfig;  // +0x000, filled by NCDGetCurrentIpConfig
    NHTTPAllocFunc alloc;  // +0x7C4
    NHTTPFreeFunc free;    // +0x7C8
    BOOL isStarted;        // +0x7CC
    int socket;            // +0x7D0
    int mUnk7D4;           // +0x7D4
    int error;             // +0x7D8, NHTTPError
    BOOL isQuitting;       // +0x7DC
    u8* threadStack;       // +0x7E0
    NHTTPSslCallback sslCallback;  // +0x7E4
} NHTTPBgnEndInfo;

// One entry of a ring of header fields or POST values.
typedef struct NHTTPField {
    struct NHTTPField* prev;  // +0x00
    struct NHTTPField* next;  // +0x04
    const char* name;         // +0x08
    const char* value;        // +0x0C
    int length;               // +0x10
    BOOL isBinary;            // +0x14
} NHTTPField;

// The rest of a long header.
typedef struct NHTTPHeaderBlock {
    struct NHTTPHeaderBlock* next;  // +0x000
    char data[0x200];               // +0x004
} NHTTPHeaderBlock;

struct NHTTPResponse;

typedef int (*NHTTPSendCallback)(const char* name, const char** data, int* size, int offset, void* userParam);
typedef char* (*NHTTPBufferFullCallback)(char** buffer, int* bufferSize, int length, NHTTPAllocFunc alloc,
                                         NHTTPFreeFunc free, void* userParam);
typedef void (*NHTTPDoneCallback)(int error, struct NHTTPResponse* response, void* userParam);
typedef void (*NHTTPFreeBufferCallback)(char* buffer, NHTTPFreeFunc free, void* userParam);

typedef struct NHTTPResponse {
    volatile int headerLength;                     // +0x000
    int receivedLength;                          // +0x004
    int totalLength;                             // +0x008
    int contentLength;                           // +0x00C, -1 if it is not known
    BOOL isSuccess;                              // +0x010
    BOOL hasHeader;                              // +0x014
    int status;                                  // +0x018
    volatile u32 bufferSize;                          // +0x01C
    char* mUnk20;                                // +0x020
    char* mUnk24;                                // +0x024
    char* buffer;                                // +0x028
    NHTTPBufferFullCallback bufferFullCallback;  // +0x02C
    NHTTPFreeBufferCallback freeBufferCallback;  // +0x030
    NHTTPHeaderBlock* blocks;                    // +0x034
    u8 header[0x400];                            // +0x038
    void* userParam;                             // +0x438
} NHTTPResponse;

typedef struct NHTTPRequest {
    BOOL isCanceled;               // +0x000
    BOOL isStarted;            // +0x004
    BOOL isHttps;              // +0x008
    BOOL useProxy;             // +0x00C
    BOOL isRawPost;            // +0x010
    int hostEnd;               // +0x014, index in the URL
    int portEnd;               // +0x018, index in the URL
    int method;                // +0x01C
    int port;                  // +0x020
    char* url;                 // +0x024
    char* host;                // +0x028
    NHTTPResponse* response;   // +0x02C
    NHTTPField* headers;       // +0x030
    NHTTPField* postData;      // +0x034
    char boundary[0x14];       // +0x038
    char authorization[0x5C];  // +0x04C
    int authorizationLength;   // +0x0A8
    int ssl;                   // +0x0AC
    const u8* clientCert;      // +0x0B0
    int clientCertSize;        // +0x0B4
    const u8* clientKey;       // +0x0B8
    int clientKeySize;         // +0x0BC
    const u8* rootCa;          // +0x0C0
    int rootCaSize;            // +0x0C4
    int useBuiltinClientCert;  // +0x0C8
    u32 verifyOption;          // +0x0CC
    int postEncoding;          // +0x0D0
    int mUnkD4;                // +0x0D4
    int builtinRootCa;         // +0x0D8
    int builtinClientCert;     // +0x0DC
    char proxyHost[0x100];     // +0x0E0
    int proxyPort;             // +0x1E0
    char proxyAuthorization[0x5C];  // +0x1E4
    int proxyAuthorizationLength;   // +0x240
    int receiveBufferSize;     // +0x244
    int sendBufferSize;        // +0x248
    const char* rawData;       // +0x24C
    int rawDataSize;           // +0x250
    NHTTPSendCallback sendCallback;  // +0x254
} NHTTPRequest;

// One waiting request.
typedef struct NHTTPQueueItem {
    struct NHTTPQueueItem* prev;  // +0x00
    struct NHTTPQueueItem* next;  // +0x04
    int id;                       // +0x08
    NHTTPRequest* volatile request;        // +0x0C
    int socket;                   // +0x10
} NHTTPQueueItem;

typedef struct NHTTPListInfo {
    NHTTPQueueItem* queue;  // +0x00
    int nextId;             // +0x04
} NHTTPListInfo;

// The request that the thread works on.
typedef struct NHTTPCurrentInfo {
    NHTTPQueueItem* item;  // +0x00
} NHTTPCurrentInfo;

typedef struct NHTTPMutexInfo {
    OSMutex mutex;       // +0x00
    BOOL isInitialized;  // +0x18
} NHTTPMutexInfo;

typedef struct NHTTPThreadInfo {
    OSMessageQueue queue;         // +0x000
    OSMessage messages[3];        // +0x020
    OSThread thread;              // +0x030
    BOOL isQueueInitialized;      // +0x348
    char sendBuffer[NHTTP_SEND_BUFFER_SIZE] ALIGN(32);  // +0x360
} NHTTPThreadInfo;

// The one object of the library, see NHTTPi_GetSystemInfoP.
typedef struct NHTTPContext {
    NHTTPBgnEndInfo bgnEndInfo ALIGN(32);  // +0x000
    NHTTPListInfo listInfo ALIGN(32);      // +0x800
    NHTTPCurrentInfo currentInfo;          // +0x808
    NHTTPMutexInfo mutexInfo;                   // +0x80C
    NHTTPThreadInfo threadInfo ALIGN(32);  // +0x840
} NHTTPContext;

struct NHTTPConnection;

typedef enum NHTTPEvent {
    NHTTP_EVENT_SEND = 1,
    NHTTP_EVENT_BUFFER_FULL = 2,
    NHTTP_EVENT_RECEIVED = 3,
    NHTTP_EVENT_DONE = 4
} NHTTPEvent;

typedef union NHTTPEventArg {
    struct {
        const char* name;  // +0x00
        const char* data;  // +0x04
        int size;          // +0x08
        int offset;        // +0x0C
    } send;
    struct {
        char* buffer;        // +0x00
        int bufferSize;      // +0x04
        int receivedLength;  // +0x08
    } receive;
} NHTTPEventArg;

typedef int (*NHTTPConnectionCallback)(struct NHTTPConnection* connection, int event, NHTTPEventArg* arg);

typedef struct NHTTPConnection {
    int step;                          // +0x00, NHTTPStep
    int error;                         // +0x04, NHTTPError
    int sslError;                      // +0x08
    int state;                         // +0x0C
    NHTTPRequest* request;             // +0x10
    NHTTPResponse* response;           // +0x14
    int id;                            // +0x18
    NHTTPConnectionCallback callback;  // +0x1C
    struct NHTTPConnection* next;      // +0x20
    const char* sendData;              // +0x24
    int sendSize;                      // +0x28
    int partLength;                    // +0x2C
    NHTTPDoneCallback doneCallback;    // +0x30
    char receiveBuffer[0x8000] ALIGN(32);  // +0x40
    int receivedPos;                   // +0x8040
    u32 receivedSize;                  // +0x8044
} NHTTPConnection;

// What the thread works on.
typedef struct NHTTPThreadState {
    int id;                   // +0x000
    char host[0x100];         // +0x004
    char dummyBuffer[0x200];  // +0x104
    char statusLine[14];      // +0x304
    u32 address;              // +0x314
    u32 lastAddress;          // +0x318
    int port;                 // +0x31C
    int lastPort;             // +0x320
    int sendPos;              // +0x324
    int pos;                  // +0x328
    int restLength;           // +0x32C
    int error;                // +0x330, NHTTPError
    BOOL isRetry;             // +0x334
    BOOL isConnected;         // +0x338
    BOOL isChunked;           // +0x33C
} NHTTPThreadState;

// IPv4 address of a socket
typedef struct NHTTPSocketAddress {
    u8 length;    // +0x00
    u8 family;    // +0x01
    u16 port;     // +0x02
    u32 address;  // +0x04
} NHTTPSocketAddress;

typedef struct NHTTPAddressInfo {
    int mUnk00[6];                // +0x00
    NHTTPSocketAddress* address;  // +0x18
    struct NHTTPAddressInfo* next;  // +0x1C
} NHTTPAddressInfo;

// NHTTP_bgnend.c
void NHTTPi_InitBgnEndInfo(NHTTPBgnEndInfo* info);
void* NHTTPi_alloc(u32 size, int align);
void NHTTPi_free(void* block);
void NHTTPi_SetError(NHTTPBgnEndInfo* info, int error);
void NHTTPi_SetSSLError(NHTTPBgnEndInfo* info, int value);
int NHTTPi_GetSSLError(NHTTPBgnEndInfo* info);
BOOL NHTTPi_Startup(NHTTPContext* context, NHTTPAllocFunc alloc, NHTTPFreeFunc free, int priority);
void NHTTPi_CleanupAsync(NHTTPContext* context, NHTTPCallback callback);

// Header fields and POST values
BOOL addHdrList(NHTTPField** list, NHTTPBgnEndInfo* info, const char* name, const char* value);
NHTTPField* NHTTPi_getHdrFromList(NHTTPField** list);
BOOL NHTTP_AddHeaderField(NHTTPRequest* request, NHTTPBgnEndInfo* info, const char* name, const char* value);
BOOL NHTTP_AddPostDataAscii(NHTTPRequest* request, NHTTPBgnEndInfo* info, const char* name, const char* value);
BOOL NHTTPi_AddPostDataBinary(NHTTPRequest* request, NHTTPBgnEndInfo* info, const char* name, const char* value,
                              int length);

// Waiting requests
void NHTTPi_InitListInfo(NHTTPListInfo* info);
int NHTTPi_setReqQueue(NHTTPListInfo* info, NHTTPRequest* request);
BOOL NHTTPi_freeReqQueue(NHTTPListInfo* info, NHTTPMutexInfo* mutexInfo, int id);
void NHTTPi_allFreeReqQueue(NHTTPListInfo* info, NHTTPMutexInfo* mutexInfo);
NHTTPQueueItem* NHTTPi_getReqFromReqQueue(NHTTPListInfo* info);

// NHTTP_os_RVL.c
void NHTTPi_InitMutexInfo(NHTTPMutexInfo* info);
void NHTTPi_initLockReqList(NHTTPMutexInfo* info);
void NHTTPi_exitLockReqList(void);
void NHTTPi_lockReqList(NHTTPMutexInfo* info);
void NHTTPi_unlockReqList(NHTTPMutexInfo* info);
BOOL NHTTPi_createCommThread(NHTTPThreadInfo* info, int priority, u8* stack);
void NHTTPi_destroyCommThread(NHTTPThreadInfo* info, NHTTPBgnEndInfo* bgnEndInfo);
void NHTTPi_idleCommThread(NHTTPThreadInfo* info);
void NHTTPi_kickCommThread(NHTTPThreadInfo* info);
void NHTTPi_CheckCurrentThread(NHTTPThreadInfo* info, BOOL isOtherThread);
void* NHTTPi_CommThreadProc(void* arg);

// Requests, the received header and the sockets
int NHTTPi_findNextLineHdrRecvBuf(const NHTTPResponse* response, int pos, int end, int* colon, int* newlineLength);
int NHTTPi_skipSpaceHdrRecvBuf(const NHTTPResponse* response, int pos, int end);
int NHTTPi_compareTokenN_HdrRecvBuf(const NHTTPResponse* response, int pos, int end, const char* text, char delimiter);
BOOL NHTTPi_loadFromHdrRecvBuf(NHTTPResponse* response, char* dst, int pos, int size);
BOOL NHTTPi_isRecvBufFull(NHTTPResponse* response, u32 length);
int NHTTPi_RecvBuf(NHTTPMutexInfo* mutexInfo, NHTTPRequest* request, int socket, int offset, int flags);
int NHTTPi_RecvBufN(NHTTPMutexInfo* mutexInfo, NHTTPRequest* request, int socket, u32 offset, int size, int flags);
void NHTTPi_InitRequestInfo(NHTTPCurrentInfo* info);
NHTTPRequest* NHTTP_CreateRequest(NHTTPBgnEndInfo* info, const char* url, int method, char* buffer, u32 bufferSize,
                          void* userParam, NHTTPBufferFullCallback bufferFullCallback,
                          NHTTPFreeBufferCallback freeBufferCallback);
void NHTTP_DestroyRequest(NHTTPContext* context, NHTTPRequest* request);
int NHTTP_SendRequestAsync(NHTTPContext* context, NHTTPRequest* request);
BOOL NHTTP_CancelRequestAsync(NHTTPContext* context, int id);
void NHTTP_DestroyResponse(NHTTPMutexInfo* mutexInfo, NHTTPResponse* response);
int NHTTPi_getHeaderValue(const NHTTPResponse* response, const char* name, int* start);
int NHTTPi_SocCheckKeepAlive(int socket);
int NHTTPi_SocOpen(NHTTPRequest* request);
int NHTTPi_SocClose(NHTTPMutexInfo* mutexInfo, NHTTPRequest* request, int socket);
int NHTTPi_SocConnect(NHTTPBgnEndInfo* info, NHTTPMutexInfo* mutexInfo, NHTTPRequest* request, int socket, u32 address,
                int port);
int NHTTPi_SocSSLConnect(NHTTPBgnEndInfo* info, NHTTPMutexInfo* mutexInfo, NHTTPRequest* request, int socket);
int NHTTPi_SocRecv_sub(NHTTPConnection* connection, int socket, char* dst, int size, int flags);
int NHTTPi_SocRecv(NHTTPMutexInfo* mutexInfo, NHTTPRequest* request, int socket, char* buffer, int size, int flags);
int NHTTPi_SocSend_sub(int socket, const char* data, u32 size, int flags);
int NHTTPi_SocSend(const NHTTPRequest* request, int socket, const char* data, int size, int flags);
void NHTTPi_SocCancel(NHTTPMutexInfo* mutexInfo, NHTTPRequest* request, int socket);
u32 NHTTPi_resolveHostname(NHTTPRequest* request, const char* host);
BOOL NHTTPi_destroyRequestObject(NHTTPMutexInfo* mutexInfo, NHTTPRequest* request);
void NHTTPi_cancelAllRequests(NHTTPContext* context);
void NHTTPi_memcpy(char* dst, const char* src, u32 size);
int NHTTPi_strlen(const char* text);
int NHTTPi_strcmp(const char* a, const char* b);
void NHTTPi_memclr(char* dst, u32 size);
int NHTTPi_strnicmp(const char* a, const char* b, int length);
int NHTTPi_getUrlEncodedSize(const char* text);
int NHTTPi_getUrlEncodedSize2(const char* data, int size);
int NHTTPi_encodeUrlChar(char* dst, char c);
int NHTTPi_strToHex(const char* text, int length);
int NHTTPi_strToInt(const char* text, int length);
int NHTTPi_intToStr(char* dst, u32 value);
int NHTTPi_compareToken(const char* a, const char* b);
int NHTTPi_strtonum(const char* text, u32 length);
int NHTTPi_memfind(const char* data, int length, const char* pattern, int patternLength);
int NHTTPi_Base64Encode(char* dst, const char* src);
void NHTTPi_InitThreadInfo(NHTTPThreadInfo* info);
void NHTTPi_IsCreateCommThreadMessageQueueOn(NHTTPThreadInfo* info);
BOOL NHTTPi_IsCreateCommThreadMessageQueue(NHTTPThreadInfo* info);
BOOL NHTTPi_CheckHeaderEnd(const char* last, int pos);
int NHTTPi_SaveBuf(NHTTPRequest* request, char* buffer, int socket, int* pos, const char* data, int size);
BOOL NHTTPi_GetPostContentlength(NHTTPMutexInfo* mutexInfo, NHTTPRequest* request, const char* name, int* size, int encoding);
int NHTTPi_SendPostData(NHTTPMutexInfo* mutexInfo, NHTTPRequest* request, char* buffer, const char* name, int socket, int* pos,
                int encoding);
BOOL NHTTPi_BufFull(NHTTPMutexInfo* mutexInfo, NHTTPResponse* response);
int NHTTPi_SendData(NHTTPThreadState* state, const char* data, int size);
int NHTTPi_SendProxyConnectMethod(NHTTPThreadState* state);
BOOL NHTTPi_RecvProxyConnectHeader(NHTTPThreadState* state);
int NHTTPi_SendHeaderList(NHTTPThreadState* state);
int NHTTPi_SendProcPostDataRaw(NHTTPThreadState* state);
int NHTTPi_SendProcPostDataBinary(NHTTPThreadState* state);
int NHTTPi_SendProcPostDataAscii(NHTTPThreadState* state);
void NHTTPi_ThreadReqEnd(NHTTPThreadState* state);
BOOL NHTTPi_ThreadExecReqQueue(NHTTPThreadState* state);
BOOL NHTTPi_ThreadHostAddrProc(NHTTPThreadState* state);
BOOL NHTTPi_ThreadConnectProc(NHTTPThreadState* state);
int NHTTPi_ThreadProxyProc(NHTTPThreadState* state);
int NHTTPi_ThreadSendProc(NHTTPThreadState* state);
BOOL NHTTPi_ThreadRecvHeaderProc(NHTTPThreadState* state);
BOOL NHTTPi_ThreadParseHeaderProc(NHTTPThreadState* state);
BOOL NHTTPi_ThreadRecvBodyProc(NHTTPThreadState* state);
void NHTTPi_CommThreadProcMain(void);
NHTTPConnection* fn_8069FCC8(const char* url, int method, char* buffer, u32 bufferSize,
                             NHTTPConnectionCallback callback, void* userParam);
int NHTTPStartConnection(NHTTPConnection* handle);
int NHTTPGetBodyBuffer(NHTTPConnection* handle, char** buffer, int* bufferSize);
void* NHTTPGetUserParam(NHTTPConnection* handle);
int NHTTPGetConnectionError(NHTTPConnection* handle);

// Connections
NHTTPConnection* NHTTPi_Response2Connection(NHTTPMutexInfo* mutexInfo, NHTTPResponse* response);
NHTTPConnection* NHTTPi_Request2Connection(NHTTPMutexInfo* mutexInfo, NHTTPRequest* request);
NHTTPConnection* NHTTPi_GetConnection(NHTTPMutexInfo* mutexInfo, NHTTPConnection* connection);
NHTTPResponse* NHTTPi_Connection2Response(NHTTPMutexInfo* mutexInfo, NHTTPConnection* connection);
void NHTTPi_NotifyCompletion(NHTTPConnection* connection);
NHTTPConnection* NHTTPi_ControlConnectionList(NHTTPMutexInfo* mutexInfo, void* handle, u32 mode);
int NHTTPi_CommitConnectionList(NHTTPMutexInfo* mutexInfo, NHTTPConnection* connection);
int NHTTPi_OmitConnectionList(NHTTPMutexInfo* mutexInfo, NHTTPConnection* connection);
NHTTPRequest* NHTTPi_Connection2Request(NHTTPMutexInfo* mutexInfo, NHTTPConnection* connection);
NHTTPRequest* NHTTPi_GetRequest(NHTTPMutexInfo* mutexInfo, NHTTPRequest* handle);
NHTTPResponse* NHTTPi_GetResponse(NHTTPMutexInfo* mutexInfo, NHTTPResponse* handle);
int NHTTPi_GetVirtualContentLength(NHTTPConnection* connection);
int NHTTPi_PostSendCallback(NHTTPMutexInfo* mutexInfo, NHTTPConnection* connection, const char* name, int offset);
void NHTTPi_BufferFullCallback(NHTTPMutexInfo* mutexInfo, NHTTPConnection* connection);
void NHTTPi_ReceivedCallback(NHTTPMutexInfo* mutexInfo, NHTTPConnection* connection);
void NHTTPi_SetVirtualContentLength(NHTTPConnection* connection, int length);
int NHTTPi_GetConnectionListLength(void);
void NHTTPi_CompleteCallback(NHTTPMutexInfo* mutexInfo, NHTTPConnection* connection);

// Context
NHTTPContext* NHTTPi_GetSystemInfoP(void);
NHTTPBgnEndInfo* NHTTPi_GetBgnEndInfoP(NHTTPContext* context);
NHTTPListInfo* NHTTPi_GetListInfoP(NHTTPContext* context);
NHTTPCurrentInfo* NHTTPi_GetReqInfoP(NHTTPContext* context);
NHTTPThreadInfo* NHTTPi_GetThreadInfoP(NHTTPContext* context);
NHTTPMutexInfo* NHTTPi_GetMutexInfoP(NHTTPContext* context);
void NHTTPi_InitConnectionList(void);

extern const char lbl_80767260[];

#endif
