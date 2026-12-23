#include "revoex/NHTTPPrivate.h"

// The work of the thread for one request: takes it from the queue, sends it and receives the answer. The name of the
// file is descriptive; it ends at 0x8069FAC4 because fn_8069E600 is not inlined there.

static const char sContentDisposition[] = "Content-Disposition: form-data; name=\"";
static const char sContentTypeBinary[] =
    "Content-Type: application/octet-stream\r\nContent-Transfer-Encoding: binary\r\n";
static const char sContentTypeUrlEncoded[] = "Content-Type: application/x-www-form-urlencoded\r\n";
static const char sContentTypeMultipart[] = "Content-Type: multipart/form-data; boundary=";

// Sends a text of a known length, returns if it fails.
#define SEND(state, text, length)                          \
    {                                                      \
        int sendResult = fn_8069D64C(state, text, length); \
                                                           \
        if (sendResult != SEND_OK) {                       \
            return sendResult;                             \
        }                                                  \
    }

static inline int SendProxyAuthorization(NHTTPThreadState* state) {
    NHTTPRequest* request = fn_806A1248(fn_806A11D4())->item->request;

    if (request->proxyAuthorizationLength == 0) {
        return SEND_OK;
    }
    SEND(state, "Proxy-Authorization: Basic ", 27);
    SEND(state, request->proxyAuthorization, request->proxyAuthorizationLength);
    SEND(state, "\r\n", 2);
    return SEND_OK;
}

static inline int SendAuthorization(NHTTPThreadState* state) {
    NHTTPRequest* request = fn_806A1248(fn_806A11D4())->item->request;

    if (request->authorizationLength == 0) {
        return SEND_OK;
    }
    SEND(state, "Authorization: Basic ", 21);
    SEND(state, request->authorization, request->authorizationLength);
    SEND(state, "\r\n", 2);
    return SEND_OK;
}

// 0x8069D6F8: asks the proxy for a connection to the server
int fn_8069D6F8(NHTTPThreadState* state) {
    char port[12];
    NHTTPContext* context = fn_806A11D4();
    NHTTPRequest* request = fn_806A1248(context)->item->request;
    NHTTPThreadInfo* threadInfo = fn_806A1250(context);
    NHTTPBgnEndInfo* info = fn_806A123C(context);
    char* buffer = threadInfo->sendBuffer;
    int portLength = fn_8069CBDC(port, request->port);
    int result;

    SEND(state, "CONNECT ", 8);
    SEND(state, request->url + 8, request->hostEnd - 8);
    SEND(state, ":", 1);
    SEND(state, port, portLength);
    SEND(state, " HTTP/1.1\r\n", 11);
    SEND(state, "Host: ", 6);
    SEND(state, request->url + 8, request->hostEnd - 8);
    SEND(state, ":", 1);
    SEND(state, port, portLength);
    SEND(state, "\r\n", 2);
    SEND(state, "Content-Length: 0\r\nPragma: no-cache\r\n", 37);
    result = SendProxyAuthorization(state);
    if (result != SEND_OK) {
        return result;
    }
    fn_8069D64C(state, "\r\n", 2);
    if (state->sendPos > 0) {
        result = fn_8069C63C(request, info->socket, buffer, state->sendPos, 0);
        if (result < 0) {
            return SEND_ERROR;
        }
        if (result == 0) {
            return SEND_RECONNECT;
        }
    }
    state->sendPos = 0;
    fn_8069C7BC(buffer, NHTTP_SEND_BUFFER_SIZE);
    return SEND_OK;
}

