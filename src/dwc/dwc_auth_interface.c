#include "dwc/dwc_auth_interface.h"

#include "dwc/dwc_common.h"
#include "dwc/dwc_console.h"

#include <macros.h>
#include <revolution/OS.h>
#include <revolution/SC.h>
#include <revolution/NAND.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

#define TIMEOUT 30000 // ms
#define NAND_RETRY_MAX 5
#define HTTP_RETRY_MAX 3
#define POST_VALUE_SIZE 0x800
#define SLEEP_MSEC(msec) OSSleepTicks(OS_MSEC_TO_TICKS((s64)(msec)))

// Results that the module makes itself; the server's codes are added to a base.
#define RESULT_NONE 0
#define RESULT_OK 1
#define RESULT_CANCELED 2
#define RESULT_SERVER_ERROR -20000
#define RESULT_NETWORK_ERROR -20100
#define RESULT_NO_RETURN_CODE -20101
#define RESULT_HTTP_ERROR -23000
#define RESULT_NAND_ERROR -29000
#define RESULT_NAND_CORRUPT -29001
#define RESULT_PROF_MAINTENANCE -33001

typedef enum AuthState {
    STATE_NONE,
    STATE_START,
    STATE_OPEN_READ_WAIT,
    STATE_READ,
    STATE_READ_WAIT,
    STATE_CLOSE_READ,
    STATE_CLOSE_READ_WAIT,
    STATE_DELETE,
    STATE_DELETE_WAIT,
    STATE_CREATE_ACCOUNT,
    STATE_CREATE_ACCOUNT_WAIT,
    STATE_CREATE,
    STATE_CREATE_WAIT,
    STATE_OPEN_WRITE,
    STATE_OPEN_WRITE_WAIT,
    STATE_WRITE,
    STATE_WRITE_WAIT,
    STATE_CLOSE,
    STATE_CLOSE_WAIT,
    STATE_LOGIN,
    STATE_LOGIN_WAIT,
    STATE_CANCEL,
    STATE_CANCEL_WAIT,
    STATE_CLEANUP,
    STATE_CLEANUP_WAIT,
    STATE_END,
    STATE_FINISHED,
    STATE_INVALID
} AuthState;

typedef enum AuthRequestType {
    REQUEST_CREATE_ACCOUNT,
    REQUEST_LOGIN,
    REQUEST_SERVICE_LOCATOR,
    REQUEST_PROF
} AuthRequestType;

// Network settings of the console
typedef struct NCDIfConfig {
    /* 0x000 */ u8 mMedia;
    /* 0x001 */ u8 mUnk001[3];
    /* 0x004 */ u8 mConfigMethod;
    /* 0x005 */ u8 mUnk005[0x159];
} NCDIfConfig;

typedef struct NHTTPRequest NHTTPRequest;
typedef struct NHTTPResponse NHTTPResponse;
typedef void* (*NHTTPAlloc)(u32 size, int align);
typedef void (*NHTTPFree)(void* buffer);
typedef void (*NHTTPCallback)(int error, NHTTPResponse* response, void* param);

// 0x5B30 bytes
typedef struct AuthWork {
    /* 0x0000 */ u8 mUnk0000[0x4000];
    /* 0x4000 */ NCDIfConfig mIfConfig;
    /* 0x415E */ wchar_t mPlayerName[26];
    /* 0x4192 */ char mPlayerId[12];
    /* 0x419E */ char mService[6];
    /* 0x41A4 */ const void* mWords;
    /* 0x41A8 */ int mWordsSize;
    /* 0x41AC */ BOOL mHasUserId;
    /* 0x41B0 */ char mRegion[2];
    /* 0x41B2 */ char mReceiveBuffer[0x1000];
    /* 0x51B2 */ char mPostBuffer[0x802];
    /* 0x59B4 */ int mRetry;
    /* 0x59B8 */ BOOL mNandDone;
    /* 0x59BC */ s32 mNandResult;
    /* 0x59C0 */ BOOL mAbort;
    /* 0x59C4 */ int mRequestId;
    /* 0x59C8 */ int mRequestType;
    /* 0x59CC */ NANDCommandBlock mCommandBlock;
    /* 0x5A88 */ NANDFileInfo mFileInfo;
    /* 0x5B14 */ DWCAuthAlloc mAlloc;
    /* 0x5B18 */ DWCAuthFree mFree;
    /* 0x5B20 */ s64 mStartTime;
    /* 0x5B28 */ u64 mUserId;
} AuthWork;

// 0x1D0 bytes
typedef struct AuthResult {
    /* 0x000 */ volatile int mResult;
    /* 0x004 */ char mToken[301];
    /* 0x131 */ char mChallenge[74];
    /* 0x17B */ char mLocator[53];
    /* 0x1B0 */ u64 mUserId;
    /* 0x1B8 */ int mUnk1B8;
    /* 0x1C0 */ s64 mTimeDifference;
    /* 0x1C8 */ NHTTPResponse* mResponse;
} AuthResult;

// 0x174 bytes
typedef struct ServiceLocatorResult {
    /* 0x00 */ BOOL mStatus;
    /* 0x04 */ char mHost[0x41];
    /* 0x45 */ char mToken[0x12F];
} ServiceLocatorResult;

