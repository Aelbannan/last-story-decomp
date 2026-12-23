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
int fn_80697D34(NCDIfConfig* config);
int fn_8069FFF8(NHTTPAlloc alloc, NHTTPFree free, int priority);
void fn_806A0084(void (*callback)(void));
int fn_806A00B8(void);
NHTTPRequest* fn_806A0390(const char* url, int method, char* buffer, u32 size, NHTTPCallback callback, void* param);
int NHTTPAddHeaderField(NHTTPRequest* request, const char* name, const char* value);
int NHTTPAddPostDataAscii(NHTTPRequest* request, const char* name, const char* value);
int fn_806A059C(NHTTPRequest* request);
void fn_806A05F8(int requestId);
void fn_806A0638(NHTTPResponse* response);
int fn_806A06BC(NHTTPResponse* response, char** body);
int fn_806A0724(NHTTPResponse* response);
int fn_806A0784(NHTTPRequest* request, int option);
int fn_806A0950(NHTTPRequest* request);
int fn_806A0A78(NHTTPRequest* request);
int fn_806A0AD8(NHTTPRequest* request);

// Product code and serial number of the console, and its hardware address
const char* fn_80624F90(void);
BOOL fn_80624FD0(u32* serial);
void fn_80698A28(u8* address);

char* strtok(char* text, const char* separators); // not in the C library headers yet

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

static void* fn_806D16C0(u32 size, int align);
static void fn_806D16E0(void* buffer);
static void fn_806D1700(s32 result, NANDCommandBlock* block);
static void fn_806D1720(int type, const wchar_t* playerName, const char* playerId, u64 userId);
static void fn_806D2270(int error, NHTTPResponse* response, void* param);
static void fn_806D2BD0(void);
static void fn_806D2C40(int nextState, int retryState, int noExistsState, int accessState);

static void DWCi_Auth_DestroyResponse(void) {
    if (sAuthResult.mResponse != NULL) {
        fn_806A76B0(DWC_AUTH, "NHTTPDestroyResponse()\n");
        fn_806A0638(sAuthResult.mResponse);
        sAuthResult.mResponse = NULL;
    }
}