// 0x8069D9A0: TRUE if the proxy made the connection
BOOL fn_8069D9A0(NHTTPThreadState* state) {
    char header[0x200];
    NHTTPContext* context = fn_806A11D4();
    NHTTPCurrentInfo* currentInfo = fn_806A1248(context);
    NHTTPThreadInfo* threadInfo = fn_806A1250(context);
    NHTTPBgnEndInfo* info = fn_806A123C(context);
    NHTTPMutexInfo* mutexInfo = fn_806A1258(context);
    char* buffer = threadInfo->sendBuffer;
    NHTTPRequest* request = currentInfo->item->request;
    NHTTPResponse* response = request->response;
    BOOL isConnected = FALSE;
    int length = 0;

    while (TRUE) {
        int received = fn_8069C3C8(mutexInfo, request, info->socket, header + length, sizeof(header) - length, 0);
        int i;
        BOOL isEnd;

        length += received;
        response->status = fn_8069CB3C(&header[9], 3);
        if (fn_8069C7C8(header, "HTTP/", 5) == 0 && header[8] == ' ' && response->status == 200) {
            isConnected = TRUE;
        }
        i = 0;
        isEnd = FALSE;
        for (; i < length; i++) {
            if (i > 1 && header[i - 1] == '\r' && header[i] == '\r') {
                isEnd = TRUE;
            } else if (i > 1 && header[i - 1] == '\n' && header[i] == '\n') {
                isEnd = TRUE;
            } else if (i > 3 && header[i - 3] == '\r' && header[i - 2] == '\n' && header[i - 1] == '\r' &&
                       header[i] == '\n') {
                isEnd = TRUE;
            }
        }
        if (isEnd) {
            return isConnected ? TRUE : FALSE;
        }
        if (received < 0) {
            return FALSE;
        }
        if (length >= (int)sizeof(header)) {
            received = fn_8069C3C8(mutexInfo, request, info->socket, buffer, 1, 0);
            if (received < 0) {
                return FALSE;
            }
            if (received != 0) {
                return FALSE;
            }
        }
    }
}

// 0x8069DB98: sends and deletes the fields that were added to the header
int fn_8069DB98(NHTTPThreadState* state) {
    NHTTPRequest* request = fn_806A1248(fn_806A11D4())->item->request;
    NHTTPField* field = fn_8069A574(&request->headers);

    while (field != NULL) {
        SEND(state, field->name, fn_8069C7B4(field->name));
        SEND(state, ": ", 2);
        SEND(state, field->value, fn_8069C7B4(field->value));
        SEND(state, "\r\n", 2);
        fn_8069A15C(field);
        field = fn_8069A574(&request->headers);
    }
    return SEND_OK;
}

// 0x8069DC90: sends the raw data of a POST
int fn_8069DC90(NHTTPThreadState* state) {
    char text[12];
    int size;
    NHTTPContext* context = fn_806A11D4();
    NHTTPMutexInfo* mutexInfo = fn_806A1258(context);
    NHTTPRequest* request = fn_806A1248(context)->item->request;
    NHTTPThreadInfo* threadInfo = fn_806A1250(context);
    NHTTPBgnEndInfo* info = fn_806A123C(context);
    char* buffer = threadInfo->sendBuffer;
    int length;

    size = 0;
    if (request->rawData == NULL) {
        if (!fn_8069D2EC(mutexInfo, request, NULL, &size, ENCODING_NONE)) {
            return SEND_CALLBACK_ERROR;
        }
    } else {
        size = request->rawDataSize;
    }
    length = fn_8069CBDC(text, size);
    SEND(state, "Content-Length: ", 16);
    SEND(state, text, length);
    SEND(state, "\r\n", 2);
    SEND(state, "\r\n", 2);
    if (request->rawData == NULL) {
        int result = fn_8069D3F0(mutexInfo, request, buffer, NULL, info->socket, &state->sendPos,
                                 ENCODING_NONE);

        if (result != SEND_OK) {
            return result;
        }
    } else {
        SEND(state, request->rawData, request->rawDataSize);
    }
    return SEND_OK;
}

// 0x8069DE18: sends the values of a POST as multipart/form-data
int fn_8069DE18(NHTTPThreadState* state) {
    char text[12];
    int size;
    NHTTPContext* context = fn_806A11D4();
    NHTTPMutexInfo* mutexInfo = fn_806A1258(context);
    NHTTPRequest* request = fn_806A1248(context)->item->request;
    NHTTPThreadInfo* threadInfo = fn_806A1250(context);
    NHTTPBgnEndInfo* info = fn_806A123C(context);
    char* buffer = threadInfo->sendBuffer;
    NHTTPField* field;
    int length;

    size = 0;
    field = request->postData;
    while (field != NULL) {
        size += 22;
        size += fn_8069C7B4(field->name) + 41;
        if (field->isBinary) {
            size += 75;
        }
        size += 2;
        if (field->value == NULL) {
            if (!fn_8069D2EC(mutexInfo, request, field->name, &size, ENCODING_BINARY)) {
                return SEND_CALLBACK_ERROR;
            }
        } else {
            size += field->length;
        }
        size += 2;
        if (field == request->postData->prev) {
            break;
        }
        field = field->next;
    }
    size += 24;

    length = fn_8069CBDC(text, size);
    SEND(state, sContentTypeMultipart, 44);
    SEND(state, request->boundary + 2, 18);
    SEND(state, "\r\n", 2);
    SEND(state, "Content-Length: ", 16);
    SEND(state, text, length);
    SEND(state, "\r\n", 2);
    SEND(state, "\r\n", 2);
    field = request->postData;
    while (field != NULL) {
        SEND(state, request->boundary, 20);
        SEND(state, "\r\n", 2);
        SEND(state, sContentDisposition, 38);
        SEND(state, field->name, fn_8069C7B4(field->name));
        SEND(state, "\"\r\n", 3);
        if (field->isBinary) {
            SEND(state, sContentTypeBinary, 75);
        }
        SEND(state, "\r\n", 2);
        if (field->value == NULL) {
            int result = fn_8069D3F0(mutexInfo, request, buffer, field->name, info->socket,
                                     &state->sendPos, ENCODING_BINARY);

            if (result != SEND_OK) {
                return result;
            }
        } else {
            SEND(state, field->value, field->length);
        }
        SEND(state, "\r\n", 2);
        if (field == request->postData->prev) {
            break;
        }
        field = field->next;
    }
    SEND(state, request->boundary, 20);
    SEND(state, "--\r\n", 4);
    return SEND_OK;
}