// File with the user id
typedef struct UserIdFile {
    /* 0x00 */ u64 mUserId;
    /* 0x08 */ u8 mReserved[0x18];
} UserIdFile;

// NCD and NHTTP libraries
int NCDGetCurrentIfConfig(NCDIfConfig* config);
int NHTTPStartup(NHTTPAlloc alloc, NHTTPFree free, int priority);
void NHTTPCleanupAsync(void (*callback)(void));
int NHTTPSSLGetError(void);
NHTTPRequest* NHTTPCreateRequest(const char* url, int method, char* buffer, u32 size, NHTTPCallback callback, void* param);
int NHTTPAddHeaderField(NHTTPRequest* request, const char* name, const char* value);
int NHTTPAddPostDataAscii(NHTTPRequest* request, const char* name, const char* value);
int NHTTPSendRequestAsync(NHTTPRequest* request);
void NHTTPCancelRequestAsync(int requestId);
void NHTTPDestroyResponse(NHTTPResponse* response);
int NHTTPGetBodyAll(NHTTPResponse* response, char** body);
int NHTTPGetResultCode(NHTTPResponse* response);
int NHTTPSetVerifyOption(NHTTPRequest* request, int option);
int NHTTPSetProxyDefault(NHTTPRequest* request);
int NHTTPSetRootCADefault(NHTTPRequest* request);
int NHTTPSetClientCertDefault(NHTTPRequest* request);

// Hardware address of the console
void NETGetWirelessMacAddress(u8* address);

static AuthResult sAuthResult;
static ServiceLocatorResult sServiceResult;
static UserIdFile sUserIdFile ALIGN(32);
static AuthWork* sWork;
static volatile int sState;
static int sServer;
static BOOL sUseGivenUserId;
static DWCProfResult sProfResult;

static const char* sUserIdPath = "/shared2/DWC_AUTHDATA";

static const char* sAuthUrls[] = {
    "https://naswii.test.nintendowifi.net/ac",
    "https://naswii.nintendowifi.net/ac",
    "https://naswii.dev.nintendowifi.net/ac",
};

static const char* sProfUrls[] = {
    "https://naswii.test.nintendowifi.net/pr",
    "https://naswii.nintendowifi.net/pr",
    "https://naswii.dev.nintendowifi.net/pr",
};

static void* nhttp_alloc(u32 size, int align);
static void nhttp_free(void* buffer);
static void nand_callback(s32 result, NANDCommandBlock* block);
static void DWCi_Auth_SendRequest(int type, const wchar_t* playerName, const char* playerId, u64 userId);
static char* DWCi_Auth_GetHost(void);
static void DWCi_Auth_HandleResponse(int error, NHTTPResponse* response, void* param);
static void DWCi_Auth_EndProcess(void);
static void DWCi_Auth_HandleNandResult(int nextState, int retryState, int noExistsState, int accessState);

static void DWCi_Auth_DestroyResponse(void) {
    if (sAuthResult.mResponse != NULL) {
        DWC_Printf(DWC_AUTH, "NHTTPDestroyResponse()\n");
        NHTTPDestroyResponse(sAuthResult.mResponse);
        sAuthResult.mResponse = NULL;
    }
}

BOOL DWCi_Auth_InitInterface(int server) {
    memset(&sAuthResult, 0, sizeof(sAuthResult));
    memset(&sServiceResult, 0, sizeof(sServiceResult));
    memset(&sUserIdFile, 0, sizeof(sUserIdFile));
    sWork = NULL;
    sState = STATE_NONE;
    sServer = server;
    sAuthResult.mUnk1B8 = 0;
    sUseGivenUserId = FALSE;
    return TRUE;
}

int DWCi_Auth_GetServer(void) {
    return sServer;
}

BOOL DWCi_Auth_StartAuthentication(const wchar_t* playerName, const char* playerId, u64 userId, DWCAuthAlloc alloc, DWCAuthFree free) {
    int error;

    if (sState != STATE_NONE && sState != STATE_FINISHED) {
        DWC_Printf(DWC_AUTH, " auth is processing\n");
        return FALSE;
    }

    sWork = alloc(0, sizeof(AuthWork));
    if (sWork == NULL) {
        DWC_Printf(DWC_AUTH, " memory shortage\n");
        return FALSE;
    }

    memset(sWork, 0, sizeof(AuthWork));
    sWork->mAlloc = alloc;
    sWork->mFree = free;

    error = NCDGetCurrentIfConfig(&sWork->mIfConfig);
    if (error != 0) {
        DWC_Printf(DWC_AUTH, " NCDGetCurrentIfConfig failed.[%d]\n", error);
    } else if (NHTTPStartup(nhttp_alloc, nhttp_free, 17) < 0) {
        DWC_Printf(DWC_AUTH, " failed to start NHTTP\n");
    } else {
        wcsncpy(sWork->mPlayerName, playerName, 26);
        strncpy(sWork->mPlayerId, playerId, sizeof(sWork->mPlayerId));
        sWork->mRequestType = REQUEST_LOGIN;
        memset(&sAuthResult, 0, sizeof(sAuthResult));
        sAuthResult.mUnk1B8 = 0;
        sWork->mUserId = userId;
        sState = STATE_START;
        return TRUE;
    }

    sWork->mFree(0, sWork, 0);
    return FALSE;
}

