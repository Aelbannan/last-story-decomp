#include "revoex/NHTTPPrivate.h"

// Requests, the received header and the sockets of the NHTTP library. The name of the file is descriptive;
// no border between the parts is proven.

// Socket library, no names are known.
int fn_806A37F4(int domain, int type, int protocol);
int SOClose(int socket);
int SOConnect(int socket, const NHTTPSocketAddress* address);
int SORecv(int socket, char* buffer, int size, int flags);
int SOSend(int socket, const char* data, int size, int flags);
int SOShutdown(int socket, int how);
int SOGetAddrInfo(const char* host, const char* service, const NHTTPAddressInfo* hints, NHTTPAddressInfo** result);
void SOFreeAddrInfo(NHTTPAddressInfo* info);
int SOSetSockOpt(int socket, int level, int option, const int* value, int size);
u16 SOHtoNs(u16 value);

int SSLNew(u32 verifyOption, const char* host);
int SSLConnect(int ssl, int socket);
int SSLDoHandshake(int ssl);
int SSLRead(int ssl, char* buffer, int size);
int SSLWrite(int ssl, const char* data, int size);
int SSLShutdown(int ssl);
int SSLSetClientCert(int ssl, const u8* certificate, int certificateSize, const u8* key, int keySize);
int SSLSetRootCA(int ssl, const u8* rootCa, int size);
int SSLSetBuiltinRootCA(int ssl, int id);
int SSLSetBuiltinClientCert(int ssl, int id);

#define HEADER_SIZE 0x400
#define BLOCK_SIZE 0x200

// Sets block and offset to a position of the received header.
#define SEEK_HEADER(response, pos)                             \
    if ((pos) < HEADER_SIZE) {                                 \
        offset = (pos);                                        \
        block = NULL;                                          \
    } else {                                                   \
        int count = ((pos) - HEADER_SIZE) >> 9;                \
                                                               \
        block = (response)->blocks;                            \
        for (; count != 0; count--) {                          \
            block = block->next;                               \
        }                                                      \
        offset = ((pos) - HEADER_SIZE) & (BLOCK_SIZE - 1);     \
    }

// Reads the next character of the received header.
static inline char ReadHeader(const NHTTPResponse* response, NHTTPHeaderBlock** block, int* offset) {
    if (*block == NULL) {
        if (*offset < HEADER_SIZE) {
            return response->header[(*offset)++];
        }
        *block = response->blocks;
        *offset = 0;
    } else if (*offset == BLOCK_SIZE) {
        *offset = 0;
        *block = (*block)->next;
    }
    return (*block)->data[(*offset)++];
}

#define TO_LOWER(c) (((c) >= 'A') & ((c) <= 'Z') ? (c) + ('a' - 'A') : (c))

// 0x8069ABDC: start of the next line, 0 at the end and -1 if the line has no end
int NHTTPi_findNextLineHdrRecvBuf(const NHTTPResponse* response, int pos, int end, int* colon, int* newlineLength) {
    NHTTPHeaderBlock* block;
    int offset;
    int next;
    BOOL hasReturn;
    char c;

    if (colon != NULL) {
        *colon = -1;
    }
    if (pos < end) {
        next = -1;
        hasReturn = FALSE;
        SEEK_HEADER(response, pos);
        for (; pos < end; pos++) {
            c = ReadHeader(response, &block, &offset);
            if (c == ':' && colon != NULL && *colon < 0) {
                *colon = pos;
            }
            if (hasReturn) {
                if (c == '\n') {
                    next = pos == end - 1 ? 0 : pos + 1;
                    if (newlineLength != NULL) {
                        *newlineLength = 2;
                    }
                }
                return next;
            }
            if (c == '\r') {
                hasReturn = TRUE;
                next = pos == end - 1 ? 0 : pos + 1;
                if (newlineLength != NULL) {
                    *newlineLength = 1;
                }
            }
            if (c == '\n') {
                next = pos == end - 1 ? 0 : pos + 1;
                if (newlineLength != NULL) {
                    *newlineLength = 1;
                }
                return next;
            }
        }
    }
    return -1;
}

// 0x8069ADD4: first character that is not a space
int NHTTPi_skipSpaceHdrRecvBuf(const NHTTPResponse* response, int pos, int end) {
    int offset;
    NHTTPHeaderBlock* block;
    char c;

    if (pos < end) {
        SEEK_HEADER(response, pos);
        for (; pos < end; pos++) {
            c = ReadHeader(response, &block, &offset);
            if (c != ' ') {
                return pos;
            }
        }
    }
    return -1;
}