// 0x8069E1BC: sends the values of a POST in the form of a URL
int fn_8069E1BC(NHTTPThreadState* state) {
    char text[12];
    int size;
    NHTTPContext* context = fn_806A11D4();
    NHTTPMutexInfo* mutexInfo = fn_806A1258(context);
    NHTTPRequest* request = fn_806A1248(context)->item->request;
    NHTTPThreadInfo* threadInfo = fn_806A1250(context);
    NHTTPBgnEndInfo* info = fn_806A123C(context);
    char* buffer = threadInfo->sendBuffer;
    NHTTPField* field;
    int length;

    size = 0;
    field = request->postData;
    while (field != NULL) {
        size += fn_8069C894(field->name);
        size++;
        if (field->value == NULL) {
            if (!fn_8069D2EC(mutexInfo, request, field->name, &size, ENCODING_URL)) {
                return SEND_CALLBACK_ERROR;
            }
        } else {
            size += fn_8069C894(field->value);
        }
        if (field == request->postData->prev) {
            break;
        }
        size++;
        field = field->next;
    }

    length = fn_8069CBDC(text, size);
    SEND(state, sContentTypeUrlEncoded, 49);
    SEND(state, "Content-Length: ", 16);
    SEND(state, text, length);
    SEND(state, "\r\n", 2);
    SEND(state, "\r\n", 2);
    field = request->postData;
    while (field != NULL) {
        int i;

        for (i = 0; field->name[i] != 0; i++) {
            length = fn_8069C978(text, field->name[i]);
            SEND(state, text, length);
        }
        SEND(state, "=", 1);
        if (field->value == NULL) {
            int result = fn_8069D3F0(mutexInfo, request, buffer, field->name, info->socket,
                                     &state->sendPos, ENCODING_URL);

            if (result != SEND_OK) {
                return result;
            }
        } else {
            for (i = 0; field->value[i] != 0; i++) {
                length = fn_8069C978(text, field->value[i]);
                SEND(state, text, length);
            }
        }
        if (field == request->postData->prev) {
            break;
        }
        SEND(state, "&", 1);
        field = field->next;
    }
    return SEND_OK;
}

// 0x8069E480: ends a request
void fn_8069E480(NHTTPThreadState* state) {
    NHTTPContext* context = fn_806A11D4();
    NHTTPBgnEndInfo* info = fn_806A123C(context);
    NHTTPCurrentInfo* currentInfo = fn_806A1248(context);
    NHTTPMutexInfo* mutexInfo = fn_806A1258(context);
    NHTTPRequest* request = currentInfo->item->request;
    NHTTPResponse* response = request->response;
    NHTTPConnection* connection = fn_806A0DA4(mutexInfo, request);

    if (request->isCanceled) {
        state->error = NHTTP_ERROR_CANCELED;
        state->isConnected = FALSE;
    }
    if (!state->isConnected && info->socket >= 0) {
        if (fn_8069BFE0(mutexInfo, request, info->socket) < 0) {
            state->error = NHTTP_ERROR_SOCKET;
        }
        info->socket = -1;
    }
    if (state->error == NHTTP_ERROR_NONE) {
        response->isSuccess = TRUE;
    } else {
        response->isSuccess = FALSE;
        fn_8069A1A0(info, state->error);
        if (response->buffer == state->dummyBuffer) {
            response->buffer = NULL;
            response->bufferSize = 0;
        }
    }
    if (connection != NULL) {
        connection->error = state->error;
    }
    fn_8069AA08(mutexInfo);
    fn_8069A15C(currentInfo->item);
    currentInfo->item = NULL;
    fn_8069AA0C(mutexInfo);
    fn_8069B9B0(mutexInfo, request);
    if (connection != NULL && response->isSuccess) {
        connection->step = NHTTP_STEP_DONE;
    }
    fn_806A117C(mutexInfo, connection);
    if (connection != NULL) {
        fn_806A0B48(connection);
    }
}