BOOL DWCi_Auth_Prof_StartAuthentication(const void* words, int size, char region, DWCAuthAlloc alloc, DWCAuthFree free) {
    memset(&sProfResult, 0, sizeof(sProfResult));
    sProfResult.mError = FALSE;

    DWCi_Auth_StartAuthentication(L"", "", 0, alloc, free);
    sWork->mWords = words;
    sWork->mWordsSize = size;
    sWork->mRegion[0] = region;
    sWork->mRegion[1] = '\0';
    sWork->mRequestType = REQUEST_PROF;
    if (sUserIdFile.mUserId == 0) {
        sWork->mHasUserId = FALSE;
    } else {
        sWork->mHasUserId = TRUE;
    }
    return TRUE;
}

void DWCi_Auth_AbortAuthentication(void) {
    BOOL busy;

    while (sState == STATE_CLEANUP_WAIT) {
        SLEEP_MSEC(1);
        DWC_Printf(DWC_AUTH, "wait()\n");
    }

    if (DWCi_Auth_IsFinished()) {
        sAuthResult.mResult = RESULT_NETWORK_ERROR;
        return;
    }

    if (sWork == NULL) {
        return;
    }

    sWork->mAbort = TRUE;

    // the access to the file must end first
    busy = TRUE;
    while (busy) {
        switch (sState) {
            case STATE_OPEN_READ_WAIT:
            case STATE_READ:
            case STATE_READ_WAIT:
            case STATE_CLOSE_READ:
            case STATE_CLOSE_READ_WAIT:
            case STATE_DELETE:
            case STATE_DELETE_WAIT:
            case STATE_CREATE:
            case STATE_OPEN_WRITE:
            case STATE_WRITE:
            case STATE_WRITE_WAIT:
            case STATE_CLOSE:
            case STATE_CLOSE_WAIT:
                DWCi_Auth_ProcessAuthentication();
                SLEEP_MSEC(1);
                break;
            default:
                busy = FALSE;
                break;
        }
    }

    if (sState == STATE_LOGIN_WAIT) {
        NHTTPCancelRequestAsync(sWork->mRequestId);
        while (TRUE) {
            if (sAuthResult.mResult != RESULT_NONE) {
                break;
            }
            SLEEP_MSEC(1);
        }
    }

    DWCi_Auth_DestroyResponse();

    if (sState != STATE_NONE && sState != STATE_CLEANUP_WAIT && sState != STATE_END && sState != STATE_FINISHED) {
        sState = STATE_CLEANUP_WAIT;
        NHTTPCleanupAsync(DWCi_Auth_EndProcess);
        while (sState == STATE_CLEANUP_WAIT) {
            SLEEP_MSEC(1);
        }
    }

    sState = STATE_FINISHED;
    sAuthResult.mResult = RESULT_NETWORK_ERROR;
}

