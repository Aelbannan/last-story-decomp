#include "revoex/NHTTPPrivate.h"

// The send buffer. The name of the file is descriptive; it ends at 0x8069D6F8 because the small functions here are not
// inlined in the functions after it.

// 0x8069D124
void NHTTPi_InitThreadInfo(NHTTPThreadInfo* info) {
    info->isQueueInitialized = FALSE;
}

// 0x8069D130
void NHTTPi_IsCreateCommThreadMessageQueueOn(NHTTPThreadInfo* info) {
    info->isQueueInitialized = TRUE;
}

// 0x8069D13C
BOOL NHTTPi_IsCreateCommThreadMessageQueue(NHTTPThreadInfo* info) {
    return info->isQueueInitialized;
}

// 0x8069D144: TRUE if the last characters are an empty line, last is a ring of 4
BOOL NHTTPi_CheckHeaderEnd(const char* last, int pos) {
    if (last[(pos - 2) & 3] == '\r' && last[(pos - 1) & 3] == '\r') {
        return TRUE;
    }
    if (last[(pos - 2) & 3] == '\n' && last[(pos - 1) & 3] == '\n') {
        return TRUE;
    }
    if (last[(pos - 4) & 3] == '\r' && last[(pos - 3) & 3] == '\n' && last[(pos - 2) & 3] == '\r' &&
        last[(pos - 1) & 3] == '\n') {
        return TRUE;
    }
    return FALSE;
}

// 0x8069D20C: adds data to the send buffer, sends it when it is full
int NHTTPi_SaveBuf(NHTTPRequest* request, char* buffer, int socket, int* pos, const char* data, int size) {
    int length;
    int rest = size;

    while (rest > 0) {

        if (request->isCanceled) {
            return -1;
        }
        length = rest;
        if (length > NHTTP_SEND_BUFFER_SIZE - *pos) {
            length = NHTTP_SEND_BUFFER_SIZE - *pos;
        }
        NHTTPi_memcpy(buffer + *pos, data, length);
        data += length;
        rest -= length;
        *pos += length;
        if (*pos == NHTTP_SEND_BUFFER_SIZE) {
            int result = NHTTPi_SocSend(request, socket, buffer, NHTTP_SEND_BUFFER_SIZE, 0);

            if (result <= 0) {
                return result;
            }
            *pos -= result;
        }
    }
    return size;
}

// 0x8069D2EC: adds the length of the data that the callback gives
BOOL NHTTPi_GetPostContentlength(NHTTPMutexInfo* mutexInfo, NHTTPRequest* request, const char* name, int* size, int encoding) {
    int offset = 0;
    NHTTPConnection* connection = NHTTPi_Request2Connection(mutexInfo, request);

    if (connection == NULL) {
        return FALSE;
    }
    connection->sendData = NULL;
    while (TRUE) {
        const char* data;
        int length;

        if (request->isCanceled) {
            return FALSE;
        }
        connection->sendSize = 0;
        if (NHTTPi_PostSendCallback(mutexInfo, connection, name, offset) < 0) {
            return FALSE;
        }
        length = connection->sendSize;
        data = connection->sendData;
        if (length == 0) {
            break;
        }
        if (data == NULL) {
            return FALSE;
        }
        offset += length;
        switch (encoding) {
            case ENCODING_NONE:
            case ENCODING_BINARY:
                *size += length;
                break;
            case ENCODING_URL:
                *size += NHTTPi_getUrlEncodedSize2(data, length);
                break;
        }
    }
    return TRUE;
}

// 0x8069D3F0: sends the data that the callback gives
int NHTTPi_SendPostData(NHTTPMutexInfo* mutexInfo, NHTTPRequest* request, char* buffer, const char* name, int socket, int* pos,
                int encoding) {
    int offset = 0;
    u32 length;
    int i;
    NHTTPConnection* connection = NHTTPi_Request2Connection(mutexInfo, request);

    if (connection == NULL) {
        return SEND_CALLBACK_ERROR;
    }
    connection->sendData = NULL;
    while (TRUE) {
        const char* data;
        int result;

        if (request->isCanceled) {
            return SEND_CALLBACK_ERROR;
        }
        connection->sendSize = 0;
        if (NHTTPi_PostSendCallback(mutexInfo, connection, name, offset) < 0) {
            return SEND_CALLBACK_ERROR;
        }
        length = connection->sendSize;
        data = connection->sendData;
        if (length == 0) {
            break;
        }
        if (data == NULL) {
            return SEND_CALLBACK_ERROR;
        }
        offset += length;
        switch (encoding) {
            case ENCODING_NONE:
            case ENCODING_BINARY:
                result = NHTTPi_SaveBuf(request, buffer, socket, pos, data, length);
                if (result < 0) {
                    return SEND_ERROR;
                }
                if (result == 0) {
                    return SEND_RECONNECT;
                }
                break;
            case ENCODING_URL: {
                for (i = 0; i < length; i++) {
                    char encoded[3];

                    NHTTPi_memclr(encoded, sizeof(encoded));
                    result = NHTTPi_SaveBuf(request, buffer, socket, pos, encoded, NHTTPi_encodeUrlChar(encoded, data[i]));
                    if (result < 0) {
                        return SEND_ERROR;
                    }
                    if (result == 0) {
                        return SEND_RECONNECT;
                    }
                }
                break;
            }
        }
    }
    return SEND_OK;
}

// 0x8069D580: TRUE if the buffer has space, a callback may give a new one
BOOL NHTTPi_BufFull(NHTTPMutexInfo* mutexInfo, NHTTPResponse* response) {
    BOOL result = FALSE;
    BOOL isFull = NHTTPi_isRecvBufFull(response, response->receivedLength);

    if (response->bufferSize == 0 || response->buffer == NULL || isFull) {
        NHTTPConnection* connection = NHTTPi_Response2Connection(mutexInfo, response);

        if (connection != NULL) {
            NHTTPi_BufferFullCallback(mutexInfo, connection);
            if (response->buffer != NULL && response->bufferSize != 0 &&
                !NHTTPi_isRecvBufFull(response, response->receivedLength)) {
                result = TRUE;
            }
        }
    } else if (!isFull) {
        result = TRUE;
    }
    return result;
}

// 0x8069D64C: sends data through the send buffer
int NHTTPi_SendData(NHTTPThreadState* state, const char* data, int size) {
    NHTTPContext* context = NHTTPi_GetSystemInfoP();
    NHTTPBgnEndInfo* info = NHTTPi_GetBgnEndInfoP(context);
    NHTTPThreadInfo* threadInfo = NHTTPi_GetThreadInfoP(context);
    NHTTPCurrentInfo* currentInfo = NHTTPi_GetReqInfoP(context);
    char* buffer = threadInfo->sendBuffer;
    NHTTPRequest* request = currentInfo->item->request;
    int result;

    if (size == 0) {
        return SEND_OK;
    }
    result = NHTTPi_SaveBuf(request, buffer, info->socket, &state->sendPos, data, size);
    if (result < 0) {
        return SEND_ERROR;
    }
    if (result == 0) {
        return SEND_RECONNECT;
    }
    return SEND_OK;
}
