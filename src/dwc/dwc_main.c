#include "dwc/dwc_main.h"

#include "dwc/dwc_common.h"
#include "dwc/dwc_friend.h"
#include "dwc/dwc_gamespy.h"
#include "dwc/dwc_login.h"
#include "dwc/dwc_match.h"
#include "dwc/dwc_memfunc.h"
#include "dwc/dwc_transport.h"

#include <ctype.h>
#include <macros.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DEFAULT_BUFFER_SIZE 0x2000
#define PLAYER_NAME_LENGTH 25
#define INVALID_AID 0xFF
#define PORT_BASE 0xC000
#define PORT_RANGE 0x4000
#define PRODUCT_NAMESPACE 16
#define PRODUCT_PARTNER 11
#define MASTER_SERVER_NUM 20
#define MASTER_SERVER_HASH 0x9CCF9319
#define MATCH_VERSION 90u
#define MATCH_STATUS_SERVER 6 // status of a friend that is a server

// 0x1498 bytes
typedef struct DWCControl {
    /* 0x0000 */ GT2Socket mGt2Socket;
    /* 0x0004 */ GT2ConnectionCallbacks mGt2Callbacks;
    /* 0x0014 */ int mSendSize;
    /* 0x0018 */ int mRecvSize;
    /* 0x001C */ GPConnection mGpConnection;
    /* 0x0020 */ DWCUserData* mUserData;
    /* 0x0024 */ int mState;
    /* 0x0028 */ int mLastState;
    /* 0x002C */ u8 mUnk002C;
    /* 0x002D */ u8 mIsClosing; // this console closes its connections
    /* 0x002E */ u8 mUnk002E[2];
    /* 0x0030 */ wchar_t mPlayerName[PLAYER_NAME_LENGTH + 1];
    /* 0x0064 */ int mProfileId;
    /* 0x0068 */ const char* mGameName;
    /* 0x006C */ const char* mSecretKey;
    /* 0x0070 */ DWCLoginCallback mLoginCallback;
    /* 0x0074 */ void* mLoginParam;
    /* 0x0078 */ DWCUpdateServersCallback mUpdateCallback;
    /* 0x007C */ void* mUpdateParam;
    /* 0x0080 */ DWCConnectCallback mConnectCallback;
    /* 0x0084 */ void* mConnectParam;
    /* 0x0088 */ DWCConnectionClosedCallback mClosedCallback;
    /* 0x008C */ void* mClosedParam;
    /* 0x0090 */ DWCLoginControl mLogin;
    /* 0x02F8 */ DWCFriendControl mFriend;
    /* 0x0360 */ DWCMatchControl mMatch;
    /* 0x0C70 */ DWCTransportInfo mTransport;
} DWCControl;

struct hostent;
struct hostent* gethostbyname(const char* name);
int GOAGetLastError(int socket);

static DWCControl* sControl = NULL;
static int sSocketError = 0;
static GT2Connection sConnections[DWC_CONNECTION_MAX];
static DWCConnectionInfo sConnectionInfos[DWC_CONNECTION_MAX];
static u8 sAids[DWC_CONNECTION_MAX];

static inline void DWCi_CacheHostNames(void);
static void DWCi_SetState(int state);
static BOOL DWCi_IsMatched(void);
static void DWCi_CloseQr2(void);
static int DWCi_DeleteNode(u8 aid);
static void fn_806B1B60(int error, int profileId, void* param);
static void fn_806B1CD0(int error, BOOL changed, void* param);
static void fn_806B1CF0(int error, BOOL cancel, BOOL self, BOOL isServer, int index, void* param);
static void fn_806B2000(GPConnection* connection, GPErrorArg* arg, void* param);
static void fn_806B2470(GPConnection* connection, GPRecvBuddyMessageArg* arg, void* param);
static void fn_806B2FC0(GT2Connection connection, GT2CloseReason reason);
static void fn_806B2FD0(GT2Connection connection, int latency);
static void fn_806B3030(GT2Socket socket);

static void DWCi_ClearConnections(void) {
    memset(sConnections, 0, sizeof(sConnections));
    memset(sConnectionInfos, 0, sizeof(sConnectionInfos));
}

void fn_806AF6A0(DWCUserData* userData, int productId, const char* secretKey, int sendSize, int recvSize,
                 DWCAccount* list, int listLength) {
    int length;

    fn_806A76B0(DWC_DEBUG, "!!DWC_InitFriendsMatch() was called!!\n");

    sControl = fn_806A72E0(4, sizeof(DWCControl));
    memset(sControl, 0, sizeof(DWCControl));
    fn_806A70E0();

    sControl->mGt2Socket = NULL;
    sControl->mGt2Callbacks.connected = fn_806B8D60;
    sControl->mGt2Callbacks.received = fn_806B25F0;
    sControl->mGt2Callbacks.closed = fn_806B2FC0;
    sControl->mGt2Callbacks.ping = fn_806B2FD0;
    sControl->mSendSize = sendSize ? sendSize : DEFAULT_BUFFER_SIZE;
    sControl->mRecvSize = recvSize ? recvSize : DEFAULT_BUFFER_SIZE;
    sControl->mGpConnection = NULL;
    sControl->mUserData = userData;
    sControl->mState = DWC_STATE_INIT;
    sControl->mLastState = DWC_STATE_INIT;
    sControl->mIsClosing = FALSE;
    sControl->mProfileId = 0;
    sControl->mGameName = gcd_gamename;
    sControl->mSecretKey = gcd_secret_key;
    sControl->mLoginCallback = NULL;
    sControl->mLoginParam = NULL;
    sControl->mUpdateCallback = NULL;
    sControl->mUpdateParam = NULL;
    sControl->mConnectCallback = NULL;
    sControl->mConnectParam = NULL;
    sControl->mClosedCallback = NULL;
    sControl->mClosedParam = NULL;
    DWCi_ClearConnections();

    fn_806AE750(&sControl->mLogin, userData, &sControl->mGpConnection, productId, userData->mGameCode,
                sControl->mPlayerName, fn_806B1B60, NULL);
    fn_806AC210(&sControl->mFriend, &sControl->mGpConnection, sControl->mPlayerName, list, listLength);
    DWCi_MatchInit(&sControl->mMatch, &sControl->mGpConnection, &sControl->mGt2Socket, &sControl->mGt2Callbacks,
                gcd_gamename, gcd_secret_key, list, listLength);
    fn_806CE090(&sControl->mTransport);

    length = strlen(secretKey) < sizeof(gcd_secret_key) ? strlen(secretKey) : sizeof(gcd_secret_key) - 1;
    fn_806A9CA0(gcd_secret_key, secretKey, length);
    gcd_secret_key[length] = '\0';
}

