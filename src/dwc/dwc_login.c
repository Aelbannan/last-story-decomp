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

static GPResult fn_806AEBF0(GPResult result);
static void fn_806AED20(GPConnection* connection, GPConnectResponseArg* arg, void* param);
static BOOL fn_806AEF90(void);
static void fn_806AF170(void);
static void fn_806AF3F0(GPConnection* connection, GPGetInfoResponseArg* arg, void* param);

static GPResult DWCi_ConnectToGP(void) {
    s64 now;

    fn_806A76B0(DWC_LOGIN, "Succeeded to remote authentication.\n");
    now = OSGetTime();
    sLogin->mConnectStart = now;
    sLogin->mConnecting = TRUE;
    return fn_806AEBF0(gpConnectPreAuthenticated(sLogin->mGpConnection, sLogin->mAuthToken, sLogin->mPartnerChallenge,
                                                 GP_FIREWALL, GP_NON_BLOCKING, (GPCallback)fn_806AED20, NULL));
}

void fn_806AE750(DWCLoginControl* control, DWCUserData* userData, GPConnection* connection, int productId,
                 u32 gameCode, const wchar_t* playerName, DWCLoginCallback callback, void* param) {
    fn_806A76B0(DWC_LOGIN, "Login Init\n");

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

    fn_806A76B0(DWC_LOGIN, "******************************************\n");
    fn_806A76B0(DWC_LOGIN, "userdata::\n");
    fn_806A76B0(DWC_LOGIN, "  pseudo    UserID   : %016llx\n", fn_806CF090(&userData->mPseudo));
    fn_806A76B0(DWC_LOGIN, "  pseudo    PlayerID : %08x\n", fn_806CF0A0(&userData->mPseudo));
    fn_806A76B0(DWC_LOGIN, "  authentic UserID   : %016llx\n", fn_806CF090(&userData->mAuthentic));
    fn_806A76B0(DWC_LOGIN, "  authentic PlayerID : %08x\n", fn_806CF0A0(&userData->mAuthentic));
    fn_806A76B0(DWC_LOGIN, "console::\n");
    if (fn_806D1690()) {
        fn_806A76B0(DWC_LOGIN, "  authentic UserID   : %016llx\n", fn_806D1670());
    } else {
        fn_806A76B0(DWC_LOGIN, "  pseudo    UserID   : %016llx\n", fn_806D1670());
    }
    fn_806A76B0(DWC_LOGIN, "******************************************\n");
}

BOOL fn_806AE910(void) {
    if (fn_806AEF90()) {
        sLogin->mState = DWC_LOGIN_STATE_AUTH;
        sLogin->mConnecting = FALSE;
        return TRUE;
    }

    return FALSE;
}

void fn_806AE960(void) {
    if (sLogin == NULL || fn_806A7110()) {
        return;
    }

    switch (sLogin->mState) {
        case DWC_LOGIN_STATE_AUTH:
            fn_806AF170();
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
                    fn_806AEB10(6, -61070);
                    sLogin->mConnecting = FALSE;
                }
            }
            break;
        default:
            fn_806A76B0(DWC_DEBUG, "Ignore invalid login state.\n");
            break;
    }
}

DWCUserData* fn_806AEAF0(void) {
    if (sLogin != NULL) {
        return sLogin->mUserData;
    }

    return NULL;
}

void fn_806AEB10(int error, int code) {
    if (sLogin == NULL || error == 0) {
        return;
    }

    fn_806A7130(error, code);
    if (sLogin->mCallback != NULL) {
        sLogin->mCallback(error, 0, sLogin->mParam);
    }
    if (sLogin != NULL) {
        fn_806D1660();
        sLogin->mState = DWC_LOGIN_STATE_INIT;
        sLogin->mConnecting = FALSE;
    }
}

void fn_806AEBB0(void) {
    if (!fn_806D1590()) {
        fn_806D0C30();
    }
    sLogin = NULL;
}

static GPResult fn_806AEBF0(GPResult result) {
    int error;
    int code;

    if (result == GP_NO_ERROR) {
        return GP_NO_ERROR;
    }

    fn_806A76B0(DWC_ERROR, "Login, GP error %d\n", result);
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

    fn_806AEB10(error, code - 61000);
    return result;
}

