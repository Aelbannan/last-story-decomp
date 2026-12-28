#include "dwc/dwc_login.h"

#include "dwc/dwc_auth_interface.h"
#include "dwc/dwc_common.h"
#include "dwc/dwc_console.h"
#include "dwc/dwc_main.h"
#include "dwc/dwc_match.h"
#include "dwc/dwc_random.h"

#include <stdio.h>
#include <string.h>

#define CONNECT_TIMEOUT 60000 // ms
#define USER_ID_BITS 43

static DWCLoginControl* sLogin;

static GPResult DWCi_HandleGPError(GPResult result);
static void DWCi_GPConnectCallback(GPConnection* connection, GPConnectResponseArg* arg, void* param);
static BOOL DWCi_RemoteLogin(void);
static void DWCi_RemoteLoginProcess(void);
static void DWCi_GPGetInfoCallback(GPConnection* connection, GPGetInfoResponseArg* arg, void* param);

static GPResult DWCi_ConnectToGP(void) {
    s64 now;

    DWC_Printf(DWC_LOGIN, "Succeeded to remote authentication.\n");
    now = OSGetTime();
    sLogin->mConnectStart = now;
    sLogin->mConnecting = TRUE;
    return DWCi_HandleGPError(gpConnectPreAuthenticated(sLogin->mGpConnection, sLogin->mAuthToken, sLogin->mPartnerChallenge,
                                                 GP_FIREWALL, GP_NON_BLOCKING, (GPCallback)DWCi_GPConnectCallback, NULL));
}

void DWCi_LoginInit(DWCLoginControl* control, DWCUserData* userData, GPConnection* connection, int productId,
                 u32 gameCode, const wchar_t* playerName, DWCLoginCallback callback, void* param) {
    DWC_Printf(DWC_LOGIN, "Login Init\n");

    sLogin = control;
    memset(control, 0, sizeof(DWCLoginControl));
    sLogin->mGpConnection = connection;
    sLogin->mState = DWC_LOGIN_STATE_INIT;
    sLogin->mProductId = productId;
    sLogin->mGameCode = gameCode;
    sLogin->mPlayerName = playerName;
    sLogin->mCallback = callback;
    sLogin->mParam = param;
    sLogin->mUserData = userData;

    DWC_Printf(DWC_LOGIN, "******************************************\n");
    DWC_Printf(DWC_LOGIN, "userdata::\n");
    DWC_Printf(DWC_LOGIN, "  pseudo    UserID   : %016llx\n", DWCi_Acc_GetUserId(&userData->mPseudo));
    DWC_Printf(DWC_LOGIN, "  pseudo    PlayerID : %08x\n", DWCi_Acc_GetPlayerId(&userData->mPseudo));
    DWC_Printf(DWC_LOGIN, "  authentic UserID   : %016llx\n", DWCi_Acc_GetUserId(&userData->mAuthentic));
    DWC_Printf(DWC_LOGIN, "  authentic PlayerID : %08x\n", DWCi_Acc_GetPlayerId(&userData->mAuthentic));
    DWC_Printf(DWC_LOGIN, "console::\n");
    if (fn_806D1690()) {
        DWC_Printf(DWC_LOGIN, "  authentic UserID   : %016llx\n", DWCi_Auth_GetConsoleUserId());
    } else {
        DWC_Printf(DWC_LOGIN, "  pseudo    UserID   : %016llx\n", DWCi_Auth_GetConsoleUserId());
    }
    DWC_Printf(DWC_LOGIN, "******************************************\n");
}

BOOL DWCi_LoginAsync(void) {
    if (DWCi_RemoteLogin()) {
        sLogin->mState = DWC_LOGIN_STATE_AUTH;
        sLogin->mConnecting = FALSE;
        return TRUE;
    }

    return FALSE;
}