void fn_806AF910(void) {
    fn_806A76B0(DWC_DEBUG, "!!DWC_ShutdownFriendsMatch() was called!! stpDwcCnt = 0x%x\n", sControl);

    if (sControl == NULL) {
        return;
    }

    DWCi_CloseQr2();
    if (sControl->mMatch.mServerBrowser != NULL) {
        ServerBrowserFree(sControl->mMatch.mServerBrowser);
        sControl->mMatch.mServerBrowser = NULL;
    }
    fn_806CD4E0();
    fn_806AE4A0();
    CloseStatsConnection();
    fn_806AE4B0();

    if (sControl->mGpConnection != NULL) {
        gpSetCallback(&sControl->mGpConnection, GP_ERROR, NULL, NULL);
        gpSetCallback(&sControl->mGpConnection, GP_RECV_BUDDY_MESSAGE, NULL, NULL);
        gpSetCallback(&sControl->mGpConnection, GP_RECV_BUDDY_REQUEST, NULL, NULL);
        gpSetCallback(&sControl->mGpConnection, GP_RECV_BUDDY_STATUS, NULL, NULL);
        gpProcess(&sControl->mGpConnection);
        gpDestroy(&sControl->mGpConnection);
        sControl->mGpConnection = NULL;
    }

    fn_806AEBB0();
    fn_806ACF20();
    fn_806BB5E0();
    fn_806CE6F0();

    if (sControl->mGt2Socket != NULL) {
        gt2CloseSocket(sControl->mGt2Socket);
        sControl->mGt2Socket = NULL;
    }

    fn_806A7400(4, sControl, 0);
    sControl = NULL;
}

void fn_806AFAA0(void) {
    if (sControl == NULL || sControl->mState == DWC_STATE_INIT || fn_806A7110()) {
        return;
    }

    switch (sControl->mState) {
        case DWC_STATE_AVAILABLE_CHECK:
            switch (GSIAvailableCheckThink()) {
                case GSIACAvailable:
                    fn_806A76B0(DWC_ACHECK, "Confirmed the backend of GameSpy server.\n");
                    if (fn_806B17B0(gpInitialize(&sControl->mGpConnection, sControl->mLogin.mProductId,
                                                PRODUCT_NAMESPACE, PRODUCT_PARTNER))) {
                        return;
                    }
                    if (fn_806B17B0(gpSetCallback(&sControl->mGpConnection, GP_ERROR, (GPCallback)fn_806B2000, NULL))) {
                        return;
                    }
                    if (fn_806B17B0(gpSetCallback(&sControl->mGpConnection, GP_RECV_BUDDY_MESSAGE,
                                                  (GPCallback)fn_806B2470, NULL))) {
                        return;
                    }
                    if (fn_806B17B0(gpSetCallback(&sControl->mGpConnection, GP_RECV_BUDDY_AUTH,
                                                  (GPCallback)fn_806ACA80, NULL))) {
                        return;
                    }
                    if (fn_806B17B0(gpSetCallback(&sControl->mGpConnection, GP_RECV_BUDDY_REQUEST,
                                                  (GPCallback)fn_806AC9E0, NULL))) {
                        return;
                    }
                    if (fn_806B17B0(gpSetCallback(&sControl->mGpConnection, GP_RECV_BUDDY_STATUS,
                                                  (GPCallback)fn_806ACB10, NULL))) {
                        return;
                    }

                    DWCi_SetState(DWC_STATE_LOGIN);
                    if (!fn_806AE910()) {
                        fn_806AEB10(2, -20100);
                    }
                    break;
                case GSIACUnavailable:
                    fn_806AEB10(3, -20110);
                    return;
                case GSIACTemporarilyUnavailable:
                    fn_806AEB10(4, -20101);
                    return;
            }
            break;
        case DWC_STATE_LOGIN:
            fn_806AE960();
            break;
        case DWC_STATE_ONLINE:
            fn_806AC360();
            fn_806B5860(0);
            break;
        case DWC_STATE_MATCHING:
            fn_806B5860(1);
            fn_806AC360();
            break;
        case DWC_STATE_CONNECTED:
            fn_806CE250();
            fn_806AC360();
            if (sControl->mMatch.mUnk014 == 2 || sControl->mMatch.mUnk014 == 3) {
                fn_806B5860(1);
            } else if (sControl->mGt2Socket != NULL) {
                fn_806B5860(0);
            }
            break;
    }

    if (sControl->mMatch.mMustCloseQr2 == TRUE) {
        DWCi_CloseQr2();
    }
}

static void DWCi_SetPlayerName(const wchar_t* playerName) {
    int length;

    if (playerName == NULL || playerName[0] == L'\0') {
        length = 0;
    } else {
        memset(sControl->mPlayerName, 0, sizeof(sControl->mPlayerName));
        length = _StrLenW(playerName) <= PLAYER_NAME_LENGTH ? _StrLenW(playerName) : PLAYER_NAME_LENGTH;
        fn_806A9CA0(sControl->mPlayerName, playerName, length * sizeof(wchar_t));
    }
    sControl->mPlayerName[length] = L'\0';
}

BOOL fn_806AFDB0(const wchar_t* playerName, const char* reserved, DWCLoginCallback callback, void* param) {
    fn_806A76B0(DWC_DEBUG, "!!DWC_LoginAsync() was called!!\n");

    if (playerName == NULL) {
        fn_806A76B0(DWC_WARN, "ingamesn is NULL!!\n");
        return FALSE;
    }

    if (fn_806A7110() || sControl->mState != DWC_STATE_INIT) {
        fn_806A76B0(DWC_DEBUG, "But ignored.\n");
        return FALSE;
    }

    sControl->mLoginCallback = callback;
    sControl->mLoginParam = param;
    DWCi_SetPlayerName(playerName);

    DWCi_CacheHostNames();

    DWCi_SetState(DWC_STATE_AVAILABLE_CHECK);
    GSIStartAvailableCheck(sControl->mGameName);
    return TRUE;
}

// Asks for the addresses of all servers, so that later calls do not block.
static inline void DWCi_CacheHostNames(void) {
    char host[256];
    const char* gameName;
    u32 hash;

    do {
        if (gethostbyname("gpcm.gs.nintendowifi.net") == NULL) {
            break;
        }
        if (gethostbyname("gpsp.gs.nintendowifi.net") == NULL) {
            break;
        }
        if (gethostbyname("gamestats.gs.nintendowifi.net") == NULL) {
            break;
        }
        if (gethostbyname("gamestats2.gs.nintendowifi.net") == NULL) {
            break;
        }
        gameName = gcd_gamename;
        if (gameName == NULL) {
            return;
        }

        sprintf(host, "%s.available.gs.nintendowifi.net", gameName);
        if (gethostbyname(host) == NULL) {
            break;
        }
        sprintf(host, "%s.natneg1.gs.nintendowifi.net", gameName);
        if (gethostbyname(host) == NULL) {
            break;
        }
        sprintf(host, "%s.natneg2.gs.nintendowifi.net", gameName);
        if (gethostbyname(host) == NULL) {
            break;
        }
        sprintf(host, "%s.natneg3.gs.nintendowifi.net", gameName);
        if (gethostbyname(host) == NULL) {
            break;
        }
        sprintf(host, "%s.master.gs.nintendowifi.net", gameName);
        if (gethostbyname(host) == NULL) {
            break;
        }
        sprintf(host, "%s.gamestats.gs.nintendowifi.net", gameName);
        if (gethostbyname(host) == NULL) {
            break;
        }
        sprintf(host, "%s.gamestats2.gs.nintendowifi.net", gameName);
        if (gethostbyname(host) == NULL) {
            break;
        }

        // the server browser chooses the master server in the same way
        hash = 0;
        while (*gameName != '\0') {
            hash = hash * MASTER_SERVER_HASH + tolower(*gameName);
            gameName++;
        }
        sprintf(host, "%s.ms%d.gs.nintendowifi.net", gcd_gamename, hash % MASTER_SERVER_NUM);
        if (gethostbyname(host) == NULL) {
            break;
        }

        return;
    } while (FALSE);

    fn_806A76B0(DWC_WARN, "Failed to cache DNS query.\n");
}

