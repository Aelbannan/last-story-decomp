#include "revoex/NHTTPPrivate.h"

// The function of the thread and the connections. The name of the file is descriptive.

// 0x8069FAC4: the function of the thread
void fn_8069FAC4(void) {
    NHTTPThreadState state;
    NHTTPContext* context = fn_806A11D4();
    NHTTPBgnEndInfo* info = fn_806A123C(context);
    NHTTPCurrentInfo* currentInfo = fn_806A1248(context);

    state.id = -1;
    fn_8069C7BC(state.host, sizeof(state.host));
    fn_8069C7BC(state.dummyBuffer, sizeof(state.dummyBuffer));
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
            if (!fn_8069E600(&state)) {
                continue;
            }
            if (currentInfo->item->request->isCanceled) {
                fn_8069E480(&state);
                continue;
            }
            if (!fn_8069E6B8(&state)) {
                fn_8069E480(&state);
                continue;
            }
        }
        if (state.isRetry == TRUE) {
            state.isRetry = FALSE;
        }
        if (!fn_8069E80C(&state)) {
            fn_8069E480(&state);
            continue;
        }
        switch (fn_8069E9C8(&state)) {
            case SEND_RECONNECT:
                state.isRetry = TRUE;
                continue;
            case SEND_ERROR:
                fn_8069E480(&state);
                continue;
            case SEND_OK:
                break;
        }
        switch (fn_8069EB1C(&state)) {
            case SEND_RECONNECT:
                state.isRetry = TRUE;
                continue;
            case SEND_ERROR:
            case SEND_CALLBACK_ERROR:
                fn_8069E480(&state);
                continue;
            case SEND_OK:
                break;
        }
        if (currentInfo->item->request->isCanceled) {
            fn_8069E480(&state);
            continue;
        }
        if (!fn_8069EFB8(&state)) {
            fn_8069E480(&state);
            continue;
        }
        if (!fn_8069F1A4(&state)) {
            fn_8069E480(&state);
            continue;
        }
        fn_8069F4D4(&state);
        fn_8069E480(&state);
    }
}

// 0x8069FCC8: makes a connection with its request
NHTTPConnection* fn_8069FCC8(const char* url, int method, char* buffer, u32 bufferSize,
                             NHTTPConnectionCallback callback, void* userParam) {
    NHTTPConnection* connection;
    NHTTPContext* context = fn_806A11D4();
    NHTTPBgnEndInfo* info = fn_806A123C(context);
    NHTTPMutexInfo* mutexInfo = fn_806A1258(context);

    connection = (NHTTPConnection*)fn_8069A100(sizeof(NHTTPConnection), 32);
    if (connection == NULL) {
        fn_8069A1A0(info, NHTTP_ERROR_ALLOC);
        return NULL;
    }
    fn_8069C7BC((char*)connection, sizeof(NHTTPConnection));
    connection->request = fn_8069B284(info, url, method, buffer, bufferSize, userParam, NULL, NULL);
    if (connection->request == NULL) {
        fn_8069A15C(connection);
        return NULL;
    }
    connection->response = connection->request->response;
    connection->step = NHTTP_STEP_NONE;
    connection->callback = callback;
    connection->sendData = NULL;
    connection->sendSize = 0;
    connection->id = -1;
    fn_806A0CD4(mutexInfo, connection);
    connection->error = NHTTP_ERROR_NOT_FINISHED;
    connection->sslError = 0;
    connection->state = 1;
    fn_806A1260(connection, 0);
    connection->doneCallback = NULL;
    connection->receivedPos = 0;
    connection->receivedSize = 0;
    fn_8069C7BC(connection->receiveBuffer, sizeof(connection->receiveBuffer));
    return connection;
}

// 0x8069FE10: adds the request of a connection to the queue
int fn_8069FE10(NHTTPConnection* handle) {
    NHTTPContext* context = fn_806A11D4();
    NHTTPConnection* connection = fn_806A0DB4(fn_806A1258(context), handle);

    if (connection == NULL) {
        return -1;
    }
    if (connection->request == NULL) {
        return -1;
    }
    connection->id = fn_8069BA88(context, connection->request);
    if (connection->id >= 0) {
        connection->step = NHTTP_STEP_WAITING;
    }
    return 0;
}

// 0x8069FE9C: gives the buffer of the answer, returns the length of the data
int fn_8069FE9C(NHTTPConnection* handle, char** buffer, int* bufferSize) {
    NHTTPMutexInfo* mutexInfo = fn_806A1258(fn_806A11D4());
    NHTTPConnection* connection = fn_806A0DB4(mutexInfo, handle);

    if (connection != NULL) {
        NHTTPResponse* response = fn_806A0D6C(mutexInfo, connection);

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
void* fn_8069FF38(NHTTPConnection* handle) {
    NHTTPMutexInfo* mutexInfo = fn_806A1258(fn_806A11D4());
    NHTTPConnection* connection = fn_806A0DB4(mutexInfo, handle);

    if (connection != NULL) {
        NHTTPResponse* response = fn_806A0D6C(mutexInfo, connection);

        if (response != NULL) {
            return response->userParam;
        }
        return NULL;
    }
    return NULL;
}

// 0x8069FFAC: error of a connection
int fn_8069FFAC(NHTTPConnection* handle) {
    NHTTPConnection* connection = fn_806A0DB4(fn_806A1258(fn_806A11D4()), handle);

    if (connection != NULL) {
        return connection->error;
    }
    return -1;
}