void DWCi_LoginProcess(void) {
    if (sLogin == NULL || DWCi_IsError()) {
        return;
    }

    switch (sLogin->mState) {
        case DWC_LOGIN_STATE_AUTH:
            DWCi_RemoteLoginProcess();
            break;
        case DWC_LOGIN_STATE_CONNECT:
        case DWC_LOGIN_STATE_CREATE:
        case DWC_LOGIN_STATE_SET_INFO:
            if (sLogin->mGpConnection != NULL && *sLogin->mGpConnection != NULL) {
                gpProcess(sLogin->mGpConnection);
            }
            if (sLogin->mConnecting) {
                s64 now = OSGetTime();

                if (DWC_TICKS_TO_MSEC(now - sLogin->mConnectStart) > CONNECT_TIMEOUT) {
                    DWCi_StopLogin(6, -61070);
                    sLogin->mConnecting = FALSE;
                }
            }
            break;
        default:
            DWC_Printf(DWC_DEBUG, "Ignore invalid login state.\n");
            break;
    }
}

DWCUserData* DWCi_GetUserData(void) {
    if (sLogin != NULL) {
        return sLogin->mUserData;
    }

    return NULL;
}

void DWCi_StopLogin(int error, int code) {
    if (sLogin == NULL || error == 0) {
        return;
    }

    DWCi_SetError(error, code);
    if (sLogin->mCallback != NULL) {
        sLogin->mCallback(error, 0, sLogin->mParam);
    }
    if (sLogin != NULL) {
        fn_806D1660();
        sLogin->mState = DWC_LOGIN_STATE_INIT;
        sLogin->mConnecting = FALSE;
    }
}

void DWCi_ShutdownLogin(void) {
    if (!DWCi_Auth_IsFinished()) {
        DWCi_Auth_AbortAuthentication();
    }
    sLogin = NULL;
}

static GPResult DWCi_HandleGPError(GPResult result) {
    int error;
    int code;

    if (result == GP_NO_ERROR) {
        return GP_NO_ERROR;
    }

    DWC_Printf(DWC_ERROR, "Login, GP error %d\n", result);
    switch (result) {
        case GP_MEMORY_ERROR:
            error = 9;
            code = -1;
            break;
        case GP_PARAMETER_ERROR:
            error = 9;
            code = -2;
            break;
        case GP_NETWORK_ERROR:
            error = 6;
            code = -10;
            break;
        case GP_SERVER_ERROR:
            error = 6;
            code = -20;
            break;
    }

    DWCi_StopLogin(error, code - 61000);
    return result;
}

static void DWCi_GPConnectCallback(GPConnection* connection, GPConnectResponseArg* arg, void* param) {
    char userId[64];
    char consoleCode[32];

    DWC_Printf(DWC_LOGIN, "Finished connecting to GP server, result = %d\n", arg->result);
    sLogin->mConnecting = FALSE;

    snprintf(consoleCode, sizeof(consoleCode) - 1, "%s:%016llu", DWCi_Np_GetConsoleName(), DWCi_Np_GetConsoleId());
    if (DWCi_HandleGPError(gpSetInfos(connection, GP_FIRSTNAME, consoleCode)) != GP_NO_ERROR) {
        return;
    }

    DWCi_Acc_U64ToString32(DWCi_Auth_GetConsoleUserId(), USER_ID_BITS, userId);
    if (DWCi_HandleGPError(gpSetInfos(connection, GP_AIMNAME, userId)) != GP_NO_ERROR) {
        return;
    }

    if (DWCi_HandleGPError(gpSetInfos(connection, GP_ZIPCODE, DWCi_Np_GetAppGameName())) != GP_NO_ERROR) {
        return;
    }

    if (arg->result == GP_NO_ERROR) {
        if (sLogin->mState == DWC_LOGIN_STATE_CONNECT) {
            if (sLogin->mUserData->mProfileId == arg->profile) {
                DWC_Printf(DWC_LOGIN, "  gs profile id is valid.\n");
                sLogin->mState = DWC_LOGIN_STATE_CONNECTED;
                if (DWCi_HandleGPError(DWCi_GPSetServerStatus(1)) != GP_NO_ERROR) {
                    return;
                }
                sLogin->mCallback(0, arg->profile, sLogin->mParam);
                if (DWCi_GT2Startup() == 0) {
                    fn_806CD450(arg->profile);
                    fn_806CD460();
                } else {
                    return;
                }
            } else {
                DWC_Printf(DWC_LOGIN, "  gs profile id is invalid.\n");
                DWC_Printf(DWC_LOGIN, "  You can't use copied userdata.\n");
                DWC_Printf(DWC_LOGIN, "  Please find DWC_AllowMovedUserData().\n");
                DWCi_StopLogin(6, -60000);
            }
        } else if (sLogin->mState == DWC_LOGIN_STATE_CREATE) {
            if (DWCi_HandleGPError(gpGetInfo(connection, arg->profile, GP_DONT_CHECK_CACHE, GP_NON_BLOCKING,
                                      (GPCallback)DWCi_GPGetInfoCallback, NULL)) != GP_NO_ERROR) {
                return;
            }
        }
    } else {
        DWCi_HandleGPError(arg->result);
    }
}