void DWCi_Auth_ProcessAuthentication(void) {
    switch (sState) {
        case STATE_START:
            if (sWork->mRequestType == REQUEST_PROF) {
                sState = STATE_LOGIN;
                break;
            }
            if (sUserIdFile.mUserId != 0) {
                sState = STATE_LOGIN;
                break;
            }
            NANDPrivateOpenAsync(sUserIdPath, &sWork->mFileInfo, NAND_ACCESS_READ, nand_callback, &sWork->mCommandBlock);
            sState = STATE_OPEN_READ_WAIT;
            break;
        case STATE_OPEN_READ_WAIT:
            if (sWork->mNandDone) {
                DWCi_Auth_HandleNandResult(STATE_READ, STATE_START, STATE_CREATE_ACCOUNT, STATE_DELETE);
            }
            break;
        case STATE_READ:
            NANDReadAsync(&sWork->mFileInfo, &sUserIdFile, sizeof(sUserIdFile), nand_callback, &sWork->mCommandBlock);
            sState = STATE_READ_WAIT;
            break;
        case STATE_READ_WAIT:
            if (sWork->mNandDone) {
                if (sWork->mNandResult == sizeof(sUserIdFile)) {
                    DWC_Printf(DWC_AUTH, " read userid = %llu\n", sUserIdFile.mUserId);
                    sWork->mNandResult = NAND_RESULT_OK;
                } else if (sWork->mNandResult >= 0) {
                    DWC_Printf(DWC_AUTH, " illegal size userid read = %d\n", sWork->mNandResult);
                    sWork->mNandResult = NAND_RESULT_ACCESS;
                }
                DWCi_Auth_HandleNandResult(STATE_CLOSE, STATE_READ, STATE_INVALID, STATE_CLOSE_READ);
            }
            break;
        case STATE_CLOSE_READ:
            NANDCloseAsync(&sWork->mFileInfo, nand_callback, &sWork->mCommandBlock);
            sState = STATE_CLOSE_READ_WAIT;
            break;
        case STATE_CLOSE_READ_WAIT:
            if (sWork->mNandDone) {
                DWCi_Auth_HandleNandResult(STATE_DELETE, STATE_CLOSE_READ, STATE_INVALID, STATE_INVALID);
            }
            break;
        case STATE_DELETE:
            NANDPrivateDeleteAsync(sUserIdPath, nand_callback, &sWork->mCommandBlock);
            sState = STATE_DELETE_WAIT;
            break;
        case STATE_DELETE_WAIT:
            if (sWork->mNandDone) {
                if (sWork->mNandResult == NAND_RESULT_OK) {
                    DWC_Printf(DWC_AUTH, " delete illegal userid.\n");
                }
                DWCi_Auth_HandleNandResult(STATE_CREATE_ACCOUNT, STATE_DELETE, STATE_CREATE_ACCOUNT, STATE_INVALID);
            }
            break;
        case STATE_CREATE_ACCOUNT:
            DWCi_Auth_SendRequest(REQUEST_CREATE_ACCOUNT, NULL, NULL, 0);
            sWork->mStartTime = OSGetTime();
            sState = STATE_CREATE_ACCOUNT_WAIT;
            break;
        case STATE_CREATE_ACCOUNT_WAIT:
            if (sAuthResult.mResult == RESULT_OK) {
                sState = STATE_CREATE;
                break;
            }
            if (sAuthResult.mResult >= -20999 && sAuthResult.mResult <= -20102) {
                sState = STATE_CLEANUP;
                break;
            }
            if (sAuthResult.mResult < 0) {
                sWork->mRetry++;
                if (sWork->mRetry < HTTP_RETRY_MAX) {
                    sState = STATE_CREATE_ACCOUNT;
                } else {
                    sState = STATE_CLEANUP;
                }
                break;
            }
            if (OS_TICKS_TO_MSEC(OSGetTime() - sWork->mStartTime) > TIMEOUT) {
                DWC_Printf(DWC_AUTH, " acctcreate timeout.\n");
                sState = STATE_CANCEL;
            }
            break;
        case STATE_CREATE:
            NANDPrivateCreateAsync(sUserIdPath, NAND_PERM_RWALL, 0, nand_callback, &sWork->mCommandBlock);
            sState = STATE_CREATE_WAIT;
            break;
        case STATE_CREATE_WAIT:
            if (sWork->mNandDone) {
                DWCi_Auth_HandleNandResult(STATE_OPEN_WRITE, STATE_CREATE, STATE_INVALID, STATE_INVALID);
            }
            break;
        case STATE_OPEN_WRITE:
            NANDPrivateOpenAsync(sUserIdPath, &sWork->mFileInfo, NAND_ACCESS_WRITE, nand_callback,
                                 &sWork->mCommandBlock);
            sState = STATE_OPEN_WRITE_WAIT;
            break;
        case STATE_OPEN_WRITE_WAIT:
            if (sWork->mNandDone) {
                DWCi_Auth_HandleNandResult(STATE_WRITE, STATE_OPEN_WRITE, STATE_INVALID, STATE_INVALID);
            }
            break;
        case STATE_WRITE:
            NANDWriteAsync(&sWork->mFileInfo, &sUserIdFile, sizeof(sUserIdFile), nand_callback, &sWork->mCommandBlock);
            sState = STATE_WRITE_WAIT;
            break;
        case STATE_WRITE_WAIT:
            if (sWork->mNandDone) {
                if (sWork->mNandResult == sizeof(sUserIdFile)) {
                    sWork->mNandResult = NAND_RESULT_OK;
                } else {
                    DWC_Printf(DWC_AUTH, " illegal size userid write = %d\n", sWork->mNandResult);
                    sWork->mNandResult = NAND_RESULT_ACCESS;
                }
                DWCi_Auth_HandleNandResult(STATE_CLOSE, STATE_WRITE, STATE_INVALID, STATE_INVALID);
            }
            break;
        case STATE_CLOSE:
            NANDCloseAsync(&sWork->mFileInfo, nand_callback, &sWork->mCommandBlock);
            sState = STATE_CLOSE_WAIT;
            break;
        case STATE_CLOSE_WAIT:
            if (sWork->mNandDone) {
                DWCi_Auth_HandleNandResult(STATE_LOGIN, STATE_CLOSE, STATE_INVALID, STATE_INVALID);
            }
            break;
        case STATE_LOGIN:
            if (sUseGivenUserId) {
                DWCi_Auth_SendRequest(sWork->mRequestType, sWork->mPlayerName, sWork->mPlayerId, sWork->mUserId);
            } else {
                DWCi_Auth_SendRequest(sWork->mRequestType, sWork->mPlayerName, sWork->mPlayerId, sUserIdFile.mUserId);
            }
            sWork->mStartTime = OSGetTime();
            sState = STATE_LOGIN_WAIT;
            break;
        case STATE_LOGIN_WAIT:
            if (sAuthResult.mResult == RESULT_OK) {
                sState = STATE_CLEANUP;
                break;
            }
            if (sAuthResult.mResult >= -20999 && sAuthResult.mResult <= -20102) {
                sState = STATE_CLEANUP;
                break;
            }
            if (sAuthResult.mResult < 0) {
                sWork->mRetry++;
                if (sWork->mRetry < HTTP_RETRY_MAX) {
                    sState = STATE_LOGIN;
                } else {
                    sState = STATE_CLEANUP;
                }
                break;
            }
            if (OS_TICKS_TO_MSEC(OSGetTime() - sWork->mStartTime) > TIMEOUT) {
                DWC_Printf(DWC_AUTH, " login timeout.\n");
                sState = STATE_CANCEL;
            }
            break;
        case STATE_CANCEL:
            sState = STATE_CANCEL_WAIT;
            NHTTPCancelRequestAsync(sWork->mRequestId);
            break;
        case STATE_CANCEL_WAIT:
            if (sAuthResult.mResult != RESULT_NONE) {
                sAuthResult.mResult = RESULT_NETWORK_ERROR;
                sState = STATE_CLEANUP;
            }
            break;
        case STATE_CLEANUP:
            sState = STATE_CLEANUP_WAIT;
            DWCi_Auth_DestroyResponse();
            NHTTPCleanupAsync(DWCi_Auth_EndProcess);
            break;
        case STATE_CLEANUP_WAIT:
        case STATE_END:
        case STATE_FINISHED:
            break;
    }
}

