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
int fn_8069FFF8(NHTTPAllocFunc alloc, NHTTPFreeFunc free, int priority) {
    NHTTPContext* context = fn_806A11D4();

    if (!sIsRegistered) {
        OSRegisterVersion(sVersion);
        sIsRegistered = TRUE;
    }
    return fn_8069A1B8(context, alloc, free, priority) ? 0 : -1;
}

// 0x806A0084: ends the library
void fn_806A0084(NHTTPCallback callback) {
    fn_8069A348(fn_806A11D4(), callback);
}

// 0x806A00B8: last error of SSL
int fn_806A00B8(void) {
    return fn_8069A1B0(&fn_806A11D4()->bgnEndInfo);
}

// Asks the user for data of a POST.
static inline int CallSend(NHTTPMutexInfo* mutexInfo, NHTTPConnection* connection, NHTTPEventArg* arg) {
    if (connection != NULL) {
        NHTTPRequest* request = fn_806A0D34(mutexInfo, connection);

        if (request != NULL) {
            NHTTPSendCallback callback = request->sendCallback;

            if (callback != NULL) {
                return callback(arg->send.name, &arg->send.data, &arg->send.size, arg->send.offset,
                                fn_8069FF38(connection));
            }
        }
    }
    return -1;
}

// Asks the user for a new buffer.
static inline int CallBufferFull(NHTTPMutexInfo* mutexInfo, NHTTPConnection* connection, NHTTPEventArg* arg) {
    if (connection != NULL) {
        NHTTPResponse* response = fn_806A0D6C(mutexInfo, connection);

        if (response != NULL) {
            NHTTPBufferFullCallback callback = response->bufferFullCallback;

            if (callback != NULL) {
                char* buffer = arg->receive.buffer;
                int length = fn_806A1270(connection);

                arg->receive.buffer = callback(&buffer, &arg->receive.bufferSize, length, fn_8069A100, fn_8069A15C,
                                               fn_8069FF38(connection));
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
            NHTTPResponse* response = fn_806A0D6C(mutexInfo, connection);

            if (response != NULL) {
                int error = fn_8069FFAC(connection);

                callback(error, response, fn_8069FF38(connection));
            }
        }
    }
    return 0;
}

// 0x806A00DC: calls the functions of the user
int fn_806A00DC(NHTTPConnection* handle, int event, NHTTPEventArg* arg) {
    NHTTPMutexInfo* mutexInfo = fn_806A1258(fn_806A11D4());
    NHTTPConnection* connection = fn_806A0DB4(mutexInfo, handle);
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
    NHTTPConnection* connection = fn_8069FCC8(url, method, buffer, bufferSize, fn_806A00DC, userParam);
    NHTTPRequest* request = NULL;

    if (connection != NULL) {
        NHTTPContext* context = fn_806A11D4();
        NHTTPMutexInfo* mutexInfo = fn_806A1258(context);

        connection = fn_806A0DB4(mutexInfo, connection);
        request = fn_806A0D34(mutexInfo, connection);
        if (request != NULL) {
            if (request->response != NULL) {
                connection->doneCallback = doneCallback;
                request->response->bufferFullCallback = bufferFullCallback;
                request->response->freeBufferCallback = freeBufferCallback;
                return request;
            }
            fn_8069B8AC(context, request);
            fn_806A0D04(mutexInfo, connection);
            fn_8069A15C(connection);
            request = NULL;
        }
    }
    return request;
}

// 0x806A0390: makes a request with a buffer that does not grow
NHTTPRequest* fn_806A0390(const char* url, int method, char* buffer, u32 bufferSize, NHTTPDoneCallback doneCallback,
                          void* userParam) {
    if (!sIsCreateRegistered) {
        OSRegisterVersion(sCreateVersion);
        sIsCreateRegistered = TRUE;
    }
    return fn_806A02C0(url, method, buffer, bufferSize, doneCallback, userParam, NULL, NULL);
}

// 0x806A0414
int NHTTPAddHeaderField(NHTTPRequest* handle, const char* name, const char* value) {
    NHTTPContext* context = fn_806A11D4();
    NHTTPRequest* request = fn_806A0DBC(fn_806A1258(context), handle);
    NHTTPBgnEndInfo* info = fn_806A123C(context);

    if (request == NULL) {
        return -1;
    }
    if (request->isStarted) {
        printf("%s can be called before NHTTPStartConnection()\n", __FUNCTION__);
        return -1;
    }
    if (!fn_8069A5BC(request, info, name, value)) {
        return -1;
    }
    return 0;
}

// 0x806A04D8
int NHTTPAddPostDataAscii(NHTTPRequest* handle, const char* name, const char* value) {
    NHTTPContext* context = fn_806A11D4();
    NHTTPRequest* request = fn_806A0DBC(fn_806A1258(context), handle);
    NHTTPBgnEndInfo* info = fn_806A123C(context);

    if (request == NULL) {
        return -1;
    }
    if (request->isStarted) {
        printf("%s can be called before NHTTPStartConnection()\n", __FUNCTION__);
        return -1;
    }
    if (!fn_8069A5DC(request, info, name, value)) {
        return -1;
    }
    return 0;
}

// Removed by the linker. Reconstructed from the name at 0x807BC780; the body is not proven.
int NHTTPAddPostDataBinary(NHTTPRequest* handle, const char* name, const char* value, int length) {
    NHTTPContext* context = fn_806A11D4();
    NHTTPRequest* request = fn_806A0DBC(fn_806A1258(context), handle);
    NHTTPBgnEndInfo* info = fn_806A123C(context);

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
    NHTTPRequest* request = fn_806A0DBC(fn_806A1258(fn_806A11D4()), handle);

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
    NHTTPRequest* request = fn_806A0DBC(fn_806A1258(fn_806A11D4()), handle);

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
int fn_806A059C(NHTTPRequest* handle) {
    NHTTPConnection* connection = fn_806A0DA4(fn_806A1258(fn_806A11D4()), handle);

    if (connection != NULL && fn_8069FE10(connection) == 0) {
        return connection->id;
    }
    return -1;
}

// 0x806A05F8: cancels the request with the id
int fn_806A05F8(int id) {
    if (!fn_8069BB48(fn_806A11D4(), id)) {
        return -1;
    }
    return 0;
}

// 0x806A0638: deletes an answer with its connection
void fn_806A0638(NHTTPResponse* handle) {
    NHTTPMutexInfo* mutexInfo = fn_806A1258(fn_806A11D4());
    NHTTPConnection* connection = fn_806A0DAC(mutexInfo, handle);

    if (connection != NULL) {
        if (fn_806A0D6C(mutexInfo, connection) != NULL) {
            fn_8069BCB4(mutexInfo, connection->response);
        }
        fn_806A0D04(mutexInfo, connection);
        fn_8069A15C(connection);
    }
}

// 0x806A06BC: gives the received data, returns its length
int fn_806A06BC(NHTTPResponse* handle, char** buffer) {
    NHTTPConnection* connection = fn_806A0DAC(fn_806A1258(fn_806A11D4()), handle);

    if (connection != NULL) {
        int bufferSize = 0;

        return fn_8069FE9C(connection, buffer, &bufferSize);
    }
    return -1;
}

// 0x806A0724: status of an answer
int fn_806A0724(NHTTPResponse* handle) {
    NHTTPResponse* response = fn_806A0E00(fn_806A1258(fn_806A11D4()), handle);

    if (response == NULL) {
        return -1;
    }
    if (response->hasHeader) {
        return response->status;
    }
    return -1;
}

// 0x806A0784
int fn_806A0784(NHTTPRequest* handle, u32 verifyOption) {
    NHTTPRequest* request = fn_806A0DBC(fn_806A1258(fn_806A11D4()), handle);

    if (request == NULL) {
        return -1;
    }
    request->verifyOption = verifyOption;
    return 0;
}

// 0x806A07E0
int NHTTPSetProxy(NHTTPRequest* handle, const char* host, int port, const char* user, const char* password) {
    char authorization[VERIFY_USER_LENGTH * 2 + 1];
    NHTTPRequest* request = fn_806A0DBC(fn_806A1258(fn_806A11D4()), handle);
    int length;

    if (request == NULL || host == NULL) {
        return -1;
    }
    length = fn_8069C7B4(host);
    if (length > (int)sizeof(request->proxyHost)) {
        printf("proxy-address exceeded 256 characters\n");
        return -1;
    }
    fn_8069C7B0(request->proxyHost, host, length);
    request->proxyPort = port;
    if (user != NULL && password != NULL) {
        int userLength = fn_8069C7B4(user);
        int passwordLength = fn_8069C7B4(password);

        if (userLength > VERIFY_USER_LENGTH) {
            printf("username exceeded 32 characters\n");
            return -1;
        }
        if (passwordLength > VERIFY_USER_LENGTH) {
            printf("password exceeded 32 characters\n");
            return -1;
        }
        fn_8069C7BC(authorization, sizeof(authorization));
        fn_8069C7B0(authorization, user, userLength);
        fn_8069C7B0(&authorization[userLength], ":", 1);
        fn_8069C7B0(&authorization[userLength + 1], password, passwordLength);
        request->proxyAuthorizationLength = fn_8069CF48(request->proxyAuthorization, authorization);
    }
    request->useProxy = TRUE;
    return 0;
}

// 0x806A0950: uses the proxy of the settings of the console
int fn_806A0950(NHTTPRequest* handle) {
    NHTTPContext* context = fn_806A11D4();
    NHTTPRequest* request = fn_806A0DBC(fn_806A1258(context), handle);
    NHTTPBgnEndInfo* info = fn_806A123C(context);
    NCDProxyConfig* proxy = request->isHttps ? &info->ipConfig.httpsProxy : &info->ipConfig.httpProxy;

    if (proxy->isUsed == 1) {
        const char* user = NULL;
        const char* password = NULL;
        int result;

        if (proxy->hasUser == 1) {
            user = proxy->user;
            password = proxy->password;
        }
        OSReport("Using proxy server %s:%d (%s/%s).\n", proxy->host, proxy->port, user != NULL ? user : "[no-auth]",
                 password != NULL ? password : "[no-auth]");
        result = NHTTPSetProxy(request, proxy->host, proxy->port, user, password);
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
    NHTTPRequest* request = fn_806A0DBC(fn_806A1258(fn_806A11D4()), handle);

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
int fn_806A0A78(NHTTPRequest* handle) {
    NHTTPRequest* request = fn_806A0DBC(fn_806A1258(fn_806A11D4()), handle);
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
int fn_806A0AD8(NHTTPRequest* handle) {
    NHTTPRequest* request = fn_806A0DBC(fn_806A1258(fn_806A11D4()), handle);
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