// 0x8069E600: takes the next request, waits if there is none
BOOL fn_8069E600(NHTTPThreadState* state) {
    NHTTPContext* context = fn_806A11D4();
    NHTTPMutexInfo* mutexInfo = fn_806A1258(context);
    NHTTPQueueItem* item;

    fn_8069AA08(mutexInfo);
    item = fn_8069A9B4(fn_806A1240(context));
    if (item != NULL) {
        NHTTPCurrentInfo* currentInfo = fn_806A1248(context);

        state->id = item->id;
        currentInfo->item = item;
    } else {
        state->id = -1;
    }
    fn_8069AA0C(mutexInfo);
    if (state->id < 0) {
        fn_8069AAEC(fn_806A1250(context));
        return FALSE;
    }
    return TRUE;
}

// 0x8069E6B8: finds the address of the server or of the proxy
BOOL fn_8069E6B8(NHTTPThreadState* state) {
    NHTTPRequest* request = fn_806A1248(fn_806A11D4())->item->request;
    const char* host = request->host;

    if (request->useProxy) {
        host = request->proxyHost;
    }
    if (fn_8069C7B4(host) == 0 || fn_8069C7B8(host, state->host) != 0) {
        state->address = fn_8069C73C(request, host);
        if (state->address == 0) {
            if (request->useProxy) {
                state->error = NHTTP_ERROR_PROXY_ADDRESS;
                return FALSE;
            }
            state->error = NHTTP_ERROR_ADDRESS;
            return FALSE;
        }
    } else {
        state->address = state->lastAddress;
    }
    fn_8069C7BC(state->host, sizeof(state->host));
    fn_8069C7B0(state->host, host, fn_8069C7B4(host));
    state->port = request->port;
    if (request->useProxy) {
        state->port = request->proxyPort;
    }
    if (state->address != state->lastAddress || state->port != state->lastPort || request->isHttps == TRUE) {
        state->isConnected = FALSE;
    }
    state->lastAddress = state->address;
    state->lastPort = state->port;
    return TRUE;
}

// 0x8069E80C: makes the connection if the last one can not be used
BOOL fn_8069E80C(NHTTPThreadState* state) {
    NHTTPContext* context = fn_806A11D4();
    NHTTPBgnEndInfo* info = fn_806A123C(context);
    NHTTPCurrentInfo* currentInfo = fn_806A1248(context);
    NHTTPRequest* request = currentInfo->item->request;
    NHTTPMutexInfo* mutexInfo = fn_806A1258(context);
    BOOL isClosed = FALSE;

    if (state->isConnected == TRUE && fn_8069BEB4(info->socket) == -1) {
        isClosed = TRUE;
        state->isConnected = FALSE;
    }
    if (!state->isConnected) {
        if (info->socket >= 0 && fn_8069BFE0(mutexInfo, request, info->socket) < 0 && !isClosed) {
            info->socket = -1;
            state->error = NHTTP_ERROR_SOCKET;
            return FALSE;
        }
        info->socket = fn_8069BF0C(request);
        if (info->socket < 0) {
            state->error = NHTTP_ERROR_NO_SOCKET;
            return FALSE;
        }
        fn_8069AA08(mutexInfo);
        currentInfo->item->socket = info->socket;
        fn_8069AA0C(mutexInfo);
        if (request->isCanceled) {
            return FALSE;
        }
        if (fn_8069C04C(info, mutexInfo, request, info->socket, state->address, state->port) < 0) {
            if (request->useProxy) {
                state->error = NHTTP_ERROR_PROXY_CONNECT;
                return FALSE;
            }
            if (fn_8069A1B0(info) != 0) {
                state->error = NHTTP_ERROR_SSL;
                return FALSE;
            }
            state->error = NHTTP_ERROR_CONNECT;
            return FALSE;
        }
    } else {
        fn_8069AA08(mutexInfo);
        currentInfo->item->socket = info->socket;
        fn_8069AA0C(mutexInfo);
    }
    return TRUE;
}