BOOL fn_806B0180(const wchar_t* reserved, DWCUpdateServersCallback updateCallback, void* updateParam,
                 DWCFriendStatusCallback statusCallback, void* statusParam, DWCDeleteFriendCallback deleteCallback,
                 void* deleteParam) {
    fn_806A76B0(DWC_DEBUG, "!!DWC_UpdateServersAsync() was called!!\n");

    if (fn_806A7110() || sControl->mState < DWC_STATE_ONLINE || fn_806AC820()) {
        fn_806A76B0(DWC_DEBUG, "But ignored.\n");
        return FALSE;
    }

    sControl->mUpdateCallback = updateCallback;
    sControl->mUpdateParam = updateParam;
    fn_806AC850(sControl->mLogin.mAuthToken, sControl->mLogin.mPartnerChallenge, fn_806B1CD0, NULL, statusCallback,
                statusParam, deleteCallback, deleteParam);
    return TRUE;
}

BOOL fn_806B0260(int type, u8 playerNum, const char* filter, DWCConnectCallback callback, void* param,
                 DWCNewClientCallback newClientCallback, void* newClientParam,
                 DWCEvalCallback evalCallback, void* evalParam,
                 DWCAttemptCallback attemptCallback, const u8* userData, void* attemptParam) {
    fn_806A76B0(DWC_DEBUG, "!!DWC_ConnectToAnybodyAsync() was called!!\n");

    if (fn_806A7110() || sControl->mState != DWC_STATE_ONLINE) {
        fn_806A76B0(DWC_DEBUG, "But ignored.\n");
        return FALSE;
    }

    DWCi_ClearConnections();
    sControl->mConnectCallback = callback;
    sControl->mConnectParam = param;
    DWCi_SetState(DWC_STATE_MATCHING);
    sControl->mMatch.mMatchType = DWC_MATCH_TYPE_ANYBODY;
    sControl->mMatch.mUnk8C8 = 0;
    fn_806B42B0(type, playerNum - 1, filter, fn_806B1CF0, NULL, newClientCallback, newClientParam, evalCallback,
                evalParam, attemptCallback, userData, attemptParam);
    return TRUE;
}

// Removed by the linker. Reconstructed from the text at 0x807BDFB8; the name and body are not proven.
BOOL DWC_ConnectToFriendsAsync(int type, const u8* friendIndices, int friendNum, u8 playerNum,
                               DWCConnectCallback callback, void* param, DWCNewClientCallback newClientCallback,
                               void* newClientParam, DWCEvalCallback evalCallback, void* evalParam,
                               DWCAttemptCallback attemptCallback, const u8* userData, void* attemptParam) {
    fn_806A76B0(DWC_DEBUG, "!!DWC_ConnectToFriendsAsync() was called!!\n");

    if (fn_806A7110() || sControl->mState != DWC_STATE_ONLINE) {
        fn_806A76B0(DWC_DEBUG, "But ignored.\n");
        return FALSE;
    }

    DWCi_ClearConnections();
    sControl->mConnectCallback = callback;
    sControl->mConnectParam = param;
    DWCi_SetState(DWC_STATE_MATCHING);
    sControl->mMatch.mMatchType = DWC_MATCH_TYPE_FRIENDS;
    sControl->mMatch.mUnk8C8 = 0;
    DWCi_ConnectToFriendsAsync(type, friendIndices, friendNum, playerNum - 1, fn_806B1CF0, NULL, newClientCallback,
                               newClientParam, evalCallback, evalParam, attemptCallback, userData, attemptParam);
    return TRUE;
}

BOOL fn_806B0410(int type, u8 playerNum, DWCConnectCallback callback, void* param,
                 DWCNewClientCallback newClientCallback, void* newClientParam,
                 DWCAttemptCallback attemptCallback, const u8* userData, void* attemptParam) {
    fn_806A76B0(DWC_DEBUG, "!!DWC_SetupGameServer() was called!!\n");

    if (fn_806A7110() || sControl->mState != DWC_STATE_ONLINE) {
        fn_806A76B0(DWC_DEBUG, "But ignored.\n");
        return FALSE;
    }

    DWCi_ClearConnections();
    sControl->mConnectCallback = callback;
    sControl->mConnectParam = param;
    DWCi_SetState(DWC_STATE_MATCHING);
    sControl->mMatch.mMatchType = DWC_MATCH_TYPE_SERVER;
    sControl->mMatch.mUnk8C8 = 0;
    fn_806B4940(type, playerNum - 1, fn_806B1CF0, NULL, newClientCallback, newClientParam, attemptCallback,
                userData, attemptParam);
    return TRUE;
}

