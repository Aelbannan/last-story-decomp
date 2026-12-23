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
static NHTTPConnection* sConnections;
static NHTTPContext* sContextPointer;

// 0x806A0B48: tells the waiting threads that the connection has ended
void fn_806A0B48(NHTTPConnection* connection) {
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
NHTTPConnection* fn_806A0BC4(NHTTPMutexInfo* mutexInfo, void* handle, u32 mode) {
    NHTTPConnection* result = NULL;

    fn_8069AA08(mutexInfo);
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
    fn_8069AA0C(mutexInfo);
    return result;
}

// 0x806A0CD4
int fn_806A0CD4(NHTTPMutexInfo* mutexInfo, NHTTPConnection* connection) {
    if (fn_806A0BC4(mutexInfo, connection, LIST_ADD) != NULL) {
        return 0;
    }
    return -1;
}

// 0x806A0D04
int fn_806A0D04(NHTTPMutexInfo* mutexInfo, NHTTPConnection* connection) {
    return fn_806A0BC4(mutexInfo, connection, LIST_REMOVE) == NULL ? -1 : 0;
}

// 0x806A0D34: request of a connection
NHTTPRequest* fn_806A0D34(NHTTPMutexInfo* mutexInfo, NHTTPConnection* connection) {
    NHTTPConnection* found = fn_806A0BC4(mutexInfo, connection, FIND_CONNECTION);

    return found != NULL ? found->request : NULL;
}

// 0x806A0D6C: answer of a connection
NHTTPResponse* fn_806A0D6C(NHTTPMutexInfo* mutexInfo, NHTTPConnection* connection) {
    NHTTPConnection* found = fn_806A0BC4(mutexInfo, connection, FIND_CONNECTION);

    return found != NULL ? found->response : NULL;
}

// 0x806A0DA4
NHTTPConnection* fn_806A0DA4(NHTTPMutexInfo* mutexInfo, NHTTPRequest* request) {
    return fn_806A0BC4(mutexInfo, request, FIND_REQUEST);
}

// 0x806A0DAC
NHTTPConnection* fn_806A0DAC(NHTTPMutexInfo* mutexInfo, NHTTPResponse* response) {
    return fn_806A0BC4(mutexInfo, response, FIND_RESPONSE);
}

// 0x806A0DB4
NHTTPConnection* fn_806A0DB4(NHTTPMutexInfo* mutexInfo, NHTTPConnection* connection) {
    return fn_806A0BC4(mutexInfo, connection, FIND_CONNECTION);
}

// 0x806A0DBC: request of a handle that may be a connection
NHTTPRequest* fn_806A0DBC(NHTTPMutexInfo* mutexInfo, NHTTPRequest* handle) {
    NHTTPConnection* connection = fn_806A0BC4(mutexInfo, handle, FIND_CONNECTION);

    return connection != NULL ? connection->request : handle;
}

// 0x806A0E00: answer of a handle that may be a connection
NHTTPResponse* fn_806A0E00(NHTTPMutexInfo* mutexInfo, NHTTPResponse* handle) {
    NHTTPConnection* connection = fn_806A0BC4(mutexInfo, handle, FIND_CONNECTION);

    return connection != NULL ? connection->response : handle;
}

// 0x806A0E44: number of connections
int fn_806A0E44(void) {
    NHTTPConnection* connection;
    int count = 0;

    for (connection = sConnections; connection != NULL; connection = connection->next) {
        count++;
    }
    return count;
}

// 0x806A0E64: asks the user for data of a POST
int fn_806A0E64(NHTTPMutexInfo* mutexInfo, NHTTPConnection* connection, const char* name, int offset) {
    const char* data;
    int size;
    int result = -1;

    if (fn_806A0DB4(mutexInfo, connection) != NULL && fn_806A0D6C(mutexInfo, connection) != NULL &&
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
        found = fn_806A0DB4(mutexInfo, connection);
        if (found != NULL) {
            found->sendData = data;
            found->sendSize = size;
        }
    }
    return result;
}

static inline void CallReceive(NHTTPMutexInfo* mutexInfo, NHTTPConnection* connection, int event) {
    if (fn_806A0DB4(mutexInfo, connection) != NULL) {
        NHTTPResponse* response = fn_806A0D6C(mutexInfo, connection);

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
            connection = fn_806A0DB4(mutexInfo, connection);
            if (connection != NULL) {
                response = fn_806A0D6C(mutexInfo, connection);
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
void fn_806A0F4C(NHTTPMutexInfo* mutexInfo, NHTTPConnection* connection) {
    CallReceive(mutexInfo, connection, NHTTP_EVENT_BUFFER_FULL);
}

// 0x806A1064: all data is received
void fn_806A1064(NHTTPMutexInfo* mutexInfo, NHTTPConnection* connection) {
    CallReceive(mutexInfo, connection, NHTTP_EVENT_RECEIVED);
}

// 0x806A117C: the request has ended
void fn_806A117C(NHTTPMutexInfo* mutexInfo, NHTTPConnection* connection) {
    if (fn_806A0DB4(mutexInfo, connection) != NULL && connection->callback != NULL) {
        connection->callback(connection, NHTTP_EVENT_DONE, NULL);
    }
}

// 0x806A11D4: the one object of the library
NHTTPContext* fn_806A11D4(void) {
    if (sContextPointer == NULL) {
        sContextPointer = &sContext;
        fn_8069A0D0(&sContext.bgnEndInfo);
        fn_8069A768(&sContext.listInfo);
        fn_8069B278(&sContext.currentInfo);
        fn_8069A9B8(&sContext.mutexInfo);
        fn_8069D124(&sContext.threadInfo);
    }
    return sContextPointer;
}

// 0x806A123C
NHTTPBgnEndInfo* fn_806A123C(NHTTPContext* context) {
    return &context->bgnEndInfo;
}

// 0x806A1240
NHTTPListInfo* fn_806A1240(NHTTPContext* context) {
    return &context->listInfo;
}

// 0x806A1248
NHTTPCurrentInfo* fn_806A1248(NHTTPContext* context) {
    return &context->currentInfo;
}

// 0x806A1250
NHTTPThreadInfo* fn_806A1250(NHTTPContext* context) {
    return &context->threadInfo;
}

// 0x806A1258
NHTTPMutexInfo* fn_806A1258(NHTTPContext* context) {
    return &context->mutexInfo;
}

// 0x806A1260
void fn_806A1260(NHTTPConnection* connection, int length) {
    if (connection != NULL) {
        connection->partLength = length;
    }
}

// 0x806A1270
int fn_806A1270(NHTTPConnection* connection) {
    if (connection != NULL) {
        return connection->partLength;
    }
    return 0;
}

// 0x806A1288
void fn_806A1288(void) {
    if (sConnections != NULL) {
        int count = fn_806A0E44();

        if (count != 0) {
            printf("*warning: %d connections rests! Please free connections.\n", count);
        }
    }
    sConnections = NULL;
}