// 0x8069E9C8: SSL through a proxy
int fn_8069E9C8(NHTTPThreadState* state) {
    NHTTPContext* context = fn_806A11D4();
    NHTTPBgnEndInfo* info = fn_806A123C(context);
    NHTTPCurrentInfo* currentInfo = fn_806A1248(context);
    NHTTPMutexInfo* mutexInfo = fn_806A1258(context);
    NHTTPRequest* request = currentInfo->item->request;
    int result;

    state->error = NHTTP_ERROR_SOCKET;
    state->sendPos = 0;
    if (request->isHttps && request->useProxy) {
        result = fn_8069D6F8(state);
        if (result != SEND_OK) {
            return result;
        }
        if (!fn_8069D9A0(state)) {
            return SEND_ERROR;
        }
        result = fn_8069C10C(info, mutexInfo, request, info->socket);
        if (result != 0) {
            if (result == -1004) {
                if (fn_8069A1B0(info) != 0) {
                    state->error = NHTTP_ERROR_ROOT_CA;
                }
                return SEND_ERROR;
            }
            if (result == -1005) {
                if (fn_8069A1B0(info) != 0) {
                    state->error = NHTTP_ERROR_CLIENT_CERT;
                }
                return SEND_ERROR;
            }
            if (fn_8069A1B0(info) != 0) {
                state->error = NHTTP_ERROR_SSL;
            }
            return SEND_ERROR;
        }
    }
    return SEND_OK;
}

// TRUE if the values of the POST are sent as multipart/form-data
static inline BOOL IsMultipart(NHTTPRequest* request) {
    BOOL result;

    if (request->postEncoding == 0) {
        NHTTPField* field;
        NHTTPField* first = request->postData;

        result = FALSE;
        for (field = first; field != NULL; field = field->next) {
            if (field->isBinary) {
                result = TRUE;
                break;
            }
            if (field == first->prev) {
                break;
            }
        }
    } else {
        result = request->postEncoding == 2;
    }
    return result;
}

// Sends the rest of the send buffer.
static inline int FlushSendBuffer(NHTTPThreadState* state, NHTTPBgnEndInfo* info, NHTTPRequest* request, char* buffer) {
    int result = SEND_OK;

    if (state->sendPos > 0) {
        int sent = fn_8069C63C(request, info->socket, buffer, state->sendPos, 0);

        state->sendPos = 0;
        fn_8069C7BC(buffer, NHTTP_SEND_BUFFER_SIZE);
        if (sent < 0) {
            result = SEND_ERROR;
        }
        if (sent == 0) {
            result = SEND_RECONNECT;
        }
    }
    state->sendPos = 0;
    fn_8069C7BC(buffer, NHTTP_SEND_BUFFER_SIZE);
    return result;
}

// 0x8069EB1C: sends the request
int fn_8069EB1C(NHTTPThreadState* state) {
    NHTTPContext* context = fn_806A11D4();
    NHTTPRequest* request = fn_806A1248(context)->item->request;
    NHTTPMutexInfo* mutexInfo = fn_806A1258(context);
    NHTTPBgnEndInfo* info = fn_806A123C(context);
    NHTTPConnection* connection = fn_806A0DA4(mutexInfo, request);
    char* buffer = fn_806A1250(context)->sendBuffer;
    int urlLength = fn_8069C7B4(request->url);
    int result = SEND_OK;
    int schemeLength;

    state->error = NHTTP_ERROR_SOCKET;
    if (connection != NULL) {
        connection->step = NHTTP_STEP_SEND;
    }
    state->sendPos = 0;
    switch (request->method) {
        case 0:
            result = fn_8069D64C(state, "GET ", 4);
            break;
        case 1:
            result = fn_8069D64C(state, "POST ", 5);
            break;
        case 2:
            result = fn_8069D64C(state, "HEAD ", 5);
            break;
    }
    if (result != SEND_OK) {
        return result;
    }
    if (request->useProxy && !request->isHttps) {
        SEND(state, request->url, urlLength);
    } else if (urlLength > request->portEnd) {
        SEND(state, request->url + request->portEnd, urlLength - request->portEnd);
    } else {
        SEND(state, "/", 1);
    }
    SEND(state, " HTTP/1.1\r\n", 11);
    schemeLength = request->isHttps ? 8 : 7;
    SEND(state, "Host: ", 6);
    SEND(state, request->url + schemeLength, request->hostEnd - schemeLength);
    SEND(state, "\r\n", 2);
    if (request->useProxy && !request->isHttps) {
        result = SendProxyAuthorization(state);
        if (result != SEND_OK) {
            return result;
        }
    }
    result = SendAuthorization(state);
    if (result != SEND_OK) {
        return result;
    }
    result = fn_8069DB98(state);
    if (result != SEND_OK) {
        return result;
    }
    if (request->method == 1) {
        if (request->isRawPost) {
            result = fn_8069DC90(state);
        } else if (IsMultipart(request)) {
            result = fn_8069DE18(state);
        } else {
            result = fn_8069E1BC(state);
        }
        if (result != SEND_OK) {
            if (result == SEND_CALLBACK_ERROR) {
                state->error = NHTTP_ERROR_NO_SOCKET;
            }
            return result;
        }
    } else {
        SEND(state, "\r\n", 2);
    }
    return FlushSendBuffer(state, info, request, buffer);
}