// 0x8069AECC: 0 if the header has the text at the position, without case
int NHTTPi_compareTokenN_HdrRecvBuf(const NHTTPResponse* response, int pos, int end, const char* text, char delimiter) {
    NHTTPHeaderBlock* block;
    int offset;
    char c;

    if (pos < end) {
        SEEK_HEADER(response, pos);
        c = ReadHeader(response, &block, &offset);
        while (TO_LOWER(c) == TO_LOWER(*text)) {
            if (*text == 0 || *text == ' ' || *text == delimiter || pos == end - 1) {
                return 0;
            }
            c = ReadHeader(response, &block, &offset);
            pos++;
            text++;
        }
    }
    return -1;
}

// 0x8069B0BC: copies a part of the header
BOOL NHTTPi_loadFromHdrRecvBuf(NHTTPResponse* response, char* dst, int pos, int size) {
    if (pos + size <= response->headerLength) {
        if (size != 0) {
            int length;

            if (pos < HEADER_SIZE) {
                length = size;
                if (length > HEADER_SIZE - pos) {
                    length = HEADER_SIZE - pos;
                }
                NHTTPi_memcpy(dst, (char*)&response->header[pos], length);
                pos += length;
                size -= length;
                dst += length;
            }
            if (size != 0) {
                NHTTPHeaderBlock* block = response->blocks;
                int count;

                pos -= HEADER_SIZE;
                count = pos >> 9;
                pos &= BLOCK_SIZE - 1;
                for (; count != 0; count--) {
                    block = block->next;
                }
                while (size != 0) {
                    length = size;
                    if (length > BLOCK_SIZE - pos) {
                        length = BLOCK_SIZE - pos;
                    }
                    NHTTPi_memcpy(dst, &block->data[pos], length);
                    block = block->next;
                    pos += length;
                    pos &= BLOCK_SIZE - 1;
                    size -= length;
                    dst += length;
                }
            }
        }
        return TRUE;
    }
    return FALSE;
}

// 0x8069B200
BOOL NHTTPi_isRecvBufFull(NHTTPResponse* response, u32 length) {
    return response->bufferSize <= length;
}

// 0x8069B21C: receives into the rest of the buffer
int NHTTPi_RecvBuf(NHTTPMutexInfo* mutexInfo, NHTTPRequest* request, int socket, int offset, int flags) {
    NHTTPResponse* response = request->response;

    return NHTTPi_SocRecv(mutexInfo, request, socket, response->buffer + offset, response->bufferSize - offset, flags);
}

// 0x8069B23C: receives at most size bytes into the buffer
int NHTTPi_RecvBufN(NHTTPMutexInfo* mutexInfo, NHTTPRequest* request, int socket, u32 offset, int size, int flags) {
    NHTTPResponse* response = request->response;
    char* buffer;
    int rest;

    if (response->bufferSize <= offset) {
        return -1003;
    }
    rest = response->bufferSize - offset;
    buffer = response->buffer + offset;
    if (size > rest) {
        size = rest;
    }
    return NHTTPi_SocRecv(mutexInfo, request, socket, buffer, size, flags);
}

// 0x8069B278
void NHTTPi_InitRequestInfo(NHTTPCurrentInfo* info) {
    info->item = NULL;
}