BOOL fn_806B05B0(int type, int serverIndex, DWCConnectCallback callback, void* param,
                 DWCNewClientCallback newClientCallback, void* newClientParam,
                 DWCAttemptCallback attemptCallback, const u8* userData, void* attemptParam) {
    GPBuddyStatus status;
    int buddyIndex = -1;
    char number[4];
    int profileId;
    int error;

    fn_806A76B0(DWC_DEBUG, "!!DWC_ConnectToGameServerAsync() was called!!\n");

    if (fn_806A7110() || sControl->mState != DWC_STATE_ONLINE) {
        fn_806A76B0(DWC_DEBUG, "But ignored.\n");
        return FALSE;
    }

    DWCi_ClearConnections();
    sControl->mConnectCallback = callback;
    sControl->mConnectParam = param;
    DWCi_SetState(DWC_STATE_MATCHING);

    profileId = fn_806ACC80(serverIndex);
    if (profileId == 0 || !gpIsBuddy(&sControl->mGpConnection, profileId)) {
        fn_806A76B0(DWC_ERROR, "pid %d is not buddy.\n", profileId);
        error = 11;
    } else {
        gpGetBuddyIndex(&sControl->mGpConnection, profileId, &buddyIndex);
        gpGetBuddyStatus(&sControl->mGpConnection, buddyIndex, &status);

        if (status.status != MATCH_STATUS_SERVER) {
            fn_806A76B0(DWC_ERROR, "pid %d is not game server.\n", profileId);
            error = 11;
        } else {
            number[0] = '0';
            if (fn_806CD3E0(&status)) {
                fn_806A76B0(DWC_ERROR, "pid %d is locked.\n", profileId);
                error = 24;
            } else {
                u8 maxNum;
                u8 num;

                fn_806ABA10("SCM", number, status.statusString, '/');
                maxNum = strtoul(number, NULL, 10);
                fn_806ABA10("SCN", number, status.statusString, '/');
                num = strtoul(number, NULL, 10);
                if (num == maxNum) {
                    fn_806A76B0(DWC_ERROR, "pid %d is fully occupied.\n", profileId);
                    error = 12;
                } else {
                    sControl->mMatch.mMatchType = DWC_MATCH_TYPE_CLIENT;
                    sControl->mMatch.mUnk8C8 = 0;
                    fn_806B4D20(type, profileId, fn_806B1CF0, NULL, newClientCallback, newClientParam,
                                attemptCallback, userData, attemptParam);
                    return TRUE;
                }
            }
        }
    }

    fn_806A7130(error, 0);
    sControl->mConnectCallback(error, FALSE, TRUE, FALSE, 0, sControl->mConnectParam);
    if (sControl != NULL && sControl->mState == DWC_STATE_MATCHING) {
        DWCi_SetState(DWC_STATE_ONLINE);
        fn_806BB440(1);
    }
    return TRUE;
}

// Removed by the linker. Reconstructed from the text at 0x807BE0A8; the name and body are not proven.
BOOL DWC_ConnectToGameServerByGroupID(int type, u32 groupId, DWCConnectCallback callback, void* param,
                                      DWCNewClientCallback newClientCallback, void* newClientParam,
                                      DWCAttemptCallback attemptCallback, const u8* userData, void* attemptParam) {
    fn_806A76B0(DWC_DEBUG, "!!DWC_ConnectToGameServerByGroupID() was called!!\n");

    if (fn_806A7110() || sControl->mState != DWC_STATE_ONLINE) {
        fn_806A76B0(DWC_DEBUG, "But ignored.\n");
        return FALSE;
    }

    DWCi_ClearConnections();
    sControl->mConnectCallback = callback;
    sControl->mConnectParam = param;
    DWCi_SetState(DWC_STATE_MATCHING);
    sControl->mMatch.mMatchType = DWC_MATCH_TYPE_CLIENT;
    DWCi_ConnectToGameServerByGroupID(type, groupId, fn_806B1CF0, NULL, newClientCallback, newClientParam,
                                      attemptCallback, userData, attemptParam);
    return TRUE;
}

BOOL fn_806B0950(DWCConnectionClosedCallback callback, void* param) {
    if (sControl == NULL) {
        return FALSE;
    }

    sControl->mClosedCallback = callback;
    sControl->mClosedParam = param;
    return TRUE;
}

int fn_806B0980(void) {
    BOOL isConnected = FALSE;
    int i;

    fn_806A76B0(DWC_DEBUG, "!!DWC_CloseAllConnectionsHard() was called!!\n");

    sControl->mMatch.mIsClosingAll = TRUE;
    if (fn_806B3160()) {
        return 1;
    }

    if (sControl == NULL || fn_806A7110() ||
        (sControl->mState != DWC_STATE_MATCHING && sControl->mState != DWC_STATE_CONNECTED)) {
        fn_806A76B0(DWC_DEBUG, "But ignored.\n");
        return -1;
    }

    for (i = 0; i < DWC_CONNECTION_MAX; i++) {
        if (sConnections[i] != NULL) {
            isConnected = TRUE;
            break;
        }
    }

    if (!isConnected) {
        fn_806CCCB0();
        fn_806A76B0(DWC_TRANSPORT, "Closed 0 connection.\n");
        fn_806BB440(1);
        fn_806CD4E0();
        DWCi_SetState(DWC_STATE_ONLINE);
        fn_806B9740();
        fn_806CCC90();
        fn_806CCB70(0);
        fn_806BBCA0();
        return 1;
    }

    sControl->mIsClosing = TRUE;
    gt2CloseAllConnectionsHard(sControl->mGt2Socket);

    // consoles without a connection to this one
    while (fn_806CCCB0() > 1) {
        for (i = 0; i < fn_806CCCB0(); i++) {
            DWCNodeInfo* node = fn_806CCED0(i);

            if (node->mProfileId != sControl->mProfileId) {
                fn_806B2600(NULL, GT2LocalClose, TRUE, node->mAid);
            }
        }
    }

    sControl->mIsClosing = FALSE;
    fn_806CCC90();
    fn_806CCB70(0);
    fn_806BBCA0();
    if (fn_806B1230() != DWC_STATE_ONLINE) {
        fn_806CD4E0();
        DWCi_SetState(DWC_STATE_ONLINE);
        fn_806B9740();
    }
    return 0;
}

int fn_806B0CF0(u8 aid) {
    if (fn_806B12F0()) {
        return fn_806B1A00(aid);
    }

    return -3;
}

int fn_806B0DE0(void) {
    if (sControl == NULL || !DWCi_IsMatched()) {
        return 0;
    }

    return fn_806CCCB0();
}

u8 fn_806B0E30(void) {
    DWCNodeInfo* node;

    if (sControl == NULL || !DWCi_IsMatched()) {
        return INVALID_AID;
    }

    node = fn_806CCF00(sControl->mProfileId);
    if (node == NULL) {
        return INVALID_AID;
    }
    return node->mAid;
}

int fn_806B0EB0(u8** aids) {
    int i;

    if (sControl == NULL || !DWCi_IsMatched()) {
        return 0;
    }

    memset(sAids, 0, sizeof(sAids));
    for (i = 0; i < fn_806CCCB0(); i++) {
        sAids[i] = fn_806CCED0(i)->mAid;
    }

    *aids = sAids;
    return fn_806CCCB0();
}

// The name is descriptive.
static u32 DWCi_GetAidBitmap(const u8* aids, int count) {
    u32 bitmap = 0;
    int i;

    for (i = 0; i < count; i++) {
        bitmap |= 1 << aids[i];
    }

    return bitmap;
}

u32 fn_806B0F80(void) {
    u8* aids;
    int count;

    if (sControl == NULL || !DWCi_IsMatched()) {
        return 0;
    }

    count = fn_806B0EB0(&aids);
    return DWCi_GetAidBitmap(aids, count);
}

BOOL fn_806B1170(u8 aid) {
    if (sControl == NULL) {
        return FALSE;
    }
    if (aid == fn_806B0E30()) {
        return FALSE;
    }

    return fn_806CCF50(aid) != NULL ? TRUE : FALSE;
}

int fn_806B1230(void) {
    if (sControl != NULL) {
        return sControl->mState;
    }

    return DWC_STATE_INIT;
}