BOOL DWCi_Auth_IsFinished(void) {
    if (sState == STATE_END) {
        sState = STATE_FINISHED;
        return TRUE;
    }

    if (sState == STATE_NONE || sState == STATE_FINISHED) {
        return TRUE;
    }

    return FALSE;
}

BOOL DWCi_Auth_IsSucceeded(void) {
    return sAuthResult.mResult == RESULT_OK;
}

int DWCi_Auth_GetErrorCode(void) {
    return sAuthResult.mResult;
}

void DWCi_Auth_GetGameSpyToken(char* authToken, char* partnerChallenge) {
    strcpy(authToken, sAuthResult.mToken);
    strcpy(partnerChallenge, sAuthResult.mChallenge);
}

void fn_806D1660(void) {}

u64 DWCi_Auth_GetConsoleUserId(void) {
    return sUserIdFile.mUserId;
}

BOOL fn_806D1690(void) {
    return TRUE;
}

int DWCi_Auth_GetIngamesnCheckResult(void) {
    return sAuthResult.mUnk1B8;
}

DWCProfResult* fn_806D16B0(void) {
    return &sProfResult;
}

static void* nhttp_alloc(u32 size, int align) {
    return sWork->mAlloc(13, size);
}

static void nhttp_free(void* buffer) {
    sWork->mFree(13, buffer, 0);
}

static void nand_callback(s32 result, NANDCommandBlock* block) {
    sWork->mNandDone = TRUE;
    sWork->mNandResult = result;
}

// Adds a field to a request in base 64; the buffer moves on to its free rest.
#define ADD_POST_DATA(request, name, value, size, buffer)                                                            \
    {                                                                                                                \
        char* encoded = buffer;                                                                                      \
        int length = DWC_Base64Encode(value, size, encoded, POST_VALUE_SIZE);                                             \
        encoded[length] = '\0';                                                                                      \
        buffer += length + 1;                                                                                        \
        NHTTPAddPostDataAscii(request, name, encoded);                                                                         \
    }

#define ADD_POST_STRING(request, name, value, buffer)                                                                \
    {                                                                                                                \
        const char* string = value;                                                                                  \
        ADD_POST_DATA(request, name, string, strlen(string), buffer);                                                \
    }