// 0x8069B284
NHTTPRequest* NHTTP_CreateRequest(NHTTPBgnEndInfo* info, const char* url, int method, char* buffer, u32 bufferSize,
                          void* userParam, NHTTPBufferFullCallback bufferFullCallback,
                          NHTTPFreeBufferCallback freeBufferCallback) {
    char localUrl[0x100];
    int source;
    int escapeState;
    int schemeLength;
    int restLength;
    int escapes;
    int written;
    int i;
    BOOL isInPath;
    int size;
    char* path;
    int length;
    int hostEscapeState;
    char* text = localUrl;
    char* rest;
    NHTTPRequest* request = NULL;

    if (method >= 3 || method < 0) {
        NHTTPi_SetError(info, NHTTP_ERROR_REQUEST);
        goto fail;
    }
    request = (NHTTPRequest*)NHTTPi_alloc(sizeof(NHTTPRequest), 4);
    if (request == NULL) {
        NHTTPi_SetError(info, NHTTP_ERROR_ALLOC);
        goto fail;
    }
    NHTTPi_memclr((char*)request, sizeof(NHTTPRequest));
    request->response = (NHTTPResponse*)NHTTPi_alloc(sizeof(NHTTPResponse), 4);
    if (request->response == NULL) {
        NHTTPi_SetError(info, NHTTP_ERROR_ALLOC);
        goto fail;
    }
    NHTTPi_memclr((char*)request->response, sizeof(NHTTPResponse));
    request->response->buffer = buffer;
    request->response->bufferSize = bufferSize;
    request->response->bufferFullCallback = bufferFullCallback;
    request->response->freeBufferCallback = freeBufferCallback;

    length = NHTTPi_strlen(url);
    if (length <= 7) {
        NHTTPi_SetError(info, NHTTP_ERROR_ADDRESS);
        goto fail;
    }
    if (length + 1 > (int)sizeof(localUrl)) {
        text = (char*)NHTTPi_alloc(length + 1, 4);
        if (text == NULL) {
            NHTTPi_SetError(info, NHTTP_ERROR_ADDRESS);
            goto fail;
        }
    }
    NHTTPi_memclr(text, length);
    NHTTPi_memcpy(text, url, length);

    request->port = 80;
    schemeLength = 7;
    if (NHTTPi_strnicmp(text, "http://", 7) != 0) {
        if (NHTTPi_strnicmp(text, "https://", 8) != 0) {
            NHTTPi_SetError(info, NHTTP_ERROR_ADDRESS);
            goto fail;
        }
        request->isHttps = TRUE;
        request->port = 443;
        schemeLength = 8;
    }
    restLength = length - schemeLength;
    rest = text + schemeLength;
    if (restLength <= 0) {
        NHTTPi_SetError(info, NHTTP_ERROR_ADDRESS);
        goto fail;
    }

    // Count the escaped characters of the host name.
    source = 0;
    escapes = 0;
    hostEscapeState = 0;
    for (; source < restLength && rest[source] != '/'; source++) {
        if (hostEscapeState == 2) {
            hostEscapeState--;
        } else if (hostEscapeState == 1) {
            char c = NHTTPi_strToHex(&rest[source - 1], 2);

            hostEscapeState--;
            if (c < 0) {
                NHTTPi_SetError(info, NHTTP_ERROR_ADDRESS);
                goto fail;
            }
            if (c == '/') {
                escapes--;
                break;
            }
        } else if (rest[source] == '%') {
            hostEscapeState = 2;
            escapes++;
        }
    }
    if (hostEscapeState != 0) {
        NHTTPi_SetError(info, NHTTP_ERROR_ADDRESS);
        goto fail;
    }

    size = schemeLength + restLength - escapes * 2 + 1;
    request->url = (char*)NHTTPi_alloc(size, 4);
    if (request->url == NULL) {
        NHTTPi_SetError(info, NHTTP_ERROR_ALLOC);
        goto fail;
    }
    NHTTPi_memclr(request->url, size);
    NHTTPi_memcpy(request->url, text, schemeLength);
    source = 0;
    written = 0;
    escapeState = 0;
    isInPath = FALSE;
    for (; source < restLength; source++) {
        if (escapeState == 2) {
            escapeState--;
        } else if (escapeState == 1) {
            char c = NHTTPi_strToHex(&rest[source - 1], 2);

            escapeState--;
            request->url[schemeLength + written - 1] = c;
            if (c == '/') {
                isInPath = TRUE;
            }
        } else {
            if (rest[source] == '/') {
                isInPath = TRUE;
            }
            if (!isInPath & (rest[source] == '%')) {
                escapeState = 2;
            } else {
                request->url[schemeLength + written] = rest[source];
            }
            written++;
        }
    }
    request->url[schemeLength + written] = 0;

    // Find the end of the host name and of the port.
    path = request->url + schemeLength;
    for (i = 0; i < written; i++) {
        if (path[i] == '/' || path[i] == ':') {
            request->hostEnd = i + schemeLength;
            break;
        }
    }
    if (i == written) {
        request->hostEnd = i + schemeLength;
        request->portEnd = i + schemeLength;
    } else if (path[i] == '/') {
        request->portEnd = request->hostEnd;
    } else if (path[i] == ':') {
        for (; i < written; i++) {
            if (path[i] == '/') {
                request->portEnd = i + schemeLength;
                break;
            }
        }
        if (i == written) {
            request->portEnd = i + schemeLength;
        } else {
            int port = NHTTPi_strtonum(&request->url[request->hostEnd + 1], request->portEnd - (request->hostEnd + 1));

            if (port < 0) {
                port = request->port;
            } else if (port > 0xFFFF) {
                NHTTPi_SetError(info, NHTTP_ERROR_ADDRESS);
                goto fail;
            }
            request->port = (u16)port;
        }
    }

    size = request->hostEnd - (request->isHttps ? 8 : 7);
    request->host = (char*)NHTTPi_alloc(size + 1, 4);
    if (request->host == NULL) {
        NHTTPi_SetError(info, NHTTP_ERROR_ALLOC);
        goto fail;
    }
    NHTTPi_memclr(request->host, size + 1);
    NHTTPi_memcpy(request->host, request->url + (request->isHttps ? 8 : 7), size);
    NHTTPi_memcpy(request->boundary, lbl_80767260, 20);
    request->method = method;
    request->ssl = 0;
    request->clientCert = NULL;
    request->clientCertSize = 0;
    request->clientKey = NULL;
    request->clientKeySize = 0;
    request->rootCa = NULL;
    request->rootCaSize = 0;
    request->useBuiltinClientCert = 0;
    request->verifyOption = 0;
    request->mUnkD4 = 0;
    request->response->userParam = userParam;
    request->useProxy = FALSE;
    request->receiveBufferSize = 0;
    request->sendBufferSize = 0;
    if (text != NULL && text != localUrl) {
        NHTTPi_free(text);
    }
    return request;

fail:
    if (request != NULL) {
        if (request->url != NULL) {
            NHTTPi_free(request->url);
        }
        if (request->host != NULL) {
            NHTTPi_free(request->host);
        }
        if (request->response != NULL) {
            NHTTPi_free(request->response);
        }
        NHTTPi_free(request);
    }
    if (text != NULL && text != localUrl) {
        NHTTPi_free(text);
    }
    return NULL;
}