static void fn_806AED20(GPConnection* connection, GPConnectResponseArg* arg, void* param) {
    char userId[64];
    char consoleCode[32];

    fn_806A76B0(DWC_LOGIN, "Finished connecting to GP server, result = %d\n", arg->result);
    sLogin->mConnecting = FALSE;

    snprintf(consoleCode, sizeof(consoleCode) - 1, "%s:%016llu", fn_806AA7C0(), fn_806AA690());
    if (fn_806AEBF0(gpSetInfos(connection, GP_FIRSTNAME, consoleCode)) != GP_NO_ERROR) {
        return;
    }

    fn_806CF3A0(fn_806D1670(), USER_ID_BITS, userId);
    if (fn_806AEBF0(gpSetInfos(connection, GP_AIMNAME, userId)) != GP_NO_ERROR) {
        return;
    }

    if (fn_806AEBF0(gpSetInfos(connection, GP_ZIPCODE, fn_806AA7D0())) != GP_NO_ERROR) {
        return;
    }

    if (arg->result == GP_NO_ERROR) {
        if (sLogin->mState == DWC_LOGIN_STATE_CONNECT) {
            if (sLogin->mUserData->mProfileId == arg->profile) {
                fn_806A76B0(DWC_LOGIN, "  gs profile id is valid.\n");
                sLogin->mState = DWC_LOGIN_STATE_CONNECTED;
                if (fn_806AEBF0(fn_806BB440(1)) != GP_NO_ERROR) {
                    return;
                }
                sLogin->mCallback(0, arg->profile, sLogin->mParam);
                if (fn_806B13C0() == 0) {
                    fn_806CD450(arg->profile);
                    fn_806CD460();
                } else {
                    return;
                }
            } else {
                fn_806A76B0(DWC_LOGIN, "  gs profile id is invalid.\n");
                fn_806A76B0(DWC_LOGIN, "  You can't use copied userdata.\n");
                fn_806A76B0(DWC_LOGIN, "  Please find DWC_AllowMovedUserData().\n");
                fn_806AEB10(6, -60000);
            }
        } else if (sLogin->mState == DWC_LOGIN_STATE_CREATE) {
            if (fn_806AEBF0(gpGetInfo(connection, arg->profile, GP_DONT_CHECK_CACHE, GP_NON_BLOCKING,
                                      (GPCallback)fn_806AF3F0, NULL)) != GP_NO_ERROR) {
                return;
            }
        }
    } else {
        fn_806AEBF0(arg->result);
    }
}

// Starts the authentication with the login id, or with a new one if there is none.
static BOOL fn_806AEF90(void) {
    u64 userId;

    fn_806A76B0(DWC_LOGIN, "Start Remote Auth\n");

    if (fn_806CFAA0(sLogin->mUserData)) {
        fn_806A76B0(DWC_LOGIN, "  Hmm.. you already have authentic login id.\n");
        fn_806CF570(&sLogin->mUserData->mAuthentic, sLogin->mUserData->mGameCode, sLogin->mLoginName);
        userId = fn_806CF090(&sLogin->mUserData->mAuthentic);
    } else {
        fn_806A76B0(DWC_LOGIN, "  Hmm.. you need to create authentic login id.\n");
        if (!fn_806CFA80(&sLogin->mTempLoginId)) {
            fn_806A76B0(DWC_LOGIN, "    Hmm.. you are the first time to get authentic login id.");
            if (fn_806CFA30(&sLogin->mUserData->mPseudo)) {
                fn_806A76B0(DWC_LOGIN, "- copy temp loginid from pseudo login id\n");
                sLogin->mTempLoginId = sLogin->mUserData->mPseudo;
            } else {
                fn_806A76B0(DWC_LOGIN, "- create temp loginid from console user id\n");
                fn_806CF960(&sLogin->mTempLoginId);
            }
        } else {
            DWCRandContext context;

            fn_806A76B0(DWC_LOGIN, "    Hmm.. you are NOT the first times to get authentic login id.\n");
            DWCi_InitRand(&context, OSGetTime());
            fn_806CF0D0(&sLogin->mTempLoginId, DWCi_Rand(&context, 0));
        }
        fn_806CF570(&sLogin->mTempLoginId, sLogin->mGameCode, sLogin->mLoginName);
        userId = 0;
    }

    return fn_806D0980(sLogin->mPlayerName, sLogin->mLoginName + 9, userId, fn_806A72E0, fn_806A7400);
}

