#include "revoex/NHTTPPrivate.h"

// The interface of the NHTTP library, the name of the file is in an error message. The handles of requests and answers
// may also be the connection.

#define VERIFY_USER_LENGTH 32

static const char* sVersion = "<< RVL_SDK - NHTTP \trelease build: May 12 2009 11:01:00 (0x4199_60831) >>";
// In the game (0x807BC674), but nothing uses it.
static char sUnofficialVersion[] =
    "<< RVL_SDK - NHTTP \trelease build: May 12 2009 11:01:00 (0x4199_60831) UNOFFICIAL >>";
static const char* sCreateVersion = "<< RVL_SDK - NHTTPCREATE \trelease build: May 12 2009 11:01:00 (0x4199_60831) >>";
static BOOL sIsCreateRegistered;
static BOOL sIsRegistered;

// 0x8069FFF8: starts the library
int NHTTPStartup(NHTTPAllocFunc alloc, NHTTPFreeFunc free, int priority) {
    NHTTPContext* context = NHTTPi_GetSystemInfoP();

    if (!sIsRegistered) {
        OSRegisterVersion(sVersion);
        sIsRegistered = TRUE;
    }
    return NHTTPi_Startup(context, alloc, free, priority) ? 0 : -1;
}

// 0x806A0084: ends the library
void NHTTPCleanupAsync(NHTTPCallback callback) {
    NHTTPi_CleanupAsync(NHTTPi_GetSystemInfoP(), callback);
}

// 0x806A00B8: last error of SSL
int NHTTPSSLGetError(void) {
    return NHTTPi_GetSSLError(&NHTTPi_GetSystemInfoP()->bgnEndInfo);
}

// Asks the user for data of a POST.
static inline int CallSend(NHTTPMutexInfo* mutexInfo, NHTTPConnection* connection, NHTTPEventArg* arg) {
    if (connection != NULL) {
        NHTTPRequest* request = NHTTPi_Connection2Request(mutexInfo, connection);

        if (request != NULL) {
            NHTTPSendCallback callback = request->sendCallback;

            if (callback != NULL) {
                return callback(arg->send.name, &arg->send.data, &arg->send.size, arg->send.offset,
                                NHTTPGetUserParam(connection));
            }
        }
    }
    return -1;
}

// Asks the user for a new buffer.
static inline int CallBufferFull(NHTTPMutexInfo* mutexInfo, NHTTPConnection* connection, NHTTPEventArg* arg) {
    if (connection != NULL) {
        NHTTPResponse* response = NHTTPi_Connection2Response(mutexInfo, connection);

        if (response != NULL) {
            NHTTPBufferFullCallback callback = response->bufferFullCallback;

            if (callback != NULL) {
                char* buffer = arg->receive.buffer;
                int length = NHTTPi_GetVirtualContentLength(connection);

                arg->receive.buffer = callback(&buffer, &arg->receive.bufferSize, length, NHTTPi_alloc, NHTTPi_free,
                                               NHTTPGetUserParam(connection));
                if (arg->receive.buffer != NULL && buffer != NULL) {
                    arg->receive.receivedLength = 0;
                }
            }
        }
    }
    return 0;
}

// Tells the user that the request has ended.
static inline int CallDone(NHTTPMutexInfo* mutexInfo, NHTTPConnection* connection) {
    if (connection != NULL) {
        NHTTPDoneCallback callback = connection->doneCallback;

        if (callback != NULL) {
            NHTTPResponse* response = NHTTPi_Connection2Response(mutexInfo, connection);

            if (response != NULL) {
                int error = NHTTPGetConnectionError(connection);

                callback(error, response, NHTTPGetUserParam(connection));
            }
        }
    }
    return 0;
}

// 0x806A00DC: calls the functions of the user
int NHTTPi_TemplateConnectionCallback(NHTTPConnection* handle, int event, NHTTPEventArg* arg) {
    NHTTPMutexInfo* mutexInfo = NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP());
    NHTTPConnection* connection = NHTTPi_GetConnection(mutexInfo, handle);
    int result = 0;

    switch (event) {
        case NHTTP_EVENT_SEND:
            result = CallSend(mutexInfo, connection, arg);
            break;
        case NHTTP_EVENT_BUFFER_FULL:
            result = CallBufferFull(mutexInfo, connection, arg);
            break;
        case NHTTP_EVENT_RECEIVED:
            break;
        case NHTTP_EVENT_DONE:
            result = CallDone(mutexInfo, connection);
            break;
    }
    return result;
}

