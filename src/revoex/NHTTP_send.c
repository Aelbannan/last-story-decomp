#include "revoex/NHTTPPrivate.h"

// The send buffer. The name of the file is descriptive; it ends at 0x8069D6F8 because the small functions here are not
// inlined in the functions after it.

// 0x8069D124
void fn_8069D124(NHTTPThreadInfo* info) {
    info->isQueueInitialized = FALSE;
}

// 0x8069D130
void fn_8069D130(NHTTPThreadInfo* info) {
    info->isQueueInitialized = TRUE;
}

// 0x8069D13C
BOOL fn_8069D13C(NHTTPThreadInfo* info) {
    return info->isQueueInitialized;
}

// 0x8069D144: TRUE if the last characters are an empty line, last is a ring of 4
BOOL fn_8069D144(const char* last, int pos) {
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
int fn_8069D20C(NHTTPRequest* request, char* buffer, int socket, int* pos, const char* data, int size) {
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
        fn_8069C7B0(buffer + *pos, data, length);
        data += length;
        rest -= length;
        *pos += length;
        if (*pos == NHTTP_SEND_BUFFER_SIZE) {
            int result = fn_8069C63C(request, socket, buffer, NHTTP_SEND_BUFFER_SIZE, 0);

            if (result <= 0) {
                return result;
            }
            *pos -= result;
        }
    }
    return size;
}

// 0x8069D2EC: adds the length of the data that the callback gives
BOOL fn_8069D2EC(NHTTPMutexInfo* mutexInfo, NHTTPRequest* request, const char* name, int* size, int encoding) {
    int offset = 0;
    NHTTPConnection* connection = fn_806A0DA4(mutexInfo, request);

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
        if (fn_806A0E64(mutexInfo, connection, name, offset) < 0) {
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
                *size += fn_8069C904(data, length);
                break;
        }
    }
    return TRUE;
}

// 0x8069D3F0: sends the data that the callback gives
int fn_8069D3F0(NHTTPMutexInfo* mutexInfo, NHTTPRequest* request, char* buffer, const char* name, int socket, int* pos,
                int encoding) {
    int offset = 0;
    u32 length;
    int i;
    NHTTPConnection* connection = fn_806A0DA4(mutexInfo, request);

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
        if (fn_806A0E64(mutexInfo, connection, name, offset) < 0) {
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
                result = fn_8069D20C(request, buffer, socket, pos, data, length);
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

                    fn_8069C7BC(encoded, sizeof(encoded));
                    result = fn_8069D20C(request, buffer, socket, pos, encoded, fn_8069C978(encoded, data[i]));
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
BOOL fn_8069D580(NHTTPMutexInfo* mutexInfo, NHTTPResponse* response) {
    BOOL result = FALSE;
    BOOL isFull = fn_8069B200(response, response->receivedLength);

    if (response->bufferSize == 0 || response->buffer == NULL || isFull) {
        NHTTPConnection* connection = fn_806A0DAC(mutexInfo, response);

        if (connection != NULL) {
            fn_806A0F4C(mutexInfo, connection);
            if (response->buffer != NULL && response->bufferSize != 0 &&
                !fn_8069B200(response, response->receivedLength)) {
                result = TRUE;
            }
        }
    } else if (!isFull) {
        result = TRUE;
    }
    return result;
}

// 0x8069D64C: sends data through the send buffer
int fn_8069D64C(NHTTPThreadState* state, const char* data, int size) {
    NHTTPContext* context = fn_806A11D4();
    NHTTPBgnEndInfo* info = fn_806A123C(context);
    NHTTPThreadInfo* threadInfo = fn_806A1250(context);
    NHTTPCurrentInfo* currentInfo = fn_806A1248(context);
    char* buffer = threadInfo->sendBuffer;
    NHTTPRequest* request = currentInfo->item->request;
    int result;

    if (size == 0) {
        return SEND_OK;
    }
    result = fn_8069D20C(request, buffer, info->socket, &state->sendPos, data, size);
    if (result < 0) {
        return SEND_ERROR;
    }
    if (result == 0) {
        return SEND_RECONNECT;
    }
    return SEND_OK;
}