static void fn_806AF170(void) {
    fn_806D0EA0();
    if (!fn_806D1590()) {
        return;
    }

    if (fn_806D15E0()) {
        fn_806A76B0(DWC_LOGIN, " *** Auth Done\n");
        fn_806D1610(sLogin->mAuthToken, sLogin->mPartnerChallenge);
        fn_806D1660();
        if (fn_806CFAA0(sLogin->mUserData)) {
            if (DWCi_ConnectToGP() != GP_NO_ERROR) {
                return;
            }
            sLogin->mState = DWC_LOGIN_STATE_CONNECT;
        } else {
            fn_806CF0B0(&sLogin->mTempLoginId, fn_806D1670());
            if (DWCi_ConnectToGP() != GP_NO_ERROR) {
                return;
            }
            sLogin->mState = DWC_LOGIN_STATE_CREATE;
        }
    } else {
        int error = fn_806D1600();

        fn_806A76B0(DWC_LOGIN, " *** Auth Error [%d]\n", error);
        if (error <= -29000) {
            fn_806AEB10(9, error);
        } else {
            fn_806AEB10(2, error);
        }
    }
}

// The last name of a profile is the login id that owns it.
static void fn_806AF3F0(GPConnection* connection, GPGetInfoResponseArg* arg, void* param) {
    if (arg->result == GP_NO_ERROR) {
        if (sLogin->mState == DWC_LOGIN_STATE_CREATE) {
            if (arg->lastname[0] == '\0') {
                char lastName[21];

                fn_806A76B0(DWC_LOGIN, "    login id is authenticated. set lastname field.\n");
                fn_806CF570(&sLogin->mUserData->mPseudo, sLogin->mGameCode, lastName);
                if (fn_806AEBF0(gpSetInfos(connection, GP_LASTNAME, lastName)) != GP_NO_ERROR) {
                    return;
                }
                sLogin->mState = DWC_LOGIN_STATE_SET_INFO;
                if (fn_806AEBF0(gpGetInfo(connection, arg->profile, GP_DONT_CHECK_CACHE, GP_NON_BLOCKING,
                                          (GPCallback)fn_806AF3F0, NULL)) != GP_NO_ERROR) {
                    return;
                }
                fn_806A76B0(DWC_LOGIN, "    call gpSetInfos\n");
            } else {
                fn_806A76B0(DWC_LOGIN, "    this login id is used by anybody.... retry.\n");
                gpDisconnect(connection);
                fn_806AEF90();
                sLogin->mState = DWC_LOGIN_STATE_AUTH;
            }
        } else if (sLogin->mState == DWC_LOGIN_STATE_SET_INFO) {
            char lastName[21];

            fn_806CF570(&sLogin->mUserData->mPseudo, sLogin->mGameCode, lastName);
            if (strcmp(arg->lastname, lastName) == 0) {
                char loginId[21];

                fn_806CF570(&sLogin->mTempLoginId, sLogin->mGameCode, loginId);
                fn_806A76B0(DWC_LOGIN, "    Account is created : %s(%s) - %d.\n", loginId, lastName, arg->profile);
                fn_806CFD00(sLogin->mUserData, &sLogin->mTempLoginId, arg->profile);
                gpDisconnect(connection);
                if (DWCi_ConnectToGP() != GP_NO_ERROR) {
                    return;
                }
                sLogin->mState = DWC_LOGIN_STATE_CONNECT;
            } else {
                fn_806A76B0(DWC_LOGIN, "    Login but gpSetInfo failed... %s : %d retry gpGetInfo.\n", arg->lastname,
                            arg->profile);
                if (fn_806AEBF0(gpGetInfo(connection, arg->profile, GP_DONT_CHECK_CACHE, GP_NON_BLOCKING,
                                          (GPCallback)fn_806AF3F0, NULL)) != GP_NO_ERROR) {
                    return;
                }
            }
        }
    } else {
        fn_806A76B0(DWC_LOGIN, " ERROR: gpGetInfo. why??? : %d\n", arg->result);
    }
}

BOOL fn_806AF670(void) {
    if (sLogin != NULL && sLogin->mState == DWC_LOGIN_STATE_CONNECTED) {
        return TRUE;
    }

    return FALSE;
}