// Frees a ring, the first element last.
static inline void FreeFields(NHTTPField* first) {
    while (first != NULL) {
        if (first != first->prev) {
            NHTTPField* prev = first->prev->prev;

            NHTTPi_free(first->prev);
            first->prev = prev;
        } else {
            NHTTPi_free(first);
            first = NULL;
        }
    }
}

static inline void DeleteRequest(NHTTPMutexInfo* mutexInfo, NHTTPRequest* request) {
    NHTTPConnection* connection = NHTTPi_Request2Connection(mutexInfo, request);

    if (connection != NULL) {
        connection->request = NULL;
    }
    FreeFields(request->headers);
    FreeFields(request->postData);
    NHTTPi_free(request->url);
    NHTTPi_free(request->host);
    NHTTPi_free(request);
}

// 0x8069B8AC: deletes a request that was not sent
void NHTTP_DestroyRequest(NHTTPContext* context, NHTTPRequest* request) {
    NHTTPMutexInfo* mutexInfo = NHTTPi_GetMutexInfoP(context);
    NHTTPConnection* connection = NHTTPi_Request2Connection(mutexInfo, request);

    if (connection != NULL) {
        connection->response = NULL;
    }
    NHTTPi_free(request->response);
    DeleteRequest(mutexInfo, request);
}

// 0x8069B9B0
BOOL NHTTPi_destroyRequestObject(NHTTPMutexInfo* mutexInfo, NHTTPRequest* request) {
    DeleteRequest(mutexInfo, request);
    return TRUE;
}

// 0x8069BA88: adds a request to the queue
int NHTTP_SendRequestAsync(NHTTPContext* context, NHTTPRequest* request) {
    NHTTPBgnEndInfo* info = NHTTPi_GetBgnEndInfoP(context);
    NHTTPThreadInfo* threadInfo = NHTTPi_GetThreadInfoP(context);
    NHTTPMutexInfo* mutexInfo = NHTTPi_GetMutexInfoP(context);
    int id;

    if (request->isStarted) {
        NHTTPi_SetError(info, NHTTP_ERROR_REQUEST);
        return -1;
    }
    NHTTPi_lockReqList(mutexInfo);
    id = NHTTPi_setReqQueue(NHTTPi_GetListInfoP(context), request);
    if (id >= 0) {
        request->isStarted = TRUE;
        NHTTPi_kickCommThread(threadInfo);
    } else {
        NHTTPi_SetError(info, NHTTP_ERROR_ALLOC);
    }
    NHTTPi_unlockReqList(mutexInfo);
    return id;
}