// 0x806A02C0: makes a request
NHTTPRequest* fn_806A02C0(const char* url, int method, char* buffer, u32 bufferSize, NHTTPDoneCallback doneCallback,
                          void* userParam, NHTTPBufferFullCallback bufferFullCallback,
                          NHTTPFreeBufferCallback freeBufferCallback) {
    NHTTPConnection* connection = fn_8069FCC8(url, method, buffer, bufferSize, NHTTPi_TemplateConnectionCallback, userParam);
    NHTTPRequest* request = NULL;

    if (connection != NULL) {
        NHTTPContext* context = NHTTPi_GetSystemInfoP();
        NHTTPMutexInfo* mutexInfo = NHTTPi_GetMutexInfoP(context);

        connection = NHTTPi_GetConnection(mutexInfo, connection);
        request = NHTTPi_Connection2Request(mutexInfo, connection);
        if (request != NULL) {
            if (request->response != NULL) {
                connection->doneCallback = doneCallback;
                request->response->bufferFullCallback = bufferFullCallback;
                request->response->freeBufferCallback = freeBufferCallback;
                return request;
            }
            NHTTP_DestroyRequest(context, request);
            NHTTPi_OmitConnectionList(mutexInfo, connection);
            NHTTPi_free(connection);
            request = NULL;
        }
    }
    return request;
}

// 0x806A0390: makes a request with a buffer that does not grow
NHTTPRequest* NHTTPCreateRequest(const char* url, int method, char* buffer, u32 bufferSize, NHTTPDoneCallback doneCallback,
                          void* userParam) {
    if (!sIsCreateRegistered) {
        OSRegisterVersion(sCreateVersion);
        sIsCreateRegistered = TRUE;
    }
    return fn_806A02C0(url, method, buffer, bufferSize, doneCallback, userParam, NULL, NULL);
}

// 0x806A0414
int NHTTPAddHeaderField(NHTTPRequest* handle, const char* name, const char* value) {
    NHTTPContext* context = NHTTPi_GetSystemInfoP();
    NHTTPRequest* request = NHTTPi_GetRequest(NHTTPi_GetMutexInfoP(context), handle);
    NHTTPBgnEndInfo* info = NHTTPi_GetBgnEndInfoP(context);

    if (request == NULL) {
        return -1;
    }
    if (request->isStarted) {
        printf("%s can be called before NHTTPStartConnection()\n", __FUNCTION__);
        return -1;
    }
    if (!NHTTP_AddHeaderField(request, info, name, value)) {
        return -1;
    }
    return 0;
}

// 0x806A04D8
int NHTTPAddPostDataAscii(NHTTPRequest* handle, const char* name, const char* value) {
    NHTTPContext* context = NHTTPi_GetSystemInfoP();
    NHTTPRequest* request = NHTTPi_GetRequest(NHTTPi_GetMutexInfoP(context), handle);
    NHTTPBgnEndInfo* info = NHTTPi_GetBgnEndInfoP(context);

    if (request == NULL) {
        return -1;
    }
    if (request->isStarted) {
        printf("%s can be called before NHTTPStartConnection()\n", __FUNCTION__);
        return -1;
    }
    if (!NHTTP_AddPostDataAscii(request, info, name, value)) {
        return -1;
    }
    return 0;
}

// Removed by the linker. Reconstructed from the name at 0x807BC780; the body is not proven.
int NHTTPAddPostDataBinary(NHTTPRequest* handle, const char* name, const char* value, int length) {
    NHTTPContext* context = NHTTPi_GetSystemInfoP();
    NHTTPRequest* request = NHTTPi_GetRequest(NHTTPi_GetMutexInfoP(context), handle);
    NHTTPBgnEndInfo* info = NHTTPi_GetBgnEndInfoP(context);

    if (request == NULL) {
        return -1;
    }
    if (request->isStarted) {
        printf("%s can be called before NHTTPStartConnection()\n", __FUNCTION__);
        return -1;
    }
    if (!NHTTPi_AddPostDataBinary(request, info, name, value, length)) {
        return -1;
    }
    return 0;
}

