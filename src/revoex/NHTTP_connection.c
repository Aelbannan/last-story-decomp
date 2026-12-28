#include "revoex/NHTTPPrivate.h"

// The list of the connections and the one object of the library. The name of the file is descriptive.

enum {
    FIND_CONNECTION = 0,
    FIND_REQUEST = 1,
    FIND_RESPONSE = 2,
    LIST_ADD = 3,
    LIST_REMOVE = 4
};

void OSWakeupMutexQueue(OSMutexQueue* queue);

typedef struct NHTTPWaitInfo {
    BOOL isInitialized;      // +0x00
    OSMutex mutex;           // +0x04
    OSMutexQueue queue;     // +0x1C
} NHTTPWaitInfo;

static NHTTPWaitInfo sWait;
static NHTTPContext sContext;
static NHTTPContext* sContextPointer;
static NHTTPConnection* sConnections;

// 0x806A0B48: tells the waiting threads that the connection has ended
void NHTTPi_NotifyCompletion(NHTTPConnection* connection) {
    NHTTPWaitInfo* info = &sWait;

    if (!info->isInitialized) {
        OSInitMutex(&info->mutex);
        OSInitMutexQueue(&info->queue);
        info->isInitialized = TRUE;
    }
    OSLockMutex(&info->mutex);
    connection->state = 0;
    OSWakeupMutexQueue(&info->queue);
    OSUnlockMutex(&info->mutex);
}

// 0x806A0BC4: finds, adds or removes a connection
NHTTPConnection* NHTTPi_ControlConnectionList(NHTTPMutexInfo* mutexInfo, void* handle, u32 mode) {
    NHTTPConnection* result = NULL;

    NHTTPi_lockReqList(mutexInfo);
    if (mode == LIST_ADD) {
        result = (NHTTPConnection*)handle;
        result->next = sConnections;
        sConnections = result;
    } else {
        NHTTPConnection* connection;
        NHTTPConnection** link = &sConnections;

        while ((connection = *link) != NULL) {
            switch ((int)mode) {
                case FIND_CONNECTION:
                    if (connection == handle) {
                        result = connection;
                    }
                    break;
                case FIND_REQUEST:
                    if (connection->request == handle) {
                        result = connection;
                    }
                    break;
                case FIND_RESPONSE:
                    if (connection->response == handle) {
                        result = connection;
                    }
                    break;
                case LIST_REMOVE:
                    if (connection == handle) {
                        result = connection;
                        *link = connection->next;
                    }
                    break;
            }
            if (result != NULL) {
                break;
            }
            link = &(*link)->next;
        }
    }
    NHTTPi_unlockReqList(mutexInfo);
    return result;
}

// 0x806A0CD4
int NHTTPi_CommitConnectionList(NHTTPMutexInfo* mutexInfo, NHTTPConnection* connection) {
    return NHTTPi_ControlConnectionList(mutexInfo, connection, LIST_ADD) != NULL ? 0 : -1;
}

// 0x806A0D04
int NHTTPi_OmitConnectionList(NHTTPMutexInfo* mutexInfo, NHTTPConnection* connection) {
    return NHTTPi_ControlConnectionList(mutexInfo, connection, LIST_REMOVE) != NULL ? 0 : -1;
}

// 0x806A0D34: request of a connection
NHTTPRequest* NHTTPi_Connection2Request(NHTTPMutexInfo* mutexInfo, NHTTPConnection* connection) {
    NHTTPConnection* found = NHTTPi_ControlConnectionList(mutexInfo, connection, FIND_CONNECTION);

    return found != NULL ? found->request : NULL;
}

// 0x806A0D6C: answer of a connection
NHTTPResponse* NHTTPi_Connection2Response(NHTTPMutexInfo* mutexInfo, NHTTPConnection* connection) {
    NHTTPConnection* found = NHTTPi_ControlConnectionList(mutexInfo, connection, FIND_CONNECTION);

    return found != NULL ? found->response : NULL;
}

// 0x806A0DA4
NHTTPConnection* NHTTPi_Request2Connection(NHTTPMutexInfo* mutexInfo, NHTTPRequest* request) {
    return NHTTPi_ControlConnectionList(mutexInfo, request, FIND_REQUEST);
}

// 0x806A0DAC
NHTTPConnection* NHTTPi_Response2Connection(NHTTPMutexInfo* mutexInfo, NHTTPResponse* response) {
    return NHTTPi_ControlConnectionList(mutexInfo, response, FIND_RESPONSE);
}

// 0x806A0DB4
NHTTPConnection* NHTTPi_GetConnection(NHTTPMutexInfo* mutexInfo, NHTTPConnection* connection) {
    return NHTTPi_ControlConnectionList(mutexInfo, connection, FIND_CONNECTION);
}

// 0x806A0DBC: request of a handle that may be a connection
NHTTPRequest* NHTTPi_GetRequest(NHTTPMutexInfo* mutexInfo, NHTTPRequest* handle) {
    NHTTPConnection* connection = NHTTPi_ControlConnectionList(mutexInfo, handle, FIND_CONNECTION);

    return connection != NULL ? connection->request : handle;
}

// 0x806A0E00: answer of a handle that may be a connection
NHTTPResponse* NHTTPi_GetResponse(NHTTPMutexInfo* mutexInfo, NHTTPResponse* handle) {
    NHTTPConnection* connection = NHTTPi_ControlConnectionList(mutexInfo, handle, FIND_CONNECTION);

    return connection != NULL ? connection->response : handle;
}