static void DWCi_Auth_SendRequest(int type, const wchar_t* playerName, const char* playerId, u64 userId) {
    char text[256];
    char homeDir[64];
    OSCalendarTime calendar;
    u8 address[6];
    NANDStatus status;
    u32 serial;
    char* buffer = sWork->mPostBuffer;
    const char* url;
    const char* productCode;
    NHTTPRequest* request;
    s32 error;

    if (sWork->mRequestType != REQUEST_PROF) {
        url = sAuthUrls[sServer];
    } else {
        url = sProfUrls[sServer];
    }
    DWC_Printf(DWC_AUTH, " url = %s\n", url);

    request = NHTTPCreateRequest(url, 1, sWork->mReceiveBuffer, sizeof(sWork->mReceiveBuffer), DWCi_Auth_HandleResponse, NULL);
    if (NHTTPSetRootCADefault(request) != 0) {
        OSPanic("dwc_auth_interface.c", 1047, "\tDWC Auth: failed to set RootCA\n");
    }
    if (NHTTPSetClientCertDefault(request) != 0) {
        OSPanic("dwc_auth_interface.c", 1051, "\tDWC Auth: failed to set ClientCert\n");
    }
    NHTTPSetProxyDefault(request);
    NHTTPSetVerifyOption(request, 2);
    NHTTPAddHeaderField(request, "User-Agent", "RVL SDK/1.0");

    NHTTPAddHeaderField(request, "Host", DWCi_Auth_GetHost());
    NHTTPAddHeaderField(request, "HTTP_X_GAMECD", OSGetAppGamename());
    DWC_Printf(DWC_AUTH, " HTTP_X_GAMECD = %s\n", OSGetAppGamename());

    switch (type) {
        case REQUEST_CREATE_ACCOUNT:
            ADD_POST_STRING(request, "action", "acctcreate", buffer);
            DWC_Printf(DWC_AUTH, " action = acctcreate\n");
            break;
        case REQUEST_LOGIN:
            ADD_POST_STRING(request, "action", "login", buffer);
            ADD_POST_STRING(request, "gsbrcd", playerId, buffer);
            DWC_Printf(DWC_AUTH, " action = login\n");
            DWC_Printf(DWC_AUTH, " gsbrcd = %s\n", playerId);
            sprintf(text, "%013llu", userId);
            ADD_POST_STRING(request, "userid", text, buffer);
            DWC_Printf(DWC_AUTH, " userid = 0x%016llx\n", userId);
            ADD_POST_DATA(request, "ingamesn", playerName, wcslen(playerName) * sizeof(wchar_t),
                                           buffer);
            break;
        case REQUEST_SERVICE_LOCATOR:
            ADD_POST_STRING(request, "action", "svcloc", buffer);
            DWC_Printf(DWC_AUTH, " action = svcloc\n");
            ADD_POST_STRING(request, "svc", sWork->mService, buffer);
            DWC_Printf(DWC_AUTH, " svc = %s\n", sWork->mService);
            sprintf(text, "%013llu", userId);
            ADD_POST_STRING(request, "userid", text, buffer);
            DWC_Printf(DWC_AUTH, " userid = 0x%016llx\n", userId);
            break;
        case REQUEST_PROF:
            if (sWork->mHasUserId == TRUE) {
                sprintf(text, "%013llu", userId);
                ADD_POST_STRING(request, "userid", text, buffer);
                DWC_Printf(DWC_AUTH, " userid = 0x%016llx\n", userId);
            }
            ADD_POST_STRING(request, "wregion", sWork->mRegion, buffer);
            DWC_Printf(DWC_AUTH, " wregion = %s\n", sWork->mRegion);
            NHTTPAddPostDataAscii(request, "wtype", "");
            DWC_Printf(DWC_AUTH, " wtype = \n");
            ADD_POST_STRING(request, "wenc", "UTF-16BE", buffer);
            DWC_Printf(DWC_AUTH, " wenc = UTF-16BE\n");
            ADD_POST_DATA(request, "words", sWork->mWords, sWork->mWordsSize, buffer);
            break;
    }

    ADD_POST_STRING(request, "sdkver", "001000", buffer);
    ADD_POST_STRING(request, "gamecd", OSGetAppGamename(), buffer);

    // the maker is the group that owns the home directory
    error = NANDGetHomeDir(homeDir);
    if (error == NAND_RESULT_OK) {
        error = NANDGetStatus(homeDir, &status);
        if (error == NAND_RESULT_OK) {
            if (status.groupId == 2) {
                strncpy(text, "02", 3);
            } else {
                sprintf(text, "%c%c", status.groupId >> 8, status.groupId & 0xFF);
            }
        } else {
            DWC_Printf(DWC_AUTH, " NANDGetStatus failed.[%d]\n", error);
            strncpy(text, "00", 3);
        }
    } else {
        DWC_Printf(DWC_AUTH, " NANDGetHomeDir failed.[%d]\n", error);
        strncpy(text, "00", 3);
    }
    ADD_POST_STRING(request, "makercd", text, buffer);
    DWC_Printf(DWC_AUTH, " makercd = %s\n", text);

    ADD_POST_STRING(request, "unitcd", "1", buffer);

    NETGetWirelessMacAddress(address);
    sprintf(text, "%02x%02x%02x%02x%02x%02x", address[0], address[1], address[2], address[3], address[4], address[5]);
    ADD_POST_STRING(request, "macadr", text, buffer);
    DWC_Printf(DWC_AUTH, " macadr = %s\n", text);

    sprintf(text, "%02d", SCGetLanguage());
    DWC_Printf(DWC_AUTH, " lang = %s\n", text);
    ADD_POST_STRING(request, "lang", text, buffer);

    if (sWork->mRequestType != REQUEST_PROF) {
        OSTicksToCalendarTime(OSGetTime(), &calendar);
        sprintf(text, "%02d%02d%02d%02d%02d%02d", calendar.year % 100, calendar.month + 1, calendar.mday,
                calendar.hour, calendar.min, calendar.sec);
        ADD_POST_STRING(request, "devtime", text, buffer);
        DWC_Printf(DWC_AUTH, " CalendarTime = %s\n", text);
    }

    if (sWork->mIfConfig.mMedia == 1 && sWork->mRequestType != REQUEST_PROF) {
        sprintf(text, "%02d", sWork->mIfConfig.mConfigMethod);
        DWC_Printf(DWC_AUTH, " confmethod = %s\n", text);
        ADD_POST_STRING(request, "confmethod", text, buffer);
    }

    productCode = SCGetProductCode();
    if (productCode != NULL && SCGetProductSN(&serial)) {
        sprintf(text, "%s%09d", productCode, serial);
        DWC_Printf(DWC_AUTH, " csnum = %s\n", text);
        ADD_POST_STRING(request, "csnum", text, buffer);
    }

    sprintf(text, "%016lld", DWCi_Np_GetConsoleId());
    DWC_Printf(DWC_AUTH, " cfc = %s\n", text);
    ADD_POST_STRING(request, "cfc", text, buffer);

    if (sWork->mRequestType != REQUEST_PROF) {
        sprintf(text, "%02d", SCGetProductArea());
        DWC_Printf(DWC_AUTH, " region = %s\n", text);
        ADD_POST_STRING(request, "region", text, buffer);
    }

    sWork->mRequestId = NHTTPSendRequestAsync(request);
    sAuthResult.mResult = RESULT_NONE;
}