// Removed by the linker. Reconstructed from the name at 0x807BC798 and the text at 0x807BC7AC, and from the raw data of the
// request, which nothing else sets; the body is not proven.
int NHTTPAddPostDataRaw(NHTTPRequest* handle, const char* data, int size) {
    NHTTPRequest* request = NHTTPi_GetRequest(NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP()), handle);

    if (request == NULL) {
        return -1;
    }
    if (request->isStarted) {
        printf("%s can be called before NHTTPStartConnection()\n", __FUNCTION__);
        return -1;
    }
    if (request->postData != NULL) {
        printf("already called NHTTPAddPostDataAscii or NHTTPAddPostDataBinary (exclusive fucntion)\n");
        return -1;
    }
    request->isRawPost = TRUE;
    request->rawData = data;
    request->rawDataSize = size;
    return 0;
}

// Removed by the linker. Reconstructed from the name at 0x807BC804, and from the encoding of the request, which nothing
// else sets; the body is not proven.
int NHTTPSetPostDataEncoding(NHTTPRequest* handle, int encoding) {
    NHTTPRequest* request = NHTTPi_GetRequest(NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP()), handle);

    if (request == NULL) {
        return -1;
    }
    if (request->isStarted) {
        printf("%s can be called before NHTTPStartConnection()\n", __FUNCTION__);
        return -1;
    }
    request->postEncoding = encoding;
    return 0;
}

// 0x806A059C: starts a request, returns its id
int NHTTPSendRequestAsync(NHTTPRequest* handle) {
    NHTTPConnection* connection = NHTTPi_Request2Connection(NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP()), handle);

    if (connection != NULL && NHTTPStartConnection(connection) == 0) {
        return connection->id;
    }
    return -1;
}

// 0x806A05F8: cancels the request with the id
int NHTTPCancelRequestAsync(int id) {
    if (!NHTTP_CancelRequestAsync(NHTTPi_GetSystemInfoP(), id)) {
        return -1;
    }
    return 0;
}

// 0x806A0638: deletes an answer with its connection
void NHTTPDestroyResponse(NHTTPResponse* handle) {
    NHTTPMutexInfo* mutexInfo = NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP());
    NHTTPConnection* connection = NHTTPi_Response2Connection(mutexInfo, handle);

    if (connection != NULL) {
        if (NHTTPi_Connection2Response(mutexInfo, connection) != NULL) {
            NHTTP_DestroyResponse(mutexInfo, connection->response);
        }
        NHTTPi_OmitConnectionList(mutexInfo, connection);
        NHTTPi_free(connection);
    }
}

// 0x806A06BC: gives the received data, returns its length
int NHTTPGetBodyAll(NHTTPResponse* handle, char** buffer) {
    NHTTPConnection* connection = NHTTPi_Response2Connection(NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP()), handle);

    if (connection != NULL) {
        int bufferSize = 0;

        return NHTTPGetBodyBuffer(connection, buffer, &bufferSize);
    }
    return -1;
}

// 0x806A0724: status of an answer
int NHTTPGetResultCode(NHTTPResponse* handle) {
    NHTTPResponse* response = NHTTPi_GetResponse(NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP()), handle);

    if (response == NULL) {
        return -1;
    }
    if (response->hasHeader) {
        return response->status;
    }
    return -1;
}

// 0x806A0784
int NHTTPSetVerifyOption(NHTTPRequest* handle, u32 verifyOption) {
    NHTTPRequest* request = NHTTPi_GetRequest(NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP()), handle);

    if (request == NULL) {
        return -1;
    }
    request->verifyOption = verifyOption;
    return 0;
}