BOOL fn_806D08E0(int server) {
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

int fn_806D0970(void) {
    return sServer;
}

BOOL fn_806D0980(const wchar_t* playerName, const char* playerId, u64 userId, DWCAuthAlloc alloc, DWCAuthFree free) {
    int error;

    if (sState != STATE_NONE && sState != STATE_FINISHED) {
        fn_806A76B0(DWC_AUTH, " auth is processing\n");
        return FALSE;
    }

    sWork = alloc(0, sizeof(AuthWork));
    if (sWork == NULL) {
        fn_806A76B0(DWC_AUTH, " memory shortage\n");
        return FALSE;
    }

    memset(sWork, 0, sizeof(AuthWork));
    sWork->mAlloc = alloc;
    sWork->mFree = free;

    error = fn_80697D34(&sWork->mIfConfig);
    if (error != 0) {
        fn_806A76B0(DWC_AUTH, " NCDGetCurrentIfConfig failed.[%d]\n", error);
    } else if (fn_8069FFF8(fn_806D16C0, fn_806D16E0, 17) < 0) {
        fn_806A76B0(DWC_AUTH, " failed to start NHTTP\n");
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

BOOL fn_806D0B40(const void* words, int size, char region, DWCAuthAlloc alloc, DWCAuthFree free) {
    memset(&sProfResult, 0, sizeof(sProfResult));
    sProfResult.mError = FALSE;

    fn_806D0980(L"", "", 0, alloc, free);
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

void fn_806D0C30(void) {
    BOOL busy;

    while (sState == STATE_CLEANUP_WAIT) {
        SLEEP_MSEC(1);
        fn_806A76B0(DWC_AUTH, "wait()\n");
    }

    if (fn_806D1590()) {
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
                fn_806D0EA0();
                SLEEP_MSEC(1);
                break;
            default:
                busy = FALSE;
                break;
        }
    }

    if (sState == STATE_LOGIN_WAIT) {
        fn_806A05F8(sWork->mRequestId);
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
        fn_806A0084(fn_806D2BD0);
        while (sState == STATE_CLEANUP_WAIT) {
            SLEEP_MSEC(1);
        }
    }

    sState = STATE_FINISHED;
    sAuthResult.mResult = RESULT_NETWORK_ERROR;
}

void fn_806D0EA0(void) {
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
            NANDPrivateOpenAsync(sUserIdPath, &sWork->mFileInfo, NAND_ACCESS_READ, fn_806D1700, &sWork->mCommandBlock);
            sState = STATE_OPEN_READ_WAIT;
            break;
        case STATE_OPEN_READ_WAIT:
            if (sWork->mNandDone) {
                fn_806D2C40(STATE_READ, STATE_START, STATE_CREATE_ACCOUNT, STATE_DELETE);
            }
            break;
        case STATE_READ:
            NANDReadAsync(&sWork->mFileInfo, &sUserIdFile, sizeof(sUserIdFile), fn_806D1700, &sWork->mCommandBlock);
            sState = STATE_READ_WAIT;
            break;
        case STATE_READ_WAIT:
            if (sWork->mNandDone) {
                if (sWork->mNandResult == sizeof(sUserIdFile)) {
                    fn_806A76B0(DWC_AUTH, " read userid = %llu\n", sUserIdFile.mUserId);
                    sWork->mNandResult = NAND_RESULT_OK;
                } else if (sWork->mNandResult >= 0) {
                    fn_806A76B0(DWC_AUTH, " illegal size userid read = %d\n", sWork->mNandResult);
                    sWork->mNandResult = NAND_RESULT_ACCESS;
                }
                fn_806D2C40(STATE_CLOSE, STATE_READ, STATE_INVALID, STATE_CLOSE_READ);
            }
            break;
        case STATE_CLOSE_READ:
            NANDCloseAsync(&sWork->mFileInfo, fn_806D1700, &sWork->mCommandBlock);
            sState = STATE_CLOSE_READ_WAIT;
            break;
        case STATE_CLOSE_READ_WAIT:
            if (sWork->mNandDone) {
                fn_806D2C40(STATE_DELETE, STATE_CLOSE_READ, STATE_INVALID, STATE_INVALID);
            }
            break;
        case STATE_DELETE:
            NANDPrivateDeleteAsync(sUserIdPath, fn_806D1700, &sWork->mCommandBlock);
            sState = STATE_DELETE_WAIT;
            break;
        case STATE_DELETE_WAIT:
            if (sWork->mNandDone) {
                if (sWork->mNandResult == NAND_RESULT_OK) {
                    fn_806A76B0(DWC_AUTH, " delete illegal userid.\n");
                }
                fn_806D2C40(STATE_CREATE_ACCOUNT, STATE_DELETE, STATE_CREATE_ACCOUNT, STATE_INVALID);
            }
            break;
        case STATE_CREATE_ACCOUNT:
            fn_806D1720(REQUEST_CREATE_ACCOUNT, NULL, NULL, 0);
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
                fn_806A76B0(DWC_AUTH, " acctcreate timeout.\n");
                sState = STATE_CANCEL;
            }
            break;
        case STATE_CREATE:
            NANDPrivateCreateAsync(sUserIdPath, NAND_PERM_RWALL, 0, fn_806D1700, &sWork->mCommandBlock);
            sState = STATE_CREATE_WAIT;
            break;
        case STATE_CREATE_WAIT:
            if (sWork->mNandDone) {
                fn_806D2C40(STATE_OPEN_WRITE, STATE_CREATE, STATE_INVALID, STATE_INVALID);
            }
            break;
        case STATE_OPEN_WRITE:
            NANDPrivateOpenAsync(sUserIdPath, &sWork->mFileInfo, NAND_ACCESS_WRITE, fn_806D1700,
                                 &sWork->mCommandBlock);
            sState = STATE_OPEN_WRITE_WAIT;
            break;
        case STATE_OPEN_WRITE_WAIT:
            if (sWork->mNandDone) {
                fn_806D2C40(STATE_WRITE, STATE_OPEN_WRITE, STATE_INVALID, STATE_INVALID);
            }
            break;
        case STATE_WRITE:
            NANDWriteAsync(&sWork->mFileInfo, &sUserIdFile, sizeof(sUserIdFile), fn_806D1700, &sWork->mCommandBlock);
            sState = STATE_WRITE_WAIT;
            break;
        case STATE_WRITE_WAIT:
            if (sWork->mNandDone) {
                if (sWork->mNandResult == sizeof(sUserIdFile)) {
                    sWork->mNandResult = NAND_RESULT_OK;
                } else {
                    fn_806A76B0(DWC_AUTH, " illegal size userid write = %d\n", sWork->mNandResult);
                    sWork->mNandResult = NAND_RESULT_ACCESS;
                }
                fn_806D2C40(STATE_CLOSE, STATE_WRITE, STATE_INVALID, STATE_INVALID);
            }
            break;
        case STATE_CLOSE:
            NANDCloseAsync(&sWork->mFileInfo, fn_806D1700, &sWork->mCommandBlock);
            sState = STATE_CLOSE_WAIT;
            break;
        case STATE_CLOSE_WAIT:
            if (sWork->mNandDone) {
                fn_806D2C40(STATE_LOGIN, STATE_CLOSE, STATE_INVALID, STATE_INVALID);
            }
            break;
        case STATE_LOGIN:
            if (sUseGivenUserId) {
                fn_806D1720(sWork->mRequestType, sWork->mPlayerName, sWork->mPlayerId, sWork->mUserId);
            } else {
                fn_806D1720(sWork->mRequestType, sWork->mPlayerName, sWork->mPlayerId, sUserIdFile.mUserId);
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
                fn_806A76B0(DWC_AUTH, " login timeout.\n");
                sState = STATE_CANCEL;
            }
            break;
        case STATE_CANCEL:
            sState = STATE_CANCEL_WAIT;
            fn_806A05F8(sWork->mRequestId);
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
            fn_806A0084(fn_806D2BD0);
            break;
        case STATE_CLEANUP_WAIT:
        case STATE_END:
        case STATE_FINISHED:
            break;
    }
}

BOOL fn_806D1590(void) {
    if (sState == STATE_END) {
        sState = STATE_FINISHED;
        return TRUE;
    }

    if (sState == STATE_NONE || sState == STATE_FINISHED) {
        return TRUE;
    }

    return FALSE;
}

BOOL fn_806D15E0(void) {
    return sAuthResult.mResult == RESULT_OK;
}

int fn_806D1600(void) {
    return sAuthResult.mResult;
}

void fn_806D1610(char* authToken, char* partnerChallenge) {
    strcpy(authToken, sAuthResult.mToken);
    strcpy(partnerChallenge, sAuthResult.mChallenge);
}

void fn_806D1660(void) {}

u64 fn_806D1670(void) {
    return sUserIdFile.mUserId;
}

BOOL fn_806D1690(void) {
    return TRUE;
}

int fn_806D16A0(void) {
    return sAuthResult.mUnk1B8;
}

DWCProfResult* fn_806D16B0(void) {
    return &sProfResult;
}

static void* fn_806D16C0(u32 size, int align) {
    return sWork->mAlloc(13, size);
}

static void fn_806D16E0(void* buffer) {
    sWork->mFree(13, buffer, 0);
}

static void fn_806D1700(s32 result, NANDCommandBlock* block) {
    sWork->mNandDone = TRUE;
    sWork->mNandResult = result;
}

// Adds a field to a request in base 64; the buffer moves on to its free rest.
#define ADD_POST_DATA(request, name, value, size, buffer)                                                            \
    {                                                                                                                \
        char* encoded = buffer;                                                                                      \
        int length = fn_806A6CA0(value, size, encoded, POST_VALUE_SIZE);                                             \
        encoded[length] = '\0';                                                                                      \
        buffer += length + 1;                                                                                        \
        NHTTPAddPostDataAscii(request, name, encoded);                                                                         \
    }

#define ADD_POST_STRING(request, name, value, buffer)                                                                \
    {                                                                                                                \
        const char* string = value;                                                                                  \
        ADD_POST_DATA(request, name, string, strlen(string), buffer);                                                \
    }

// Host of the server's address
static char* DWCi_Auth_GetHost(void) {
    static char host[256];
    char* begin;

    if (sWork->mRequestType != REQUEST_PROF) {
        begin = strstr(sAuthUrls[sServer], "//");
    } else {
        begin = strstr(sProfUrls[sServer], "//");
    }
    strcpy(host, begin + 2);
    *strstr(host, "/") = '\0';
    return host;
}

static void fn_806D1720(int type, const wchar_t* playerName, const char* playerId, u64 userId) {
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
    fn_806A76B0(DWC_AUTH, " url = %s\n", url);

    request = fn_806A0390(url, 1, sWork->mReceiveBuffer, sizeof(sWork->mReceiveBuffer), fn_806D2270, NULL);
    if (fn_806A0A78(request) != 0) {
        OSPanic("dwc_auth_interface.c", 1047, "\tDWC Auth: failed to set RootCA\n");
    }
    if (fn_806A0AD8(request) != 0) {
        OSPanic("dwc_auth_interface.c", 1051, "\tDWC Auth: failed to set ClientCert\n");
    }
    fn_806A0950(request);
    fn_806A0784(request, 2);
    NHTTPAddHeaderField(request, "User-Agent", "RVL SDK/1.0");

    NHTTPAddHeaderField(request, "Host", DWCi_Auth_GetHost());
    NHTTPAddHeaderField(request, "HTTP_X_GAMECD", OSGetAppGamename());
    fn_806A76B0(DWC_AUTH, " HTTP_X_GAMECD = %s\n", OSGetAppGamename());

    switch (type) {
        case REQUEST_CREATE_ACCOUNT:
            ADD_POST_STRING(request, "action", "acctcreate", buffer);
            fn_806A76B0(DWC_AUTH, " action = acctcreate\n");
            break;
        case REQUEST_LOGIN:
            ADD_POST_STRING(request, "action", "login", buffer);
            ADD_POST_STRING(request, "gsbrcd", playerId, buffer);
            fn_806A76B0(DWC_AUTH, " action = login\n");
            fn_806A76B0(DWC_AUTH, " gsbrcd = %s\n", playerId);
            sprintf(text, "%013llu", userId);
            ADD_POST_STRING(request, "userid", text, buffer);
            fn_806A76B0(DWC_AUTH, " userid = 0x%016llx\n", userId);
            ADD_POST_DATA(request, "ingamesn", playerName, wcslen(playerName) * sizeof(wchar_t),
                                           buffer);
            break;
        case REQUEST_SERVICE_LOCATOR:
            ADD_POST_STRING(request, "action", "svcloc", buffer);
            fn_806A76B0(DWC_AUTH, " action = svcloc\n");
            ADD_POST_STRING(request, "svc", sWork->mService, buffer);
            fn_806A76B0(DWC_AUTH, " svc = %s\n", sWork->mService);
            sprintf(text, "%013llu", userId);
            ADD_POST_STRING(request, "userid", text, buffer);
            fn_806A76B0(DWC_AUTH, " userid = 0x%016llx\n", userId);
            break;
        case REQUEST_PROF:
            if (sWork->mHasUserId == TRUE) {
                sprintf(text, "%013llu", userId);
                ADD_POST_STRING(request, "userid", text, buffer);
                fn_806A76B0(DWC_AUTH, " userid = 0x%016llx\n", userId);
            }
            ADD_POST_STRING(request, "wregion", sWork->mRegion, buffer);
            fn_806A76B0(DWC_AUTH, " wregion = %s\n", sWork->mRegion);
            NHTTPAddPostDataAscii(request, "wtype", "");
            fn_806A76B0(DWC_AUTH, " wtype = \n");
            ADD_POST_STRING(request, "wenc", "UTF-16BE", buffer);
            fn_806A76B0(DWC_AUTH, " wenc = UTF-16BE\n");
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
            fn_806A76B0(DWC_AUTH, " NANDGetStatus failed.[%d]\n", error);
            strncpy(text, "00", 3);
        }
    } else {
        fn_806A76B0(DWC_AUTH, " NANDGetHomeDir failed.[%d]\n", error);
        strncpy(text, "00", 3);
    }
    ADD_POST_STRING(request, "makercd", text, buffer);
    fn_806A76B0(DWC_AUTH, " makercd = %s\n", text);

    ADD_POST_STRING(request, "unitcd", "1", buffer);

    fn_80698A28(address);
    sprintf(text, "%02x%02x%02x%02x%02x%02x", address[0], address[1], address[2], address[3], address[4], address[5]);
    ADD_POST_STRING(request, "macadr", text, buffer);
    fn_806A76B0(DWC_AUTH, " macadr = %s\n", text);

    sprintf(text, "%02d", SCGetLanguage());
    fn_806A76B0(DWC_AUTH, " lang = %s\n", text);
    ADD_POST_STRING(request, "lang", text, buffer);

    if (sWork->mRequestType != REQUEST_PROF) {
        OSTicksToCalendarTime(OSGetTime(), &calendar);
        sprintf(text, "%02d%02d%02d%02d%02d%02d", calendar.year % 100, calendar.month + 1, calendar.mday,
                calendar.hour, calendar.min, calendar.sec);
        ADD_POST_STRING(request, "devtime", text, buffer);
        fn_806A76B0(DWC_AUTH, " CalendarTime = %s\n", text);
    }

    if (sWork->mIfConfig.mMedia == 1 && sWork->mRequestType != REQUEST_PROF) {
        sprintf(text, "%02d", sWork->mIfConfig.mConfigMethod);
        fn_806A76B0(DWC_AUTH, " confmethod = %s\n", text);
        ADD_POST_STRING(request, "confmethod", text, buffer);
    }

    productCode = fn_80624F90();
    if (productCode != NULL && fn_80624FD0(&serial)) {
        sprintf(text, "%s%09d", productCode, serial);
        fn_806A76B0(DWC_AUTH, " csnum = %s\n", text);
        ADD_POST_STRING(request, "csnum", text, buffer);
    }

    sprintf(text, "%016lld", fn_806AA690());
    fn_806A76B0(DWC_AUTH, " cfc = %s\n", text);
    ADD_POST_STRING(request, "cfc", text, buffer);

    if (sWork->mRequestType != REQUEST_PROF) {
        sprintf(text, "%02d", SCGetProductArea());
        fn_806A76B0(DWC_AUTH, " region = %s\n", text);
        ADD_POST_STRING(request, "region", text, buffer);
    }

    sWork->mRequestId = fn_806A059C(request);
    sAuthResult.mResult = RESULT_NONE;
}

