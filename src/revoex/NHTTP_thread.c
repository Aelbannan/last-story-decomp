#include "revoex/NHTTPPrivate.h"

// The function of the thread and the connections. The name of the file is descriptive.

// 0x8069FAC4: the function of the thread
void NHTTPi_CommThreadProcMain(void) {
    NHTTPThreadState state;
    NHTTPContext* context = NHTTPi_GetSystemInfoP();
    NHTTPBgnEndInfo* info = NHTTPi_GetBgnEndInfoP(context);
    NHTTPCurrentInfo* currentInfo = NHTTPi_GetReqInfoP(context);

    state.id = -1;
    NHTTPi_memclr(state.host, sizeof(state.host));
    NHTTPi_memclr(state.dummyBuffer, sizeof(state.dummyBuffer));
    state.address = -1;
    state.lastAddress = -1;
    state.sendPos = 0;
    state.isConnected = FALSE;
    state.isChunked = FALSE;
    state.isRetry = FALSE;
    state.restLength = 0;
    state.error = NHTTP_ERROR_NONE;
    while (!info->isQuitting) {
        if (!state.isRetry) {
            if (!NHTTPi_ThreadExecReqQueue(&state)) {
                continue;
            }
            if (currentInfo->item->request->isCanceled) {
                NHTTPi_ThreadReqEnd(&state);
                continue;
            }
            if (!NHTTPi_ThreadHostAddrProc(&state)) {
                NHTTPi_ThreadReqEnd(&state);
                continue;
            }
        }
        if (state.isRetry == TRUE) {
            state.isRetry = FALSE;
        }
        if (!NHTTPi_ThreadConnectProc(&state)) {
            NHTTPi_ThreadReqEnd(&state);
            continue;
        }
        switch (NHTTPi_ThreadProxyProc(&state)) {
            case SEND_RECONNECT:
                state.isRetry = TRUE;
                continue;
            case SEND_ERROR:
                NHTTPi_ThreadReqEnd(&state);
                continue;
            case SEND_OK:
                break;
        }
        switch (NHTTPi_ThreadSendProc(&state)) {
            case SEND_RECONNECT:
                state.isRetry = TRUE;
                continue;
            case SEND_ERROR:
            case SEND_CALLBACK_ERROR:
                NHTTPi_ThreadReqEnd(&state);
                continue;
            case SEND_OK:
                break;
        }
        if (currentInfo->item->request->isCanceled) {
            NHTTPi_ThreadReqEnd(&state);
            continue;
        }
        if (!NHTTPi_ThreadRecvHeaderProc(&state)) {
            NHTTPi_ThreadReqEnd(&state);
            continue;
        }
        if (!NHTTPi_ThreadParseHeaderProc(&state)) {
            NHTTPi_ThreadReqEnd(&state);
            continue;
        }
        NHTTPi_ThreadRecvBodyProc(&state);
        NHTTPi_ThreadReqEnd(&state);
    }
}

// 0x8069FCC8: makes a connection with its request
NHTTPConnection* fn_8069FCC8(const char* url, int method, char* buffer, u32 bufferSize,
                             NHTTPConnectionCallback callback, void* userParam) {
    NHTTPConnection* connection;
    NHTTPContext* context = NHTTPi_GetSystemInfoP();
    NHTTPBgnEndInfo* info = NHTTPi_GetBgnEndInfoP(context);
    NHTTPMutexInfo* mutexInfo = NHTTPi_GetMutexInfoP(context);

    connection = (NHTTPConnection*)NHTTPi_alloc(sizeof(NHTTPConnection), 32);
    if (connection == NULL) {
        NHTTPi_SetError(info, NHTTP_ERROR_ALLOC);
        return NULL;
    }
    NHTTPi_memclr((char*)connection, sizeof(NHTTPConnection));
    connection->request = NHTTP_CreateRequest(info, url, method, buffer, bufferSize, userParam, NULL, NULL);
    if (connection->request == NULL) {
        NHTTPi_free(connection);
        return NULL;
    }
    connection->response = connection->request->response;
    connection->step = NHTTP_STEP_NONE;
    connection->callback = callback;
    connection->sendData = NULL;
    connection->sendSize = 0;
    connection->id = -1;
    NHTTPi_CommitConnectionList(mutexInfo, connection);
    connection->error = NHTTP_ERROR_NOT_FINISHED;
    connection->sslError = 0;
    connection->state = 1;
    NHTTPi_SetVirtualContentLength(connection, 0);
    connection->doneCallback = NULL;
    connection->receivedPos = 0;
    connection->receivedSize = 0;
    NHTTPi_memclr(connection->receiveBuffer, sizeof(connection->receiveBuffer));
    return connection;
}

// 0x8069FE10: adds the request of a connection to the queue
int NHTTPStartConnection(NHTTPConnection* handle) {
    NHTTPContext* context = NHTTPi_GetSystemInfoP();
    NHTTPConnection* connection = NHTTPi_GetConnection(NHTTPi_GetMutexInfoP(context), handle);

    if (connection == NULL) {
        return -1;
    }
    if (connection->request == NULL) {
        return -1;
    }
    connection->id = NHTTP_SendRequestAsync(context, connection->request);
    if (connection->id >= 0) {
        connection->step = NHTTP_STEP_WAITING;
    }
    return 0;
}

// 0x8069FE9C: gives the buffer of the answer, returns the length of the data
int NHTTPGetBodyBuffer(NHTTPConnection* handle, char** buffer, int* bufferSize) {
    NHTTPMutexInfo* mutexInfo = NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP());
    NHTTPConnection* connection = NHTTPi_GetConnection(mutexInfo, handle);

    if (connection != NULL) {
        NHTTPResponse* response = NHTTPi_Connection2Response(mutexInfo, connection);

        if (response != NULL) {
            *buffer = response->buffer;
            *bufferSize = response->bufferSize;
            return response->receivedLength;
        }
        return -1;
    }
    return -1;
}

// 0x8069FF38
void* NHTTPGetUserParam(NHTTPConnection* handle) {
    NHTTPMutexInfo* mutexInfo = NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP());
    NHTTPConnection* connection = NHTTPi_GetConnection(mutexInfo, handle);

    if (connection != NULL) {
        NHTTPResponse* response = NHTTPi_Connection2Response(mutexInfo, connection);

        if (response != NULL) {
            return response->userParam;
        }
        return NULL;
    }
    return NULL;
}

// 0x8069FFAC: error of a connection
int NHTTPGetConnectionError(NHTTPConnection* handle) {
    NHTTPConnection* connection = NHTTPi_GetConnection(NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP()), handle);

    if (connection != NULL) {
        return connection->error;
    }
    return -1;
}