// 0x806A07E0
int NHTTPSetProxy(NHTTPRequest* handle, const char* host, int port, const char* user, const char* password) {
    char authorization[VERIFY_USER_LENGTH * 2 + 1];
    NHTTPRequest* request = NHTTPi_GetRequest(NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP()), handle);
    int length;

    if (request == NULL || host == NULL) {
        return -1;
    }
    length = NHTTPi_strlen(host);
    if (length > (int)sizeof(request->proxyHost)) {
        printf("proxy-address exceeded 256 characters\n");
        return -1;
    }
    NHTTPi_memcpy(request->proxyHost, host, length);
    request->proxyPort = port;
    if (user != NULL && password != NULL) {
        int userLength = NHTTPi_strlen(user);
        int passwordLength = NHTTPi_strlen(password);

        if (userLength > VERIFY_USER_LENGTH) {
            printf("username exceeded 32 characters\n");
            return -1;
        }
        if (passwordLength > VERIFY_USER_LENGTH) {
            printf("password exceeded 32 characters\n");
            return -1;
        }
        NHTTPi_memclr(authorization, sizeof(authorization));
        NHTTPi_memcpy(authorization, user, userLength);
        NHTTPi_memcpy(&authorization[userLength], ":", 1);
        NHTTPi_memcpy(&authorization[userLength + 1], password, passwordLength);
        request->proxyAuthorizationLength = NHTTPi_Base64Encode(request->proxyAuthorization, authorization);
    }
    request->useProxy = TRUE;
    return 0;
}

// 0x806A0950: uses the proxy of the settings of the console
int NHTTPSetProxyDefault(NHTTPRequest* handle) {
    NHTTPContext* context = NHTTPi_GetSystemInfoP();
    NHTTPRequest* request = NHTTPi_GetRequest(NHTTPi_GetMutexInfoP(context), handle);
    NHTTPBgnEndInfo* info = NHTTPi_GetBgnEndInfoP(context);
    NCDProxyConfig* proxy = request->isHttps ? &info->ipConfig.mProxy.mHttps : &info->ipConfig.mProxy.mHttp;

    if (proxy->mIsUsed == 1) {
        const char* user = NULL;
        const char* password = NULL;
        int result;

        if (proxy->mHasUser == 1) {
            user = proxy->mUser;
            password = proxy->mPassword;
        }
        OSReport("Using proxy server %s:%d (%s/%s).\n", proxy->mHost, proxy->mPort, user != NULL ? user : "[no-auth]",
                 password != NULL ? password : "[no-auth]");
        result = NHTTPSetProxy(request, proxy->mHost, proxy->mPort, user, password);
        if (result < 0) {
            OSReport("NHTTPSetProxy failed.(%d)\n", result);
            OSPanic("d_nhttp.c", 988, "NHTTPSetProxy");
        } else {
            return 0;
        }
    }
    return -1;
}

// Removed by the linker. Reconstructed from the name at 0x807BC8F8; the body is not proven.
int NHTTPDisableVerifyOptionForDebug(NHTTPRequest* handle, u32 verifyOption) {
    NHTTPRequest* request = NHTTPi_GetRequest(NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP()), handle);

    if (request == NULL) {
        return -1;
    }
    if (request->isStarted) {
        printf("%s can be called before NHTTPStartConnection()\n", __FUNCTION__);
        return -1;
    }
    request->verifyOption &= ~verifyOption;
    return 0;
}

// 0x806A0A78: uses the root certificate of the console
int NHTTPSetRootCADefault(NHTTPRequest* handle) {
    NHTTPRequest* request = NHTTPi_GetRequest(NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP()), handle);
    int result;

    if (request == NULL) {
        result = -1;
    } else {
        request->builtinRootCa = 0;
        request->rootCa = NULL;
        request->rootCaSize = 0;
        result = 0;
    }
    return result;
}

// 0x806A0AD8: uses the client certificate of the console
int NHTTPSetClientCertDefault(NHTTPRequest* handle) {
    NHTTPRequest* request = NHTTPi_GetRequest(NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP()), handle);
    int result;

    if (request == NULL) {
        result = -1;
    } else {
        request->builtinClientCert = 0;
        request->useBuiltinClientCert = 1;
        request->clientCert = NULL;
        request->clientCertSize = 0;
        request->clientKey = NULL;
        request->clientKeySize = 0;
        result = 0;
    }
    return result;
}