// Starts the authentication with the login id, or with a new one if there is none.
static BOOL DWCi_RemoteLogin(void) {
    u64 userId;

    DWC_Printf(DWC_LOGIN, "Start Remote Auth\n");

    if (DWCi_Acc_IsAuthentic(sLogin->mUserData)) {
        DWC_Printf(DWC_LOGIN, "  Hmm.. you already have authentic login id.\n");
        DWCi_Acc_LoginIdToUserName(&sLogin->mUserData->mAuthentic, sLogin->mUserData->mGameCode, sLogin->mLoginName);
        userId = DWCi_Acc_GetUserId(&sLogin->mUserData->mAuthentic);
    } else {
        DWC_Printf(DWC_LOGIN, "  Hmm.. you need to create authentic login id.\n");
        if (!DWCi_Acc_IsValidLoginId(&sLogin->mTempLoginId)) {
            DWC_Printf(DWC_LOGIN, "    Hmm.. you are the first time to get authentic login id.");
            if (DWCi_Acc_CheckConsoleUserId(&sLogin->mUserData->mPseudo)) {
                DWC_Printf(DWC_LOGIN, "- copy temp loginid from pseudo login id\n");
                sLogin->mTempLoginId = sLogin->mUserData->mPseudo;
            } else {
                DWC_Printf(DWC_LOGIN, "- create temp loginid from console user id\n");
                DWCi_Acc_CreateTempLoginId(&sLogin->mTempLoginId);
            }
        } else {
            DWCRandContext context;

            DWC_Printf(DWC_LOGIN, "    Hmm.. you are NOT the first times to get authentic login id.\n");
            DWCi_InitRand(&context, OSGetTime());
            DWCi_Acc_SetPlayerId(&sLogin->mTempLoginId, DWCi_Rand(&context, 0));
        }
        DWCi_Acc_LoginIdToUserName(&sLogin->mTempLoginId, sLogin->mGameCode, sLogin->mLoginName);
        userId = 0;
    }

    return DWCi_Auth_StartAuthentication(sLogin->mPlayerName, sLogin->mLoginName + 9, userId, DWC_Alloc, DWC_Free);
}