// Host of the server's address
static char* DWCi_Auth_GetHost(void) {
    static char host[256];
    char* begin;
    char* end;

    if (sWork->mRequestType != REQUEST_PROF) {
        begin = strstr(sAuthUrls[sServer], "//");
    } else {
        begin = strstr(sProfUrls[sServer], "//");
    }
    strcpy(host, begin + 2);
    end = strstr(host, "/");
    *end = '\0';
    return host;
}

// An answer consists of "name=value" with the value in base 64.
#define IS_NAME(token, name) (strncmp(token, name, strlen(name)) == 0)
#define DECODE_VALUE(token, name, value, length)                                                                     \
    length = DWC_Base64Decode(token + strlen(name), strlen(token) - strlen(name), value, sizeof(value));                  \
    value[length] = '\0'

static s64 DWCi_Auth_ParseTime(const char* text) {
    OSCalendarTime calendar;

    if (sscanf(text, "%04d%02d%02d%02d%02d%02d", &calendar.year, &calendar.month, &calendar.mday, &calendar.hour,
               &calendar.min, &calendar.sec) != 6) {
        DWC_Printf(DWC_AUTH, " cannot parse datetime: %s\n", text);
        return 0;
    }

    calendar.month--;
    calendar.wday = 0;
    calendar.yday = 0;
    calendar.msec = 0;
    calendar.usec = 0;
    return OSCalendarTimeToTicks(&calendar);
}