// 0x8069BB48: cancels the request with the id
BOOL NHTTP_CancelRequestAsync(NHTTPContext* context, int id) {
    BOOL result = FALSE;
    NHTTPCurrentInfo* currentInfo = NHTTPi_GetReqInfoP(context);
    NHTTPMutexInfo* mutexInfo = NHTTPi_GetMutexInfoP(context);
    NHTTPQueueItem* item = currentInfo->item;

    NHTTPi_lockReqList(mutexInfo);
    if (item != NULL && item->id == id && !item->request->isCanceled) {
        item->request->isCanceled = TRUE;
        NHTTPi_SocCancel(mutexInfo, item->request, item->socket);
        result = TRUE;
    }
    if (!result) {
        result = NHTTPi_freeReqQueue(NHTTPi_GetListInfoP(context), mutexInfo, id);
    }
    NHTTPi_unlockReqList(mutexInfo);
    return result;
}

// 0x8069BC0C: cancels all requests
void NHTTPi_cancelAllRequests(NHTTPContext* context) {
    NHTTPCurrentInfo* currentInfo = NHTTPi_GetReqInfoP(context);
    NHTTPListInfo* listInfo = NHTTPi_GetListInfoP(context);
    NHTTPMutexInfo* mutexInfo = NHTTPi_GetMutexInfoP(context);
    NHTTPQueueItem* item = currentInfo->item;

    NHTTPi_lockReqList(mutexInfo);
    if (item != NULL && !item->request->isCanceled) {
        item->request->isCanceled = TRUE;
        NHTTPi_SocCancel(mutexInfo, item->request, item->socket);
    }
    NHTTPi_allFreeReqQueue(listInfo, mutexInfo);
    NHTTPi_unlockReqList(mutexInfo);
}

// 0x8069BCB4
void NHTTP_DestroyResponse(NHTTPMutexInfo* mutexInfo, NHTTPResponse* response) {
    NHTTPConnection* connection;

    while (response->blocks != NULL) {
        NHTTPHeaderBlock* next = response->blocks->next;

        NHTTPi_free(response->blocks);
        response->blocks = next;
    }
    if (response->mUnk20 != NULL) {
        NHTTPi_free(response->mUnk20);
    }
    if (response->mUnk24 != NULL) {
        NHTTPi_free(response->mUnk24);
    }
    if (response->freeBufferCallback != NULL) {
        response->freeBufferCallback(response->buffer, NHTTPi_free, response->userParam);
        response->buffer = NULL;
        response->bufferSize = 0;
    }
    connection = NHTTPi_Response2Connection(mutexInfo, response);
    if (connection != NULL) {
        connection->response = NULL;
    }
    NHTTPi_free(response);
}

// 0x8069BD80: finds the value of a header field, returns its length or -1
int NHTTPi_getHeaderValue(const NHTTPResponse* response, const char* name, int* start) {
    int colon;
    int newlineLength = 0;
    int pos = NHTTPi_findNextLineHdrRecvBuf(response, 12, response->headerLength, &colon, &newlineLength);

    while (pos > 0) {
        int next = NHTTPi_findNextLineHdrRecvBuf(response, pos, response->headerLength, &colon, &newlineLength);

        if (colon > 0 && NHTTPi_compareTokenN_HdrRecvBuf(response, pos, colon, name, 0) == 0) {
            if (colon + 1 < response->headerLength) {
                int end = NHTTPi_findNextLineHdrRecvBuf(response, colon + 1, response->headerLength, NULL, &newlineLength);
                int first;

                if (end <= 0) {
                    end = response->headerLength;
                } else if (end < newlineLength) {
                    return -1;
                } else {
                    end -= newlineLength;
                }
                first = NHTTPi_skipSpaceHdrRecvBuf(response, colon + 1, end);
                if (first < 0) {
                    first = end;
                }
                *start = first;
                return end - first;
            }
            return 0;
        }
        pos = next;
    }
    return -1;
}