// 0x8069EFB8: receives the header
BOOL fn_8069EFB8(NHTTPThreadState* state) {
    NHTTPContext* context = fn_806A11D4();
    NHTTPRequest* request = fn_806A1248(context)->item->request;
    NHTTPResponse* response = request->response;
    NHTTPMutexInfo* mutexInfo = fn_806A1258(context);
    NHTTPConnection* connection = fn_806A0DA4(mutexInfo, request);
    NHTTPBgnEndInfo* info = fn_806A123C(context);
    char last[4] = {0, 0, 0, 0};
    NHTTPHeaderBlock* block;

    if (connection != NULL) {
        connection->step = NHTTP_STEP_HEADER;
    }
    response->headerLength = 0;
    fn_8069C7BC(state->statusLine, sizeof(state->statusLine));
    block = response->blocks;
    state->pos = 0;
    while (TRUE) {
        int received;

        if (request->isCanceled) {
            return FALSE;
        }
        if (state->pos < (int)sizeof(response->header)) {
            received = fn_8069C3C8(mutexInfo, request, info->socket, (char*)&response->header[state->pos], 1, 0);
            last[state->pos & 3] = response->header[state->pos];
        } else {
            int offset = state->pos & (sizeof(block->data) - 1);

            if (offset == 0) {
                if (block != NULL) {
                    block->next = (NHTTPHeaderBlock*)fn_8069A100(sizeof(NHTTPHeaderBlock), 4);
                    block = block->next;
                } else {
                    block = (NHTTPHeaderBlock*)fn_8069A100(sizeof(NHTTPHeaderBlock), 4);
                    response->blocks = block;
                }
                if (block == NULL) {
                    state->error = NHTTP_ERROR_ALLOC;
                    return FALSE;
                }
                block->next = NULL;
            }
            received = fn_8069C3C8(mutexInfo, request, info->socket, &block->data[offset], 1, 0);
            last[state->pos & 3] = block->data[offset];
        }
        if (received <= 0) {
            state->error = NHTTP_ERROR_SOCKET;
            return FALSE;
        }
        state->pos += received;
        if (fn_8069D144(last, state->pos)) {
            response->headerLength = state->pos;
            if (response->headerLength == 0) {
                state->error = NHTTP_ERROR_HEADER;
                return FALSE;
            }
            return TRUE;
        }
    }
}