// 0x806A0E44: number of connections
int NHTTPi_GetConnectionListLength(void) {
    NHTTPConnection* connection;
    int count = 0;

    for (connection = sConnections; connection != NULL; connection = connection->next) {
        count++;
    }
    return count;
}

// 0x806A0E64: asks the user for data of a POST
int NHTTPi_PostSendCallback(NHTTPMutexInfo* mutexInfo, NHTTPConnection* connection, const char* name, int offset) {
    const char* data;
    int size;
    int result = -1;

    if (NHTTPi_GetConnection(mutexInfo, connection) != NULL && NHTTPi_Connection2Response(mutexInfo, connection) != NULL &&
        connection->callback != NULL) {
        NHTTPEventArg arg;
        NHTTPConnection* found;

        arg.send.name = name;
        arg.send.data = connection->sendData;
        arg.send.size = connection->sendSize;
        arg.send.offset = offset;
        result = connection->callback(connection, NHTTP_EVENT_SEND, &arg);
        size = arg.send.size;
        data = arg.send.data;
        found = NHTTPi_GetConnection(mutexInfo, connection);
        if (found != NULL) {
            found->sendData = data;
            found->sendSize = size;
        }
    }
    return result;
}

static inline void CallReceive(NHTTPMutexInfo* mutexInfo, NHTTPConnection* connection, int event) {
    if (NHTTPi_GetConnection(mutexInfo, connection) != NULL) {
        NHTTPResponse* response = NHTTPi_Connection2Response(mutexInfo, connection);

        if (response != NULL && connection->callback != NULL) {
            NHTTPEventArg arg;
            int receivedLength;
            int bufferSize;
            char* buffer;

            arg.receive.buffer = response->buffer;
            arg.receive.bufferSize = response->bufferSize;
            arg.receive.receivedLength = response->receivedLength;
            connection->callback(connection, event, &arg);
            receivedLength = arg.receive.receivedLength;
            bufferSize = arg.receive.bufferSize;
            buffer = arg.receive.buffer;
            connection = NHTTPi_GetConnection(mutexInfo, connection);
            if (connection != NULL) {
                response = NHTTPi_Connection2Response(mutexInfo, connection);
                if (response != NULL) {
                    response->buffer = buffer;
                    response->bufferSize = bufferSize;
                    response->receivedLength = receivedLength;
                }
            }
        }
    }
}

// 0x806A0F4C: the buffer is full, the user may give a new one
void NHTTPi_BufferFullCallback(NHTTPMutexInfo* mutexInfo, NHTTPConnection* connection) {
    CallReceive(mutexInfo, connection, NHTTP_EVENT_BUFFER_FULL);
}

// 0x806A1064: all data is received
void NHTTPi_ReceivedCallback(NHTTPMutexInfo* mutexInfo, NHTTPConnection* connection) {
    CallReceive(mutexInfo, connection, NHTTP_EVENT_RECEIVED);
}

// 0x806A117C: the request has ended
void NHTTPi_CompleteCallback(NHTTPMutexInfo* mutexInfo, NHTTPConnection* connection) {
    if (NHTTPi_GetConnection(mutexInfo, connection) != NULL && connection->callback != NULL) {
        connection->callback(connection, NHTTP_EVENT_DONE, NULL);
    }
}

// 0x806A11D4: the one object of the library
NHTTPContext* NHTTPi_GetSystemInfoP(void) {
    if (sContextPointer == NULL) {
        sContextPointer = &sContext;
        NHTTPi_InitBgnEndInfo(&sContext.bgnEndInfo);
        NHTTPi_InitListInfo(&sContext.listInfo);
        NHTTPi_InitRequestInfo(&sContext.currentInfo);
        NHTTPi_InitMutexInfo(&sContext.mutexInfo);
        NHTTPi_InitThreadInfo(&sContext.threadInfo);
    }
    return sContextPointer;
}

// 0x806A123C
NHTTPBgnEndInfo* NHTTPi_GetBgnEndInfoP(NHTTPContext* context) {
    return &context->bgnEndInfo;
}

// 0x806A1240
NHTTPListInfo* NHTTPi_GetListInfoP(NHTTPContext* context) {
    return &context->listInfo;
}

// 0x806A1248
NHTTPCurrentInfo* NHTTPi_GetReqInfoP(NHTTPContext* context) {
    return &context->currentInfo;
}

// 0x806A1250
NHTTPThreadInfo* NHTTPi_GetThreadInfoP(NHTTPContext* context) {
    return &context->threadInfo;
}

// 0x806A1258
NHTTPMutexInfo* NHTTPi_GetMutexInfoP(NHTTPContext* context) {
    return &context->mutexInfo;
}

// 0x806A1260
void NHTTPi_SetVirtualContentLength(NHTTPConnection* connection, int length) {
    if (connection != NULL) {
        connection->partLength = length;
    }
}

// 0x806A1270
int NHTTPi_GetVirtualContentLength(NHTTPConnection* connection) {
    if (connection != NULL) {
        return connection->partLength;
    }
    return 0;
}

// 0x806A1288
void NHTTPi_InitConnectionList(void) {
    if (sConnections != NULL) {
        int count = NHTTPi_GetConnectionListLength();

        if (count != 0) {
            printf("*warning: %d connections rests! Please free connections.\n", count);
        }
    }
    sConnections = NULL;
}