u8 fn_806B1250(void) {
    DWCNodeInfo* node;

    if (sControl == NULL || sControl->mMatch.mState == 9 || sControl->mMatch.mState == 10 || sControl->mMatch.mState == 11 ||
        sControl->mMatch.mState == 0 || !sControl->mMatch.mIsConnected || sControl->mMatch.mRole == 0) {
        return INVALID_AID;
    }

    node = fn_806CCED0(0);
    if (node == NULL) {
        fn_806A76B0(DWC_WARN, "*** DWC_GetServerAID first node is NULL!!! ***\n");
        return INVALID_AID;
    }
    return node->mAid;
}

BOOL fn_806B12F0(void) {
    if (sControl == NULL) {
        return FALSE;
    }
    if (fn_806B1250() == INVALID_AID) {
        return FALSE;
    }

    return sControl->mMatch.mRole == 2;
}

int fn_806B13C0(void) {
    u16 port;
    GT2Result result;

    if (sControl->mGt2Socket != NULL) {
        fn_806A76B0(DWC_WARN, "gt2Socket is already made.\n");
        return 0;
    }

    port = PORT_BASE + fn_806ABB70(PORT_RANGE);
    fn_806A76B0(DWC_MATCH_NN, "--- Private port = %d ---\n", port);

    result = gt2CreateSocket(&sControl->mGt2Socket, gt2AddressToString(0, port, NULL), sControl->mSendSize,
                             sControl->mRecvSize, fn_806B3030);
    if (fn_806B1910(result)) {
        return result;
    }

    gt2Listen(sControl->mGt2Socket, fn_806B85B0);
    gt2SetUnrecognizedMessageCallback(sControl->mGt2Socket, fn_806B8430);
    return result;
}

GT2Connection fn_806B14D0(u8 aid) {
    int i;

    if (sControl == NULL) {
        return NULL;
    }

    for (i = 0; i < DWC_CONNECTION_MAX; i++) {
        if (sConnections[i] != NULL) {
            DWCConnectionInfo* info = gt2GetConnectionData(sConnections[i]);

            if (aid == info->mAid) {
                return sConnections[i];
            }
        }
    }

    return NULL;
}

u8 fn_806B1570(GT2Connection connection) {
    DWCConnectionInfo* info = gt2GetConnectionData(connection);

    if (info != NULL) {
        return info->mAid;
    }

    return INVALID_AID;
}

int fn_806B15B0(void) {
    int i;

    for (i = 0; i < DWC_CONNECTION_MAX; i++) {
        if (sConnections[i] == NULL) {
            return i;
        }
    }

    return -1;
}

GT2Connection* fn_806B1660(int index) {
    return &sConnections[index];
}

GT2Connection* fn_806B1680(int profileId, BOOL unk) {
    int i;

    for (i = 0; i < DWC_CONNECTION_MAX; i++) {
        if (sConnections[i] != NULL) {
            DWCConnectionInfo* info = gt2GetConnectionData(sConnections[i]);

            if (profileId == info->mProfileId) {
                return &sConnections[i];
            }
        }
    }

    return NULL;
}

DWCConnectionInfo* fn_806B1710(int index) {
    return &sConnectionInfos[index];
}

BOOL fn_806B1730(u8 aid) {
    int i;

    for (i = 0; i < DWC_CONNECTION_MAX; i++) {
        if (sConnections[i] != NULL) {
            DWCConnectionInfo* info = gt2GetConnectionData(sConnections[i]);

            if (aid == info->mAid) {
                return TRUE;
            }
        }
    }

    return FALSE;
}

static void DWCi_SetState(int state) {
    const char* names[] = { "DWC_STATE_INIT",   "DWC_STATE_AVAILABLE_CHECK", "DWC_STATE_LOGIN",
                            "DWC_STATE_ONLINE", "DWC_STATE_MATCHING",        "DWC_STATE_CONNECTED" };

    fn_806A76B0(DWC_DEBUG, "dwc state changed %s -> %s\n", names[sControl->mState], names[state]);
    sControl->mLastState = sControl->mState;
    sControl->mState = state;
}

int fn_806B17B0(int result) {
    int code;
    int error;

    if (result == GP_NO_ERROR) {
        return 0;
    }

    fn_806A76B0(DWC_ERROR, "Main, GP error %d\n", result);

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

    switch (sControl->mState) {
        case DWC_STATE_AVAILABLE_CHECK:
            code += -61000;
            fn_806AEB10(error, code);
            break;
        case DWC_STATE_LOGIN:
            code += -61000;
            if (sControl->mLogin.mState < DWC_LOGIN_STATE_AUTH) {
                fn_806AEB10(error, code);
            } else {
                fn_806A76B0(DWC_ERROR, "Not handle an error here.\n");
            }
            break;
        case DWC_STATE_MATCHING:
            code += -81000;
            fn_806B9500(error, code);
            break;
        default:
            code += -91000;
            break;
    }

    fn_806AC8F0(error, code);
    return result;
}

int fn_806B1910(int result) {
    int error;
    int code;

    if (result == GT2Success) {
        return 0;
    }

    fn_806A76B0(DWC_ERROR, "Main, GT2 error %d\n", result);

    switch (result) {
        case GT2OutOfMemory:
            error = 9;
            code = -1;
            break;
        case GT2Rejected:
        case GT2DuplicateAddress:
            error = 0;
            code = 0;
            result = GT2Success;
            break;
        case GT2NetworkError:
            error = 6;
            code = -10;
            break;
        case GT2AddressError:
            error = 6;
            code = -30;
            break;
        case GT2TimedOut:
            error = 6;
            code = -70;
            break;
        case GT2NegotiationError:
            error = 6;
            code = -80;
            break;
    }

    if (error != 0) {
        fn_806AEB10(error, code - 67000);
    }
    return result;
}

int fn_806B1A00(u8 aid) {
    GT2Connection connection;

    fn_806A76B0(DWC_DEBUG, "!!DWCi_CloseConnectionHard() was called!! aid = %d.\n", aid);

    if (sControl == NULL || fn_806A7110() ||
        (sControl->mState != DWC_STATE_MATCHING && sControl->mState != DWC_STATE_CONNECTED)) {
        fn_806A76B0(DWC_DEBUG, "But ignored.\n");
        return -1;
    }

    connection = fn_806B14D0(aid);
    if (connection == NULL) {
        DWCNodeInfo* node = fn_806CCF50(aid);

        if (node == NULL) {
            fn_806A76B0(DWC_DEBUG, "No connection!\n");
            return -2;
        }
        fn_806B2600(NULL, GT2LocalClose, TRUE, node->mAid);
        return 0;
    }

    gt2CloseConnectionHard(connection);
    return 0;
}