static void DWCi_Auth_HandleResponse(int error, NHTTPResponse* response, void* param) {
    char value[256];
    char* errorBody;
    char* body;
    char returnCode[4];
    char* token;
    const char* separators;
    BOOL hasReturnCode;
    int status;
    int length;
    int code;

    if (sAuthResult.mResponse != NULL) {
        DWC_Printf(DWC_AUTH, "NHTTPDestroyResponse()\n");
        NHTTPDestroyResponse(sAuthResult.mResponse);
    }
    sAuthResult.mResponse = response;
    DWC_Printf(DWC_AUTH, " request_callback = %d\n", error);

    if (error == 8) {
        DWC_Printf(DWC_AUTH, " nhttp canceled(%d)\n", error);
        sAuthResult.mResult = RESULT_CANCELED;
        return;
    }

    if (error != 0) {
        if (error == 14) {
            DWC_Printf(DWC_AUTH, " ssl error(%d)\n", NHTTPSSLGetError());
        }
        DWC_Printf(DWC_AUTH, " nhttp error(%d)\n", error);
        sAuthResult.mResult = RESULT_NETWORK_ERROR;
        sProfResult.mError = TRUE;
        return;
    }

    status = NHTTPGetResultCode(response);
    if (status != 200) {
        DWC_Printf(DWC_AUTH, " status code is not 200, but %d\n", status);
        sAuthResult.mResult = RESULT_HTTP_ERROR - status;
        if (NHTTPGetBodyAll(response, &errorBody) > 0) {
            DWC_Printf(DWC_AUTH, "%s\n", errorBody);
        } else {
            DWC_Printf(DWC_AUTH, "no body\n", errorBody);
        }
        return;
    }

    separators = "&\r\n";
    hasReturnCode = FALSE;
    if (NHTTPGetBodyAll(response, &body) > 0) {
        DWC_Printf(DWC_AUTH, " %s\n", body);

        for (token = strtok(body, separators); token != NULL; token = strtok(NULL, separators)) {
            if (IS_NAME(token, "retry=")) {
                DECODE_VALUE(token, "retry=", value, length);
                DWC_Printf(DWC_AUTH, " (%d) retry=%s\n", length, value);
            } else if (IS_NAME(token, "returncd=")) {
                DECODE_VALUE(token, "returncd=", value, length);
                strcpy(returnCode, value);
                DWC_Printf(DWC_AUTH, " (%d) returncd=%s\n", length, value);
                hasReturnCode = TRUE;
            } else if (IS_NAME(token, "datetime=")) {
                DECODE_VALUE(token, "datetime=", value, length);
                sAuthResult.mTimeDifference = DWCi_Auth_ParseTime(value) - OSGetTime();
                DWC_Printf(DWC_AUTH, " (%d) datetime=%s\n", length, value);
            } else if (IS_NAME(token, "locator=")) {
                DECODE_VALUE(token, "locator=", value, length);
                strcpy(sAuthResult.mLocator, value);
                DWC_Printf(DWC_AUTH, " (%d) locator=%s\n", length, value);
            } else if (IS_NAME(token, "token=")) {
                DECODE_VALUE(token, "token=", value, length);
                strcpy(sAuthResult.mToken, value);
                DWC_Printf(DWC_AUTH, " (%d) token=%s\n", length, value);
            } else if (IS_NAME(token, "challenge=")) {
                DECODE_VALUE(token, "challenge=", value, length);
                strcpy(sAuthResult.mChallenge, value);
                DWC_Printf(DWC_AUTH, " (%d) challenge=%s\n", length, value);
            } else if (IS_NAME(token, "userid=")) {
                DECODE_VALUE(token, "userid=", value, length);
                sscanf(value, "%llu", &sAuthResult.mUserId);
                DWC_Printf(DWC_AUTH, " (%d) userid=%llu\n", length, sAuthResult.mUserId);
                sUserIdFile.mUserId = sAuthResult.mUserId;
            } else if (IS_NAME(token, "svchost=")) {
                DECODE_VALUE(token, "svchost=", value, length);
                strcpy(sServiceResult.mHost, value);
                DWC_Printf(DWC_AUTH, " (%d) svlhost=%s\n", length, value);
            } else if (IS_NAME(token, "servicetoken=")) {
                DECODE_VALUE(token, "servicetoken=", value, length);
                strcpy(sServiceResult.mToken, value);
                DWC_Printf(DWC_AUTH, " (%d) servicetoken=%s\n", length, value);
            } else if (IS_NAME(token, "statusdata=")) {
                DECODE_VALUE(token, "statusdata=", value, length);
                if (value[0] == 'Y') {
                    sServiceResult.mStatus = TRUE;
                } else {
                    sServiceResult.mStatus = FALSE;
                }
                DWC_Printf(DWC_AUTH, " (%d) statusdata=%s\n", length, value);
            } else if (IS_NAME(token, "prwords=")) {
                DECODE_VALUE(token, "prwords=", value, length);
                strcpy(sProfResult.mWords, value);
            } else {
                DWC_Printf(DWC_AUTH, " unknown token : %s\n", token);
            }
        }
    }

    if (hasReturnCode) {
        code = strtol(returnCode, NULL, 10);
        if (code == 0 && sWork->mRequestType != REQUEST_PROF) {
            DWC_Printf(DWC_AUTH, " cannot parse returncd(%s)\n", returnCode);
            sAuthResult.mResult = RESULT_NO_RETURN_CODE;
            return;
        }
        if (code == 1 && sWork->mRequestType == REQUEST_PROF) {
            DWC_Printf(DWC_AUTH, " prof server maintenance(%s)\n", returnCode);
            sAuthResult.mResult = RESULT_PROF_MAINTENANCE;
            return;
        }
        if (code >= 100) {
            if (sWork->mRequestType == REQUEST_PROF && code == 100) {
                DWC_Printf(DWC_AUTH, " prof server retruns error (%d) but ignored by DWC library\n", code);
            } else {
                DWC_Printf(DWC_AUTH, " server retruns error (%d)\n", code);
                sAuthResult.mResult = RESULT_SERVER_ERROR - code;
                return;
            }
        }
        if (code == 40) {
            sAuthResult.mUnk1B8 = 2;
        } else {
            sAuthResult.mUnk1B8 = 1;
        }
    } else {
        DWC_Printf(DWC_AUTH, " no return code.\n");
        sAuthResult.mResult = RESULT_NO_RETURN_CODE;
        return;
    }

    sAuthResult.mResult = RESULT_OK;
}

static void DWCi_Auth_EndProcess(void) {
    DWC_Printf(DWC_AUTH, "DWCi_Auth_EndProcess()\n");
    sWork->mFree(0, sWork, 0);
    sWork = NULL;
    sState = STATE_END;
}

// Goes on after an access to the file; STATE_INVALID means that the case is an error.
static void DWCi_Auth_HandleNandResult(int nextState, int retryState, int noExistsState, int accessState) {
    sWork->mNandDone = FALSE;

    if (retryState != STATE_INVALID && sWork->mNandResult == NAND_RESULT_BUSY && sWork->mRetry < NAND_RETRY_MAX) {
        sWork->mRetry++;
        sState = retryState;
        return;
    }

    sWork->mRetry = 0;
    if (sWork->mNandResult == NAND_RESULT_OK) {
        sState = nextState;
        return;
    }
    if (noExistsState != STATE_INVALID && sWork->mNandResult == NAND_RESULT_NOEXISTS) {
        sState = noExistsState;
        return;
    }
    if (accessState != STATE_INVALID && sWork->mNandResult == NAND_RESULT_ACCESS) {
        sState = accessState;
        return;
    }

    DWC_Printf(DWC_AUTH, " NAND access failed.[%d]\n", sWork->mNandResult);
    if (sWork->mNandResult == NAND_RESULT_CORRUPT) {
        sAuthResult.mResult = RESULT_NAND_CORRUPT;
    } else {
        sAuthResult.mResult = RESULT_NAND_ERROR;
    }
    DWCi_Auth_EndProcess();
}