// 0x8069F1A4: reads the values of the header
BOOL fn_8069F1A4(NHTTPThreadState* state) {
    NHTTPContext* context = fn_806A11D4();
    NHTTPRequest* request = fn_806A1248(context)->item->request;
    NHTTPResponse* response = request->response;
    char* buffer = fn_806A1250(context)->sendBuffer;
    int colon;
    int start;
    int length;

    if (!fn_8069B0BC(response, state->statusLine, 0, sizeof(state->statusLine))) {
        state->error = NHTTP_ERROR_HEADER;
        return FALSE;
    }
    if (fn_8069C7C8(state->statusLine, "HTTP/", 5) != 0) {
        state->error = NHTTP_ERROR_HEADER;
        return FALSE;
    }
    if (state->statusLine[8] != ' ') {
        state->error = NHTTP_ERROR_HEADER;
        return FALSE;
    }
    response->status = fn_8069CB3C(&state->statusLine[9], 3);
    if (response->status < 0) {
        state->error = NHTTP_ERROR_HEADER;
        return FALSE;
    }
    if (fn_8069ABDC(response, 12, response->headerLength, &colon, NULL) < 0) {
        state->error = NHTTP_ERROR_HEADER;
        return FALSE;
    }
    state->restLength = fn_8069BD80(response, "Content-Length", &start);
    if (state->restLength == 0) {
        state->error = NHTTP_ERROR_NONE;
        return FALSE;
    }
    if (state->restLength > NHTTP_SEND_BUFFER_SIZE) {
        state->error = NHTTP_ERROR_HEADER;
        return FALSE;
    }
    if (state->restLength > 0) {
        if (!fn_8069B0BC(response, buffer, start, state->restLength)) {
            state->error = NHTTP_ERROR_HEADER;
            return FALSE;
        }
        state->restLength = fn_8069CB3C(buffer, state->restLength);
        if (state->restLength < 0) {
            state->error = NHTTP_ERROR_HEADER;
            return FALSE;
        }
        response->contentLength = state->restLength;
    } else {
        response->contentLength = -1;
    }
    if (request->isHttps) {
        state->isConnected = FALSE;
    } else {
        length = fn_8069BD80(response, "Connection", &start);
        if (length == 0) {
            state->error = NHTTP_ERROR_HEADER;
            state->isConnected = FALSE;
            return FALSE;
        }
        if (fn_8069C7C8(state->statusLine, "HTTP/1.1", 8) == 0) {
            state->isConnected = TRUE;
        } else {
            state->isConnected = FALSE;
        }
        if (length <= 0x100 && length > 0) {
            if (fn_8069AECC(response, start, start + length, "Keep-Alive", 0) == 0) {
                state->isConnected = TRUE;
            }
            if (fn_8069AECC(response, start, start + length, "Close", 0) == 0) {
                state->isConnected = FALSE;
            }
        }
    }
    state->isChunked = fn_8069BD80(response, "Transfer-Encoding", &start);
    if (state->isChunked == 0) {
        state->error = NHTTP_ERROR_HEADER;
        return FALSE;
    }
    if (state->isChunked > 0x100) {
        state->isChunked = FALSE;
    } else {
        state->isChunked = state->isChunked > 0
                               ? fn_8069AECC(response, start, start + state->isChunked, "chunked", ';') == 0
                               : FALSE;
    }
    state->error = NHTTP_ERROR_NONE;
    response->hasHeader = TRUE;
    return TRUE;
}

// Receives the rest of a line, returns its length.
static inline int SkipLine(NHTTPMutexInfo* mutexInfo, NHTTPRequest* request, int socket) {
    char last[2];
    int length;
    int pos;

    last[0] = 0;
    last[1] = 0;
    length = 0;
    pos = 0;
    while (last[pos & 1] != '\r' || last[(pos - 1) & 1] != '\n') {
        int received = fn_8069C3C8(mutexInfo, request, socket, &last[pos & 1], 1, 0);

        if (received <= 0) {
            return received;
        }
        length += received;
        pos++;
    }
    return length;
}

// The buffer is full: the rest is received into a buffer that nobody reads.
static inline void UseDummyBuffer(NHTTPThreadState* state, NHTTPResponse* response) {
    state->error = NHTTP_ERROR_BUFFER_FULL;
    response->buffer = state->dummyBuffer;
    response->bufferSize = sizeof(state->dummyBuffer);
}