// 0x8069BEB4: 0 if the socket is still connected
int NHTTPi_SocCheckKeepAlive(int socket) {
    int result = 0;
    char c;

    if (socket == -1) {
        result = -1;
    } else if (SORecv(socket, &c, 1, 4) != -6) {
        result = -1;
    }
    return result;
}

// 0x8069BF0C: makes a socket
int NHTTPi_SocOpen(NHTTPRequest* request) {
    int socket = fn_806A37F4(2, 1, 0);
    int receiveSize = 0;
    int sendSize = 0;

    if (request != NULL) {
        receiveSize = request->receiveBufferSize;
    }
    if (socket >= 0 && receiveSize != 0) {
        SOSetSockOpt(socket, 0xFFFF, 0x1002, &receiveSize, sizeof(receiveSize));
    }
    if (request != NULL) {
        sendSize = request->sendBufferSize;
    }
    if (socket >= 0 && sendSize != 0) {
        SOSetSockOpt(socket, 0xFFFF, 0x1001, &sendSize, sizeof(sendSize));
    }
    return socket;
}

// 0x8069BFE0
int NHTTPi_SocClose(NHTTPMutexInfo* mutexInfo, NHTTPRequest* request, int socket) {
    NHTTPi_lockReqList(mutexInfo);
    if (request->ssl > 0) {
        SSLShutdown(request->ssl);
        request->ssl = -1;
    }
    NHTTPi_unlockReqList(mutexInfo);
    return SOClose(socket);
}

// 0x8069C04C
int NHTTPi_SocConnect(NHTTPBgnEndInfo* info, NHTTPMutexInfo* mutexInfo, NHTTPRequest* request, int socket, u32 address,
                int port) {
    NHTTPSocketAddress socketAddress;

    socketAddress.length = sizeof(socketAddress);
    socketAddress.family = 2;
    socketAddress.port = SOHtoNs(port);
    socketAddress.address = address;
    if (SOConnect(socket, &socketAddress) < 0) {
        int result = -1001;

        if (request->isCanceled) {
            result = -1002;
        }
        return result;
    }
    if (request->isHttps && !request->useProxy) {
        return NHTTPi_SocSSLConnect(info, mutexInfo, request, socket);
    }
    return 0;
}

// 0x8069C10C: starts the SSL connection
int NHTTPi_SocSSLConnect(NHTTPBgnEndInfo* info, NHTTPMutexInfo* mutexInfo, NHTTPRequest* request, int socket) {
    BOOL isDone = FALSE;

    request->ssl = SSLNew(request->verifyOption, request->host);
    if (info->sslCallback != NULL && request->mUnkD4 != 0) {
        info->sslCallback(request->ssl, request->mUnkD4);
    }
    if (request->useBuiltinClientCert == 1) {
        if (SSLSetBuiltinClientCert(request->ssl, request->builtinClientCert) != 0) {
            return -1005;
        }
    } else if (request->clientCert != NULL && request->clientKey != NULL) {
        if (SSLSetClientCert(request->ssl, request->clientCert, request->clientCertSize, request->clientKey,
                        request->clientKeySize) != 0) {
            return -1005;
        }
    }
    if (request->rootCa != NULL) {
        if (SSLSetRootCA(request->ssl, request->rootCa, request->rootCaSize) != 0) {
            return -1004;
        }
    } else {
        if (SSLSetBuiltinRootCA(request->ssl, request->builtinRootCa) != 0) {
            return -1004;
        }
    }
    if (SSLConnect(request->ssl, socket) < -1) {
        return -1001;
    }
    while (!isDone) {
        NHTTPConnection* connection = NHTTPi_Request2Connection(mutexInfo, request);
        int result = SSLDoHandshake(request->ssl);

        NHTTPi_SetSSLError(info, result);
        if (connection != NULL) {
            connection->sslError = result;
        }
        switch (result) {
            case 0:
                isDone = TRUE;
                break;
            case -2:
            case -3:
            case -7:
                break;
            default:
                return -1001;
        }
    }
    return 0;
}