static void DWCi_RemoteLoginProcess(void) {
    DWCi_Auth_ProcessAuthentication();
    if (!DWCi_Auth_IsFinished()) {
        return;
    }

    if (DWCi_Auth_IsSucceeded()) {
        DWC_Printf(DWC_LOGIN, " *** Auth Done\n");
        DWCi_Auth_GetGameSpyToken(sLogin->mAuthToken, sLogin->mPartnerChallenge);
        fn_806D1660();
        if (DWCi_Acc_IsAuthentic(sLogin->mUserData)) {
            if (DWCi_ConnectToGP() != GP_NO_ERROR) {
                return;
            }
            sLogin->mState = DWC_LOGIN_STATE_CONNECT;
        } else {
            DWCi_Acc_SetUserId(&sLogin->mTempLoginId, DWCi_Auth_GetConsoleUserId());
            if (DWCi_ConnectToGP() != GP_NO_ERROR) {
                return;
            }
            sLogin->mState = DWC_LOGIN_STATE_CREATE;
        }
    } else {
        int error = DWCi_Auth_GetErrorCode();

        DWC_Printf(DWC_LOGIN, " *** Auth Error [%d]\n", error);
        if (error <= -29000) {
            DWCi_StopLogin(9, error);
        } else {
            DWCi_StopLogin(2, error);
        }
    }
}

// The last name of a profile is the login id that owns it.
static void DWCi_GPGetInfoCallback(GPConnection* connection, GPGetInfoResponseArg* arg, void* param) {
    if (arg->result == GP_NO_ERROR) {
        if (sLogin->mState == DWC_LOGIN_STATE_CREATE) {
            if (arg->lastname[0] == '\0') {
                char lastName[21];

                DWC_Printf(DWC_LOGIN, "    login id is authenticated. set lastname field.\n");
                DWCi_Acc_LoginIdToUserName(&sLogin->mUserData->mPseudo, sLogin->mGameCode, lastName);
                if (DWCi_HandleGPError(gpSetInfos(connection, GP_LASTNAME, lastName)) != GP_NO_ERROR) {
                    return;
                }
                sLogin->mState = DWC_LOGIN_STATE_SET_INFO;
                if (DWCi_HandleGPError(gpGetInfo(connection, arg->profile, GP_DONT_CHECK_CACHE, GP_NON_BLOCKING,
                                          (GPCallback)DWCi_GPGetInfoCallback, NULL)) != GP_NO_ERROR) {
                    return;
                }
                DWC_Printf(DWC_LOGIN, "    call gpSetInfos\n");
            } else {
                DWC_Printf(DWC_LOGIN, "    this login id is used by anybody.... retry.\n");
                gpDisconnect(connection);
                DWCi_RemoteLogin();
                sLogin->mState = DWC_LOGIN_STATE_AUTH;
            }
        } else if (sLogin->mState == DWC_LOGIN_STATE_SET_INFO) {
            char lastName[21];

            DWCi_Acc_LoginIdToUserName(&sLogin->mUserData->mPseudo, sLogin->mGameCode, lastName);
            if (strcmp(arg->lastname, lastName) == 0) {
                char loginId[21];

                DWCi_Acc_LoginIdToUserName(&sLogin->mTempLoginId, sLogin->mGameCode, loginId);
                DWC_Printf(DWC_LOGIN, "    Account is created : %s(%s) - %d.\n", loginId, lastName, arg->profile);
                DWCi_Acc_SetLoginIdToUserData(sLogin->mUserData, &sLogin->mTempLoginId, arg->profile);
                gpDisconnect(connection);
                if (DWCi_ConnectToGP() != GP_NO_ERROR) {
                    return;
                }
                sLogin->mState = DWC_LOGIN_STATE_CONNECT;
            } else {
                DWC_Printf(DWC_LOGIN, "    Login but gpSetInfo failed... %s : %d retry gpGetInfo.\n", arg->lastname,
                            arg->profile);
                if (DWCi_HandleGPError(gpGetInfo(connection, arg->profile, GP_DONT_CHECK_CACHE, GP_NON_BLOCKING,
                                          (GPCallback)DWCi_GPGetInfoCallback, NULL)) != GP_NO_ERROR) {
                    return;
                }
            }
        }
    } else {
        DWC_Printf(DWC_LOGIN, " ERROR: gpGetInfo. why??? : %d\n", arg->result);
    }
}

BOOL DWCi_CheckLogin(void) {
    if (sLogin != NULL && sLogin->mState == DWC_LOGIN_STATE_CONNECTED) {
        return TRUE;
    }

    return FALSE;
}