// Removed by the linker. Reconstructed from the text at 0x807BE298; the name and body are not proven.
int DWCi_CloseConnectionHardBitmap(u32 bitmap) {
    u8 i;

    fn_806A76B0(DWC_DEBUG, "!!DWCi_CloseConnectionHardBitmap() was called!! AID bitmap = 0x%x\n", bitmap);

    if (sControl == NULL || fn_806A7110() ||
        (sControl->mState != DWC_STATE_MATCHING && sControl->mState != DWC_STATE_CONNECTED)) {
        fn_806A76B0(DWC_DEBUG, "But ignored.\n");
        return -1;
    }

    for (i = 0; i < DWC_CONNECTION_MAX; i++) {
        if (bitmap & (1 << i)) {
            fn_806B1A00(i);
        }
    }
    return 0;
}

static void DWCi_CloseQr2(void) {
    if (sControl->mMatch.mQr2 != NULL) {
        qr2_shutdown(sControl->mMatch.mQr2);
        sControl->mMatch.mQr2 = NULL;
    }
    sControl->mMatch.mMustCloseQr2 = FALSE;
}

// TRUE if the consoles have their ids
static BOOL DWCi_IsMatched(void) {
    return sControl->mMatch.mMatchType == DWC_MATCH_TYPE_SERVER || sControl->mMatch.mIsConnected;
}

static void fn_806B1B60(int error, int profileId, void* param) {
    if (error == 0) {
        sControl->mProfileId = profileId;
        DWCi_SetState(DWC_STATE_ONLINE);
        fn_806ACDB0();
    } else {
        DWCi_SetState(DWC_STATE_INIT);
    }

    if (sControl->mLoginCallback != NULL) {
        sControl->mLoginCallback(error, profileId, sControl->mLoginParam);
    }
}

static void fn_806B1CD0(int error, BOOL changed, void* param) {
    sControl->mUpdateCallback(error, changed, sControl->mUpdateParam);
}

static void fn_806B1CF0(int error, BOOL cancel, BOOL self, BOOL isServer, int index, void* param) {
    int i;

    if (error == 0 && cancel) {
        if (sControl->mMatch.mState == 0) {
            DWCi_SetState(DWC_STATE_ONLINE);
            fn_806B9740();
        }
    } else if (error == 0) {
        DWCi_SetState(DWC_STATE_CONNECTED);
    }

    if (error == 0) {
        // the list is printed by the same lines in 0x806B2600; as a function of its own the loops get other registers
        fn_806A76B0(DWC_DEBUG, "[**node info]\n");
        for (i = 0; i < sControl->mMatch.mNodeList.mNodeNum; i++) {
            fn_806A76B0(DWC_DEBUG, "[%02d] aid = %d, pid = %u, qr2 pub adr=%s\n", i,
                        sControl->mMatch.mNodeList.mNodes[i].mAid, sControl->mMatch.mNodeList.mNodes[i].mProfileId,
                        gt2AddressToString(sControl->mMatch.mNodeList.mNodes[i].mPublicIp,
                                           sControl->mMatch.mNodeList.mNodes[i].mPublicPort, NULL));
        }

        fn_806A76B0(DWC_DEBUG, "[**user data]\n");
        for (i = 0; i < sControl->mMatch.mNodeList.mNodeNum; i++) {
            u8* userData = sControl->mMatch.mNodeList.mNodes[i].mUserData;

            fn_806A76B0(DWC_DEBUG, "[%02d] aid = %d  buf[ 0=%d 1=%d 2=%d 3=%d ]\n", i,
                        sControl->mMatch.mNodeList.mNodes[i].mAid, userData[0], userData[1],
                        userData[2], userData[3]);
        }
    }

    if (!sControl->mMatch.mIsClosingAll) {
        sControl->mConnectCallback(error, cancel, self, isServer, index, sControl->mConnectParam);
    }

    if (error != 0 && sControl != NULL &&
        (sControl->mState == DWC_STATE_MATCHING || sControl->mState == DWC_STATE_CONNECTED)) {
        DWCi_SetState(DWC_STATE_ONLINE);
    }
}