// An answer consists of "name=value" with the value in base 64.
#define IS_NAME(token, name) (strncmp(token, name, strlen(name)) == 0)
#define DECODE_VALUE(token, name, value, length)                                                                     \
    length = fn_806A6E40(token + strlen(name), strlen(token) - strlen(name), value, sizeof(value));                  \
    value[length] = '\0'

static s64 DWCi_Auth_ParseTime(const char* text) {
    OSCalendarTime calendar;

    if (sscanf(text, "%04d%02d%02d%02d%02d%02d", &calendar.year, &calendar.month, &calendar.mday, &calendar.hour,
               &calendar.min, &calendar.sec) != 6) {
        fn_806A76B0(DWC_AUTH, " cannot parse datetime: %s\n", text);
        return 0;
    }

    calendar.month--;
    calendar.wday = 0;
    calendar.yday = 0;
    calendar.msec = 0;
    calendar.usec = 0;
    return OSCalendarTimeToTicks(&calendar);
}

static void fn_806D2270(int error, NHTTPResponse* response, void* param) {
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
        fn_806A76B0(DWC_AUTH, "NHTTPDestroyResponse()\n");
        fn_806A0638(sAuthResult.mResponse);
    }
    sAuthResult.mResponse = response;
    fn_806A76B0(DWC_AUTH, " request_callback = %d\n", error);

    if (error == 8) {
        fn_806A76B0(DWC_AUTH, " nhttp canceled(%d)\n", error);
        sAuthResult.mResult = RESULT_CANCELED;
        return;
    }

    if (error != 0) {
        if (error == 14) {
            fn_806A76B0(DWC_AUTH, " ssl error(%d)\n", fn_806A00B8());
        }
        fn_806A76B0(DWC_AUTH, " nhttp error(%d)\n", error);
        sAuthResult.mResult = RESULT_NETWORK_ERROR;
        sProfResult.mError = TRUE;
        return;
    }

    status = fn_806A0724(response);
    if (status != 200) {
        fn_806A76B0(DWC_AUTH, " status code is not 200, but %d\n", status);
        sAuthResult.mResult = RESULT_HTTP_ERROR - status;
        if (fn_806A06BC(response, &errorBody) > 0) {
            fn_806A76B0(DWC_AUTH, "%s\n", errorBody);
        } else {
            fn_806A76B0(DWC_AUTH, "no body\n", errorBody);
        }
        return;
    }

    separators = "&\r\n";
    hasReturnCode = FALSE;
    if (fn_806A06BC(response, &body) > 0) {
        fn_806A76B0(DWC_AUTH, " %s\n", body);

        for (token = strtok(body, separators); token != NULL; token = strtok(NULL, separators)) {
            if (IS_NAME(token, "retry=")) {
                DECODE_VALUE(token, "retry=", value, length);
                fn_806A76B0(DWC_AUTH, " (%d) retry=%s\n", length, value);
            } else if (IS_NAME(token, "returncd=")) {
                DECODE_VALUE(token, "returncd=", value, length);
                strcpy(returnCode, value);
                fn_806A76B0(DWC_AUTH, " (%d) returncd=%s\n", length, value);
                hasReturnCode = TRUE;
            } else if (IS_NAME(token, "datetime=")) {
                DECODE_VALUE(token, "datetime=", value, length);
                sAuthResult.mTimeDifference = DWCi_Auth_ParseTime(value) - OSGetTime();
                fn_806A76B0(DWC_AUTH, " (%d) datetime=%s\n", length, value);
            } else if (IS_NAME(token, "locator=")) {
                DECODE_VALUE(token, "locator=", value, length);
                strcpy(sAuthResult.mLocator, value);
                fn_806A76B0(DWC_AUTH, " (%d) locator=%s\n", length, value);
            } else if (IS_NAME(token, "token=")) {
                DECODE_VALUE(token, "token=", value, length);
                strcpy(sAuthResult.mToken, value);
                fn_806A76B0(DWC_AUTH, " (%d) token=%s\n", length, value);
            } else if (IS_NAME(token, "challenge=")) {
                DECODE_VALUE(token, "challenge=", value, length);
                strcpy(sAuthResult.mChallenge, value);
                fn_806A76B0(DWC_AUTH, " (%d) challenge=%s\n", length, value);
            } else if (IS_NAME(token, "userid=")) {
                DECODE_VALUE(token, "userid=", value, length);
                sscanf(value, "%llu", &sAuthResult.mUserId);
                fn_806A76B0(DWC_AUTH, " (%d) userid=%llu\n", length, sAuthResult.mUserId);
                sUserIdFile.mUserId = sAuthResult.mUserId;
            } else if (IS_NAME(token, "svchost=")) {
                DECODE_VALUE(token, "svchost=", value, length);
                strcpy(sServiceResult.mHost, value);
                fn_806A76B0(DWC_AUTH, " (%d) svlhost=%s\n", length, value);
            } else if (IS_NAME(token, "servicetoken=")) {
                DECODE_VALUE(token, "servicetoken=", value, length);
                strcpy(sServiceResult.mToken, value);
                fn_806A76B0(DWC_AUTH, " (%d) servicetoken=%s\n", length, value);
            } else if (IS_NAME(token, "statusdata=")) {
                DECODE_VALUE(token, "statusdata=", value, length);
                if (value[0] == 'Y') {
                    sServiceResult.mStatus = TRUE;
                } else {
                    sServiceResult.mStatus = FALSE;
                }
                fn_806A76B0(DWC_AUTH, " (%d) statusdata=%s\n", length, value);
            } else if (IS_NAME(token, "prwords=")) {
                DECODE_VALUE(token, "prwords=", value, length);
                strcpy(sProfResult.mWords, value);
            } else {
                fn_806A76B0(DWC_AUTH, " unknown token : %s\n", token);
            }
        }
    }

    if (hasReturnCode) {
        code = strtol(returnCode, NULL, 10);
        if (code == 0 && sWork->mRequestType != REQUEST_PROF) {
            fn_806A76B0(DWC_AUTH, " cannot parse returncd(%s)\n", returnCode);
            sAuthResult.mResult = RESULT_NO_RETURN_CODE;
            return;
        }
        if (code == 1 && sWork->mRequestType == REQUEST_PROF) {
            fn_806A76B0(DWC_AUTH, " prof server maintenance(%s)\n", returnCode);
            sAuthResult.mResult = RESULT_PROF_MAINTENANCE;
            return;
        }
        if (code >= 100) {
            if (sWork->mRequestType == REQUEST_PROF && code == 100) {
                fn_806A76B0(DWC_AUTH, " prof server retruns error (%d) but ignored by DWC library\n", code);
            } else {
                fn_806A76B0(DWC_AUTH, " server retruns error (%d)\n", code);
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
        fn_806A76B0(DWC_AUTH, " no return code.\n");
        sAuthResult.mResult = RESULT_NO_RETURN_CODE;
        return;
    }

    sAuthResult.mResult = RESULT_OK;
}

static void fn_806D2BD0(void) {
    fn_806A76B0(DWC_AUTH, "DWCi_Auth_EndProcess()\n");
    sWork->mFree(0, sWork, 0);
    sWork = NULL;
    sState = STATE_END;
}

// Goes on after an access to the file; STATE_INVALID means that the case is an error.
static void fn_806D2C40(int nextState, int retryState, int noExistsState, int accessState) {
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

    fn_806A76B0(DWC_AUTH, " NAND access failed.[%d]\n", sWork->mNandResult);
    if (sWork->mNandResult == NAND_RESULT_CORRUPT) {
        sAuthResult.mResult = RESULT_NAND_CORRUPT;
    } else {
        sAuthResult.mResult = RESULT_NAND_ERROR;
    }
    fn_806D2BD0();
}