// 0x8069F4D4: receives the data
BOOL fn_8069F4D4(NHTTPThreadState* state) {
    NHTTPContext* context = fn_806A11D4();
    NHTTPRequest* request = fn_806A1248(context)->item->request;
    NHTTPResponse* response = request->response;
    NHTTPBgnEndInfo* info = fn_806A123C(context);
    NHTTPMutexInfo* mutexInfo = fn_806A1258(context);
    NHTTPConnection* connection = fn_806A0DA4(mutexInfo, request);
    char* buffer = fn_806A1250(context)->sendBuffer;
    int received;

    if (request->method == 2 || response->status == 204 || response->status == 304 ||
        (response->status >= 100 && response->status < 200)) {
        return TRUE;
    }
    fn_806A1260(connection, 0);
    if (connection != NULL) {
        connection->step = NHTTP_STEP_BODY;
    }
    if (state->restLength >= 0) {
        fn_806A1260(connection, state->restLength);
        while (state->restLength > 0) {
            if (state->error != NHTTP_ERROR_BUFFER_FULL && !fn_8069D580(mutexInfo, response)) {
                UseDummyBuffer(state, response);
            }
            if (state->error == NHTTP_ERROR_BUFFER_FULL) {
                received = fn_8069B23C(mutexInfo, request, info->socket, 0, state->restLength, 0);
            } else {
                received =
                    fn_8069B23C(mutexInfo, request, info->socket, response->receivedLength, state->restLength, 0);
            }
            if (received < 0) {
                return FALSE;
            }
            if (received == 0) {
                break;
            }
            if (state->error != NHTTP_ERROR_BUFFER_FULL) {
                response->receivedLength += received;
                response->totalLength += received;
            }
            state->restLength -= received;
        }
        if (state->error != NHTTP_ERROR_BUFFER_FULL) {
            if (state->restLength != 0) {
                state->error =
                    fn_8069B200(response, response->receivedLength) ? NHTTP_ERROR_BUFFER_FULL : NHTTP_ERROR_SOCKET;
            } else {
                state->error = NHTTP_ERROR_NONE;
            }
        }
    } else {
        state->error = NHTTP_ERROR_SOCKET;
        if (state->isChunked) {
            char last[2];
            int chunkSize = -1;

            while (TRUE) {
                last[0] = 0;
                last[1] = 0;
                for (state->pos = 0; state->pos < NHTTP_SEND_BUFFER_SIZE; state->pos++) {
                    int pos;
                    char c;

                    if (fn_8069C3C8(mutexInfo, request, info->socket, buffer + state->pos, 1, 0) < 0) {
                        return FALSE;
                    }
                    pos = state->pos;
                    c = buffer[pos];
                    last[pos & 1] = c;
                    if (c == ';' || (c == '\n' && last[(pos - 1) & 1] == '\r')) {
                        if (c == '\n') {
                            pos--;
                        } else if (SkipLine(mutexInfo, request, info->socket) <= 0) {
                            return FALSE;
                        }
                        if (pos == 0) {
                            return FALSE;
                        }
                        chunkSize = fn_8069CA18(buffer, pos);
                        if (chunkSize < 0) {
                            return FALSE;
                        }
                        break;
                    }
                }
                if (state->pos == NHTTP_SEND_BUFFER_SIZE) {
                    state->error = NHTTP_ERROR_HEADER;
                    return FALSE;
                }
                if (chunkSize <= 0) {
                    break;
                }
                fn_806A1260(connection, chunkSize);
                while (chunkSize > 0) {
                    if (state->error != NHTTP_ERROR_BUFFER_FULL && !fn_8069D580(mutexInfo, response)) {
                        UseDummyBuffer(state, response);
                    }
                    if (state->error == NHTTP_ERROR_BUFFER_FULL) {
                        received = fn_8069B23C(mutexInfo, request, info->socket, 0, chunkSize, 0);
                    } else {
                        received =
                            fn_8069B23C(mutexInfo, request, info->socket, response->receivedLength, chunkSize, 0);
                    }
                    if (received <= 0) {
                        return FALSE;
                    }
                    chunkSize -= received;
                    response->receivedLength += received;
                    response->totalLength += received;
                    if (chunkSize == 0 && fn_8069C3C8(mutexInfo, request, info->socket, buffer, 2, 0) <= 0) {
                        return FALSE;
                    }
                }
            }
            SkipLine(mutexInfo, request, info->socket);
            state->error = NHTTP_ERROR_NONE;
        } else {
            while (TRUE) {
                if (!fn_8069D580(mutexInfo, response)) {
                    UseDummyBuffer(state, response);
                }
                if (state->error == NHTTP_ERROR_BUFFER_FULL) {
                    received = fn_8069B21C(mutexInfo, request, info->socket, 0, 0);
                } else {
                    received = fn_8069B21C(mutexInfo, request, info->socket, response->receivedLength, 0);
                }
                if (received < 0) {
                    return FALSE;
                }
                if (received == 0) {
                    if (state->error != NHTTP_ERROR_BUFFER_FULL) {
                        state->error = NHTTP_ERROR_NONE;
                    }
                    break;
                }
                response->receivedLength += received;
                response->totalLength += received;
            }
        }
    }
    connection = fn_806A0DAC(mutexInfo, response);
    if (state->error == NHTTP_ERROR_NONE && connection != NULL) {
        fn_806A1064(mutexInfo, connection);
    }
    return TRUE;
}