static void fn_806B2000(GPConnection* connection, GPErrorArg* arg, void* param) {
    const char* codeText;
    const char* resultText;

    if (arg->errorCode == GP_ADDBUDDY_ALREADY_BUDDY || arg->errorCode == GP_BM_NOT_BUDDY ||
        arg->errorCode == GP_DELBUDDY_NOT_BUDDY) {
        fn_806A76B0(DWC_DEBUG, "Ignore GP ALLREADY_BUDDY or NOT_BUDDY %d.\n", arg->errorCode);
        return;
    }

    switch (arg->result) {
        case GP_NO_ERROR:
            resultText = "GP_NO_ERROR";
            break;
        case GP_MEMORY_ERROR:
            resultText = "GP_MEMORY_ERROR";
            break;
        case GP_PARAMETER_ERROR:
            resultText = "GP_PARAMETER_ERROR";
            break;
        case GP_NETWORK_ERROR:
            resultText = "GP_NETWORK_ERROR";
            break;
        case GP_SERVER_ERROR:
            resultText = "GP_SERVER_ERROR";
            break;
        default:
            resultText = "Unknown result!\n";
            break;
    }

    switch (arg->errorCode) {
        case GP_GENERAL:
            codeText = "GP_GENERAL";
            break;
        case GP_PARSE:
            codeText = "GP_PARSE";
            break;
        case GP_NOT_LOGGED_IN:
            codeText = "GP_NOT_LOGGED_IN";
            break;
        case GP_BAD_SESSKEY:
            codeText = "GP_BAD_SESSKEY";
            break;
        case GP_DATABASE:
            codeText = "GP_DATABASE";
            break;
        case GP_NETWORK:
            codeText = "GP_NETWORK";
            break;
        case GP_FORCED_DISCONNECT:
            codeText = "GP_FORCED_DISCONNECT";
            break;
        case GP_CONNECTION_CLOSED:
            codeText = "GP_CONNECTION_CLOSED";
            break;
        case GP_LOGIN:
            codeText = "GP_LOGIN";
            break;
        case GP_LOGIN_TIMEOUT:
            codeText = "GP_LOGIN_TIMEOUT";
            break;
        case GP_LOGIN_BAD_NICK:
            codeText = "GP_LOGIN_BAD_NICK";
            break;
        case GP_LOGIN_BAD_EMAIL:
            codeText = "GP_LOGIN_BAD_EMAIL";
            break;
        case GP_LOGIN_BAD_PASSWORD:
            codeText = "GP_LOGIN_BAD_PASSWORD";
            break;
        case GP_LOGIN_BAD_PROFILE:
            codeText = "GP_LOGIN_BAD_PROFILE";
            break;
        case GP_LOGIN_PROFILE_DELETED:
            codeText = "GP_LOGIN_PROFILE_DELETED";
            break;
        case GP_LOGIN_CONNECTION_FAILED:
            codeText = "GP_LOGIN_CONNECTION_FAILED";
            break;
        case GP_LOGIN_SERVER_AUTH_FAILED:
            codeText = "GP_LOGIN_SERVER_AUTH_FAILED";
            break;
        case GP_NEWUSER:
            codeText = "GP_NEWUSER";
            break;
        case GP_NEWUSER_BAD_NICK:
            codeText = "GP_NEWUSER_BAD_NICK";
            break;
        case GP_NEWUSER_BAD_PASSWORD:
            codeText = "GP_NEWUSER_BAD_PASSWORD";
            break;
        case GP_UPDATEUI:
            codeText = "GP_UPDATEUI";
            break;
        case GP_UPDATEUI_BAD_EMAIL:
            codeText = "GP_UPDATEUI_BAD_EMAIL";
            break;
        case GP_NEWPROFILE:
            codeText = "GP_NEWPROFILE";
            break;
        case GP_NEWPROFILE_BAD_NICK:
            codeText = "GP_NEWPROFILE_BAD_NICK";
            break;
        case GP_NEWPROFILE_BAD_OLD_NICK:
            codeText = "GP_NEWPROFILE_BAD_OLD_NICK";
            break;
        case GP_UPDATEPRO:
            codeText = "GP_UPDATEPRO";
            break;
        case GP_UPDATEPRO_BAD_NICK:
            codeText = "GP_UPDATEPRO_BAD_NICK";
            break;
        case GP_ADDBUDDY:
            codeText = "GP_ADDBUDDY";
            break;
        case GP_ADDBUDDY_BAD_FROM:
            codeText = "GP_ADDBUDDY_BAD_FROM";
            break;
        case GP_ADDBUDDY_BAD_NEW:
            codeText = "GP_ADDBUDDY_BAD_NEW";
            break;
        case GP_ADDBUDDY_ALREADY_BUDDY:
            codeText = "GP_ADDBUDDY_ALREADY_BUDDY";
            break;
        case GP_AUTHADD:
            codeText = "GP_AUTHADD";
            break;
        case GP_AUTHADD_BAD_FROM:
            codeText = "GP_AUTHADD_BAD_FROM";
            break;
        case GP_AUTHADD_BAD_SIG:
            codeText = "GP_AUTHADD_BAD_SIG";
            break;
        case GP_STATUS:
            codeText = "GP_STATUS";
            break;
        case GP_BM:
            codeText = "GP_BM";
            break;
        case GP_BM_NOT_BUDDY:
            codeText = "GP_BM_NOT_BUDDY";
            break;
        case GP_GETPROFILE:
            codeText = "GP_GETPROFILE";
            break;
        case GP_GETPROFILE_BAD_PROFILE:
            codeText = "GP_GETPROFILE_BAD_PROFILE";
            break;
        case GP_DELBUDDY:
            codeText = "GP_DELBUDDY";
            break;
        case GP_DELBUDDY_NOT_BUDDY:
            codeText = "GP_DELBUDDY_NOT_BUDDY";
            break;
        case GP_DELPROFILE:
            codeText = "GP_DELPROFILE";
            break;
        case GP_DELPROFILE_LAST_PROFILE:
            codeText = "GP_DELPROFILE_LAST_PROFILE";
            break;
        case GP_SEARCH:
            codeText = "GP_SEARCH";
            break;
        case GP_SEARCH_CONNECTION_FAILED:
            codeText = "GP_SEARCH_CONNECTION_FAILED";
            break;
        default:
            codeText = "Unknown error code!\n";
            break;
    }

    if (arg->fatal) {
        fn_806A76B0(DWC_ERROR, "FATAL ERROR\n");
    } else {
        fn_806A76B0(DWC_ERROR, "ERROR\n");
    }
    fn_806A76B0(DWC_ERROR, "RESULT: %s (%d)\n", resultText, arg->result);
    fn_806A76B0(DWC_ERROR, "ERROR CODE: %s (0x%X)\n", codeText, arg->errorCode);
    fn_806A76B0(DWC_ERROR, "ERROR STRING: %s\n", arg->errorString);
    fn_806B17B0(GP_NETWORK_ERROR);
}

static void fn_806B2470(GPConnection* connection, GPRecvBuddyMessageArg* arg, void* param) {
    char version[12] = { 0 };
    char* message = arg->message;
    u32 length;

    if (memcmp(message, "GPCM", strlen("GPCM")) != 0) {
        fn_806A76B0(DWC_WARN, "Received undefined buddy message. '%s'\n", message);
        return;
    }

    message += strlen("GPCM");
    length = strchr(message, 'v') - message;
    strncpy(version, message, length);
    if (length > 10 || strtoul(version, NULL, 10) != MATCH_VERSION) {
        fn_806A76B0(DWC_WARN, "Received different version buddy message command. '%s'\n", message);
        return;
    }

    message += length + 1;
    if (memcmp(message, "MAT", strlen("MAT")) == 0) {
        if (sControl->mState == DWC_STATE_MATCHING ||
            (sControl->mState == DWC_STATE_CONNECTED &&
             (sControl->mMatch.mUnk014 == 2 || sControl->mMatch.mUnk014 == 3))) {
            message += strlen("MAT");
            fn_806B9410(connection, arg->profile, message);
        } else {
            fn_806A76B0(DWC_DEBUG, "Ignore delayed GP matching command.\n");
        }
    }
}

void fn_806B25F0(GT2Connection connection, GT2Byte* message, int size, GT2Bool reliable) {
    fn_806CE0F0(connection, message, size, reliable);
}