// 0x8069C2BC: receives through the buffer of the connection
int NHTTPi_SocRecv_sub(NHTTPConnection* connection, int socket, char* dst, int size, int flags) {
    char* buffer = connection->receiveBuffer;
    int result = 0;

    if (size > 0) {
        if (connection->receivedSize == 0) {
            int received = SORecv(socket, buffer, sizeof(connection->receiveBuffer), flags);

            if (received > 0) {
                connection->receivedSize = received;
                connection->receivedPos = 0;
            } else {
                return received;
            }
        }
        if (connection->receivedSize != 0) {
            size = size > connection->receivedSize ? connection->receivedSize : size;
            NHTTPi_memcpy(dst, buffer + connection->receivedPos, size);
            connection->receivedSize -= size;
            if (connection->receivedSize == 0) {
                NHTTPi_memclr(buffer, sizeof(connection->receiveBuffer));
                connection->receivedPos = 0;
            } else {
                connection->receivedPos += size;
            }
            result = size;
        }
    }
    return result;
}

// 0x8069C3C8: receives
int NHTTPi_SocRecv(NHTTPMutexInfo* mutexInfo, NHTTPRequest* request, int socket, char* buffer, int size, int flags) {
    int result;

    if (request->ssl > 0) {
        result = SSLRead(request->ssl, buffer, size);
    } else {
        NHTTPConnection* connection = NHTTPi_Request2Connection(mutexInfo, request);

        if (connection != NULL) {
            result = NHTTPi_SocRecv_sub(connection, socket, buffer, size, flags);
        } else {
            return -1001;
        }
    }
    if (result < 0) {
        if (request->isCanceled) {
            return -1002;
        }
        if (request->ssl > 0) {
            if (result == -7 || result == -6) {
                return 0;
            }
        } else if (result == -56) {
            return 0;
        }
        return -1001;
    }
    return result;
}

// 0x8069C4A4: sends, the data of each call is aligned to 32 bytes
int NHTTPi_SocSend_sub(int socket, const char* data, u32 size, int flags) {
    char block[32] ALIGN(32);
    u32 length = (u32)data % 32 != 0 ? 32 - (u32)data % 32 : 0;
    int sent = 0;
    int result;

    NHTTPi_memclr(block, sizeof(block));
    if (length != 0) {
        if (length > size) {
            length = size;
        }
        NHTTPi_memcpy(block, data, length);
        result = SOSend(socket, block, length, flags);
        if (result > 0) {
            sent = result;
            if (result < length) {
                return result;
            }
            data += result;
            size -= result;
        } else {
            return result;
        }
    }
    if ((int)size > 0) {
        length = size & ~31;
        if (length != 0) {
            result = SOSend(socket, data, length, flags);
            if (result > 0) {
                sent += result;
                if (result < length) {
                    return sent;
                }
                data += result;
                size -= result;
            } else if (sent > 0) {
                return sent;
            } else {
                return result;
            }
        }
    }
    if ((int)size > 0) {
        length = size & 31;
        if (length != 0) {
            NHTTPi_memclr(block, sizeof(block));
            NHTTPi_memcpy(block, data, length);
            result = SOSend(socket, block, length, flags);
            if (result > 0) {
                sent += result;
            } else if (sent > 0) {
                return sent;
            } else {
                return result;
            }
        }
    }
    return sent;
}

// 0x8069C63C: sends
int NHTTPi_SocSend(const NHTTPRequest* request, int socket, const char* data, int size, int flags) {
    int result;

    if (request->ssl > 0) {
        result = SSLWrite(request->ssl, data, size);
    } else {
        result = NHTTPi_SocSend_sub(socket, data, size, flags);
    }
    if (result < 0) {
        if (request->isCanceled) {
            return -1002;
        }
        if (request->ssl > 0) {
            if (result == -7 || result == -6) {
                return 0;
            }
        } else if (result == -56) {
            return 0;
        }
        return -1001;
    }
    return result;
}

// 0x8069C6E8: ends the traffic of a socket
void NHTTPi_SocCancel(NHTTPMutexInfo* mutexInfo, NHTTPRequest* request, int socket) {
    NHTTPi_lockReqList(mutexInfo);
    if (socket >= 0) {
        SOShutdown(socket, 2);
    }
    NHTTPi_unlockReqList(mutexInfo);
}

// 0x8069C73C: address of a host, 0 if it is not found
u32 NHTTPi_resolveHostname(NHTTPRequest* request, const char* host) {
    u32 address = 0;
    NHTTPAddressInfo* info;

    if (SOGetAddrInfo(host, NULL, NULL, &info) == 0) {
        NHTTPi_memcpy((char*)&address, (char*)&info->address->address, sizeof(address));
        SOFreeAddrInfo(info);
    } else {
        address = 0;
    }
    return address;
}