void fn_806B2600(GT2Connection connection, int reason, BOOL hasNoConnection, int aid) {
    int profileId = 0;
    int code;
    int i;
    BOOL isServer = FALSE;
    BOOL isValid;
    int error;

    if (fn_806BB6A0()) {
        fn_806A76B0(DWC_WARN, "Called DWC_ShutdownFriendsMatch() with unexpected status.\n");
        return;
    }

    switch (reason) {
        case GT2LocalClose:
        case GT2RemoteClose:
            error = 0;
            code = 0;
            break;
        case GT2CommunicationError:
        case GT2SocketError:
            error = 6;
            code = -7600;
            break;
        case GT2NotEnoughMemory:
            error = 9;
            code = -7601;
            break;
    }

    fn_806A76B0(DWC_DEBUG, "Connection was closed (reason %d) pseud(%d).\n", reason, hasNoConnection);

    if (error == 0) {
        DWCConnectionInfo* info;

        if (!hasNoConnection) {
            info = gt2GetConnectionData(connection);
            if (info == NULL) {
                return;
            }
            aid = info->mAid;
        }

        isValid = fn_806CCF50(aid) != NULL ? TRUE : FALSE;
        if (!hasNoConnection) {
            fn_806CE660(aid);
        }
        fn_806A76B0(DWC_DEBUG, "aid = %d (validity %d).\n", (u8)aid, isValid);

        if (fn_806CCEA0() != NULL && (u8)aid == fn_806CCEA0()->mAid) {
            isServer = TRUE;
            fn_806A76B0(DWC_DEBUG, "**** SC server was dead....****\n");
        }

        profileId = DWCi_DeleteNode(aid);
        sControl->mMatch.mSuspendBitmap &= ~(1 << (u8)aid);
        if (sControl->mMatch.mIsSuspending != 0 && isServer && !fn_806CB4C0()) {
            sControl->mMatch.mMustRestartSuspend = 1;
        }

        if (profileId == 0) {
            DWCConnectionInfo* connectionInfo = gt2GetConnectionData(fn_806B14D0(aid));

            profileId = connectionInfo->mProfileId;
            fn_806A76B0(DWC_DEBUG, "**** pid(%u) is not in node info.****\n", profileId);
        }

        if (!hasNoConnection) {
            sConnections[info->mIndex] = NULL;
        }
    }

    if (sControl->mMatch.mIsLocked == TRUE && fn_806B12F0()) {
        sControl->mMatch.mIsLocked = TRUE;
    } else if (sControl->mMatch.mMatchType == DWC_MATCH_TYPE_CLIENT ||
               sControl->mMatch.mMatchType == DWC_MATCH_TYPE_SERVER) {
        sControl->mMatch.mIsLocked = FALSE;
    } else if (fn_806B0DE0() == 1) {
        sControl->mMatch.mIsLocked = TRUE;
    } else {
        sControl->mMatch.mIsLocked = FALSE;
    }

    if (fn_806CB4C0()) {
        // the server is gone, and this console takes its place
        sControl->mMatch.mServerDownBitmap = 0;
        i = 0;
        while (i < fn_806CCCB0()) {
            DWCNodeInfo* node = fn_806CCED0(i);

            if (node->mProfileId != sControl->mMatch.mProfileId && fn_806B14D0(node->mAid) == NULL) {
                if (sControl->mClosedCallback != NULL) {
                    sControl->mClosedCallback(error, reason == GT2LocalClose ? TRUE : FALSE, isServer, node->mAid,
                                              fn_806ACCF0(node->mProfileId), sControl->mClosedParam);
                }
                DWCi_DeleteNode(node->mAid);
            } else {
                sControl->mMatch.mServerDownBitmap |= 1 << fn_806CCED0(i)->mAid;
                i++;
            }
        }
        fn_806A76B0(DWC_DEBUG, "[next server] serverDownBase bitmap = 0x%x\n", sControl->mMatch.mServerDownBitmap);
    }

    if (reason != GT2LocalClose && fn_806B12F0() == TRUE) {
        sControl->mMatch.mServerPollingTime = 0;
        if (fn_806CD3C0() && sControl->mMatch.mState == 16 && sControl->mMatch.mLastCommand.mCommand == 8) {
            sControl->mMatch.mLastCommand.mTime = 0;
        }
    }

    if (!sControl->mIsClosing && sControl->mState == DWC_STATE_CONNECTED && !isValid) {
        if (sControl->mMatch.mUnk014 == 2 && error == 0) {
            fn_806BB440(-1);
            fn_806BB3F0(profileId);
        }
        fn_806A76B0(DWC_DEBUG, "Closing process by matching SC.\n");
        return;
    }

    if (fn_806BAE10(error, code, profileId)) {
        fn_806A76B0(DWC_DEBUG, "Closing process by matching.\n");
        return;
    }

    if (error != 0) {
        fn_806A7130(error, code - 80000);
        return;
    }

    if (sControl->mMatch.mUnk014 == 2) {
        if (!sControl->mIsClosing) {
            fn_806BB440(-1);
        } else if (fn_806CCCB0() == 1) {
            fn_806BB440(1);
        }
    } else if (fn_806CCCB0() == 1) {
        fn_806BB440(1);
    }

    fn_806A76B0(DWC_DEBUG, "[**node info]\n");
    for (i = 0; i < sControl->mMatch.mNodeList.mNodeNum; i++) {
        fn_806A76B0(DWC_DEBUG, "[%02d] aid = %d, pid = %u, qr2 pub adr=%s\n", i,
                    sControl->mMatch.mNodeList.mNodes[i].mAid, sControl->mMatch.mNodeList.mNodes[i].mProfileId,
                    gt2AddressToString(sControl->mMatch.mNodeList.mNodes[i].mPublicIp,
                                       sControl->mMatch.mNodeList.mNodes[i].mPublicPort, NULL));
    }

    fn_806A76B0(DWC_DEBUG, "[**user data]\n");
    for (i = 0; i < sControl->mMatch.mNodeList.mNodeNum; i++) {
        u8* userData = sControl->mMatch.mNodeList.mNodes[i].mUserData;

        fn_806A76B0(DWC_DEBUG, "[%02d] aid = %d  buf[ 0=%d 1=%d 2=%d 3=%d ]\n", i,
                    sControl->mMatch.mNodeList.mNodes[i].mAid, userData[0], userData[1],
                    userData[2], userData[3]);
    }
    if (sControl->mMatch.mRole == 2) {
        qr2_send_statechanged(sControl->mMatch.mQr2);
    }

    if (sControl->mClosedCallback != NULL && isValid) {
        sControl->mClosedCallback(error, reason == GT2LocalClose ? TRUE : FALSE, isServer, aid, fn_806ACCF0(profileId),
                                  sControl->mClosedParam);
    }

    if (!sControl->mIsClosing && sControl->mMatch.mUnk014 == 2) {
        return;
    }

    if (fn_806CD150() == 1) {
        fn_806CCB70(1);
    }

    if (fn_806CCCB0() == 1) {
        if (sControl->mIsClosing) {
            fn_806CD4E0();
            DWCi_SetState(DWC_STATE_ONLINE);
            fn_806B9740();
            sControl->mMatch.mRole = 0;
        } else {
            fn_806CCB70(11);
        }
    } else if (sControl->mMatch.mUnk014 == 3 && isServer && fn_806CCCB0() >= 1) {
        if (fn_806CCCB0() == 1 && fn_806CCC70()) {
            fn_806CCB70(11);
        } else {
            fn_806CCB70(9);
        }
    }
}

// Returns the profile id, or 0 if the console is not in the match.
static int DWCi_DeleteNode(u8 aid) {
    DWCNodeInfo* node = fn_806CCF50(aid);
    int profileId;

    if (node == NULL) {
        return 0;
    }

    profileId = node->mProfileId;
    fn_806CCCC0(aid);
    return profileId;
}

static void fn_806B2FC0(GT2Connection connection, GT2CloseReason reason) {
    fn_806B2600(connection, reason, FALSE, INVALID_AID);
}

static void fn_806B2FD0(GT2Connection connection, int latency) {
    fn_806A76B0(DWC_TRANSPORT, "Ping: %dms\n", latency);
    fn_806CE1E0(connection, latency);
}

static void fn_806B3030(GT2Socket socket) {
    sSocketError = GOAGetLastError(gt2GetSocketSOCKET(socket));
    fn_806A76B0(DWC_ERROR, "Socket fatal error! (%d)\n", sSocketError);
    fn_806A7130(9, -97003);
    sControl->mGt2Socket = NULL;
}

u8 fn_806B30A0(void) {
    u8 aid = fn_806B1250();

    if (aid == INVALID_AID) {
        DWCNodeInfo* node = fn_806CCED0(0);

        if (node != NULL) {
            aid = node->mAid;
        }
    }

    return aid;
}
