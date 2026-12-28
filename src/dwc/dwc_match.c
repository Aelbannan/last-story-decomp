#include "dwc/dwc_match.h"

#include "dwc/dwc_common.h"
#include "dwc/dwc_friend.h"
#include "dwc/dwc_gamespy.h"
#include "dwc/dwc_login.h"
#include "dwc/dwc_main.h"
#include "dwc/dwc_memfunc.h"
#include "dwc/dwc_transport.h"

#include "gsPlatform.h"
#include "gsPlatformSocket.h"
#include "natneg.h"
#include "qr2regkeys.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MATCH_VERSION 90
#define INVALID_AID 0xFF
#define SUSPEND_NONE 0xFF

// Statuses of the player that friends see
#define STATUS_KEEP -1
#define STATUS_ONLINE 1
#define STATUS_PLAYING 2
#define STATUS_ANYBODY 3
#define STATUS_FRIENDS 4
#define STATUS_SERVER_CLIENT 5
#define STATUS_SERVER 6

// Keys that all consoles report to the master server
#define KEY_PID 50
#define KEY_MATCH_TYPE 51
#define KEY_MATCH_VERSION 52
#define KEY_EVAL 53
#define KEY_GROUP_ID 54
#define KEY_HOST_STATE 55
#define KEY_SUSPEND 56
#define KEY_USER 100 // first key of the application
#define KEY_USER_NUM 154
#define NUMPLAYERS_ID 8
#define MAXPLAYERS_ID 10
#define SEARCH_KEY_MAX 204
#define FILTER_SIZE 511

#define EVAL_MAX 0x7FFFFF
#define SEARCH_TIMEOUT 30000 // ms
#define SEARCH_RATIO_AUTO -2
#define SEARCH_RATIO_TOGGLE -1

#define GT2_CONNECT_TIMEOUT 5000 // ms
#define GT2_CONNECT_MAX 5
#define LATENCY_MAX 0xFFFF
// The name is descriptive. DWCi_SendMatchCommand compares the result of the only try with sbe_dnserror.
#define SB_RETRY_MAX 1
#define NN_BEGIN_MAX 1
#define NN_RETRY_MAX 1
#define QR2_RETRY_MAX 0
#define NN_FAILURE_MAX 5
#define SYN_RETRY_MAX 5
#define SYN_TIMEOUT 6000         // ms
#define SYN_CLOSE_TIMEOUT 3000   // ms
#define SUSPEND_RETRY_TIME 3000  // ms
#define POLLING_INTERVAL 15000   // ms

#define COMMAND_MAGIC "\xBBI\xCCM"
#define COMMAND_HEADER_SIZE 0x14
#define BUDDY_MESSAGE_SIZE 0x200

#define TICKS_PER_MSEC (DWC_BUS_CLOCK / 4 / 1000)

// Commands between the consoles
#define COMMAND_RESERVE        0x01
#define COMMAND_RESV_OK        0x02
#define COMMAND_RESV_DENY      0x03
#define COMMAND_RESV_WAIT      0x04
#define COMMAND_CANCEL_RESERVE 0x05
#define COMMAND_SERVER_ADDRESS 0x06
#define COMMAND_NEW_PID_AID    0x07
#define COMMAND_LINK_CLS_REQ   0x08
#define COMMAND_LINK_CLS_SUC   0x09
#define COMMAND_LINK_CLS_REP   0x0A
#define COMMAND_CANCEL         0x0C
#define COMMAND_CANCEL_SYN     0x0D // and the two that follow
#define COMMAND_CLOSE_CLIENT   0x10
#define COMMAND_KEEP_ALIVE     0x40
#define COMMAND_KEEP_ALIVE_ACK 0x41
#define COMMAND_SVDOWN_QUERY   0x52
#define COMMAND_SVDOWN_ACK     0x53
#define COMMAND_SVDOWN_NAK     0x54
#define COMMAND_SVDOWN_KEEP    0x55
#define COMMAND_SEARCH_GROUPID 0x70
#define COMMAND_SUSPEND_MATCH  0x82
#define COMMAND_POLLING        0x83

// Reasons to deny a reservation
enum DenyReason {
    DENY_FULL = 16,
    DENY_CLOSED = 17,
    DENY_CONDITION = 18,
    DENY_LOCKED = 19,
    DENY_CLIENT = 20,
    DENY_NOT_IN_LIST = 21,
    DENY_REJECTED = 22,
    DENY_OTHER_HOST = 23,
    DENY_MESH = 24
};

// Messages of the last handshake, by the type of the transport
enum SynType {
    SYN = 2,
    SYN_ACK = 3,
    ACK = 4
};

// Command in little endian order, 0x94 bytes
typedef struct MatchCommandData {
    /* 0x00 */ char mMagic[4];
    /* 0x04 */ u32 mVersion;
    /* 0x08 */ u8 mCommand;
    /* 0x09 */ u8 mSize; // of the data
    /* 0x0A */ u16 mPort;
    /* 0x0C */ u32 mIp;
    /* 0x10 */ u32 mProfileId;
    /* 0x14 */ u32 mData[DWC_COMMAND_DATA_MAX];
} MatchCommandData;

// Key of the application, 0xC bytes
typedef struct MatchKey {
    /* 0x0 */ u8 mId; // 0: unused
    /* 0x1 */ u8 mIsString;
    /* 0x2 */ u16 mUnk2;
    /* 0x4 */ char* mName;
    /* 0x8 */ const void* mValue;
} MatchKey;

static const char* DWCi_GetStateName(DWCMatchState state);

static const int sSelectRates[] = { 3, 3, 2, 2, 1, 1 };

static int sUnk = 5;
static int sSearchRatio = SEARCH_RATIO_AUTO;

static char* sFilter = NULL;
static BOOL sIsInBrowserCallback = FALSE;
static BOOL sMustFreeBrowser = FALSE;
static BOOL sIsInNNCallback = FALSE;
static BOOL sMustFreeNN = FALSE;
static MatchKey sKeys[KEY_USER_NUM] = { 0 };
static s64 sStateTime = 0;
extern DWCMatchControl* gControl;

// The functions of this file reach the control through an inline function: the game loads the pointer before the
// call in "control->x = function()". Its name is descriptive.
static inline DWCMatchControl* DWCi_GetControl(void) {
    return gControl;
}

static inline s64 DWCi_GetTick(void) {
    return OSGetTime();
}

// Compared as an int in the game. Its name is descriptive.
static inline int DWCi_GetRole(void) {
    return DWCi_GetControl()->mRole;
}

// The game reads it before the calls in the other arguments of DWCi_ConnectToGameServerAsync. Its name is descriptive.
static inline int DWCi_GetConnectionType(void) {
    return DWCi_GetControl()->mConnectionType;
}

// Profile id of this console. Its name is descriptive.
static inline int DWCi_GetProfileId(void) {
    return DWCi_GetControl()->mProfileId;
}

// The game tests the pointer and reads the state again where the state is already known. Its name is descriptive.
static inline int DWCi_GetState(const DWCMatchControl* control) {
    return control != NULL ? control->mState : 0;
}

static BOOL DWCi_InsertNode(const DWCNodeInfo* node);
static inline DWCNodeInfo* DWCi_GetOwnNode(void) {
    return DWCi_NodeInfoList_GetNodeInfoForProfileID(DWCi_GetControl()->mProfileId);
}
static BOOL DWCi_CancelConnection(int profileId);
static u8 DWCi_GetAid(int profileId);
static int DWCi_HandleNNError(int result);

static inline u16 DWCi_SwapEndian16(u16 value) {
    return (value >> 8) | (value << 8);
}

static BOOL DWCi_CanCancel(void) {
    if (DWCi_IsError()) {
        return FALSE;
    }
    if (gControl == NULL || DWC_GetState() != 4 || DWCi_GetControl()->mIsCanceling) {
        return FALSE;
    }
    return TRUE;
}

// Removed by the linker. Reconstructed from the texts at 0x807BE9D8 and 0x807BEA04; the name and body are not proven.
// Nothing else changes the switch that lets friends see if the match is locked.
BOOL DWC_RegisterMatchStatus(BOOL isRegistered) {
    DWC_Printf(DWC_DEBUG, "!!DWC_RegisterMatchStatus() was called!!\n");

    if (gControl == NULL || DWCi_IsError()) {
        DWC_Printf(DWC_DEBUG, "But ignored.\n");
        return FALSE;
    }

    DWCi_GetControl()->mUnk908 = isRegistered;
    return TRUE;
}

BOOL DWC_CancelMatching(void) {
    BOOL result;

    if (DWCi_CanCancel()) {
        DWCi_DoCancelMatch();
        result = TRUE;
    } else {
        if (!DWCi_GetControl()->mIsClosingAll) {
            DWC_Printf(DWC_DEBUG, "Now unable to cancel.\n");
        }
        result = FALSE;
    }

    DWCi_GetControl()->mIsClosingAll = FALSE;
    return result;
}

// TRUE if the server does not accept more consoles.
static BOOL DWCi_IsServerLocked(void) {
    if (!DWCi_GetControl()->mUnk908) {
        return FALSE;
    }
    if (DWC_IsServerMyself() &&
        (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_FRIENDS || DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_CLIENT ||
         DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_SERVER) &&
        !DWCi_GetControl()->mIsLocked) {
        return TRUE;
    }
    return FALSE;
}

// Number of consoles that friends see; a server without clients counts itself.
static int DWCi_GetEntryNum(void) {
    int num = DWCi_GetControl()->mNodeList.mNodeNum;

    if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_SERVER && num == 0) {
        num = 1;
    }
    return num;
}

static void DWCi_MakeStatusString(char* statusString) {
    char number[12];

    snprintf(number, sizeof(number), "%u", DWCi_GetControl()->mMaxNodeNum + 1);
    DWC_SetCommonKeyValueString("SCM", number, statusString, '/');
    snprintf(number, sizeof(number), "%u", DWCi_GetEntryNum());
    DWC_AddCommonKeyValueString("SCN", number, statusString, '/');
    snprintf(number, sizeof(number), "%u", MATCH_VERSION);
    DWC_AddCommonKeyValueString("VER", number, statusString, '/');
    snprintf(number, sizeof(number), "%u", DWCi_IsServerLocked() ? 1 : 0);
    DWC_AddCommonKeyValueString("LCK", number, statusString, '/');
}

static u8 DWCi_GetNewKeyId(void) {
    u8 i;

    for (i = 0; i < KEY_USER_NUM; i++) {
        if (sKeys[i].mId == 0) {
            return i + KEY_USER;
        }
    }
    return 0;
}

u8 DWC_AddMatchKeyInt(u8 id, const char* name, const int* value) {
    if (name == NULL || value == NULL) {
        return 0;
    }

    if (id >= KEY_USER && sKeys[id - KEY_USER].mId != 0) {
        if (sKeys[id - KEY_USER].mName != NULL && strcmp(sKeys[id - KEY_USER].mName, name) != 0) {
            return 0;
        }
    } else {
        id = DWCi_GetNewKeyId();
        if (id == 0) {
            return 0;
        }
    }

    sKeys[id - KEY_USER].mId = id;
    sKeys[id - KEY_USER].mIsString = FALSE;
    sKeys[id - KEY_USER].mUnk2 = 0;
    if (sKeys[id - KEY_USER].mName != NULL) {
        DWC_Free(4, sKeys[id - KEY_USER].mName, 0);
    }
    sKeys[id - KEY_USER].mName = DWC_Alloc(4, strlen(name) + 1);
    if (sKeys[id - KEY_USER].mName == NULL) {
        DWCi_StopMatching(9, -80001);
        return 0;
    }
    strcpy(sKeys[id - KEY_USER].mName, name);
    DWC_Printf(DWC_DEBUG, "DWC_AddMatchKeyInt: key='%s', value=%d\n", name, *value);
    sKeys[id - KEY_USER].mValue = value;
    qr2_register_keyA(id, sKeys[id - KEY_USER].mName);
    return id;
}

u8 DWC_AddMatchKeyString(u8 id, const char* name, const char* value) {
    if (name == NULL || value == NULL) {
        return 0;
    }

    if (id >= KEY_USER && sKeys[id - KEY_USER].mId != 0) {
        if (sKeys[id - KEY_USER].mName != NULL && strcmp(sKeys[id - KEY_USER].mName, name) != 0) {
            return 0;
        }
    } else {
        id = DWCi_GetNewKeyId();
        if (id == 0) {
            return 0;
        }
    }

    sKeys[id - KEY_USER].mId = id;
    sKeys[id - KEY_USER].mIsString = TRUE;
    sKeys[id - KEY_USER].mUnk2 = 0;
    if (sKeys[id - KEY_USER].mName != NULL) {
        DWC_Free(4, sKeys[id - KEY_USER].mName, 0);
    }
    sKeys[id - KEY_USER].mName = DWC_Alloc(4, strlen(name) + 1);
    if (sKeys[id - KEY_USER].mName == NULL) {
        DWCi_StopMatching(9, -80001);
        return 0;
    }
    strcpy(sKeys[id - KEY_USER].mName, name);
    DWC_Printf(DWC_DEBUG, "DWC_AddMatchKeyString: key='%s' value='%s'\n", name, value);
    sKeys[id - KEY_USER].mValue = value;
    qr2_register_keyA(id, sKeys[id - KEY_USER].mName);
    return id;
}

int DWC_GetMatchIntValue(int index, const char* key, int defaultValue) {
    SBServer server;

    if (gControl == NULL || DWCi_IsError()) {
        return defaultValue;
    }

    server = ServerBrowserGetServer(DWCi_GetControl()->mServerBrowser, index);
    if (server != NULL) {
        return SBServerGetIntValueA(server, key, defaultValue);
    }
    return defaultValue;
}

const char* DWC_GetMatchStringValue(int index, const char* key, const char* defaultValue) {
    SBServer server;

    if (gControl == NULL || DWCi_IsError()) {
        return defaultValue;
    }

    server = ServerBrowserGetServer(DWCi_GetControl()->mServerBrowser, index);
    if (server != NULL) {
        return SBServerGetStringValueA(server, key, defaultValue);
    }
    return defaultValue;
}

u32 DWC_GetLastMatchingType(void) {
    if (gControl == NULL) {
        return 0;
    }

    return DWCi_GetControl()->mGroupId;
}

// All consoles of the list count as alive now. The name is descriptive.
static void DWCi_ResetAliveTimes(void) {
    int i;

    for (i = 0; i < DWCi_GetControl()->mNodeList.mNodeNum; i++) {
        DWCi_ResetLastSomeDataRecvTimeByAid(DWCi_NodeInfoList_GetNodeInfoForIndex(i)->mAid);
    }
}

BOOL DWC_RequestSuspendMatchAsync(BOOL suspend, DWCSuspendCallback callback, void* param) {
    DWC_Printf(DWC_DEBUG, "!!DWC_RequestSuspendMatchAsync(%s) was called!!\n", suspend ? "TRUE" : "FALSE");
    return DWCi_RequestSuspendMatchAsync(suspend, callback, param);
}

// TRUE if this console waits like the others.
static BOOL DWCi_IsWaiting(void) {
    if (DWC_IsServerMyself()) {
        if (DWCi_GetControl()->mState == DWC_MATCH_STATE_SV_WAITING || DWCi_GetControl()->mState == DWC_MATCH_STATE_SEARCH_OWN) {
            return TRUE;
        }
        return FALSE;
    }
    return TRUE;
}

BOOL DWC_GetSuspendMatch(void) {
    int isSuspended = -1;
    u32 bitmap;

    if (gControl == NULL) {
        return FALSE;
    }
    if (DWCi_GetRole() == DWC_MATCH_ROLE_NONE) {
        return FALSE;
    }
    if (DWC_GetNumConnectionHost() == 0) {
        return FALSE;
    }

    bitmap = DWCi_GetControl()->mSuspendBitmap;
    bitmap &= DWC_GetAIDBitmap();
    if (!DWCi_IsWaiting()) {
        bitmap &= ~(1 << DWC_GetMyAID());
    }

    if ((bitmap ^ DWC_GetAIDBitmap()) == 0) {
        isSuspended = TRUE;
    } else if ((bitmap & DWC_GetAIDBitmap()) == 0) {
        isSuspended = FALSE;
    }

    if (isSuspended != -1) {
        DWCi_GetControl()->mIsSuspended = isSuspended == TRUE;
    }
    return DWCi_GetControl()->mIsSuspended;
}

static void DWCi_ClearKeys(void) {
    int i;

    for (i = 0; i < KEY_USER_NUM; i++) {
        if (sKeys[i].mName != NULL) {
            DWC_Free(4, sKeys[i].mName, 0);
        }
    }
    memset(sKeys, 0, sizeof(sKeys));
}

void DWCi_MatchInit(DWCMatchControl* control, GPConnection* connection, GT2Socket* socket,
                 GT2ConnectionCallbacks* callbacks, const char* gameName, const char* secretKey, DWCAccount* list,
                 int listLength) {
    gControl = control;
    sStateTime = DWCi_GetTick();
    DWCi_GetControl()->mGpConnection = connection;
    DWCi_GetControl()->mGt2Socket = socket;
    DWCi_GetControl()->mGt2Callbacks = callbacks;
    DWCi_GetControl()->mQr2 = NULL;
    DWCi_GetControl()->mQr2Ip = 0;
    DWCi_GetControl()->mQr2Port = 0;
    DWCi_GetControl()->mServerBrowser = NULL;
    DWCi_SetMatchStatus(DWC_MATCH_STATE_INIT);
    DWCi_GetControl()->mUnk019 = 0;
    DWCi_GetControl()->mProfileId = 0;
    DWCi_GetControl()->mGameName = gameName;
    DWCi_GetControl()->mSecretKey = secretKey;
    DWCi_GetControl()->mFriendList = list;
    DWCi_GetControl()->mFriendListLength = listLength;
    memset(DWCi_GetControl()->mFriendIndices, 0, sizeof(DWCi_GetControl()->mFriendIndices));
    DWCi_GetControl()->mFriendNum = 0;
    DWCi_GetControl()->mConnectCallback = NULL;
    DWCi_GetControl()->mConnectParam = NULL;
    DWCi_GetControl()->mEvalCallback = NULL;
    DWCi_GetControl()->mEvalParam = NULL;
    DWCi_GetControl()->mUnk8B8 = 0;
    DWCi_GetControl()->mServerDownBitmap = 0;
    DWCi_GetControl()->mGroupId = 0;
    DWCi_GetControl()->mUnk8C4 = 0;
    DWCi_GetControl()->mUnk8C8 = FALSE;
    DWCi_GetControl()->mMatchType = DWC_MATCH_TYPE_ANYBODY;
    DWCi_GetControl()->mRole = DWC_MATCH_ROLE_NONE;
    DWCi_GetControl()->mSearchTimeout = 0;
    DWCi_GetControl()->mServerPollingId = 0;
    DWCi_GetControl()->mUnk908 = TRUE;
    DWCi_GetControl()->mIsClosingAll = FALSE;
    DWCi_GetControl()->mResvRetryMax = 0;
    DWC_Printf(DWC_DEBUG, "ServerBrowserLimitUpdate timeout reset.(%s)\n", __FUNCTION__);
    DWCi_GetControl()->mConnectionType = 0;
    memset(&DWCi_GetControl()->mNodeList, 0, sizeof(DWCi_GetControl()->mNodeList));
    memset(&DWCi_GetControl()->mNewNode, 0, sizeof(DWCi_GetControl()->mNewNode));
    DWCi_ClearKeys();
    DWCi_ResetMatchParam(0);
}

int DWCi_QR2Startup(int profileId) {
    int error;
    int retry;

    if (DWCi_GetControl()->mQr2 != NULL) {
        DWC_Printf(DWC_MATCH_NN, "QR2 is already set up.\n");
        return 0;
    }

    for (retry = 0; retry <= QR2_RETRY_MAX; retry++) {
        error = qr2_init_socketA(&DWCi_GetControl()->mQr2, gt2GetSocketSOCKET(*DWCi_GetControl()->mGt2Socket),
                                 gt2GetLocalPort(*DWCi_GetControl()->mGt2Socket), DWCi_GetControl()->mGameName,
                                 DWCi_GetControl()->mSecretKey, 1, 1, DWCi_QR2ServerKeyCallback, DWCi_QR2PlayerKeyCallback, DWCi_QR2TeamKeyCallback,
                                 DWCi_QR2KeyListCallback, DWCi_QR2CountCallback, DWCi_QR2AddErrorCallback, NULL);
        if (error == e_qrnoerror) {
            break;
        }
        qr2_shutdown(DWCi_GetControl()->mQr2);
        DWCi_GetControl()->mQr2 = NULL;
        if (error != e_qrdnserror || retry == QR2_RETRY_MAX) {
            DWCi_HandleQR2Error(error);
            return error;
        }
    }

    DWCi_GetControl()->mQr2Ip = 0;
    DWCi_GetControl()->mQr2Port = 0;
    qr2_register_publicaddress_callback(DWCi_GetControl()->mQr2, DWCi_QR2PublicAddrCallback);
    qr2_register_natneg_callback(DWCi_GetControl()->mQr2, DWCi_QR2NatnegCallback);
    qr2_register_clientmessage_callback(DWCi_GetControl()->mQr2, DWCi_QR2ClientMsgCallback);
    fn_806CD460();
    qr2_send_statechanged(DWCi_GetControl()->mQr2);
    return error;
}

static void DWCi_MakeSearchFilter(char* filter, int profileId, u8 maxNodeNum, int matchType, u8 hostState) {
    char hostFilter[FILTER_SIZE];

    if (hostState == 3) {
        snprintf(hostFilter, sizeof(hostFilter), "(%s = %u or %s = %u)", "dwc_hoststate", 0, "dwc_hoststate", 2);
    } else {
        snprintf(hostFilter, sizeof(hostFilter), "%s = %u", "dwc_hoststate", hostState);
    }
    snprintf(filter, FILTER_SIZE,
             "%s = %d and %s != %u and maxplayers = %d and numplayers < %d and %s = %d and %s = %u and %s", "dwc_mver",
             MATCH_VERSION, "dwc_pid", profileId, maxNodeNum, maxNodeNum, "dwc_mtype", matchType, "dwc_suspend", 0,
             hostFilter);
}

static void DWCi_SetUserData(const u8* userData) {
    if (userData != NULL) {
        memcpy(DWCi_GetControl()->mUserData, userData, sizeof(DWCi_GetControl()->mUserData));
    } else {
        memset(DWCi_GetControl()->mUserData, 0, sizeof(DWCi_GetControl()->mUserData));
    }
}

static void DWCi_InitServerBrowser(void) {
    if (DWCi_GetControl()->mServerBrowser == NULL) {
        DWCi_GetControl()->mServerBrowser = ServerBrowserNewA(DWCi_GetControl()->mGameName, DWCi_GetControl()->mGameName, DWCi_GetControl()->mSecretKey, 0, 20, 1,
                                               SBFalse, DWCi_SBCallback, NULL);
    }
}

static void DWCi_SetRole(u8 role) {
    DWCi_GetControl()->mRole = role;
    if (DWCi_GetControl()->mQr2 != NULL) {
        qr2_send_statechanged(DWCi_GetControl()->mQr2);
    }
}

// The errors come from the GameSpy SDK that the match type uses.
static int DWCi_HandleError(int error) {
    if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_ANYBODY) {
        return DWCi_HandleSBError(error);
    } else {
        return fn_806C5C10(error);
    }
}

void DWCi_ConnectToAnybodyAsync(int type, u8 maxNodeNum, const char* filter, DWCConnectCallback callback, void* param,
                 DWCNewClientCallback newClientCallback, void* newClientParam, DWCEvalCallback evalCallback,
                 void* evalParam, DWCAttemptCallback attemptCallback, const u8* userData, void* attemptParam) {
    if (sFilter != NULL) {
        DWC_Free(4, sFilter, 0);
        sFilter = NULL;
    }

    if (filter != NULL) {
        char searchFilter[FILTER_SIZE];
        int length;
        u32 size;

        // the longest text that the library adds
        DWCi_MakeSearchFilter(searchFilter, -1, DWC_NODE_MAX, 3, 3);
        length = strlen(searchFilter);
        size = FILTER_SIZE - length - strlen(" and ()");
        sFilter = DWC_Alloc(4, size);
        if (sFilter == NULL) {
            DWCi_StopMatching(9, -80001);
            return;
        }
        DWCi_Np_CPUCopyFast(sFilter, filter, size);
        sFilter[size - 1] = '\0';
    }

    DWCi_SetMatchCommonParam(0, maxNodeNum, callback, param);
    DWCi_GetControl()->mNewClientCallback = newClientCallback;
    DWCi_GetControl()->mNewClientParam = newClientParam;
    DWCi_GetControl()->mEvalCallback = evalCallback;
    DWCi_GetControl()->mEvalParam = evalParam;
    DWCi_GetControl()->mConnectionType = type;
    DWCi_GetControl()->mAttemptCallback = attemptCallback;
    DWCi_SetUserData(userData);
    DWCi_GetControl()->mAttemptParam = attemptParam;
    DWCi_SetMatchStatus(DWC_MATCH_STATE_SEARCH_OWN);
    DWCi_InitServerBrowser();
    if (DWCi_GetControl()->mServerBrowser == NULL) {
        if (DWCi_HandleSBError(5)) {
            return;
        }
    }

    DWCi_GPSetServerStatus(STATUS_ANYBODY);
    if (DWCi_GetControl()->mQr2 == NULL) {
        if (DWCi_QR2Startup(DWCi_GetControl()->mProfileId)) {
            return;
        }
    } else {
        qr2_send_statechanged(DWCi_GetControl()->mQr2);
    }
    if (DWCi_HandleSBError(DWCi_SBUpdateAsync(DWCi_GetControl()->mProfileId))) {
        return;
    }
}

static void DWCi_CreateGroupId(void) {
    u32 groupId = DWCi_GetControl()->mProfileId + DWCi_GetMathRand32(10000000) + 100000000;

    DWC_Printf(DWC_INFO, "Create New Group ID:%u\n", groupId);
    DWCi_GetControl()->mGroupId = groupId;
}

// Removed by the linker. Reconstructed from the text of DWC_ConnectToFriendsAsync at 0x807BDFB8 and from the
// list of friends, which nothing else fills; the name and body are not proven.
// Without a list all friends are possible.
void DWCi_ConnectToFriendsAsync(int type, const u8* friendIndices, int friendNum, u8 maxNodeNum,
                                DWCConnectCallback callback, void* param, DWCNewClientCallback newClientCallback,
                                void* newClientParam, DWCEvalCallback evalCallback, void* evalParam,
                                DWCAttemptCallback attemptCallback, const u8* userData, void* attemptParam) {
    int i;

    DWCi_SetMatchCommonParam(1, maxNodeNum, callback, param);
    if (friendIndices == NULL) {
        friendNum = DWCi_GetControl()->mFriendListLength;
    }
    for (i = 0; i < friendNum; i++) {
        DWCi_GetControl()->mFriendIndices[i] = friendIndices != NULL ? friendIndices[i] : i;
    }
    DWCi_GetControl()->mFriendNum = friendNum;
    DWCi_GetControl()->mNewClientCallback = newClientCallback;
    DWCi_GetControl()->mNewClientParam = newClientParam;
    DWCi_GetControl()->mEvalCallback = evalCallback;
    DWCi_GetControl()->mEvalParam = evalParam;
    DWCi_GetControl()->mConnectionType = type;
    DWCi_GetControl()->mAttemptCallback = attemptCallback;
    DWCi_SetUserData(userData);
    DWCi_GetControl()->mAttemptParam = attemptParam;
    DWCi_SetMatchStatus(DWC_MATCH_STATE_SEARCH_OWN);
    DWCi_InitServerBrowser();
    if (DWCi_GetControl()->mServerBrowser == NULL) {
        if (DWCi_HandleSBError(5)) {
            return;
        }
    }

    if (fn_806C5C10(DWCi_GPSetServerStatus(STATUS_FRIENDS))) {
        return;
    }
    if (DWCi_GetControl()->mQr2 == NULL) {
        if (DWCi_QR2Startup(DWCi_GetControl()->mProfileId)) {
            return;
        }
    } else {
        qr2_send_statechanged(DWCi_GetControl()->mQr2);
    }
    if (DWCi_HandleSBError(DWCi_SBUpdateAsync(DWCi_GetControl()->mProfileId))) {
        return;
    }
}

void DWCi_SetupGameServer(int type, u8 maxNodeNum, DWCConnectCallback callback, void* param,
                 DWCNewClientCallback newClientCallback, void* newClientParam, DWCAttemptCallback attemptCallback,
                 const u8* userData, void* attemptParam) {
    DWCi_SetMatchCommonParam(2, maxNodeNum, callback, param);
    DWCi_GetControl()->mNewClientCallback = newClientCallback;
    DWCi_GetControl()->mNewClientParam = newClientParam;
    DWCi_GetControl()->mConnectionType = type;
    DWCi_GetControl()->mAttemptCallback = attemptCallback;
    DWCi_SetUserData(userData);
    DWCi_GetControl()->mAttemptParam = attemptParam;
    DWCi_SetMatchStatus(DWC_MATCH_STATE_SEARCH_OWN);
    if (fn_806C5C10(DWCi_GPSetServerStatus(STATUS_SERVER))) {
        return;
    }

    DWCi_SetRole(DWC_MATCH_ROLE_SERVER);
    DWCi_GetControl()->mIsLocked = TRUE;
    if (DWCi_GetControl()->mQr2 == NULL && DWCi_QR2Startup(DWCi_GetControl()->mProfileId)) {
        return;
    }
    DWCi_CreateGroupId();
    DWCi_InitServerBrowser();
    qr2_send_statechanged(DWCi_GetControl()->mQr2);
    if (DWCi_HandleSBError(DWCi_SBUpdateAsync(DWCi_GetControl()->mProfileId))) {
        return;
    }
}

static BOOL DWCi_InsertNode(const DWCNodeInfo* node) {
    int i;

    if (DWCi_GetControl()->mNodeList.mNodeNum == DWC_NODE_MAX) {
        return FALSE;
    }

    for (i = DWCi_GetControl()->mNodeList.mNodeNum; i > 0; i--) {
        DWCi_GetControl()->mNodeList.mNodes[i] = DWCi_GetControl()->mNodeList.mNodes[i - 1];
    }
    DWCi_GetControl()->mNodeList.mNodes[0] = *node;
    DWCi_GetControl()->mNodeList.mNodeNum++;
    return TRUE;
}

static BOOL DWCi_AppendNode(const DWCNodeInfo* node) {
    if (DWCi_GetControl()->mNodeList.mNodeNum == DWC_NODE_MAX) {
        return FALSE;
    }

    DWCi_GetControl()->mNodeList.mNodes[DWCi_GetControl()->mNodeList.mNodeNum] = *node;
    DWCi_GetControl()->mNodeList.mNodeNum++;
    return TRUE;
}

void DWCi_ConnectToGameServerAsync(int type, int serverProfileId, DWCConnectCallback callback, void* param,
                 DWCNewClientCallback newClientCallback, void* newClientParam, DWCAttemptCallback attemptCallback,
                 const u8* userData, void* attemptParam) {
    DWCNodeInfo newNode;
    DWCNodeInfo ownNode;
    u8 resvRetryNum;

    if (DWCi_GetControl()->mUnk8C8) {
        newNode = DWCi_GetControl()->mNewNode;
        ownNode = *DWCi_GetOwnNode();
        resvRetryNum = DWCi_GetControl()->mResvRetryNum;
    }

    DWCi_SetMatchCommonParam(3, 0, callback, param);
    DWCi_GetControl()->mConnectionType = type;
    if (!DWCi_GetControl()->mUnk8C8) {
        DWCNodeInfo node;

        memset(&node, 0, sizeof(node));
        memset(&DWCi_GetControl()->mNewNode, 0, sizeof(DWCi_GetControl()->mNewNode));
        DWCi_GetControl()->mNewNode.mAid = INVALID_AID;
        DWCi_GetControl()->mNewNode.mProfileId = serverProfileId;
    } else {
        DWCi_GetControl()->mNewNode = newNode;
        DWCi_InsertNode(&ownNode);
        DWCi_Np_CPUCopyFast(DWCi_GetControl()->mUserData, ownNode.mUserData, sizeof(ownNode.mUserData));
        DWCi_GetControl()->mResvRetryNum = resvRetryNum;
    }

    DWCi_GetControl()->mNewClientCallback = newClientCallback;
    DWCi_GetControl()->mNewClientParam = newClientParam;
    DWCi_GetControl()->mAttemptCallback = attemptCallback;
    DWCi_SetUserData(userData);
    DWCi_GetControl()->mAttemptParam = attemptParam;
    DWCi_GetControl()->mIsReserved = TRUE;
    DWCi_GetControl()->mReservedProfileId = DWCi_GetControl()->mProfileId;
    DWCi_SetRole(DWC_MATCH_ROLE_CLIENT);
    if (!DWCi_GetControl()->mUnk8C8) {
        DWCi_SetMatchStatus(DWC_MATCH_STATE_SEARCH_OWN);
    }

    DWCi_InitServerBrowser();
    if (DWCi_GetControl()->mServerBrowser == NULL) {
        if (DWCi_HandleSBError(5)) {
            return;
        }
    }

    if (fn_806C5C10(DWCi_GPSetServerStatus(STATUS_SERVER_CLIENT))) {
        return;
    }
    if (DWCi_GetControl()->mQr2 == NULL) {
        if (DWCi_QR2Startup(DWCi_GetControl()->mProfileId)) {
            return;
        }
    } else {
        qr2_send_statechanged(DWCi_GetControl()->mQr2);
    }

    if (!DWCi_GetControl()->mUnk8C8) {
        if (DWCi_HandleSBError(DWCi_SBUpdateAsync(DWCi_GetControl()->mProfileId))) {
            return;
        }
    } else {
        qr2_send_statechanged(DWCi_GetControl()->mQr2);
        DWCi_SetMatchStatus(DWC_MATCH_STATE_CL_WAIT_RESV);
        if (DWCi_HandleError(DWCi_SendResvCommand(serverProfileId, FALSE))) {
            return;
        }
    }
}

// Removed by the linker. Reconstructed from the text of DWC_ConnectToGameServerByGroupID at 0x807BE0A8, and from
// mUnk8C8, which nothing else sets to TRUE; the name and body are not proven.
// The search for the own server comes first, then the one for the server of the group.
void DWCi_ConnectToGameServerByGroupID(int type, u32 groupId, DWCConnectCallback callback, void* param,
                                       DWCNewClientCallback newClientCallback, void* newClientParam,
                                       DWCAttemptCallback attemptCallback, const u8* userData, void* attemptParam) {
    DWCi_SetMatchCommonParam(3, 0, callback, param);
    DWCi_GetControl()->mUnk8C8 = TRUE;
    DWCi_GetControl()->mGroupId = groupId;
    DWCi_GetControl()->mNewClientCallback = newClientCallback;
    DWCi_GetControl()->mNewClientParam = newClientParam;
    DWCi_GetControl()->mConnectionType = type;
    DWCi_GetControl()->mAttemptCallback = attemptCallback;
    DWCi_SetUserData(userData);
    DWCi_GetControl()->mAttemptParam = attemptParam;
    DWCi_SetMatchStatus(DWC_MATCH_STATE_SEARCH_OWN);
    DWCi_InitServerBrowser();
    if (DWCi_GetControl()->mServerBrowser == NULL) {
        if (DWCi_HandleSBError(5)) {
            return;
        }
    }

    if (DWCi_GetControl()->mQr2 == NULL) {
        if (DWCi_QR2Startup(DWCi_GetControl()->mProfileId)) {
            return;
        }
    } else {
        qr2_send_statechanged(DWCi_GetControl()->mQr2);
    }
    if (DWCi_HandleSBError(DWCi_SBUpdateAsync(DWCi_GetControl()->mProfileId))) {
        return;
    }
}

static void DWCi_ClearNewNode(void) {
    memset(&DWCi_GetControl()->mNewNode, 0, sizeof(DWCi_GetControl()->mNewNode));
}

static void DWCi_StopResending(int command) {
    DWCi_GetControl()->mLastCommand.mCommand = 0xFF;
    DWCi_GetControl()->mLastCommand.mCount = 0;
    DWC_Printf(DWC_MATCH_NN, "Stop resending command %d.\n", command);
}

// The new server ends the suspend request that the old one did not answer.
static void DWCi_AutoSuspendComplete(void) {
    if (DWCi_GetControl()->mSuspendRequest == TRUE) {
        DWCi_GetControl()->mSuspendBitmap = DWC_GetAIDBitmap();
    } else {
        DWCi_GetControl()->mSuspendBitmap = 0;
    }
    DWC_Printf(DWC_INFO, "DWCi_AutoSuspendComplete - suspend is %s.\n",
                DWCi_GetControl()->mSuspendRequest ? "TRUE" : "FALSE");
    if (DWCi_GetControl()->mSuspendCallback != NULL) {
        DWCi_GetControl()->mSuspendCallback(0, DWCi_GetControl()->mSuspendRequest, DWCi_GetControl()->mSuspendParam);
    }
    qr2_send_statechanged(DWCi_GetControl()->mQr2);
    DWCi_GetControl()->mSuspendRequest = SUSPEND_NONE;
    DWCi_GetControl()->mIsSuspending = FALSE;
}

// Follows the two versions of the function in the public decompilation yannicksuter/mscharged-decomp (CC0).
static void DWCi_SendStateChanged(qr2_t qr2) {
    if (qr2 == NULL) {
        return;
    }

    qr2_think(qr2);
    if (qr2->userstatechangerequested) {
        return;
    }

    // Older versions send the change here, depending on the type and the state; this one still reads the type.
    switch (DWCi_GetControl()->mUnk014) {
    case DWC_MATCH_TYPE_ANYBODY:
    case DWC_MATCH_TYPE_FRIENDS:
    case DWC_MATCH_TYPE_SERVER:
        break;
    }
}

void DWCi_MatchProcess(BOOL isMatching) {
    if (gControl == NULL || DWCi_IsError()) {
        return;
    }

    if (!isMatching) {
        if (DWCi_GetControl()->mQr2 != NULL) {
            qr2_think(DWCi_GetControl()->mQr2);
        }
        if (DWCi_GetControl()->mGt2Socket != NULL) {
            gt2Think(*DWCi_GetControl()->mGt2Socket);
        }
        return;
    }
    if (DWCi_GetControl()->mState == DWC_MATCH_STATE_INIT) {
        return;
    }

    switch (DWCi_GetControl()->mState) {
        case DWC_MATCH_STATE_CL_WAIT_RESV:
            if (DWCi_GetControl()->mResvTimeout != 0 && DWC_TICKS_TO_MSEC(DWCi_GetTick() - DWCi_GetControl()->mResvTime) > DWCi_GetControl()->mResvTimeout) {
                DWCi_GetControl()->mResvTimeout = 0;
                if (DWCi_GetControl()->mUnk8C8) {
                    if (DWCi_GetControl()->mResvRetryMax != 0) {
                        DWC_Printf(DWC_MATCH_NN, "GroupID Timeout: wait server response %d/%d.\n", DWCi_GetControl()->mResvRetryNum,
                                    DWCi_GetControl()->mResvRetryMax);
                    }
                    DWCi_GetControl()->mResvRetryNum++;
                    if (DWCi_GetControl()->mResvRetryNum > DWCi_GetControl()->mResvRetryMax) {
                        DWCi_StopMatching(25, -80432);
                    } else {
                        DWCi_RetryReserving(0);
                    }
                    return;
                }

                if (DWCi_StopMeshMaking() == TRUE) {
                    DWC_Printf(DWC_MATCH_NN, "Mesh NN resv timed out.\n");
                    DWCi_SetMatchStatus(DWC_MATCH_STATE_CL_WAITING);
                    break;
                }

                if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_CLIENT) {
                    if (DWCi_GetControl()->mResvRetryMax != 0) {
                        DWC_Printf(DWC_MATCH_NN, "Timeout: wait server response %d/%d.\n", DWCi_GetControl()->mResvRetryNum,
                                    DWCi_GetControl()->mResvRetryMax);
                    }
                    DWCi_GetControl()->mResvRetryNum++;
                    if (DWCi_GetControl()->mResvRetryNum > DWCi_GetControl()->mResvRetryMax) {
                        DWCi_StopMatching(25, -80430);
                        return;
                    }
                    if (DWCi_HandleError(DWCi_SendResvCommand(DWCi_GetControl()->mNewNode.mProfileId, FALSE))) {
                        return;
                    }
                } else if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_FRIENDS) {
                    DWC_Printf(DWC_MATCH_NN, "<FRIEND> NN resv(with %u) timed out. Try next server.\n",
                                DWCi_GetControl()->mNewNode.mProfileId);
                    DWCi_ClearNewNode();
                    if (!DWCi_RetryReserving(0)) {
                        return;
                    }
                } else {
                    DWC_Printf(DWC_MATCH_NN, "NN resv(with %u) timed out. Try next server.\n",
                                DWCi_GetControl()->mNewNode.mProfileId);
                    DWCi_ClearNewNode();
                    if (!DWCi_RetryReserving(0)) {
                        return;
                    }
                }
            }

            if (DWCi_GetControl()->mIsResvDelayed && DWC_TICKS_TO_MSEC(DWCi_GetTick() - DWCi_GetControl()->mResvDelayTime) >= 3000) {
                if (DWCi_HandleError(DWCi_SendResvCommand(DWCi_GetControl()->mNewNode.mProfileId, FALSE))) {
                    return;
                }
            }
            break;

        case DWC_MATCH_STATE_CL_SEARCH_HOST:
        case DWC_MATCH_STATE_CL_SEARCH_EVAL_HOST:
        case DWC_MATCH_STATE_SEARCH_OWN:
            if (DWCi_GetControl()->mUnk708 > 0) {
                u32 interval;

                if (DWCi_GetControl()->mState == DWC_MATCH_STATE_CL_SEARCH_HOST) {
                    if (DWCi_GetControl()->mUnk708 == 1 || DWCi_GetControl()->mSearchCount <= 1) {
                        interval = 4000;
                    } else {
                        interval = 12000;
                    }
                } else if (DWCi_GetControl()->mState == DWC_MATCH_STATE_SEARCH_OWN) {
                    interval = 4000;
                } else {
                    interval = DWCi_GetControl()->mUnk708 == 1 ? 4000 : 12000;
                }

                if (DWC_TICKS_TO_MSEC(DWCi_GetTick() - DWCi_GetControl()->mUnk710) > interval) {
                    if (DWCi_HandleSBError(DWCi_SBUpdateAsync(DWCi_GetControl()->mResvProfileId))) {
                        return;
                    }
                    DWCi_GetControl()->mUnk708 = 0;
                }
            }
            break;

        case DWC_MATCH_STATE_CL_GT2:
            if (DWCi_GetControl()->mConnectTime != 0) {
                if (DWC_TICKS_TO_MSEC(DWCi_GetTick() - DWCi_GetControl()->mConnectTime) > 25000) {
                    DWC_Printf(DWC_MATCH_NN, "Timeout: wait gt2Connect().\n");
                    DWCi_GetControl()->mConnectTime = 0;
                    if (DWCi_StopMeshMaking() == TRUE) {
                        DWC_Printf(DWC_MATCH_NN, "Mesh NN resv timed out.\n");
                        DWCi_SetMatchStatus(DWC_MATCH_STATE_CL_WAITING);
                    } else if (!DWCi_CancelPreConnectedClientProcess(DWCi_GetControl()->mNewNode.mProfileId)) {
                        DWCi_ClearNewNode();
                        return;
                    }
                }
            } else if (DWCi_GetControl()->mLastCommand.mCommand == COMMAND_SERVER_ADDRESS &&
                       DWC_TICKS_TO_MSEC(DWCi_GetTick() - DWCi_GetControl()->mLastCommand.mTime) > 6000) {
                DWC_Printf(DWC_DEBUG, "RTT Timeout with DWC_MATCH_STATE_CL_GT2.\n");
                if (DWCi_StopMeshMaking() == TRUE) {
                    DWCi_StopResending(COMMAND_SERVER_ADDRESS);
                    DWC_Printf(DWC_MATCH_NN, "Mesh NN resv timed out.\n");
                    DWCi_SetMatchStatus(DWC_MATCH_STATE_CL_WAITING);
                    break;
                }

                DWCi_GetControl()->mLastCommand.mCount++;
                if (DWCi_GetControl()->mLastCommand.mCount > 5) {
                    DWCi_StopResending(COMMAND_SERVER_ADDRESS);
                    if (!DWCi_CancelPreConnectedClientProcess(DWCi_GetControl()->mNewNode.mProfileId)) {
                        DWCi_ClearNewNode();
                        return;
                    }
                } else if (DWCi_HandleError(DWCi_SendMatchCommand(COMMAND_SERVER_ADDRESS, DWCi_GetControl()->mLastCommand.mProfileId,
                                                        DWCi_GetControl()->mLastCommand.mIp, DWCi_GetControl()->mLastCommand.mPort,
                                                        DWCi_GetControl()->mLastCommand.mData,
                                                        DWCi_GetControl()->mLastCommand.mDataNum))) {
                    return;
                }
            }
            break;

        case DWC_MATCH_STATE_SV_OWN_NN:
            if (DWCi_GetControl()->mLastCommand.mCommand == COMMAND_RESV_OK &&
                ((DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_ANYBODY &&
                  DWC_TICKS_TO_MSEC(DWCi_GetTick() - DWCi_GetControl()->mLastCommand.mTime) > 6000) ||
                 (DWCi_GetControl()->mMatchType != DWC_MATCH_TYPE_ANYBODY &&
                  DWC_TICKS_TO_MSEC(DWCi_GetTick() - DWCi_GetControl()->mLastCommand.mTime) > 19000))) {
                DWC_Printf(DWC_MATCH_NN, "Reservation timeout. Cancel reservation.\n");
                DWCi_GetControl()->mLastCommand.mCommand = 0xFF;
                DWCi_GetControl()->mLastCommand.mCount = 0;
                if (DWCi_StopMeshMaking() == TRUE) {
                    DWCi_SetMatchStatus(DWC_MATCH_STATE_CL_WAITING);
                } else if (!DWCi_CancelConnection(DWCi_GetControl()->mNewNode.mProfileId)) {
                    return;
                }
            }
            break;

        case DWC_MATCH_STATE_SV_WAIT_CL_LINK:
            if (DWCi_GetControl()->mLastCommand.mCommand == COMMAND_LINK_CLS_REQ &&
                DWC_TICKS_TO_MSEC(DWCi_GetTick() - DWCi_GetControl()->mLastCommand.mTime) > 30000) {
                DWCi_GetControl()->mLastCommand.mCount++;
                if (DWCi_GetControl()->mLastCommand.mCount > 0) {
                    DWCi_GetControl()->mLastCommand.mCommand = 0xFF;
                    DWCi_GetControl()->mLastCommand.mCount = 0;
                    DWC_Printf(DWC_MATCH_NN, "Wait clients connecting timeout.\n");
                    if (!DWCi_CancelConnection(DWCi_GetControl()->mNewNode.mProfileId)) {
                        return;
                    }
                }
            }
            break;

        case DWC_MATCH_STATE_CL_WAITING:
            if (DWC_GetState() == 4 && DWCi_GetControl()->mUnk757 && DWC_TICKS_TO_MSEC(DWCi_GetTick() - DWCi_GetControl()->mPollingTime) > 30000) {
                DWCNodeInfo* server = &DWCi_GetControl()->mNewNode;

                DWC_Printf(DWC_MATCH_NN, "No data from server %d/%d.\n", DWCi_GetControl()->mUnk756, 5);
                if (DWCi_GetControl()->mUnk756 >= 5) {
                    DWC_Printf(DWC_MATCH_NN, "Timeout: Connection to server was shut down.\n");
                    if (!DWCi_CancelPreConnectedClientProcess(server->mProfileId)) {
                        return;
                    }
                } else {
                    if (DWCi_HandleError(DWCi_SendMatchCommand(COMMAND_KEEP_ALIVE, server->mProfileId, server->mPublicIp,
                                                     server->mPublicPort, NULL, 0))) {
                        return;
                    }
                    DWCi_GetControl()->mUnk756++;
                    DWCi_GetControl()->mPollingTime = DWCi_GetTick() - DWC_MSEC_TO_TICKS(24000);
                }
            }
            break;

        case DWC_MATCH_STATE_CL_SVDOWN_1: {
            DWCMatchControl* control;

            DWCi_StopMeshMaking();
            control = DWCi_GetControl();
            control->mUnk8B8 = 0;
            control->mUnk8CC = 0;
            control->mUnk8CD = 0;
            if (!DWCi_IsBackupMine() && DWCi_GetGT2Connection(DWCi_NodeInfoList_GetNodeInfoForIndex(0)->mAid) == NULL) {
                DWC_Printf(DWC_INFO, "[shutdown myself] It doesn't have the GT2 connection with next server.\n");
                DWCi_StopMatching(25, -80431);
                return;
            }

            control->mUnk8B8 |= 1 << DWCi_GetAid(control->mProfileId);
            if (DWCi_IsBackupMine()) {
                if (DWCi_GetControl()->mConnectionType == 1) {
                    DWCi_StopMatching(25, -80431);
                } else {
                    DWC_Printf(DWC_INFO, "Reserve: I am Next Server!!\n");
                    DWCi_SendServerDownQuery();
                    DWCi_SetMatchStatus(DWC_MATCH_STATE_CL_SVDOWN_2);
                    qr2_send_statechanged(DWCi_GetControl()->mQr2);
                    DWCi_GetControl()->mUnk756 = 0;
                    DWCi_GetControl()->mPollingTime = DWCi_GetTick();
                }
            } else {
                qr2_send_statechanged(DWCi_GetControl()->mQr2);
                DWCi_SetMatchStatus(DWC_MATCH_STATE_CL_SVDOWN_2);
                DWCi_GetControl()->mUnk756 = 0;
                DWCi_GetControl()->mPollingTime = DWCi_GetTick();
            }
            break;
        }

        case DWC_MATCH_STATE_CL_SVDOWN_2:
            if (DWCi_IsBackupMine()) {
                if (DWC_TICKS_TO_MSEC(DWCi_GetTick() - DWCi_GetControl()->mPollingTime) > 5000) {
                    DWCi_SendServerDownQuery();
                    if (++DWCi_GetControl()->mUnk8CC > 5) {
                        u32 bitmap = ~(DWCi_GetControl()->mUnk8B8 & DWCi_GetControl()->mServerDownBitmap);
                        int i;

                        for (i = 0; i < DWCi_GetControl()->mNodeList.mNodeNum; i++) {
                            DWCNodeInfo* node = DWCi_NodeInfoList_GetNodeInfoForIndex(i);

                            if (bitmap & (1 << node->mAid)) {
                                DWC_Printf(DWC_INFO, "**** [SV Changing] shutdown no response host(PID:%u aid:%d)\n",
                                            node->mProfileId, node->mAid);
                                DWCi_CloseConnectionHard(node->mAid);
                            }
                        }
                        DWCi_GetControl()->mUnk8B8 = DWCi_GetControl()->mServerDownBitmap;
                    }
                }
                if ((DWCi_GetControl()->mUnk8B8 ^ DWCi_GetControl()->mServerDownBitmap) == 0) {
                    DWCi_SetMatchStatus(DWC_MATCH_STATE_CL_SVDOWN_3);
                }
            } else if (DWC_TICKS_TO_MSEC(DWCi_GetTick() - DWCi_GetControl()->mPollingTime) > 60000) {
                DWC_Printf(DWC_INFO, "Backup message timed out.\n");
                DWCi_StopMatching(25, -80431);
            }
            break;

        case DWC_MATCH_STATE_CL_SVDOWN_3:
            if (DWCi_IsBackupMine()) {
                if (DWCi_GetControl()->mConnectionType == 1) {
                    DWCi_StopMatching(25, -80431);
                } else {
                    DWC_Printf(DWC_INFO, "Server Down Detected!!\n");
                    DWCi_SetupGameServer_InterChange(FALSE);
                    DWC_Printf(DWC_INFO, "I am New Server!!\n");
                    DWCi_GetControl()->mServerPollingTime = 0;
                    DWCi_ResetAliveTimes();
                    if (DWCi_GetControl()->mSuspendRequest != SUSPEND_NONE) {
                        DWCi_AutoSuspendComplete();
                    }
                    qr2_send_statechanged(DWCi_GetControl()->mQr2);
                }
            } else if (DWC_TICKS_TO_MSEC(DWCi_GetTick() - DWCi_GetControl()->mPollingTime) > 20000) {
                DWCi_SetMatchStatus(DWC_MATCH_STATE_CL_WAITING);
            }
            break;

        case DWC_MATCH_STATE_CL_SEARCH_GROUPID_HOST:
            if (DWCi_GetControl()->mUnk708 > 0 && DWC_TICKS_TO_MSEC(DWCi_GetTick() - DWCi_GetControl()->mUnk710) > 8000) {
                if (++DWCi_GetControl()->mUnk8C4 > 15) {
                    DWCi_StopMatching(25, -80432);
                } else {
                    DWC_Printf(DWC_SB_UPDATE, "Retry search host by groupID[%d/%d].\n", DWCi_GetControl()->mUnk8C4, 15);
                    if (DWCi_HandleSBError(DWCi_SBUpdateAsync(0))) {
                        return;
                    }
                    DWCi_GetControl()->mUnk708 = 0;
                }
            }
            break;
    }

    if ((DWCi_GetControl()->mState == DWC_MATCH_STATE_SV_OWN_NN || DWCi_GetControl()->mState == DWC_MATCH_STATE_CL_NN) &&
        DWCi_GetControl()->mUnk728 != 0 && DWC_TICKS_TO_MSEC(DWCi_GetTick() - DWCi_GetControl()->mUnk728) > 10000) {
        DWC_Printf(DWC_MATCH_NN, "Timeout : wait NN retry.\n");
        DWCi_NNCompletedCallback(nr_deadbeatpartner, 0, NULL, &DWCi_GetControl()->mNNInfo);
    }

    // connect to the other clients
    if (DWCi_GetControl()->mConnectionType == 0 && !DWCi_GetControl()->mIsMeshMaking && DWCi_GetControl()->mState == DWC_MATCH_STATE_CL_WAITING &&
        DWCi_GetControl()->mNextNode.mProfileId == 0 && DWCi_GetControl()->mNodeList.mNodeNum > 2) {
        int i;

        for (i = 1; i < DWCi_GetControl()->mNodeList.mNodeNum; i++) {
            DWCNodeInfo* node = DWCi_NodeInfoList_GetNodeInfoForIndex(i);

            if (DWCi_GetOwnNode() == node || DWCi_GetGT2Connection(node->mAid) != NULL) {
                continue;
            }
            if (node->mUnk20 == 0) {
                node->mUnk20 = DWCi_GetNextMeshMakeTryTick();
            }
            if (DWCi_GetTick() > node->mUnk20 && node->mNNFailNum <= sUnk) {
                DWC_Printf(DWC_MATCH_NN, "*** TRY mesh create: aid(%d)\n", node->mAid);
                node->mUnk20 = DWCi_GetNextMeshMakeTryTick();
                DWCi_GetControl()->mNewNode = *node;
                DWCi_GetControl()->mIsMeshMaking = TRUE;
                if (DWCi_HandleError(DWCi_SendResvCommand(node->mProfileId, FALSE))) {
                    DWCi_GetControl()->mIsMeshMaking = FALSE;
                    DWCi_ClearNewNode();
                } else {
                    DWCi_GetControl()->mMeshState = DWC_MATCH_STATE_INIT;
                    memset(&DWCi_GetControl()->mMeshNode, 0, sizeof(DWCi_GetControl()->mMeshNode));
                    DWCi_SetMatchStatus(DWC_MATCH_STATE_CL_WAIT_RESV);
                }
                break;
            }
        }
    }

    if (DWCi_GetControl()->mServerBrowser != NULL) {
        sIsInBrowserCallback = 0;
        sMustFreeBrowser = FALSE;
        sIsInNNCallback = TRUE;
        ServerBrowserThink(DWCi_GetControl()->mServerBrowser);
        if (sMustFreeBrowser) {
            ServerBrowserFree(DWCi_GetControl()->mServerBrowser);
            DWCi_GetControl()->mServerBrowser = NULL;
        }
        if (DWCi_GetControl()->mServerBrowser != NULL && ServerBrowserState(DWCi_GetControl()->mServerBrowser) != sb_disconnected &&
            DWCi_GetControl()->mSearchTimeout != 0 && DWCi_GetTick() > DWCi_GetControl()->mSearchTimeout) {
            DWCi_StopMatching(6, -85010);
            DWC_Printf(DWC_SB_UPDATE, "ServerBrowserLimitUpdate timeout.\n");
        }
    }

    sMustFreeNN = FALSE;
    sIsInNNCallback = TRUE;
    DWCi_SendStateChanged(DWCi_GetControl()->mQr2);
    NNThink();
    sIsInNNCallback = FALSE;
    if (sMustFreeNN == TRUE) {
        sMustFreeNN = FALSE;
        NNFreeNegotiateList();
    }

    if (DWCi_GetControl()->mGt2Socket != NULL) {
        gt2Think(*DWCi_GetControl()->mGt2Socket);
    }

    if (DWCi_GetControl()->mState == DWC_MATCH_STATE_WAIT_CLOSE && DWC_TICKS_TO_MSEC(DWCi_GetTick() - DWCi_GetControl()->mWaitCloseTime) > 3000) {
        DWC_Printf(DWC_DEBUG, "RTT Timeout with DWCi_MatchProcess.\n");
        DWC_Printf(DWC_MATCH_NN, "Timeout : Wait prior profileID.\n");
        DWCi_GetControl()->mIsReserved = FALSE;
        DWCi_GetControl()->mReservedProfileId = 0;
        DWCi_GetControl()->mIsClosing = FALSE;
        DWCi_RestartFromCancel(1);
    }

    DWCi_RequestSuspendMatchProcess();
    DWCi_SendServerPolling(FALSE);
    if (!DWCi_ProcessMatchSynTimeout()) {
        return;
    }
    if (!DWCi_ProcessCancelMatchSynTimeout()) {
        return;
    }
}

GT2Bool DWCi_GT2UnrecognizedMessageCallback(GT2Socket socket, unsigned int ip, unsigned short port, GT2Byte* message, int size) {
    SOCKADDR_IN address;

    if (size == 0 || message == NULL) {
        return GT2False;
    }

    memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = ip;
    address.sin_port = htons(port);

    if ((message[0] == 0xFE && message[1] == 0xFD) || message[0] == '\\') {
        DWC_Printf(DWC_MATCH_NN, "GT2 Unrecognized : Received QR2 data.\n");
        if (DWCi_GetControl()->mQr2 != NULL) {
            qr2_parse_queryA(DWCi_GetControl()->mQr2, (char*)message, size, (struct sockaddr*)&address);
        } else {
            DWC_Printf(DWC_MATCH_NN, "  ignore qr2 message.\n");
        }
    } else if (memcmp(message, NNMagicData, NATNEG_MAGIC_LEN) == 0) {
        DWC_Printf(DWC_MATCH_NN, "GT2 Unrecognized : Received NN data.\n");
        NNProcessData((char*)message, size, &address);
    } else if (message[0] == 0xFE && message[1] == 0xFE) {
        DWC_Printf(DWC_MATCH_GT2, "GT2 Unrecognized : Not Connected gt2 data.\n");
        return GT2False;
    } else {
        DWC_Printf(DWC_WARN, "GT2 Unrecognized : Received unrecognized data.\n");
        return GT2False;
    }

    return GT2True;
}

void DWCi_GT2ConnectAttemptCallback(GT2Socket socket, GT2Connection connection, unsigned int ip, unsigned short port, int latency,
                 GT2Byte* message, int size) {
    int profileId = 0;
    int index;
    GT2Connection* connectionSlot;
    DWCConnectionInfo* info;

    if (gControl != NULL && DWCi_GetControl()->mState == DWC_MATCH_STATE_CL_NN) {
        DWC_Printf(DWC_MATCH_GT2, "DWCi_GT2ConnectAttemptCallback in DWC_MATCH_STATE_CL_NN\n");
        return;
    }
    if (gControl == NULL || DWCi_GetControl()->mState != DWC_MATCH_STATE_CL_GT2 || DWCi_GetControl()->mIsCanceling) {
        gt2Reject(connection, (GT2Byte*)"Init state", -1);
        DWC_Printf(DWC_MATCH_GT2, "gt2Reject was called : Init state\n");
        return;
    }

    DWC_Printf(DWC_MATCH_GT2, "Got DWCi_GT2ConnectAttemptCallback latency(%d) msg(%s)\n", latency, message);
    if (message != NULL && size != 0) {
        profileId = strtoul((char*)message, NULL, 10);
    }
    DWC_Printf(DWC_MATCH_GT2, "remote PID = %d\n", profileId);

    index = DWCi_GT2GetConnectionListIdx();
    if (index == -1) {
        gt2Reject(connection, (GT2Byte*)"Server full", -1);
        DWC_Printf(DWC_MATCH_GT2, "gt2Reject was called : Server full\n");
        if (DWCi_StopMeshMaking() == 1) {
            DWCi_GetControl()->mLastCommand.mCommand = 0xFF;
            DWCi_GetControl()->mLastCommand.mCount = 0;
            DWC_Printf(DWC_MATCH_GT2, "Mesh stop.\n");
            DWCi_SetMatchStatus(DWC_MATCH_STATE_CL_WAITING);
        } else {
            DWCi_StopMatching(6, -87100);
        }
        return;
    }

    if (ip != DWCi_GetControl()->mNewNode.mConnectIp || ntohs(port) != DWCi_GetControl()->mNewNode.mConnectPort) {
        if (profileId == DWCi_GetControl()->mNewNode.mProfileId) {
            DWC_Printf(DWC_WARN, "gt2Connect() came before NN complete.\n");
            DWCi_GetControl()->mNewNode.mConnectIp = ip;
            DWCi_GetControl()->mNewNode.mConnectPort = ntohs(port);
        } else {
            gt2Reject(connection, (GT2Byte*)"Unknown connect attempt", -1);
            DWC_Printf(DWC_WARN, "gt2Reject was called : Unknown connect attempt from %s\n",
                        gt2AddressToString(ip, port, NULL));
            return;
        }
    }

    DWCi_GetControl()->mConnectTime = 0;
    if (!gt2Accept(connection, DWCi_GetControl()->mGt2Callbacks)) {
        DWC_Printf(DWC_WARN, "Unexpected failure to gt2Accept.\n");
        DWCi_StopMatching(6, -80410);
        return;
    }

    DWC_Printf(DWC_MATCH_GT2, "Accepted connection from %s (latency %d)\n", gt2AddressToString(ip, port, NULL),
                latency);
    DWCi_GetControl()->mLastCommand.mCommand = 0xFF;
    DWCi_GetControl()->mLastCommand.mCount = 0;
    if (!DWCi_GetControl()->mIsMeshMaking && DWCi_GetControl()->mNodeList.mNodeNum == 1) {
        DWCi_GetControl()->mLatency = MIN(latency >> 1, LATENCY_MAX);
    }

    connectionSlot = DWCi_GetGT2ConnectionByIdx(index);
    info = DWCi_GetConnectionInfoByIdx(index);
    *connectionSlot = connection;
    info->mIndex = index;
    info->mAid = DWCi_GetControl()->mNewNode.mAid;
    info->mProfileId = DWCi_GetControl()->mNewNode.mProfileId;
    DWCi_ResetLastSomeDataRecvTimeByAid(info->mAid);
    gt2SetConnectionData(connection, info);
    DWCi_PostProcessConnection(2);
}

// Gives up the connection to the console. A client goes further back if it has never been connected.
static BOOL DWCi_CancelConnection(int profileId) {
    int level = 2;

    if ((DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_ANYBODY || DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_FRIENDS) &&
        !DWCi_GetControl()->mIsConnected) {
        level = 1;
    }
    return DWCi_CancelPreConnectedServerProcessWithResetLevel(profileId, level);
}

void DWCi_GT2ConnectedCallback(GT2Connection connection, GT2Result result, GT2Byte* message, int size) {
    int index;
    GT2Connection* connectionSlot;
    DWCConnectionInfo* info;

    DWC_Printf(DWC_MATCH_GT2, "DWCi_GT2ConnectedCallback(port=%d,result=%d,msg=[%s])\n", gt2GetRemotePort(connection),
                result, message != NULL ? (char*)message : "");
    if (gControl == NULL ||
        (DWCi_GetControl()->mState != DWC_MATCH_STATE_CL_GT2 && DWCi_GetControl()->mState != DWC_MATCH_STATE_SV_OWN_GT2)) {
        DWC_Printf(DWC_MATCH_GT2, "gt2ConnectedCallback: Already cancel(port=%d,result=%d,msg=[%s]).\n",
                    gt2GetRemotePort(connection), result, message != NULL ? (char*)message : "");
        if (DWCi_GetControl()->mMeshState == DWC_MATCH_STATE_SV_OWN_GT2) {
            DWC_Printf(DWC_MATCH_GT2, "gt2ConnectedCallback: mesh creating.. go next process.\n");
        } else {
            DWC_Printf(DWC_MATCH_GT2, "@@@@@ gt2ConnectedCallback: but ignored.\n");
            return;
        }
    }

    if (result != GT2Success) {
        if (message == NULL) {
            message = (GT2Byte*)"";
        }
        DWC_Printf(DWC_MATCH_GT2, "GT2 connect failed %d: %s\n", result, message);
        if (DWCi_StopMeshMaking() == 1) {
            DWC_Printf(DWC_MATCH_NN, "Mesh NN resv timed out.\n");
            DWCi_SetMatchStatus(DWC_MATCH_STATE_CL_WAITING);
            return;
        }
        if (DWCi_GetControl()->mMeshState == DWC_MATCH_STATE_SV_OWN_GT2) {
            DWCi_GetControl()->mMeshState = DWC_MATCH_STATE_INIT;
            memset(&DWCi_GetControl()->mMeshNode, 0, sizeof(DWCi_GetControl()->mMeshNode));
            DWC_Printf(DWC_MATCH_NN, "Mesh gt2 failed.\n");
            return;
        }
        if (result == GT2DuplicateAddress) {
            return;
        }
        if (result == GT2TimedOut) {
            DWCi_GetControl()->mConnectCount++;
            if (DWCi_GetControl()->mConnectCount > GT2_CONNECT_MAX) {
                DWC_Printf(DWC_MATCH_GT2, "gt2Connect() retry over.\n");
                DWCi_GetControl()->mConnectCount = 0;
                DWCi_CancelConnection(DWCi_GetControl()->mNewNode.mProfileId);
            } else {
                char number[24];
                GT2Result connectResult;

                DWC_Printf(DWC_MATCH_GT2, "Retry to gt2Connect.\n");
                snprintf(number, sizeof(number), "%u", DWCi_GetControl()->mProfileId);
                connectResult =
                    gt2Connect(*DWCi_GetControl()->mGt2Socket, NULL,
                               gt2AddressToString(DWCi_GetControl()->mNewNode.mConnectIp, DWCi_GetControl()->mNewNode.mConnectPort, NULL),
                               (GT2Byte*)number, -1, GT2_CONNECT_TIMEOUT, DWCi_GetControl()->mGt2Callbacks, GT2False);
                if (connectResult == GT2OutOfMemory) {
                    fn_806C6470(connectResult);
                    return;
                } else if (connectResult != GT2Success) {
                    if (!DWCi_CancelConnection(DWCi_GetControl()->mNewNode.mProfileId)) {
                        return;
                    }
                }
            }
        } else {
            if (!DWCi_CancelConnection(DWCi_GetControl()->mNewNode.mProfileId)) {
                return;
            }
        }
    } else {
        DWC_Printf(DWC_MATCH_GT2, "GT2 connected.\n");
        index = DWCi_GT2GetConnectionListIdx();
        if (index == -1) {
            DWC_Printf(DWC_WARN, "Don't continue matching without closing connections!!\n");
            DWCi_StopMatching(6, -87100);
            return;
        }

        connectionSlot = DWCi_GetGT2ConnectionByIdx(index);
        info = DWCi_GetConnectionInfoByIdx(index);
        *connectionSlot = connection;
        info->mIndex = index;
        if (DWCi_GetControl()->mMeshState != DWC_MATCH_STATE_SV_OWN_GT2) {
            info->mAid = DWCi_GetControl()->mNewNode.mAid;
            info->mProfileId = DWCi_GetControl()->mNewNode.mProfileId;
        } else {
            info->mAid = DWCi_GetControl()->mMeshNode.mAid;
            info->mProfileId = DWCi_GetControl()->mMeshNode.mProfileId;
        }
        DWCi_ResetLastSomeDataRecvTimeByAid(info->mAid);
        gt2SetConnectionData(connection, info);

        if (DWCi_GetControl()->mState == DWC_MATCH_STATE_SV_OWN_GT2 || DWCi_GetControl()->mMeshState == DWC_MATCH_STATE_SV_OWN_GT2) {
            DWCi_PostProcessConnection(0);
        } else {
            DWCi_PostProcessConnection(1);
        }
    }
}

void DWCi_MatchGPRecvBuddyMsgCallback(GPConnection* connection, int profileId, char* message) {
    u32 data[BUDDY_MESSAGE_SIZE / sizeof(u32)];
    int size;
    int length;

    DWC_Printf(DWC_MATCH_NN, "<GP> RECV-0x%02x <- [--------:-----] [pid=%u]\n", (u8)message[0], profileId);
    length = strlen(message) - 1;
    if (length == 0) {
        size = 0;
    } else {
        size = DWC_Base64Decode(message + 1, length, data, sizeof(data));
        if (size == -1 || size % 4 != 0 || size > (int)sizeof(data)) {
            DWC_Printf(DWC_DEBUG, "Ignore illegal data(%d,%d).\n", length, size);
            return;
        }
        size /= 4;
    }

    DWCi_ProcessRecvMatchCommand(message[0], profileId, 0, 0, data, size);
}

static void DWCi_CloseAllConnections(void) {
    DWCi_GetControl()->mIsClosing = TRUE;
    gt2CloseAllConnectionsHard(*DWCi_GetControl()->mGt2Socket);
    DWCi_GetControl()->mIsClosing = FALSE;
}

void DWCi_StopMatching(int error, int code) {
    if (gControl == NULL || error == 0) {
        return;
    }

    DWCi_CloseAllConnections();
    DWCi_SetError(error, code);
    DWCi_GPSetServerStatus(STATUS_ONLINE);
    DWCi_GetControl()->mConnectCallback(error, FALSE, DWCi_GetControl()->mClientProfileId == 0 ? TRUE : FALSE, DWCi_GetControl()->mUnk014 == 2,
                               DWCi_GetFriendListIndex(DWCi_GetControl()->mClientProfileId), DWCi_GetControl()->mConnectParam);
    DWCi_CloseMatch();
}

void DWCi_ClearQR2Key(void) {
    if (DWC_GetState() == 3) {
        DWCi_GetControl()->mMaxNodeNum = 0;
        DWCi_GetControl()->mGroupId = 0;
        qr2_send_statechanged(DWCi_GetControl()->mQr2);
    } else {
        DWC_Printf(DWC_DEBUG, "DWCi_ClearQR2Key ignored.\n");
    }
}

void DWCi_ProcessMatchSynPacket(u8 aid, u16 type, u32* message) {
    DWC_Printf(DWC_MATCH_GT2, "Received SYN %d packet from aid %d.\n", type - 2, aid);
    DWCi_ProcessMatchSynPacketSub_Hybrid(aid, type, message);
}

// Reads the description of a console in the SYN and ACK messages.
static void DWCi_ReadNode(const u32* data, DWCNodeInfo* node) {
    memset(node, 0, sizeof(*node));
    node->mAid = DWCi_SwapEndian(data[0]);
    node->mHasPrivateAddress = DWCi_SwapEndian(data[0]) >> 16;
    node->mProfileId = DWCi_SwapEndian(data[1]);
    node->mPublicIp = data[2];
    node->mPrivateIp = data[3];
    node->mPublicPort = DWCi_SwapEndian(data[4]) >> 16;
    node->mPrivatePort = DWCi_SwapEndian(data[4]);
    memcpy(node->mUserData, data + 5, sizeof(node->mUserData));
}

// Bitmap of the consoles that must answer the server
static u32 DWCi_GetClientBitmap(BOOL hasNewNode) {
    u32 bitmap = 0;
    int i;
    int num = DWCi_GetControl()->mNodeList.mNodeNum;

    for (i = 1; i < num; i++) {
        bitmap |= 1 << DWCi_NodeInfoList_GetNodeInfoForIndex(i)->mAid;
    }
    if (hasNewNode) {
        bitmap |= 1 << DWCi_GetControl()->mNewNode.mAid;
    }
    return bitmap;
}

static void DWCi_SendTypeMatchAck(void) {
    int i;

    if (DWCi_GetRole() != DWC_MATCH_ROLE_SERVER) {
        DWC_Printf(DWC_MATCH_GT2, "[WARN] DWCi_SendTypeMatchAck: I'm not server!!\n");
        return;
    }

    for (i = 1; i < DWCi_GetControl()->mNodeList.mNodeNum; i++) {
        DWCi_SendMatchSynPacket(DWCi_NodeInfoList_GetNodeInfoForIndex(i)->mAid, ACK);
    }
    if (DWCi_GetControl()->mNewNode.mProfileId != 0) {
        DWCi_SendMatchSynPacket(DWCi_GetControl()->mNewNode.mAid, ACK);
    }
    DWCi_SetMatchStatus(DWC_MATCH_STATE_SV_SYN_WAIT);
    DWC_Printf(DWC_MATCH_GT2, "Wait max latency %d msec.\n", DWCi_GetControl()->mLatency);
}

void DWCi_ProcessMatchSynPacketSub_Hybrid(u8 aid, u16 type, u32* message) {
    switch (type) {
        case SYN: {
            DWCNodeInfo node;

            if (DWCi_GetControl()->mState != DWC_MATCH_STATE_CL_WAITING) {
                return;
            }
            if (DWCi_SwapEndian(message[0]) == 1) {
                // this console is the new one
                DWCi_GetControl()->mClientProfileId = 0;
                DWCi_GetControl()->mNextNode.mProfileId = 0;
                DWCi_GetControl()->mServerPollingId = DWCi_SwapEndian(message[1]);
                if (DWCi_GetControl()->mConnectionType == 2) {
                    DWCi_InsertNode(&DWCi_GetControl()->mNewNode);
                }
            } else {
                DWCi_ReadNode(message + 1, &node);
                DWCi_GetControl()->mNextNode = node;
                DWCi_GetControl()->mServerPollingId = DWCi_SwapEndian(message[7]);
                DWCi_GetControl()->mClientProfileId = node.mProfileId;
            }

            DWCi_GetControl()->mPollingTime = DWCi_GetControl()->mNodeList.mNodeNum == 1 ? 90000 : DWCi_GetControl()->mNodeList.mNodeNum * 12000;
            DWC_Printf(DWC_MATCH_GT2, "SYN wait time = %d\n", DWCi_GetControl()->mPollingTime);
            DWCi_GetControl()->mUnk756 = 0;
            DWCi_SetMatchStatus(DWC_MATCH_STATE_CL_SYN);
            DWCi_SendMatchSynPacket(aid, SYN_ACK);
            break;
        }
        case SYN_ACK:
            if (DWCi_GetControl()->mState == DWC_MATCH_STATE_SV_SYN) {
                const u8* bytes = (const u8*)message;
                u16 latency = bytes[0] | (bytes[1] << 8);
                u32 bitmap;

                DWCi_GetControl()->mUnk780 |= 1 << aid;
                if (latency > DWCi_GetControl()->mLatency) {
                    DWCi_GetControl()->mLatency = latency;
                }
                bitmap = DWCi_GetClientBitmap(TRUE);
                if (bitmap == DWCi_GetControl()->mUnk780) {
                    DWCi_GetControl()->mServerPollingId = DWCi_GetMathRand32(0xFFFFFFFE) + 1;
                    DWCi_SendTypeMatchAck();
                    DWCi_GetControl()->mUnk754 = 0;
                    DWCi_GetControl()->mUnk788 = DWCi_GetTick();
                }
            } else {
                DWCi_SendMatchSynPacket(aid, ACK);
            }
            break;
        case ACK: {
            int i;
            int num;

            if (DWCi_GetControl()->mState != DWC_MATCH_STATE_CL_SYN) {
                return;
            }
            num = DWCi_SwapEndian(message[0]);
            if (num != 0) {
                for (i = 0; i < num; i++) {
                    DWCNodeInfo node;
                    const u32* data = message + 1 + (num - 1 - i) * 6;

                    DWCi_ReadNode(data, &node);
                    DWCi_InsertNode(&node);
                }
                DWCi_GetControl()->mServerPollingId = DWCi_SwapEndian(*(message + 1 + num * 6));
                DWCi_InsertNode(&DWCi_GetControl()->mNewNode);
                memset(&DWCi_GetControl()->mNewNode, 0, sizeof(DWCi_GetControl()->mNewNode));
            } else {
                DWCi_GetControl()->mServerPollingId = DWCi_SwapEndian(message[1]);
            }
            DWCi_PostProcessConnection(3);
            break;
        }
    }
}

// Closes the consoles that the server does not see any more. The name is descriptive.
static void DWCi_CheckDeadAid(u32 bitmap) {
    u32 deadBitmap;
    u8 aid;

    deadBitmap = DWC_GetAIDBitmap();
    deadBitmap = deadBitmap & (deadBitmap ^ bitmap);
    if (deadBitmap != 0) {
        DWC_Printf(DWC_RECV, "check dead aid: dead aidBitmap is %08x.\n", deadBitmap);
        for (aid = 0; aid < DWC_NODE_MAX; aid++) {
            if (deadBitmap & (1 << aid)) {
                DWCi_CloseConnectionHard(aid);
            }
        }
    }
}

void DWCi_ProcessMatchPollingPacket(const u32* data) {
    u32 profileId = DWCi_SwapEndian(data[0]);
    u32 bitmap = DWCi_SwapEndian(data[1]);
    u32 pollingId = DWCi_SwapEndian(data[2]);
    DWCNodeInfo* server;

    DWC_Printf(DWC_RECV, "Received Polling packet from pid %d(%08x).\n", profileId, bitmap);
    if (DWC_IsServerMyself()) {
        DWC_Printf(DWC_RECV, "I'm a server. ignore.\n");
        return;
    }
    if (pollingId != DWCi_GetControl()->mServerPollingId) {
        DWC_Printf(DWC_INFO, "ignore serverPollingUID(%d).\n", pollingId);
        return;
    }
    server = DWCi_NodeInfoList_GetServerNodeInfo();
    if (server == NULL || server->mProfileId != profileId) {
        DWC_Printf(DWC_RECV, "command from wrong server. ignore.\n");
        return;
    }

    DWCi_CheckDeadAid(bitmap);
}

BOOL DWCi_ProcessMatchClosing(int error, int code, int profileId) {
    if (DWC_GetState() != 4) {
        return FALSE;
    }
    if (DWCi_GetControl()->mUnk014 == 2) {
        DWC_Printf(DWC_DEBUG, "DWCi_ProcessMatchClosing: SC_SV.\n");
        return TRUE;
    }
    if (error != 0) {
        DWCi_StopMatching(error, code - 80000);
        return TRUE;
    }
    if (DWCi_GetControl()->mIsCanceling == TRUE || DWCi_GetControl()->mIsClosing == TRUE) {
        return TRUE;
    }

    if (DWCi_GetControl()->mNNInfo.mCookie != 0) {
        NNCancel(DWCi_GetControl()->mNNInfo.mCookie);
        DWCi_GetControl()->mNNInfo.mCookie = 0;
    }

    if (DWCi_GetControl()->mNodeList.mNodeNum > 1) {
        if (!DWCi_GetControl()->mIsClosing) {
            DWCi_GetControl()->mIsClosing = 2;
            gt2CloseAllConnectionsHard(*DWCi_GetControl()->mGt2Socket);
        }
    } else if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_CLIENT) {
        DWCi_StopMatching(25, -80430);
    } else if (DWCi_GetControl()->mState == DWC_MATCH_STATE_CL_WAITING) {
        DWC_Printf(DWC_MATCH_NN, "Wait prior profileID.\n");
        DWCi_SetMatchStatus(DWC_MATCH_STATE_WAIT_CLOSE);
        DWCi_GetControl()->mWaitCloseTime = DWCi_GetTick();
    } else {
        DWC_Printf(DWC_MATCH_NN, "Restart matching immediately.\n");
        DWCi_RestartFromCancel(1);
    }

    return TRUE;
}

void DWCi_ProcessMatchSCClosing(int profileId) {
    if (DWCi_GetControl()->mIsClosing == TRUE) {
        return;
    }

    DWCi_CancelConnection(profileId);
}

GPResult DWCi_GPSetServerStatus(int status) {
    char statusString[39];  // 37 to 39 give the same code

    DWCi_MakeStatusString(statusString);
    return DWCi_SetGPStatus(status, statusString, NULL);
}

void DWCi_ShutdownMatch(void) {
    gControl = NULL;
    sStateTime = DWCi_GetTick();
    if (sFilter != NULL) {
        DWC_Free(4, sFilter, 0);
        sFilter = NULL;
    }
    DWCi_ClearKeys();
}

BOOL DWCi_IsShutdownMatch(void) {
    return !gControl;
}

void DWCi_ResetMatchParam(int level) {
    DWCi_GetControl()->mConnectCount = 0;
    DWCi_GetControl()->mUnk720 = 0;
    DWCi_GetControl()->mCookieBase = DWCi_GetMathRand32(0x10000);
    DWCi_GetControl()->mUnk724 = 0;
    DWCi_GetControl()->mUnk728 = 0;
    DWCi_GetControl()->mConnectTime = 0;
    DWCi_GetControl()->mUnk748 = 0;
    DWCi_GetControl()->mIsCanceling = FALSE;
    DWCi_GetControl()->mResvRetryNum = 0;
    DWCi_GetControl()->mUnk754 = 0;
    DWCi_GetControl()->mUnk755 = 0;
    DWCi_GetControl()->mUnk750 = 0;
    DWCi_GetControl()->mIsClosing = FALSE;
    DWCi_GetControl()->mUnk75A = 0;
    DWCi_GetControl()->mUnk788 = 0;
    DWCi_GetControl()->mWaitCloseTime = 0;
    memset(&DWCi_GetControl()->mLastCommand, 0, sizeof(DWCi_GetControl()->mLastCommand));
    DWCi_GetControl()->mIsMeshMaking = FALSE;
    DWCi_GetControl()->mMeshState = DWC_MATCH_STATE_INIT;
    memset(&DWCi_GetControl()->mMeshNode, 0, sizeof(DWCi_GetControl()->mMeshNode));

    if (level == 2) {
        if (DWCi_GetRole() == DWC_MATCH_ROLE_SERVER) {
            DWCi_SetMatchStatus(DWC_MATCH_STATE_SV_WAITING);
        } else if (DWCi_GetRole() == DWC_MATCH_ROLE_CLIENT) {
            DWCi_SetMatchStatus(DWC_MATCH_STATE_CL_WAITING);
        } else {
            DWC_Printf(DWC_WARN, "DWCi_ResetMatchParam: Host is Free!\n");
        }
        return;
    }

    DWCi_GetControl()->mIsReserved = FALSE;
    DWCi_GetControl()->mReservedProfileId = 0;
    DWCi_GetControl()->mUnk708 = FALSE;
    DWCi_GetControl()->mLatency = 0;
    DWCi_GetControl()->mFriendIndex = 0;
    DWCi_GetControl()->mIsResvDelayed = FALSE;
    DWCi_GetControl()->mResvDelayTime = 0;
    DWCi_GetControl()->mResvTimeout = 0;
    DWCi_GetControl()->mResvTime = 0;
    DWCi_GetControl()->mUnk780 = 0;
    DWCi_GetControl()->mResvProfileId = 0;
    memset(&DWCi_GetControl()->mNNInfo, 0, sizeof(DWCi_GetControl()->mNNInfo));
    DWCi_GetControl()->mUnk8B8 = 0;
    DWCi_GetControl()->mServerDownBitmap = 0;
    DWCi_GetControl()->mUnk8C4 = 0;
    DWCi_GetControl()->mUnk8D8 = 1;
    DWCi_GetControl()->mSearchCount = 0;
    DWCi_GetControl()->mRole = DWC_MATCH_ROLE_NONE;
    DWCi_GetControl()->mIsConnected = FALSE;
    DWCi_GetControl()->mAttemptCallback = NULL;
    DWCi_GetControl()->mAttemptParam = NULL;
    memset(&DWCi_GetControl()->mNodeList, 0, sizeof(DWCi_GetControl()->mNodeList));
    memset(&DWCi_GetControl()->mNewNode, 0, sizeof(DWCi_GetControl()->mNewNode));
    DWCi_GetControl()->mNextNode.mProfileId = 0;

    if (level == 1) {
        if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_ANYBODY || DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_FRIENDS) {
            DWCi_SetMatchStatus(DWC_MATCH_STATE_SEARCH_OWN);
        }
        return;
    }

    DWCi_GetControl()->mUnk014 = 0;
    DWCi_GetControl()->mMaxNodeNum = 0;
    DWCi_GetControl()->mMustCloseQr2 = FALSE;
    DWCi_GetControl()->mClientProfileId = 0;
    DWCi_GetControl()->mUnk756 = 0;
    DWCi_GetControl()->mPollingTime = 0;
    DWCi_GetControl()->mNewClientCallback = NULL;
    DWCi_GetControl()->mNewClientParam = NULL;
    memset(DWCi_GetControl()->mUserData, 0, sizeof(DWCi_GetControl()->mUserData));
}

void DWCi_SetMatchCommonParam(u8 connectMode, u8 maxNodeNum, DWCConnectCallback callback, void* param) {
    DWCi_ResetMatchParam(0);
    DWCi_GetControl()->mUnk014 = connectMode;
    DWCi_GetControl()->mMaxNodeNum = maxNodeNum;
    DWCi_GetControl()->mConnectCallback = callback;
    DWCi_GetControl()->mConnectParam = param;
    DWCi_GetControl()->mUnk721 = 0;
    DWCi_GetControl()->mSuspendRequest = SUSPEND_NONE;
    DWCi_GetControl()->mIsSuspendSent = FALSE;
    DWCi_GetControl()->mRole = DWC_MATCH_ROLE_NONE;
    DWCi_GetControl()->mUnk8D8 = 1;
    DWCi_GetControl()->mSearchCount = 0;
    DWCi_GetControl()->mMaxNodeNum = maxNodeNum;
    DWCi_GetControl()->mSuspendBitmap = 0;
    DWCi_GetControl()->mIsSuspended = FALSE;
    DWCi_GetControl()->mSuspendSendTime = 0;
    DWCi_GetControl()->mIsSuspending = FALSE;
    DWCi_GetControl()->mIsLocked = TRUE;
    DWCi_GetControl()->mSuspendRetryTime = 0;
    DWCi_GetControl()->mResvCheckValue = 0;
}

void DWCi_CloseMatch(void) {
    DWC_Printf(DWC_MATCH_NN, " Close Match....\n");
    if (gControl == NULL) {
        return;
    }

    if (DWCi_GetControl()->mServerBrowser != NULL) {
        if (!sIsInBrowserCallback) {
            ServerBrowserFree(DWCi_GetControl()->mServerBrowser);
            DWCi_GetControl()->mServerBrowser = NULL;
        } else {
            sMustFreeBrowser = TRUE;
        }
    }
    fn_806CD4E0();
    DWCi_SetMatchStatus(DWC_MATCH_STATE_INIT);
    if (sFilter != NULL) {
        DWC_Free(4, sFilter, 0);
        sFilter = NULL;
    }
    DWCi_ClearKeys();
    DWCi_GetControl()->mMustCloseQr2 = TRUE;
    memset(&DWCi_GetControl()->mNodeList, 0, sizeof(DWCi_GetControl()->mNodeList));
    memset(&DWCi_GetControl()->mNewNode, 0, sizeof(DWCi_GetControl()->mNewNode));
    DWCi_GetControl()->mIsLocked = TRUE;
    DWCi_GPSetServerStatus(STATUS_ONLINE);
}

SBError DWCi_SBUpdateAsync(int profileId) {
    u8 fields[SEARCH_KEY_MAX];
    char filter[FILTER_SIZE];
    int fieldNum = 0;
    SBBool async = SBTrue;
    int ratio;
    int hostState;
    SBError error;
    int i;

    fields[fieldNum++] = NUMPLAYERS_ID;
    fields[fieldNum++] = MAXPLAYERS_ID;
    fields[fieldNum++] = KEY_PID;
    fields[fieldNum++] = KEY_MATCH_TYPE;
    fields[fieldNum++] = KEY_MATCH_VERSION;
    fields[fieldNum++] = KEY_EVAL;
    fields[fieldNum++] = KEY_GROUP_ID;
    fields[fieldNum++] = KEY_HOST_STATE;
    fields[fieldNum++] = KEY_SUSPEND;
    if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_ANYBODY || DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_FRIENDS) {
        for (i = 0; i < KEY_USER_NUM; i++) {
            if (sKeys[i].mId != 0) {
                fields[fieldNum] = sKeys[i].mId;
                fieldNum++;
            }
        }
    }

    switch (DWCi_GetControl()->mState) {
        case DWC_MATCH_STATE_CL_SEARCH_HOST:
            ratio = sSearchRatio;
            if (ratio == SEARCH_RATIO_AUTO) {
                hostState = 3;
                if (DWCi_GetControl()->mUnk8D8 == 1) {
                    hostState = 2;
                }
                DWCi_GetControl()->mUnk8D8 = 0;
            } else if (ratio == SEARCH_RATIO_TOGGLE) {
                hostState = 0;
                if (DWCi_GetControl()->mUnk8D8 != 0) {
                    hostState = 2;
                }
                DWCi_GetControl()->mUnk8D8 ^= 1;
            } else {
                int random = DWCi_GetMathRand32(100);

                hostState = random < ratio ? DWC_MATCH_ROLE_SERVER : DWC_MATCH_ROLE_NONE;
                DWC_Printf(DWC_MATCH_NN, "ServerSearchRatio=%d %% (next search->%d)\n", ratio, hostState);
            }
            DWCi_MakeSearchFilter(filter, DWCi_GetProfileId(), DWCi_GetControl()->mMaxNodeNum, DWCi_GetControl()->mMatchType, hostState);
            {
                int length = strlen(filter);

                if (sFilter != NULL) {
                    snprintf(filter + length, sizeof(filter) - length, " and (%s)", sFilter);
                    filter[sizeof(filter) - 1] = '\0';
                }
            }
            DWCi_GetControl()->mSearchCount++;
            break;
        case DWC_MATCH_STATE_SEARCH_OWN:
        case DWC_MATCH_STATE_CL_WAIT_RESV:
        case DWC_MATCH_STATE_CL_SEARCH_EVAL_HOST:
            snprintf(filter, sizeof(filter), "%s = %u", "dwc_pid", profileId);
            DWCi_GetControl()->mResvProfileId = profileId;
            break;
        case DWC_MATCH_STATE_CL_SVDOWN_1:
        case DWC_MATCH_STATE_CL_SVDOWN_2:
        case DWC_MATCH_STATE_CL_SVDOWN_3:
            snprintf(filter, sizeof(filter), "%s = %u", "dwc_pid", profileId);
            async = SBFalse;
            break;
        case DWC_MATCH_STATE_CL_SEARCH_GROUPID_HOST:
            snprintf(filter, sizeof(filter), "(%s = %u) and (%s = %u) and (%s != %u)", "dwc_groupid",
                     DWCi_GetControl()->mGroupId, "dwc_hoststate", 2, "dwc_pid", DWCi_GetControl()->mProfileId);
            break;
        default:
            DWC_Printf(DWC_ERROR, "---DWCi_SBUpdateAsync() illegal state %d.\n", DWCi_GetControl()->mState);
            break;
    }

    DWC_Printf(DWC_MATCH_NN, "ServerBrowserFilter : %s\n", filter);
    ServerBrowserClear(DWCi_GetControl()->mServerBrowser);
    for (i = 0; i < SB_RETRY_MAX; i++) {
        error = ServerBrowserLimitUpdateA(DWCi_GetControl()->mServerBrowser, async, SBFalse, fields, fieldNum, filter,
                                          DWCi_GetControl()->mState == DWC_MATCH_STATE_SEARCH_OWN ? 1 : 6);
        if (error != sbe_dnserror) {
            break;
        }
        DWC_Printf(DWC_SB_UPDATE, "Retry\n");
    }
    if (error == sbe_noerror) {
        DWCi_GetControl()->mSearchTimeout = DWCi_GetTick() + DWC_MSEC_TO_TICKS(SEARCH_TIMEOUT);
        DWC_Printf(DWC_DEBUG, "ServerBrowserLimitUpdate timeout set.(%s)\n", __FUNCTION__);
    }
    return error;
}

// TRUE if the address is one of a private network.
static BOOL DWCi_IsPrivateAddress(u32 ip) {
    u32 byte0 = ip >> 24;
    u32 byte1 = (ip >> 16) & 0xFF;

    if (byte0 == 10) {
        return TRUE;
    }
    if (byte0 == 172 && 16 <= byte1 && byte1 <= 31) {
        return TRUE;
    }
    if (byte0 == 192 && byte1 == 168) {
        return TRUE;
    }
    return FALSE;
}

static NegotiateError DWCi_StartNN(DWCNNInfo* info) {
    NegotiateError error;
    int i;

    if (!info->mIsChild) {
        if (DWCi_HandleSBError(ServerBrowserSendNatNegotiateCookieToServerA(DWCi_GetControl()->mServerBrowser, gt2AddressToString(info->mIp, 0, NULL), info->mPort,
                                    info->mCookie))) {
            return ne_socketerror;
        }
        DWC_Printf(DWC_MATCH_NN, "Send NN cookie = %x.\n", info->mCookie);
    }
    for (i = 0; i < NN_BEGIN_MAX; i++) {
        error = NNBeginNegotiationWithSocket(gt2GetSocketSOCKET(*DWCi_GetControl()->mGt2Socket), info->mCookie,
                                             info->mIsChild, DWCi_NNProgressCallback, DWCi_NNCompletedCallback, info);
        if (error != ne_dnserror) {
            break;
        }
        DWC_Printf(DWC_DEBUG, " dns error occurs when NatNegotiation begin... retry\n");
    }
    return error;
}

// Starts to connect to the console.
NegotiateError DWCi_NNStartupAsync(BOOL isChild, int cookie, DWCNodeInfo* node) {
    BOOL needNN;
    NegotiateError error = ne_noerror;

    NNCancel(DWCi_GetControl()->mNNInfo.mCookie);
    if (!isChild) {
        cookie = (DWCi_GetControl()->mProfileId & 0xFFFF) | (DWCi_GetControl()->mCookieBase << 16);
        if (node->mHasPrivateAddress) {
            if (node->mPublicIp == ServerBrowserGetMyPublicIPAddr(DWCi_GetControl()->mServerBrowser)) {
                DWC_Printf(DWC_MATCH_NN, "Server[%u] is behind same NAT as me.\n", node->mProfileId);
                needNN = FALSE;
                node->mConnectIp = node->mPrivateIp;
                node->mConnectPort = node->mPrivatePort;
            } else {
                DWC_Printf(DWC_MATCH_NN, "Server[%u] is behind NAT.\n", node->mProfileId);
                needNN = TRUE;
            }
        } else if (DWCi_IsPrivateAddress(SONtoHl(SOGetHostID()))) {
            DWC_Printf(DWC_MATCH_NN, "Server[%u] is not behind NAT. But I'm behind NAT.\n", node->mProfileId);
            needNN = TRUE;
        } else {
            DWC_Printf(DWC_MATCH_NN, "Both I and Server[%u] are not behind NAT.\n", node->mProfileId);
            needNN = FALSE;
            node->mConnectIp = node->mPublicIp;
            node->mConnectPort = node->mPublicPort;
        }

        if (needNN) {
            DWCi_GetControl()->mCookieBase = DWCi_GetMathRand32(0x10000);
            DWCi_GetControl()->mNNInfo.mCookie = cookie;
        } else {
            u32 data[2];
            int sendError;

            data[0] = SOGetHostID();
            data[1] = DWCi_SwapEndian(gt2GetLocalPort(*DWCi_GetControl()->mGt2Socket));
            sendError = DWCi_SendMatchCommand(COMMAND_SERVER_ADDRESS, node->mProfileId, node->mPublicIp, node->mPublicPort, data,
                                    2);
            DWCi_GetControl()->mLastCommand.mCount = 0;
            if (sendError != 0) {
                return ne_socketerror;
            }
            DWCi_GetControl()->mNNInfo.mCookie = 0;
        }
        DWCi_GetControl()->mNNInfo.mIsChild = FALSE;
        DWCi_GetControl()->mNNInfo.mUnk1 = 0;
        DWCi_GetControl()->mNNInfo.mPort = node->mPublicPort;
        DWCi_GetControl()->mNNInfo.mIp = node->mPublicIp;
    } else {
        DWCi_GetControl()->mNNInfo.mIsChild = TRUE;
        DWCi_GetControl()->mNNInfo.mUnk1 = 0;
        DWCi_GetControl()->mNNInfo.mPort = 0;
        DWCi_GetControl()->mNNInfo.mIp = 0;
        DWCi_GetControl()->mNNInfo.mCookie = cookie;
        needNN = TRUE;
    }

    if (needNN) {
        error = DWCi_StartNN(&DWCi_GetControl()->mNNInfo);
    } else {
        DWCi_NNCompletedCallback(nr_success, gt2GetSocketSOCKET(*DWCi_GetControl()->mGt2Socket), NULL, &DWCi_GetControl()->mNNInfo);
        DWCi_GetControl()->mConnectTime = 0;
    }
    return error;
}

static BOOL DWCi_IsConnectedNode(int profileId) {
    if (DWCi_GetGT2ConnectionByProfileID(profileId, TRUE) == NULL) {
        return FALSE;
    }
    return DWCi_NodeInfoList_GetNodeInfoForProfileID(profileId) != NULL;
}

static void DWCi_SetCommand(MatchCommandData* message, u8 command, const u32* data, int dataNum) {
    if (data != NULL && dataNum != 0) {
        DWCi_Np_CPUCopyFast(message->mData, data, dataNum * sizeof(u32));
    } else {
        dataNum = 0;
    }

    strcpy(message->mMagic, COMMAND_MAGIC);
    message->mVersion = DWCi_SwapEndian(MATCH_VERSION);
    message->mCommand = command;
    message->mSize = dataNum * sizeof(u32);
    message->mPort = DWCi_SwapEndian16(DWCi_GetControl()->mQr2Port);
    message->mIp = DWCi_GetControl()->mQr2Ip;
    message->mProfileId = DWCi_SwapEndian(DWCi_GetControl()->mProfileId);
}

static int DWCi_SendGT2Command(const DWCNodeInfo* node, u8 command, int profileId, const u32* data, int dataNum) {
    MatchCommandData message;

    DWCi_SetCommand(&message, command, data, dataNum);
    DWC_Printf(DWC_MATCH_NN, "<GT2> SEND-0x%02x -> [--------:-----] [pid=%u]\n", command, profileId);
    DWCi_SendUnreliable(DWC_GetMyAID(), node->mAid, &message, message.mSize + COMMAND_HEADER_SIZE, FALSE);
    return 0;
}

// Follows DWCi_SendGPBuddyMsgCommand of the public decompilations yannicksuter/mscharged-decomp and
// TheSoraHD/TheLastStoryDecomp (CC0).
static GPResult DWCi_SendBuddyCommand(GPConnection* connection, u8 command, int profileId, const char* data) {
    char message[BUDDY_MESSAGE_SIZE];
    u32 length = snprintf(message, sizeof(message), "%s%dv%s", "GPCM", MATCH_VERSION, "MAT");
    u32 dataLength;
    GPResult result;

    message[length] = command;
    message[length + 1] = '\0';
    dataLength = strlen(data);
    DWCi_Np_CPUCopyFast(&message[length + 1], data, dataLength);
    message[length + 1 + dataLength] = '\0';
    result = gpSendBuddyMessageA(connection, profileId, message);
    DWC_Printf(DWC_MATCH_NN, "<GP> SEND-0x%02x -> [--------:-----] [pid=%u]\n", command, profileId);
    return result;
}

static SBError DWCi_SendSBCommand(u8 command, u32 ip, u16 port, const u32* data, int dataNum) {
    MatchCommandData message;
    SBError error;
    int i;

    DWCi_SetCommand(&message, command, data, dataNum);
    DWC_Printf(DWC_MATCH_NN, "<SB> SEND-0x%02x -> [%08x:%d] [pid=--------]\n", command, ip, port);
    for (i = 0; i < SB_RETRY_MAX; i++) {
        error = ServerBrowserSendMessageToServerA(DWCi_GetControl()->mServerBrowser, gt2AddressToString(ip, 0, NULL), port, (const char*)&message,
                           message.mSize + COMMAND_HEADER_SIZE);
        if (error != sbe_dnserror) {
            break;
        }
    }
    return error;
}

int DWCi_SendMatchCommand(u8 command, int profileId, u32 ip, u16 port, const u32* data, int dataNum) {
    int error;

    if (DWCi_IsConnectedNode(profileId)) {
        DWC_Printf(DWC_DEBUG, "SEND GT2 MSG TO PID:%u\n", profileId);
        error = DWCi_SendGT2Command(DWCi_NodeInfoList_GetNodeInfoForProfileID(profileId), command, profileId, data, dataNum);
    } else if (gpIsBuddy(DWCi_GetControl()->mGpConnection, profileId)) {
        char text[BUDDY_MESSAGE_SIZE];
        int length = 0;

        DWC_Printf(DWC_DEBUG, "SEND BUDDY MSG TO PID:%u\n", profileId);
        if (data != NULL && dataNum != 0) {
            length = DWC_Base64Encode(data, dataNum * sizeof(u32), text, sizeof(text));
        }
        text[length] = '\0';
        error = DWCi_SendBuddyCommand(DWCi_GetControl()->mGpConnection, command, profileId, text);
    } else {
        if (ip == 0) {
            DWCNodeInfo* node = DWCi_NodeInfoList_GetNodeInfoForProfileID(profileId);

            ip = node->mPublicIp;
            port = node->mPublicPort;
            DWC_Printf(DWC_DEBUG, "FROM BM but peer is not buddy.\n");
        }
        DWC_Printf(DWC_DEBUG, "SEND SB MSG TO IP/PORT:(%08x:%d)\n", ip, port);
        error = DWCi_SendSBCommand(command, ip, port, data, dataNum);
    }

    if (command == COMMAND_RESV_OK || command == COMMAND_SERVER_ADDRESS || command == COMMAND_LINK_CLS_REQ ||
        command == COMMAND_LINK_CLS_SUC) {
        DWCi_GetControl()->mLastCommand.mCommand = command;
        DWCi_GetControl()->mLastCommand.mPort = port;
        DWCi_GetControl()->mLastCommand.mIp = ip;
        DWCi_GetControl()->mLastCommand.mProfileId = profileId;
        DWCi_GetControl()->mLastCommand.mDataNum = dataNum;
        DWCi_GetControl()->mLastCommand.mTime = DWCi_GetTick();
        if (data != NULL && dataNum != 0) {
            DWCi_Np_CPUCopyFast(DWCi_GetControl()->mLastCommand.mData, data, dataNum * sizeof(u32));
        }
    }
    return error;
}

static const char* DWCi_GetDenyMessage(u8 reason) {
    switch (reason) {
        case DENY_FULL:
            return "Game server is fully occupied.";
        case DENY_CLOSED:
            return "This Domain is already closed.";
        case DENY_CONDITION:
            return "The condition was not satisfied.";
        case DENY_LOCKED:
            return "This Domain is already locked.";
        case DENY_CLIENT:
            return "It tried to go to the client for the reservation.";
        case DENY_NOT_IN_LIST:
            return "It is a reservation to the friend who doesn't exist in the list.";
        case DENY_REJECTED:
            return "It was rejected by the attempt callback.";
        case DENY_OTHER_HOST:
            return "The reservation came from a different other host.";
        case DENY_MESH:
            return "Illegal mesh reservation.";
        default:
            return "";
    }
}

static void DWCi_TempNewNodeInfo_Clear(void) {
    DWC_Printf(DWC_DEBUG, "DWCi_TempNewNodeInfo_Clear()\n");
    memset(&DWCi_GetControl()->mNewNode, 0, sizeof(DWCi_GetControl()->mNewNode));
}

// Handles a command from another console.
// Follows the public decompilation of the European version (TheSoraHD/TheLastStoryDecomp, CC0).
BOOL DWCi_ProcessRecvMatchCommand(u8 command, int profileId, u32 ip, u16 port, const u32* data, int dataNum) {
    u8 aid;
    u16 serverPort;
    u32 serverIp;
    int clientProfileId;
    int replyNum = 0;
    int nnError;
    int i;

    if (gControl == NULL || DWCi_GetControl()->mState == DWC_MATCH_STATE_INIT) {
        return TRUE;
    }
    if (DWC_GetState() == 4 && DWCi_GetControl()->mState == DWC_MATCH_STATE_CL_WAITING && DWCi_GetControl()->mNodeList.mNodeNum >= 1 &&
        profileId == DWCi_GetControl()->mNodeList.mNodes[0].mProfileId) {
        DWCi_GetControl()->mUnk756 = 0;
        DWCi_GetControl()->mPollingTime = DWCi_GetTick();
    }

    switch (command) {
        case COMMAND_RESERVE: {
            u32 reply[DWC_MATCH_INDEX_MAX + 1];
            DWCNodeInfo node;
            u32 matchType = DWCi_SwapEndian(data[0]);
            BOOL isGroupId;
            u32 connectionType;
            u32 checkValue;
            BOOL isMesh;
            u8 result;

            memset(&node, 0, sizeof(node));
            node.mAid = INVALID_AID;
            node.mProfileId = profileId;
            node.mPublicIp = data[1];
            node.mPublicPort = DWCi_SwapEndian(data[2]);
            node.mPrivateIp = data[3];
            node.mPrivatePort = DWCi_SwapEndian(data[4]);
            node.mHasPrivateAddress = DWCi_SwapEndian(data[5]);
            isGroupId = DWCi_SwapEndian(data[6]);
            connectionType = DWCi_SwapEndian(data[7]);
            memcpy(node.mUserData, &data[8], sizeof(node.mUserData));
            checkValue = DWCi_SwapEndian(data[9]);
            isMesh = FALSE;
            if (dataNum >= 11) {
                isMesh = DWCi_SwapEndian(data[10]) == 1;
            }

            result = DWCi_CheckResvCommand(node.mProfileId, node.mPublicIp, node.mPublicPort, matchType, isGroupId != 0,
                                 connectionType, node.mUserData, isMesh);
            if (result == COMMAND_RESV_OK) {
                DWCNodeInfo* ownNode;

                DWCi_ClearNewNode();
                DWCi_GetControl()->mNewNode = node;
                if (DWCi_HandleError(DWCi_ProcessResvOK(profileId, ip, port))) {
                    return FALSE;
                }
                if (DWCi_GetControl()->mIsMeshMaking) {
                    DWCi_GetControl()->mNewNode.mAid = DWCi_NodeInfoList_GetNodeInfoForProfileID(DWCi_GetControl()->mNewNode.mProfileId)->mAid;
                }
                if (!DWCi_GetControl()->mIsMeshMaking && DWCi_GetControl()->mUnk014 == 2 &&
                    DWCi_GetControl()->mState != DWC_MATCH_STATE_SV_OWN_NN &&
                    ((DWCi_GetControl()->mMatchType != DWC_MATCH_TYPE_ANYBODY && DWCi_GetControl()->mMatchType != DWC_MATCH_TYPE_FRIENDS) ||
                     DWCi_GetControl()->mIsConnected) &&
                    DWCi_GetControl()->mNewClientCallback != NULL) {
                    DWCi_GetControl()->mNewClientCallback(DWCi_GetFriendListIndex(profileId), DWCi_GetControl()->mNewClientParam);
                }

                ownNode = DWCi_GetOwnNode();
                reply[replyNum++] = DWCi_SwapEndian(DWCi_GetControl()->mMaxNodeNum);
                reply[replyNum++] = DWCi_SwapEndian(ownNode->mAid);
                reply[replyNum++] = DWCi_SwapEndian(ownNode->mProfileId);
                reply[replyNum++] = ownNode->mPublicIp;
                reply[replyNum++] = DWCi_SwapEndian(ownNode->mPublicPort);
                reply[replyNum++] = ownNode->mPrivateIp;
                reply[replyNum++] = DWCi_SwapEndian(ownNode->mPrivatePort);
                reply[replyNum++] = DWCi_SwapEndian(ownNode->mHasPrivateAddress);
                reply[replyNum++] = *(const u32*)ownNode->mUserData;
                reply[replyNum++] = DWCi_SwapEndian(DWCi_GetControl()->mGroupId);
                reply[replyNum++] = DWCi_SwapEndian(DWCi_GetControl()->mNewNode.mAid);
                reply[replyNum++] = DWCi_SwapEndian(checkValue);
                reply[replyNum++] = DWCi_SwapEndian(DWCi_GetControl()->mNodeList.mNodeNum);
                reply[replyNum++] = DWCi_SwapEndian(DWCi_GetControl()->mIsMeshMaking ? 1 : 0);
                DWC_Printf(DWC_INFO, "Send <DWC_MATCH_COMMAND_RESV_OK> to: [%u]\n", node.mProfileId);
                DWC_Printf(DWC_INFO, "Send Server AID(%d)\n", ownNode->mAid);
                DWC_Printf(DWC_INFO, "Send Group ID(%d)\n", DWCi_GetControl()->mGroupId);
                DWC_Printf(DWC_INFO, "Send Max Entry(%d)\n", DWCi_GetControl()->mMaxNodeNum);
                DWC_Printf(DWC_INFO, "new client aid: [%u]\n", DWCi_GetControl()->mNewNode.mAid);
                DWCi_SetMatchStatus(DWC_MATCH_STATE_SV_OWN_NN);
            } else if (result == COMMAND_RESV_DENY) {
                DWC_Printf(DWC_INFO, "send RESV_DENY. %s\n", DWCi_GetDenyMessage(DWCi_GetControl()->mDenyReason));
                reply[replyNum++] = DWCi_SwapEndian(DWCi_GetControl()->mDenyReason);
            }

            if (result != 0xFF) {
                if (DWCi_HandleError(
                        DWCi_SendMatchCommand(result, node.mProfileId, node.mPublicIp, node.mPublicPort, reply, replyNum))) {
                    return FALSE;
                }
            }
            break;
        }

        case COMMAND_RESV_OK: {
            DWCNodeInfo node;
            DWCNodeInfo* ownNode = NULL;
            u32 maxNodeNum = DWCi_SwapEndian(data[0]);
            u32 groupId;

            if (DWCi_GetControl()->mState != DWC_MATCH_STATE_CL_WAIT_RESV) {
                DWC_Printf(DWC_MATCH_NN, "****** Ignore NN reservation ****** \n");
                break;
            }
            DWC_Printf(DWC_MATCH_NN, "Succeeded NN reservation.\n");
            if (profileId != DWCi_GetControl()->mResvProfileId) {
                // The game passes no profile id here, although the message asks for one.
                DWC_Printf(DWC_MATCH_NN, "****** Ignore RESV_OK. from wrong server(%d). ****** \n");
                break;
            }
            if (profileId != DWCi_SwapEndian(data[2])) {
                DWC_Printf(DWC_MATCH_NN, "****** Ignore RESV_OK. wrong server info. ****** \n");
                break;
            }
            if (DWCi_GetControl()->mResvCheckValue != DWCi_SwapEndian(data[11])) {
                DWC_Printf(DWC_MATCH_NN, "****** Ignore RESV_OK. wrong resvCheckValue. ****** \n");
                DWC_Printf(DWC_MATCH_NN, "****** myvalue:%u  wrong value:%u. ****** \n", DWCi_GetControl()->mResvCheckValue,
                            DWCi_SwapEndian(data[11]));
                break;
            }
            if (dataNum >= 14) {
                BOOL isMesh = DWCi_SwapEndian(data[13]) == 1;

                if (isMesh != DWCi_GetControl()->mIsMeshMaking) {
                    DWC_Printf(DWC_MATCH_NN, "****** Ignore RESV_OK. wrong meshReserve. ****** \n");
                    DWC_Printf(DWC_MATCH_NN, "****** my(%u) reserved:%s target(%u) reserved:%s. ****** \n",
                                DWCi_GetControl()->mProfileId, DWCi_GetControl()->mIsMeshMaking ? "TRUE" : "FALSE", DWCi_SwapEndian(data[2]),
                                isMesh ? "TRUE" : "FALSE");
                    break;
                }
            }

            DWCi_GetControl()->mUnk750 = 0;
            DWCi_GetControl()->mResvTimeout = 0;
            DWCi_GetControl()->mIsResvDelayed = FALSE;
            memset(&node, 0, sizeof(node));
            node.mAid = DWCi_SwapEndian(data[1]);
            node.mProfileId = DWCi_SwapEndian(data[2]);
            node.mPublicIp = data[3];
            node.mPublicPort = DWCi_SwapEndian(data[4]);
            node.mPrivateIp = data[5];
            node.mPrivatePort = DWCi_SwapEndian(data[6]);
            node.mHasPrivateAddress = DWCi_SwapEndian(data[7]);
            memcpy(node.mUserData, &data[8], sizeof(node.mUserData));
            groupId = DWCi_SwapEndian(data[9]);
            if (!DWCi_GetControl()->mIsMeshMaking) {
                ownNode = DWCi_GetOwnNode();
                ownNode->mAid = DWCi_SwapEndian(data[10]);
            }
            DWCi_GetControl()->mNewNode = node;
            DWC_Printf(DWC_DEBUG, "Server IP:%x, port:%d\n", node.mPublicIp, node.mPrivatePort);

            if (DWCi_GetControl()->mUnk014 == 3) {
                DWCi_GetControl()->mGroupId = groupId;
                DWCi_GetControl()->mMaxNodeNum = maxNodeNum;
                DWC_Printf(DWC_DEBUG, "Recv Server AID:%d\n", node.mAid);
                DWC_Printf(DWC_RECV, "Recv GroupID:%u.\n", DWCi_GetControl()->mGroupId);
                DWC_Printf(DWC_RECV, "Recv Max Entry:%d.\n", DWCi_GetControl()->mMaxNodeNum);
                DWC_Printf(DWC_RECV, "Recv User Data: 0[%d] 1[%d] 2[%d] 3[%d].\n", DWCi_GetControl()->mNewNode.mUserData[0],
                            DWCi_GetControl()->mNewNode.mUserData[1], DWCi_GetControl()->mNewNode.mUserData[2],
                            DWCi_GetControl()->mNewNode.mUserData[3]);
                if (ownNode != NULL) {
                    DWC_Printf(DWC_RECV, "My AID:%d.\n", ownNode->mAid);
                }
            }

            if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_FRIENDS && DWCi_GetControl()->mEvalCallback != NULL &&
                !DWCi_GetControl()->mIsMeshMaking && !DWCi_GetControl()->mUnk8C8) {
                DWCi_SetMatchStatus(DWC_MATCH_STATE_CL_SEARCH_EVAL_HOST);
                if (DWCi_HandleSBError(DWCi_SBUpdateAsync(profileId))) {
                    return FALSE;
                }
            } else {
                DWCi_SetMatchStatus(DWC_MATCH_STATE_CL_NN);
                nnError = DWCi_NNStartupAsync(FALSE, 0, &DWCi_GetControl()->mNewNode);
                if (DWCi_HandleNNError(nnError)) {
                    return FALSE;
                }
            }
            break;
        }

        case COMMAND_RESV_DENY:
            if (DWCi_GetControl()->mState == DWC_MATCH_STATE_CL_WAIT_RESV && profileId == DWCi_GetControl()->mResvProfileId) {
                u32 reason;

                DWC_Printf(DWC_MATCH_NN, "Reservation was denied by %u.\n", profileId);
                reason = DWCi_SwapEndian(data[0]);
                DWC_Printf(DWC_MATCH_NN, "%s\n", DWCi_GetDenyMessage(reason));
                if (DWCi_StopMeshMaking() == TRUE) {
                    DWCi_SetMatchStatus(DWC_MATCH_STATE_CL_WAITING);
                    break;
                }
                if (DWCi_GetControl()->mUnk8C8 || DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_CLIENT) {
                    int error = 24;

                    if (reason == DENY_FULL) {
                        error = 12;
                    }
                    DWCi_StopMatching(error, 0);
                    return FALSE;
                }
                return DWCi_RetryReserving(DWCi_GetControl()->mResvProfileId);
            }
            break;

        case COMMAND_RESV_WAIT:
            if (DWCi_GetControl()->mState != DWC_MATCH_STATE_CL_WAIT_RESV) {
                break;
            }
            if (DWCi_StopMeshMaking() == TRUE) {
                DWCi_SetMatchStatus(DWC_MATCH_STATE_CL_WAITING);
                break;
            }
            if (DWCi_GetControl()->mUnk8C8) {
                if (profileId == DWCi_GetControl()->mResvProfileId && gpIsBuddy(DWCi_GetControl()->mGpConnection, profileId)) {
                    DWCi_GetControl()->mResvRetryMax = 1;
                    DWCi_GetControl()->mResvRetryNum = 0;
                    DWCi_GetControl()->mResvTimeout = 12000;
                    DWCi_GetControl()->mResvTime = DWCi_GetTick();
                }
            } else if (profileId == DWCi_GetControl()->mResvProfileId) {
                DWCi_GetControl()->mResvTime = DWCi_GetTick();
                DWCi_GetControl()->mUnk750 = 0;
                if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_ANYBODY) {
                    DWCi_TempNewNodeInfo_Clear();
                    DWCi_SetMatchStatus(DWC_MATCH_STATE_CL_SEARCH_HOST);
                    DWCi_GetControl()->mUnk708 = 1;
                    DWCi_GetControl()->mUnk710 = DWCi_GetTick();
                } else if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_FRIENDS) {
                    DWCi_TempNewNodeInfo_Clear();
                    DWCi_SendResvCommandToFriend(TRUE, FALSE, 0);
                } else if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_CLIENT) {
                    DWCi_GetControl()->mResvRetryMax = 1;
                    DWCi_GetControl()->mResvRetryNum = 0;
                    DWCi_GetControl()->mResvTimeout = 12000;
                    DWCi_GetControl()->mResvTime = DWCi_GetTick();
                }
            }
            break;

        case COMMAND_CANCEL_RESERVE:
            if (DWCi_GetControl()->mIsReserved && profileId == DWCi_GetControl()->mReservedProfileId) {
                if (DWCi_StopMeshMaking() == TRUE) {
                    DWCi_SetMatchStatus(DWC_MATCH_STATE_CL_WAITING);
                    break;
                }
                if (DWCi_GetControl()->mUnk014 == 2 && DWCi_GetControl()->mNewNode.mProfileId != 0 &&
                    DWCi_GetGT2ConnectionByProfileID(DWCi_GetControl()->mNewNode.mProfileId, FALSE) != NULL &&
                    profileId == DWCi_GetControl()->mNewNode.mProfileId) {
                    gt2CloseAllConnectionsHard(*DWCi_GetControl()->mGt2Socket);
                }
                if (!DWCi_CancelConnection(profileId)) {
                    return FALSE;
                }
            }
            break;

        case COMMAND_SERVER_ADDRESS: {
            struct sockaddr_in address;

            serverIp = data[0];
            serverPort = DWCi_SwapEndian(data[1]);

            if (DWCi_GetControl()->mNewNode.mProfileId == 0) {
                DWC_Printf(DWC_MATCH_NN, "new node info is invaild. ignore.\n");
                break;
            }
            DWC_Printf(DWC_MATCH_NN, "NN parent is behind same NAT as me. Received IP %x & port %d\n", serverIp,
                        serverPort);
            if (DWCi_GetControl()->mConnectionType != 2 && DWCi_GetControl()->mUnk014 == 3 && !DWCi_GetControl()->mIsMeshMaking) {
                DWC_Printf(DWC_MATCH_NN, "I'm client. not in mesh making..ignore.\n");
                break;
            }

            if (DWCi_GetControl()->mState == DWC_MATCH_STATE_CL_WAITING) {
                DWCi_SetMatchStatus(DWC_MATCH_STATE_CL_NN);
            } else if ((DWCi_GetControl()->mState != DWC_MATCH_STATE_CL_NN && DWCi_GetControl()->mState != DWC_MATCH_STATE_SV_OWN_NN) ||
                       profileId != DWCi_GetControl()->mReservedProfileId) {
                DWC_Printf(DWC_MATCH_NN, "But already canceled reservation.\n");
                break;
            }

            DWCi_GetControl()->mLastCommand.mCommand = 0xFF;
            address.sin_addr.s_addr = serverIp;
            address.sin_port = htons(serverPort);
            DWCi_GetControl()->mNNInfo.mIsChild = TRUE;
            DWCi_NNCompletedCallback(nr_success, gt2GetSocketSOCKET(*DWCi_GetControl()->mGt2Socket), &address, &DWCi_GetControl()->mNNInfo);
            DWCi_GetControl()->mConnectTime = 0;
            break;
        }

        case COMMAND_NEW_PID_AID: {
            if (DWCi_StopMeshMaking() == TRUE) {
                DWCi_SetMatchStatus(DWC_MATCH_STATE_CL_WAITING);
            }
            if (DWCi_GetControl()->mState != DWC_MATCH_STATE_CL_WAITING || profileId != DWCi_NodeInfoList_GetNodeInfoForIndex(0)->mProfileId) {
                DWC_Printf(DWC_DEBUG, "Ignore delayed NEW_PID_AID command.\n");
                break;
            }

            clientProfileId = DWCi_SwapEndian(data[0]);
            aid = DWCi_SwapEndian(data[1]);
            if (DWCi_GetControl()->mNextNode.mProfileId != 0) {
                DWC_Printf(DWC_DEBUG, "Ignore dup NEW_PID_AID command. I'm waiting pid(%u)..\n",
                            DWCi_GetControl()->mNextNode.mProfileId);
                break;
            }
            DWCi_GetControl()->mUnk8B8 = 0;
            if (DWCi_GetControl()->mConnectionType == 2) {
                DWCi_GetControl()->mNewNode.mProfileId = clientProfileId;
                DWCi_GetControl()->mNewNode.mAid = aid;
            } else {
                DWCi_GetControl()->mNextNode.mProfileId = clientProfileId;
            }
            if (DWCi_GetControl()->mNewClientCallback != NULL) {
                DWCi_GetControl()->mNewClientCallback(DWCi_GetFriendListIndex(clientProfileId), DWCi_GetControl()->mNewClientParam);
            }
            DWC_Printf(DWC_MATCH_NN, "Received new client's profileID = %u & aid = %d.\n", clientProfileId, aid);
            break;
        }

        case COMMAND_LINK_CLS_SUC: {
            DWCNodeInfo* node = DWCi_NodeInfoList_GetNodeInfoForIndex(DWCi_GetControl()->mNodeList.mNodeNum - 1 - DWCi_GetControl()->mUnk748);

            if (DWCi_GetControl()->mState == DWC_MATCH_STATE_SV_WAIT_CL_LINK && node != NULL && node->mProfileId == DWCi_SwapEndian(data[0])) {
                DWCi_GetControl()->mUnk748++;
                DWCi_PostProcessConnection(0);
            } else {
                DWC_Printf(DWC_MATCH_NN, "Ignore delayed LINK_CLS_SUC command %d.\n", COMMAND_LINK_CLS_SUC);
            }
            break;
        }

        case COMMAND_LINK_CLS_REQ: {
            DWCNodeInfo* node;

            if (DWCi_GetControl()->mState != DWC_MATCH_STATE_CL_WAITING || profileId != DWCi_GetControl()->mNewNode.mProfileId) {
                DWC_Printf(DWC_DEBUG, "Ignore delayed LINK_CLS_REQ command.\n");
                break;
            }

            node = &DWCi_GetControl()->mNewNode;
            clientProfileId = DWCi_SwapEndian(data[0]);
            aid = DWCi_SwapEndian(data[2]);
            if (DWCi_GetGT2Connection(aid) != NULL) {
                u32 reply = DWCi_SwapEndian(clientProfileId);

                DWC_Printf(DWC_MATCH_NN, "Resend command %d for delayed command %d.\n", COMMAND_LINK_CLS_SUC,
                            COMMAND_LINK_CLS_REQ);
                if (DWCi_HandleError(DWCi_SendMatchCommand(COMMAND_LINK_CLS_SUC, profileId, node->mPublicIp, node->mPublicPort,
                                                 &reply, 1))) {
                    return FALSE;
                }
            } else {
                struct in_addr address;

                DWCi_GetControl()->mNextNode = DWCi_GetControl()->mNewNode;
                node->mProfileId = clientProfileId;
                node->mAid = aid;
                node->mPublicIp = data[3];
                node->mPublicPort = DWCi_SwapEndian(data[4]);
                node->mPrivateIp = data[5];
                node->mPrivatePort = DWCi_SwapEndian(data[6]);
                node->mHasPrivateAddress = DWCi_SwapEndian(data[7]);
                memcpy(node->mUserData, &data[8], sizeof(node->mUserData));
                address.s_addr = node->mPublicIp;
                DWC_Printf(DWC_DEBUG, "Client IP:%s, port:%d\n", inet_ntoa(address), node->mPublicPort);
                DWCi_SetMatchStatus(DWC_MATCH_STATE_CL_NN);
                DWCi_GetControl()->mResvTimeout = 0;
                DWCi_GetControl()->mIsResvDelayed = FALSE;
                DWCi_NNStartupAsync(FALSE, 0, node);
            }
            break;
        }

        case COMMAND_LINK_CLS_REP: {
            if (DWCi_GetControl()->mState != DWC_MATCH_STATE_CL_WAITING || profileId != DWCi_NodeInfoList_GetServerNodeInfo()->mProfileId) {
                DWC_Printf(DWC_DEBUG, "Ignore delayed LINK_CLS_REP command.\n");
                break;
            }

            clientProfileId = DWCi_SwapEndian(data[0]);
            aid = DWCi_SwapEndian(data[1]);
            if (clientProfileId != DWCi_GetControl()->mNewNode.mProfileId || aid != DWCi_GetControl()->mNewNode.mAid) {
                DWC_Printf(DWC_INFO, "LINK_CLS_REP: recovery aid(%d->%d) and profileid(%d->%d).\n",
                            DWCi_GetControl()->mNewNode.mAid, aid, DWCi_GetControl()->mNewNode.mProfileId, clientProfileId);
                DWCi_GetControl()->mNewNode.mAid = aid;
                DWCi_GetControl()->mNewNode.mProfileId = clientProfileId;
            } else {
                DWC_Printf(DWC_INFO, "LINK_CLS_REP: client info is valid.\n");
            }
            break;
        }

        case COMMAND_CANCEL:
            if (profileId != DWCi_GetControl()->mNewNode.mProfileId) {
                DWC_Printf(DWC_DEBUG, "Ignore delayed CANCEL command.\n");
                break;
            }
            DWC_Printf(DWC_MATCH_NN, "Received cancel command from %u data[0] = %d.\n", profileId, DWCi_SwapEndian(data[0]));
            if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_ANYBODY || DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_FRIENDS) {
                if (!DWCi_CancelPreConnectedClientProcess(profileId)) {
                    return FALSE;
                }
            } else if (DWCi_GetControl()->mUnk014 == 3) {
                DWCi_GetControl()->mClientProfileId = profileId;
                DWCi_CloseAllConnections();
                DWCi_RestartFromCancel(0);
            }
            break;

        case COMMAND_CANCEL_SYN:
        case COMMAND_CANCEL_SYN + 1:
        case COMMAND_CANCEL_SYN + 2:
            if (!DWCi_ProcessCancelMatchSynCommand(profileId, command, DWCi_SwapEndian(data[0]))) {
                return FALSE;
            }
            break;

        case COMMAND_CLOSE_CLIENT: {
            DWCNodeInfo* server = DWCi_NodeInfoList_GetServerNodeInfo();
            u8 isClosing;

            if (server == NULL) {
                DWC_Printf(DWC_DEBUG, "server node is NULL!!\n");
                return TRUE;
            }
            if (profileId != server->mProfileId) {
                return TRUE;
            }

            DWC_Printf(DWC_DEBUG, "Close shutdown client.\n");
            isClosing = DWCi_GetControl()->mIsClosing;
            DWCi_GetControl()->mIsClosing = TRUE;
            for (i = 0; i < dataNum; i++) {
                DWCNodeInfo* node = DWCi_NodeInfoList_GetNodeInfoForProfileID(DWCi_SwapEndian(data[i]));

                if (node == NULL && DWCi_GetControl()->mNextNode.mProfileId == (int)DWCi_SwapEndian(data[i])) {
                    DWCi_CloseConnectionHard(DWCi_GetControl()->mNextNode.mAid);
                    DWCi_GetControl()->mNextNode.mProfileId = 0;
                } else if (node != NULL) {
                    DWCi_CloseConnectionHard(node->mAid);
                }
            }
            DWCi_GetControl()->mIsClosing = isClosing;
            break;
        }

        case COMMAND_KEEP_ALIVE:
            if (DWCi_GetControl()->mNewNode.mProfileId != 0 && profileId == DWCi_GetControl()->mNewNode.mProfileId) {
                if (DWCi_HandleError(DWCi_SendMatchCommand(COMMAND_KEEP_ALIVE_ACK, profileId, ip, port, NULL, 0))) {
                    return FALSE;
                }
            }
            break;

        case COMMAND_KEEP_ALIVE_ACK:
            break;

        case COMMAND_SVDOWN_QUERY:
            if (DWCi_GetControl()->mIsConnected) {
                BOOL isDown;
                u8 ownAid;

                if (DWCi_IsBackupMine()) {
                    DWC_Printf(DWC_RECV, "WARN!! SVDOWNQUERY to Next server!!\n");
                    return FALSE;
                }
                ownAid = DWCi_GetAid(DWCi_GetControl()->mProfileId);
                if (ownAid == INVALID_AID) {
                    return FALSE;
                }
                if (DWCi_GetAid(profileId) == INVALID_AID) {
                    DWC_Printf(DWC_RECV, "already next server downed[%u].\n", profileId);
                    return FALSE;
                }

                if (profileId != DWCi_NodeInfoList_GetNodeInfoForIndex(0)->mProfileId) {
                    isDown = FALSE;
                } else {
                    isDown = (DWCi_GetControl()->mUnk8B8 & (1 << ownAid)) != 0;
                }
                if (DWCi_HandleError(DWCi_SendMatchCommand(isDown ? COMMAND_SVDOWN_ACK : COMMAND_SVDOWN_NAK, profileId, ip, port,
                                                 NULL, 0))) {
                    return FALSE;
                }
                DWC_Printf(DWC_RECV, "Send ServerDown is %s:%u.\n", isDown ? "down" : "alive", profileId);
                DWCi_GetControl()->mPollingTime = DWCi_GetTick();
                if (isDown && DWCi_GetControl()->mState == DWC_MATCH_STATE_CL_SVDOWN_2) {
                    DWCi_SetMatchStatus(DWC_MATCH_STATE_CL_WAITING);
                    DWCi_ResetAliveTimes();
                }
            }
            break;

        case COMMAND_SVDOWN_ACK:
            if (DWCi_GetControl()->mIsConnected) {
                if (DWCi_IsBackupMine()) {
                    u8 aid = DWCi_GetAid(profileId);
                    int error;

                    if (aid == INVALID_AID) {
                        DWC_Printf(DWC_RECV, "WARN!! idx of PID %u is 0xff.\n", profileId);
                        return FALSE;
                    }
                    DWCi_GetControl()->mUnk8B8 |= 1 << aid;
                    DWC_Printf(DWC_RECV, "Recv ServerDown State: ACK:%u.\n", profileId);
                    error = DWCi_SendMatchCommand(COMMAND_SVDOWN_ACK, profileId, ip, port, NULL, 0);
                    DWC_Printf(DWC_RECV, "Send ACK to [%u]: IP:%d Port:%d\n", profileId, ip, port);
                    if (DWCi_HandleError(error)) {
                        DWC_Printf(DWC_RECV, "Send Failed!\n");
                        return FALSE;
                    }
                } else {
                    DWC_Printf(DWC_RECV, "Recv ACK From Backup.\n");
                }
            }
            break;

        case COMMAND_SVDOWN_NAK:
            if (DWCi_GetControl()->mIsConnected) {
                if (++DWCi_GetControl()->mUnk8CD > DWCi_NodeInfoList_GetCount() * 5) {
                    DWC_CloseAllConnectionsHard();
                } else {
                    DWC_Printf(DWC_RECV, "Recv ServerDown State: NAK:%u.\n", profileId);
                    DWCi_GetControl()->mPollingTime = DWCi_GetTick();
                }
            }
            break;

        case COMMAND_SVDOWN_KEEP:
            if (DWCi_GetControl()->mIsConnected) {
                DWC_Printf(DWC_RECV, "recv SVDOWN_KEEP.\n");
            }
            break;

        case COMMAND_SEARCH_GROUPID:
            DWCi_SBUpdateAsync(0);
            DWCi_GetControl()->mUnk756 = 0;
            DWCi_GetControl()->mPollingTime = DWCi_GetTick();
            DWCi_SetMatchStatus(DWC_MATCH_STATE_CL_SEARCH_GROUPID_HOST);
            DWC_Printf(DWC_RECV, "Retry SB Search.\n");
            break;

        case COMMAND_SUSPEND_MATCH: {
            int fromProfileId = DWCi_SwapEndian(data[0]);
            u8 isFromServer = DWCi_SwapEndian(data[1]);
            u8 suspend = DWCi_SwapEndian(data[2]);

            if (DWCi_NodeInfoList_GetNodeInfoForProfileID(fromProfileId) == NULL) {
                DWC_Printf(DWC_DEBUG, "Ignore suspend cmd(from [%u] who isn't in list).\n", fromProfileId);
                break;
            }

            if (DWCi_GetRole() == DWC_MATCH_ROLE_SERVER) {
                u8 aid = DWCi_SwapEndian(data[3]);

                if (isFromServer == TRUE) {
                    DWC_Printf(DWC_DEBUG, "Ignore suspend cmd(from SV[%u],I'm SV).\n", fromProfileId);
                    break;
                }
                DWC_Printf(DWC_RECV, "Server: AID(%u) suspend(%u).\n", aid, suspend);
                DWCi_ProcessRequestMatch(aid, suspend, 1);
            } else if (DWCi_GetRole() == DWC_MATCH_ROLE_CLIENT) {
                if (!isFromServer) {
                    DWC_Printf(DWC_DEBUG, "Ignore suspend cmd(from CL[%u],I'm CL).\n", fromProfileId);
                    break;
                }
                if (dataNum == 2) {
                    if (DWCi_GetControl()->mIsSuspendSent != TRUE) {
                        DWCi_GetControl()->mIsSuspendSent = TRUE;
                        DWCi_GetControl()->mSuspendRetryTime = 8000;
                        DWCi_GetControl()->mSuspendSendTime = DWCi_GetTick();
                        DWC_Printf(DWC_DEBUG, "*** DWC_MATCH_COMMAND_SUSPEND_MATCH: get server responce.\n");
                    } else {
                        DWC_Printf(DWC_DEBUG, "*** DWC_MATCH_COMMAND_SUSPEND_MATCH: It has not completed it yet.\n");
                    }
                } else {
                    u32 bitmap;

                    DWCi_GetControl()->mIsSuspendSent = TRUE;
                    bitmap = DWCi_SwapEndian(data[3]);
                    DWC_Printf(DWC_RECV, "Client: suspend(%u). Bitmap(%u)\n", suspend, bitmap);
                    DWCi_GetControl()->mSuspendBitmap = bitmap;
                }
            }
            break;
        }

        case COMMAND_POLLING:
            DWCi_ProcessMatchPollingPacket(data);
            break;

        default:
            DWC_Printf(DWC_ERROR, "Received unexpected matching command 0x%02x.\n", command);
            break;
    }
    return TRUE;
}

// TRUE if the console is a member of the match that is not connected yet.
static BOOL DWCi_IsUnconnectedNode(int profileId) {
    DWCNodeInfo* node = DWCi_NodeInfoList_GetNodeInfoForProfileID(profileId);

    if (node == NULL) {
        return FALSE;
    }
    if (node == DWCi_GetOwnNode()) {
        return FALSE;
    }
    return DWCi_GetGT2Connection(node->mAid) == NULL;
}

u8 DWCi_CheckResvCommand(int profileId, u32 qr2Ip, u32 qr2Port, u32 matchType, BOOL isGroupId, u32 connectionType,
                u8* userData, BOOL isMesh) {
    u8 result;

    DWCi_GetControl()->mDenyReason = 1;
    switch (DWCi_GetControl()->mRole) {
        case DWC_MATCH_ROLE_CLIENT:
            if (DWCi_IsUnconnectedNode(profileId)) {
                if (!DWCi_GetControl()->mIsMeshMaking) {
                    if (DWCi_GetControl()->mState == DWC_MATCH_STATE_CL_WAITING) {
                        if (DWCi_GetControl()->mNextNode.mProfileId == 0) {
                            DWCi_GetControl()->mIsMeshMaking = TRUE;
                            DWCi_GetControl()->mMeshState = DWC_MATCH_STATE_INIT;
                            memset(&DWCi_GetControl()->mMeshNode, 0, sizeof(DWCi_GetControl()->mMeshNode));
                            result = 2;
                            DWCi_GetControl()->mLastCommand.mTime = DWCi_GetTick();
                            DWC_Printf(DWC_MATCH_NN, "*** 1-A\n");
                        } else {
                            result = 4;
                            DWC_Printf(DWC_MATCH_NN, "*** 1-B\n");
                        }
                    } else {
                        result = 4;
                        DWC_Printf(DWC_MATCH_NN, "*** 2\n");
                    }
                } else if (DWCi_GetControl()->mState == DWC_MATCH_STATE_CL_WAIT_RESV) {
                    DWCNodeInfo* ownNode = DWCi_GetOwnNode();

                    if (profileId == DWCi_GetControl()->mNewNode.mProfileId) {
                        if (ownNode->mProfileId < profileId) {
                            result = 2;
                            DWCi_GetControl()->mLastCommand.mTime = DWCi_GetTick();
                            DWC_Printf(DWC_MATCH_NN, "*** 3\n");
                        } else {
                            result = 0xFF;
                            DWC_Printf(DWC_MATCH_NN, "*** 4\n");
                        }
                    } else {
                        result = 4;
                        DWC_Printf(DWC_MATCH_NN, "*** 5\n");
                    }
                } else {
                    result = 4;
                    DWC_Printf(DWC_MATCH_NN, "*** 6\n");
                }
            } else {
                result = 3;
                DWCi_GetControl()->mDenyReason = DENY_CLIENT;
            }
            break;
        case DWC_MATCH_ROLE_NONE:
        case DWC_MATCH_ROLE_SERVER:
            result = DWCi_CheckResvCommand_Sub(profileId, qr2Ip, qr2Port, matchType, isGroupId, connectionType, userData, isMesh);
            break;
    }
    return result;
}

static BOOL DWCi_IsInFriendList(int profileId) {
    int i;

    if (DWCi_GetControl()->mFriendList == NULL) {
        return FALSE;
    }
    for (i = 0; i < DWCi_GetControl()->mFriendNum; i++) {
        int friendProfileId = DWCi_GetProfileIDFromList(DWCi_GetControl()->mFriendIndices[i]);

        if (friendProfileId > 0 && friendProfileId == profileId) {
            return TRUE;
        }
    }
    return FALSE;
}

u8 DWCi_CheckResvCommand_Sub(int profileId, u32 qr2Ip, u32 qr2Port, u32 matchType, BOOL isGroupId, u32 connectionType,
                u8* userData, BOOL isMesh) {
    u8 result;
    int connectedNum;
    int maxNum;

    if (DWCi_IsServerLocked()) {
        DWC_Printf(DWC_DEBUG, "*** this server is locked!!!\n");
        DWCi_GetControl()->mDenyReason = DENY_LOCKED;
        return 3;
    }
    if (isMesh) {
        DWC_Printf(DWC_DEBUG, "*** illegal mesh reserve command(%u).\n", profileId);
        DWCi_GetControl()->mDenyReason = DENY_MESH;
        return 3;
    }

    if (!isGroupId) {
        if ((matchType == DWC_MATCH_TYPE_ANYBODY && DWCi_GetControl()->mMatchType != DWC_MATCH_TYPE_ANYBODY) ||
            (matchType == DWC_MATCH_TYPE_FRIENDS && DWCi_GetControl()->mMatchType != DWC_MATCH_TYPE_FRIENDS) ||
            (matchType == DWC_MATCH_TYPE_CLIENT && DWCi_GetControl()->mMatchType != DWC_MATCH_TYPE_SERVER)) {
            DWC_Printf(DWC_MATCH_NN, "*** my match type(%d) resv match type(%d).\n", DWCi_GetControl()->mMatchType, matchType);
            DWCi_GetControl()->mDenyReason = DENY_CONDITION;
            return 3;
        }

        if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_FRIENDS) {
            if (!gpIsBuddy(DWCi_GetControl()->mGpConnection, profileId) || DWCi_GetFriendListIndex(profileId) == -1) {
                return 0xFF;
            }
            if (!DWCi_IsInFriendList(profileId)) {
                DWCi_GetControl()->mDenyReason = DENY_NOT_IN_LIST;
                DWC_Printf(DWC_MATCH_NN, "This friend doesn't exist in friendIdxList.\n");
                return 3;
            }
        } else if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_SERVER) {
            if (!gpIsBuddy(DWCi_GetControl()->mGpConnection, profileId) || DWCi_GetFriendListIndex(profileId) == -1) {
                return 0xFF;
            }
        }
    }

    connectedNum = DWC_GetNumConnectionHost();
    maxNum = DWCi_GetControl()->mMaxNodeNum + 1;
    if (maxNum == connectedNum) {
        DWCi_GetControl()->mDenyReason = DENY_FULL;
        result = 3;
    } else if (DWCi_GetControl()->mState == DWC_MATCH_STATE_SEARCH_OWN) {
        result = 4;
    } else if (DWC_GetSuspendMatch() || DWCi_GetControl()->mIsSuspending) {
        DWCi_GetControl()->mDenyReason = DENY_CLOSED;
        result = 3;
    } else if (connectionType != DWCi_GetControl()->mConnectionType) {
        result = 3;
        DWC_Printf(DWC_MATCH_NN, "*** my topology(%d) resv topology(%d).\n", DWCi_GetControl()->mConnectionType,
                    connectionType);
        DWCi_GetControl()->mDenyReason = DENY_CONDITION;
    } else if (DWCi_NodeInfoList_GetNodeInfoForProfileID(profileId) != NULL) {
        DWC_Printf(DWC_MATCH_NN, "*** pid(%u) has already been in list.\n", profileId);
        result = 0xFF;
    } else if ((DWCi_GetControl()->mState != DWC_MATCH_STATE_SV_WAITING &&
                DWCi_GetControl()->mState != DWC_MATCH_STATE_CL_SEARCH_HOST &&
                DWCi_GetControl()->mState != DWC_MATCH_STATE_CL_WAIT_RESV) ||
               (DWCi_GetControl()->mQr2Ip == 0 && DWCi_GetControl()->mQr2Port == 0) || (qr2Ip == 0 && qr2Port == 0)) {
        if (DWCi_GetControl()->mState == DWC_MATCH_STATE_SV_OWN_NN &&
            profileId == DWCi_GetControl()->mReservedProfileId) {
            result = 0xFF;
        } else {
            DWC_Printf(DWC_MATCH_NN, "please wait: qr2IP:%u qr2Port:%u qr2IPM:%u qr2PortM: %u\n", qr2Ip, qr2Port,
                        DWCi_GetControl()->mQr2Ip, DWCi_GetControl()->mQr2Port);
            result = 4;
        }
    } else if (DWCi_GetControl()->mUnk014 != 2 && DWCi_GetControl()->mResvProfileId != 0) {
        // two consoles that want to connect to each other
        if (profileId == DWCi_GetControl()->mResvProfileId) {
            if (DWCi_GetControl()->mProfileId < profileId) {
                result = 2;
            } else {
                result = 0xFF;
            }
        } else {
            DWCi_GetControl()->mDenyReason = DENY_OTHER_HOST;
            result = 3;
        }
    } else {
        result = 2;
    }

    if (result == 2) {
        if (DWCi_GetControl()->mAttemptCallback != NULL &&
            !DWCi_GetControl()->mAttemptCallback(userData, DWCi_GetControl()->mAttemptParam)) {
            DWCi_GetControl()->mDenyReason = DENY_REJECTED;
            return 3;
        }
        if (DWCi_GetRole() == DWC_MATCH_ROLE_NONE) {
            DWCi_SetupGameServer_InterChange(TRUE);
        }
    }
    return result;
}

static u8 DWCi_GetNewAid(void) {
    u8 aid;
    int i;

    if (DWCi_GetControl()->mNodeList.mNodeNum == DWC_NODE_MAX) {
        return INVALID_AID;
    }

    for (aid = 0; aid < DWC_NODE_MAX; aid++) {
        for (i = 0; i < DWCi_GetControl()->mNodeList.mNodeNum; i++) {
            if (aid == DWCi_GetControl()->mNodeList.mNodes[i].mAid) {
                break;
            }
        }
        if (i == DWCi_GetControl()->mNodeList.mNodeNum) {
            return aid;
        }
    }
    return INVALID_AID;
}

int DWCi_ProcessResvOK(int profileId, u32 ip, u16 port) {
    if (DWCi_GetControl()->mIsReserved && profileId == DWCi_GetControl()->mReservedProfileId) {
        return 0;
    }

    DWCi_GetControl()->mIsReserved = TRUE;
    DWCi_GetControl()->mReservedProfileId = profileId;
    DWCi_GetControl()->mIsResvDelayed = FALSE;
    DWCi_GetControl()->mResvTimeout = 0;
    qr2_send_statechanged(DWCi_GetControl()->mQr2);
    DWCi_GetControl()->mResvProfileId = 0;
    DWCi_GetControl()->mNewNode.mAid = DWCi_GetNewAid();

    if (!DWCi_GetControl()->mIsMeshMaking) {
        u32 data[16];
        DWCNodeInfo* ownNode;
        int i;

        data[0] = DWCi_SwapEndian(DWCi_GetControl()->mNewNode.mProfileId);
        data[1] = DWCi_SwapEndian(DWCi_GetControl()->mNewNode.mAid);
        ownNode = DWCi_GetOwnNode();
        for (i = 0; i < DWCi_GetControl()->mNodeList.mNodeNum; i++) {
            DWCNodeInfo* node = DWCi_NodeInfoList_GetNodeInfoForIndex(i);

            if (ownNode->mProfileId != node->mProfileId) {
                int error = DWCi_SendMatchCommand(COMMAND_NEW_PID_AID, node->mProfileId, node->mPublicIp, node->mPublicPort, data, 2);

                if (error != 0) {
                    return error;
                }
            }
        }
    }
    return 0;
}

int DWCi_SendResvCommand(int profileId, BOOL isDelayed) {
    u32 data[16];
    u32 ip = 0;
    u16 port = 0;
    DWCNodeInfo* ownNode;
    int dataNum = 0;

    if (isDelayed || (DWCi_GetControl()->mQr2Ip == 0 && DWCi_GetControl()->mQr2Port == 0)) {
        DWCi_GetControl()->mIsResvDelayed = TRUE;
        DWCi_GetControl()->mResvDelayTime = DWCi_GetTick();
        DWCi_GetControl()->mResvProfileId = 0;
        if (!isDelayed) {
            DWC_Printf(DWC_DEBUG, "Delay ResvCommand - qr2IP & qr2Port = 0.\n");
        }
        return 0;
    }

    if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_ANYBODY) {
        ip = DWCi_GetControl()->mNewNode.mPublicIp;
        port = DWCi_GetControl()->mNewNode.mPublicPort;
        DWCi_GetControl()->mResvProfileId = profileId;
    } else {
        DWCi_GetControl()->mResvProfileId = profileId;
        if (!gpIsBuddy(DWCi_GetControl()->mGpConnection, profileId)) {
            ip = DWCi_GetControl()->mNewNode.mPublicIp;
            port = DWCi_GetControl()->mNewNode.mPublicPort;
        }
    }

    if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_CLIENT ||
        (DWCi_GetControl()->mUnk8C8 && gpIsBuddy(DWCi_GetControl()->mGpConnection, profileId))) {
        DWCi_GetControl()->mResvRetryMax = 0;
        DWCi_GetControl()->mResvTimeout = 30000;
    } else {
        DWCi_GetControl()->mResvRetryMax = 5;
        DWCi_GetControl()->mResvTimeout = 12000;
    }
    DWCi_GetControl()->mResvTime = DWCi_GetTick();
    DWCi_GetControl()->mIsResvDelayed = FALSE;

    ownNode = DWCi_GetOwnNode();
    data[dataNum++] = DWCi_SwapEndian(DWCi_GetControl()->mMatchType);
    data[dataNum++] = ownNode->mPublicIp;
    data[dataNum++] = DWCi_SwapEndian(ownNode->mPublicPort);
    data[dataNum++] = ownNode->mPrivateIp;
    data[dataNum++] = DWCi_SwapEndian(ownNode->mPrivatePort);
    data[dataNum++] = DWCi_SwapEndian(ownNode->mHasPrivateAddress);
    data[dataNum++] = DWCi_SwapEndian(DWCi_GetControl()->mUnk8C8);
    data[dataNum++] = DWCi_SwapEndian(DWCi_GetControl()->mConnectionType);
    data[dataNum++] = *(const u32*)DWCi_GetControl()->mUserData;
    DWCi_GetControl()->mResvCheckValue = DWCi_GetMathRand32(0xFFFFFFFE) + 1;
    data[dataNum++] = DWCi_SwapEndian(DWCi_GetControl()->mResvCheckValue);
    data[dataNum++] = DWCi_SwapEndian(DWCi_GetControl()->mIsMeshMaking ? 1 : 0);
    return DWCi_SendMatchCommand(COMMAND_RESERVE, profileId, ip, port, data, dataNum);
}

int DWCi_SendResvCommandToFriend(BOOL isDelayed, BOOL keepIndex, int lastProfileId) {
    int profileId;
    int i;
    BOOL isFound = FALSE;

    if (!keepIndex) {
        DWCi_GetControl()->mFriendIndex++;
        DWCi_GetControl()->mFriendIndex = DWCi_GetControl()->mFriendIndex % DWCi_GetControl()->mFriendNum;
    }

    DWCi_GetControl()->mUnk014 = 3;
    i = 0;
    while (i < DWCi_GetControl()->mFriendNum) {
        profileId = DWC_GetGsProfileId(DWCi_GetUserData(),
                                &DWCi_GetControl()->mFriendList[DWCi_GetControl()->mFriendIndices[DWCi_GetControl()->mFriendIndex]]);
        if (profileId != 0 && profileId != -1 &&
            DWCi_Acc_IsValidFriendData(&DWCi_GetControl()->mFriendList[DWCi_GetControl()->mFriendIndices[DWCi_GetControl()->mFriendIndex]]) &&
            DWCi_NodeInfoList_GetNodeInfoForProfileID(profileId) == NULL) {
            GPBuddyStatus status;
            int index;
            GPResult result;

            result = gpGetBuddyIndex(DWCi_GetControl()->mGpConnection, profileId, &index);
            result |= gpGetBuddyStatus(DWCi_GetControl()->mGpConnection, index, &status);
            if (DWCi_IsLockedBuddyStatus(&status)) {
                DWC_Printf(DWC_DEBUG, "this buddy is locked. search next buddy...\n");
            } else if (result == GP_NO_ERROR && status.status == STATUS_FRIENDS) {
                isFound = TRUE;
                break;
            }
        }
        i++;
        DWCi_GetControl()->mFriendIndex = (DWCi_GetControl()->mFriendIndex + i) % DWCi_GetControl()->mFriendNum;
    }

    if (isFound) {
        if (profileId == lastProfileId) {
            isDelayed = TRUE;
        }
        memset(&DWCi_GetControl()->mNewNode, 0, sizeof(DWCi_GetControl()->mNewNode));
        DWCi_GetControl()->mNewNode.mAid = INVALID_AID;
        DWCi_GetControl()->mNewNode.mProfileId = profileId;
        return DWCi_SendResvCommand(profileId, isDelayed);
    }

    DWCi_GetControl()->mResvTimeout = 3000;
    DWCi_GetControl()->mResvTime = DWCi_GetTick();
    DWCi_GetControl()->mIsResvDelayed = FALSE;
    return 0;
}

BOOL DWCi_RetryReserving(int lastProfileId) {
    DWCi_GetControl()->mResvProfileId = 0;
    DWCi_GetControl()->mUnk750 = 0;
    DWCi_GetControl()->mResvTime = DWCi_GetTick();
    memset(&DWCi_GetControl()->mNewNode, 0, sizeof(DWCi_GetControl()->mNewNode));

    if (DWCi_GetControl()->mUnk8C8) {
        DWCi_SetMatchStatus(DWC_MATCH_STATE_CL_SEARCH_GROUPID_HOST);
        if (DWCi_HandleSBError(DWCi_SBUpdateAsync(0))) {
            return FALSE;
        }
    } else if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_ANYBODY) {
        DWCi_SetMatchStatus(DWC_MATCH_STATE_CL_SEARCH_HOST);
        if (lastProfileId != 0) {
            DWCi_GetControl()->mUnk708 = TRUE;
            DWCi_GetControl()->mUnk710 = DWCi_GetTick();
        } else if (DWCi_HandleSBError(DWCi_SBUpdateAsync(0))) {
            return FALSE;
        }
    } else if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_FRIENDS) {
        if (DWCi_HandleError(DWCi_SendResvCommandToFriend(TRUE, FALSE, lastProfileId))) {
            return FALSE;
        }
    } else if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_CLIENT) {
        DWCi_StopMatching(6, -80410);
        return FALSE;
    }
    return TRUE;
}

static void DWCi_CancelNN(void) {
    if (DWCi_GetControl()->mNNInfo.mCookie != 0) {
        NNCancel(DWCi_GetControl()->mNNInfo.mCookie);
        DWCi_GetControl()->mNNInfo.mCookie = 0;
    }
}

// type: number of the message in the handshake
static BOOL DWCi_SendCancelSyn(int profileId, int type) {
    u32 clientProfileId;
    DWCNodeInfo* node;

    DWC_Printf(DWC_MATCH_GT2, "Sent CANCEL SYN %d command to %u.\n", type, profileId);
    if (type == 0) {
        clientProfileId = DWCi_SwapEndian(DWCi_GetControl()->mClientProfileId);
    }

    node = DWCi_NodeInfoList_GetNodeInfoForProfileID(profileId);
    if (node == NULL) {
        DWC_Printf(DWC_MATCH_GT2, "DWCi_NodeInfoList_GetNodeInfoForProfileID is NULL\n");
        return FALSE;
    }
    if (DWCi_HandleError(DWCi_SendMatchCommand(COMMAND_CANCEL_SYN + type, profileId, node->mPublicIp, node->mPublicPort,
                                     &clientProfileId, type == 0 ? 1 : 0))) {
        return FALSE;
    }

    DWCi_GetControl()->mCancelSynTime = DWCi_GetTick();
    return TRUE;
}

BOOL DWCi_CancelPreConnectedServerProcessWithResetLevel(int profileId, int level) {
    if (DWCi_GetControl()->mNewNode.mProfileId != 0) {
        memset(&DWCi_GetControl()->mNewNode, 0, sizeof(DWCi_GetControl()->mNewNode));
    }
    DWCi_GetControl()->mLastCommand.mCommand = 0xFF;
    DWCi_CancelNN();
    DWCi_GetControl()->mResvProfileId = 0;

    if (DWCi_GetRole() == DWC_MATCH_ROLE_SERVER) {
        GT2Connection* connection;
        int i;

        DWC_Printf(DWC_DEBUG, "DWCi_CancelPreConnectedServerProcess : server\n");
        DWCi_GetControl()->mIsReserved = FALSE;
        DWCi_GetControl()->mReservedProfileId = 0;
        DWCi_SetMatchStatus(DWC_MATCH_STATE_SV_CANCEL_SYN);
        DWCi_GetControl()->mUnk784 = 0;
        DWCi_GetControl()->mUnk75A = 0;
        DWCi_GetControl()->mClientProfileId = profileId;
        connection = DWCi_GetGT2ConnectionByProfileID(profileId, FALSE);
        if (connection != NULL) {
            DWCi_GetControl()->mIsClosing = TRUE;
            gt2CloseConnectionHard(*connection);
            DWCi_GetControl()->mIsClosing = FALSE;
            DWCi_NodeInfoList_RemoveProfileID(profileId);
        } else {
            DWCi_NodeInfoList_RemoveProfileID(profileId);
        }

        for (i = 1; i < DWCi_GetControl()->mNodeList.mNodeNum; i++) {
            if (!DWCi_SendCancelSyn(DWCi_NodeInfoList_GetNodeInfoForIndex(i)->mProfileId, 0)) {
                return FALSE;
            }
        }
        if (DWCi_GetControl()->mNodeList.mNodeNum == 1) {
            DWCi_RestartFromCancel(level);
        }
    } else {
        DWC_Printf(DWC_DEBUG, "DWCi_CancelPreConnectedServerProcess : client\n");
        DWCi_StopMeshMaking();
    }
    return TRUE;
}

BOOL DWCi_CancelPreConnectedClientProcess(int profileId) {
    BOOL result = TRUE;

    if (DWCi_GetControl()->mUnk8C8 || DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_CLIENT) {
        if (DWCi_GetControl()->mNodeList.mNodeNum > 1) {
            DWCi_CloseAllConnections();
        }
        if (DWCi_GetControl()->mUnk8C8) {
            DWCi_StopMatching(25, -80432);
        } else {
            DWCi_StopMatching(25, -80430);
        }
        return FALSE;
    }

    if (DWCi_StopMeshMaking() == TRUE) {
        return TRUE;
    }
    if (DWCi_GetControl()->mNextNode.mProfileId != 0) {
        DWC_Printf(DWC_MATCH_NN, "Clear temp new client info.\n");
        DWCi_GetControl()->mNextNode.mProfileId = 0;
    }
    DWCi_CancelNN();

    if ((DWCi_GetControl()->mConnectionType == 2 && DWCi_GetControl()->mUnk757) ||
        (DWCi_GetControl()->mNewNode.mProfileId != 0 && DWCi_GetGT2ConnectionByProfileID(DWCi_GetControl()->mNewNode.mProfileId, TRUE) != NULL) ||
        DWCi_GetControl()->mNodeList.mNodeNum > 1) {
        DWC_Printf(DWC_MATCH_NN, "Close all connection and restart matching.\n");
        if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_SERVER || DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_CLIENT) {
            DWC_Printf(DWC_WARN, "DWCi_RestartFromTimeout() shouldn't be called.\n");
        } else {
            DWCi_CloseAllConnections();
            DWC_Printf(DWC_MATCH_NN, "Closed all connections and restart matching.\n");
            DWCi_RestartFromCancel(1);
        }
    } else {
        DWC_Printf(DWC_MATCH_NN, "Cancel and restart client process.\n");
        DWCi_SetMatchStatus(DWC_MATCH_STATE_CL_WAIT_RESV);
        DWC_Printf(DWC_MATCH_NN, "Cancel and retry to reserve.\n");
        result = DWCi_RetryReserving(0);
    }
    return result;
}

void DWCi_PostProcessConnection(int step) {
    switch (step) {
        case 0:
            if (DWCi_GetControl()->mConnectionType == 2) {
                DWCi_PostProcessSVConnectionFullmesh();
            } else {
                DWCi_PostProcessSVConnectionHybrid();
            }
            break;
        case 1:
            DWCi_SetMatchStatus(DWC_MATCH_STATE_CL_WAITING);
            if (DWCi_GetControl()->mUnk014 == 3) {
                DWCi_GetControl()->mClientProfileId = DWCi_GetControl()->mNewNode.mProfileId;
            }
            break;
        case 2:
            DWCi_SetMatchStatus(DWC_MATCH_STATE_CL_WAITING);
            if (DWCi_StopMeshMaking() == TRUE) {
                DWC_Printf(DWC_MATCH_NN, "Mesh create completed.\n");
                DWCi_GetControl()->mMeshState = DWC_MATCH_STATE_INIT;
                memset(&DWCi_GetControl()->mMeshNode, 0, sizeof(DWCi_GetControl()->mMeshNode));
                break;
            }
            DWCi_SetRole(DWC_MATCH_ROLE_CLIENT);
            DWCi_GetControl()->mUnk014 = 3;
            if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_ANYBODY || DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_FRIENDS) {
                DWCi_GetControl()->mIsReserved = TRUE;
                DWCi_GetControl()->mReservedProfileId = DWCi_GetControl()->mProfileId;
            }
            DWCi_GetControl()->mUnk756 = 0;
            DWCi_GetControl()->mPollingTime = DWCi_GetTick();
            if (DWCi_GetControl()->mConnectionType == 2) {
                if (DWCi_GetControl()->mNextNode.mProfileId != 0) {
                    u32 profileId = DWCi_SwapEndian(DWCi_GetControl()->mNewNode.mProfileId);
                    int error;

                    DWCi_InsertNode(&DWCi_GetControl()->mNewNode);
                    DWCi_GetControl()->mNewNode = DWCi_GetControl()->mNextNode;
                    error = DWCi_SendMatchCommand(COMMAND_LINK_CLS_SUC, DWCi_GetControl()->mNewNode.mProfileId, DWCi_GetControl()->mNewNode.mPublicIp,
                                        DWCi_GetControl()->mNewNode.mPublicPort, &profileId, 1);
                    memset(&DWCi_GetControl()->mNextNode, 0, sizeof(DWCi_GetControl()->mNextNode));
                    if (DWCi_HandleError(error)) {
                        return;
                    }
                }
                DWCi_GetControl()->mUnk757 = TRUE;
            }
            break;
        case 3:
            DWC_Printf(DWC_MATCH_NN, "Accepted connectionCompleted matching!\n");
            DWCi_GetControl()->mIsConnected = TRUE;
            DWCi_GetControl()->mUnk721 = 0;
            if (DWCi_GetControl()->mConnectionType == 2) {
                fn_806C2880();
                DWCi_GetControl()->mUnk757 = FALSE;
            } else {
                fn_806C2880();
            }
            DWCi_GetControl()->mUnk8C8 = FALSE;
            qr2_send_statechanged(DWCi_GetControl()->mQr2);
            DWCi_GetControl()->mConnectCallback(0, FALSE, DWCi_GetControl()->mClientProfileId == 0 ? TRUE : FALSE, FALSE,
                                       DWCi_GetFriendListIndex(DWCi_GetControl()->mClientProfileId), DWCi_GetControl()->mConnectParam);
            if (DWCi_GetControl()->mUnk014 == 2) {
                if (fn_806C5C10(DWCi_GPSetServerStatus(STATUS_KEEP))) {
                    return;
                }
                DWCi_SetMatchStatus(DWC_MATCH_STATE_SV_WAITING);
            } else {
                DWCi_GPSetServerStatus(STATUS_PLAYING);
                DWCi_SetMatchStatus(DWC_MATCH_STATE_CL_WAITING);
            }
            DWCi_GetControl()->mClientProfileId = 0;
            DWCi_GetControl()->mIsCanceling = FALSE;
            DWCi_ResetAliveTimes();
            break;
    }

    if (DWCi_GetControl()->mServerBrowser != NULL) {
        ServerBrowserClear(DWCi_GetControl()->mServerBrowser);
        DWCi_GetControl()->mSearchTimeout = 0;
    }
}

void fn_806C2880(void) {
    if (DWCi_GetControl()->mUnk014 == 2) {
        if (DWCi_GetControl()->mNewNode.mProfileId != 0) {
            DWCi_AppendNode(&DWCi_GetControl()->mNewNode);
            memset(&DWCi_GetControl()->mNewNode, 0, sizeof(DWCi_GetControl()->mNewNode));
        }
    } else if (DWCi_GetControl()->mNodeList.mNodeNum == 1) {
        DWCi_InsertNode(&DWCi_GetControl()->mNewNode);
        memset(&DWCi_GetControl()->mNewNode, 0, sizeof(DWCi_GetControl()->mNewNode));
    } else if (DWCi_GetControl()->mNextNode.mProfileId != 0) {
        DWCNodeInfo* nextNode = &DWCi_GetControl()->mNextNode;
        DWCNodeInfo* node = DWCi_NodeInfoList_GetNodeInfoForProfileID(nextNode->mProfileId);

        if (node != NULL) {
            DWC_Printf(DWC_DEBUG, "*** WARNING *** pid(%u) aid(%d) is in list..close\n", node->mProfileId, node->mAid);
            DWCi_CloseConnectionHard(node->mAid);
        }
        node = DWCi_NodeInfoList_GetNodeInfoForAID(nextNode->mAid);
        if (node != NULL) {
            DWC_Printf(DWC_DEBUG, "*** WARNING *** pid(%u) aid(%d) is in list..close\n", node->mProfileId, node->mAid);
            DWCi_CloseConnectionHard(node->mAid);
        }
        DWCi_AppendNode(nextNode);
        nextNode->mProfileId = 0;
    }
}

BOOL DWCi_PostProcessSVConnectionHybrid(void) {
    BOOL result = FALSE;
    int i;

    if (DWCi_GetControl()->mIsMeshMaking || DWCi_GetControl()->mMeshState == DWC_MATCH_STATE_SV_OWN_GT2) {
        DWCi_GetControl()->mIsReserved = FALSE;
        DWCi_GetControl()->mReservedProfileId = 0;
        DWCi_SetMatchStatus(DWC_MATCH_STATE_CL_WAITING);
        DWCi_StopMeshMaking();
        DWC_Printf(DWC_MATCH_NN, "Mesh create completed.\n");
        return FALSE;
    }

    DWC_Printf(DWC_MATCH_NN, "Tell new client completion of matching.\n");
    DWCi_GetControl()->mIsReserved = FALSE;
    DWCi_GetControl()->mReservedProfileId = 0;
    if (!DWCi_GetControl()->mIsConnected && DWCi_GetControl()->mNodeList.mNodeNum == 1) {
        DWCi_GetControl()->mServerPollingTime = DWCi_GetTick();
    }
    qr2_send_statechanged(DWCi_GetControl()->mQr2);
    if (DWCi_GetControl()->mUnk014 == 2) {
        DWCi_GetControl()->mClientProfileId = DWCi_GetControl()->mNewNode.mProfileId;
    }
    DWCi_SetMatchStatus(DWC_MATCH_STATE_SV_SYN);
    DWCi_GetControl()->mUnk780 = 0;
    for (i = 1; i < DWCi_GetControl()->mNodeList.mNodeNum; i++) {
        DWCi_SendMatchSynPacket(DWCi_NodeInfoList_GetNodeInfoForIndex(i)->mAid, SYN);
    }
    DWCi_SendMatchSynPacket(DWCi_GetControl()->mNewNode.mAid, SYN);
    if (DWCi_GetControl()->mUnk014 != 2) {
        result = TRUE;
    }
    return result;
}

BOOL DWCi_PostProcessSVConnectionFullmesh(void) {
    u32 data[16];
    DWCNodeInfo newNode = DWCi_GetControl()->mNewNode;
    DWCNodeInfo* node;
    u8 index;
    int dataNum = 0;
    int nodeNum = DWCi_GetControl()->mNodeList.mNodeNum;

    if (DWCi_GetControl()->mUnk748 < nodeNum - 1) {
        index = nodeNum - 1 - DWCi_GetControl()->mUnk748;
        DWC_Printf(DWC_MATCH_NN, "Send client-client link request(%d).\n", index);
        DWCi_SetMatchStatus(DWC_MATCH_STATE_SV_WAIT_CL_LINK);
        node = DWCi_NodeInfoList_GetNodeInfoForIndex(index);
        data[dataNum++] = DWCi_SwapEndian(node->mProfileId);
        data[dataNum++] = DWCi_SwapEndian(index);
        data[dataNum++] = DWCi_SwapEndian(node->mAid);
        data[dataNum++] = node->mPublicIp;
        data[dataNum++] = DWCi_SwapEndian(node->mPublicPort);
        data[dataNum++] = node->mPrivateIp;
        data[dataNum++] = DWCi_SwapEndian(node->mPrivatePort);
        data[dataNum++] = DWCi_SwapEndian(node->mHasPrivateAddress);
        data[dataNum++] = *(const u32*)node->mUserData;
    } else {
        DWCi_GetControl()->mUnk748 = 0;
        return DWCi_PostProcessSVConnectionHybrid();
    }

    if (DWCi_GetControl()->mState != DWC_MATCH_STATE_SV_SYN) {
        if (DWCi_HandleError(DWCi_SendMatchCommand(COMMAND_LINK_CLS_REQ, newNode.mProfileId, newNode.mPublicIp,
                                         newNode.mPublicPort, data, dataNum))) {
            return FALSE;
        }
        node = DWCi_NodeInfoList_GetNodeInfoForIndex(index);
        dataNum = 0;
        data[dataNum++] = DWCi_SwapEndian(newNode.mProfileId);
        data[dataNum++] = DWCi_SwapEndian(newNode.mAid);
        if (DWCi_HandleError(
                DWCi_SendMatchCommand(COMMAND_LINK_CLS_REP, node->mProfileId, node->mPublicIp, node->mPublicPort, data, dataNum))) {
            return FALSE;
        }
        DWCi_GetControl()->mLastCommand.mCount = 0;
    }
    return FALSE;
}

static int DWCi_SendCancelReserve(void) {
    int error;

    if (DWCi_GetControl()->mNewNode.mProfileId == 0) {
        return 0;
    }
    error = DWCi_SendMatchCommand(COMMAND_CANCEL_RESERVE, DWCi_GetControl()->mNewNode.mProfileId, DWCi_GetControl()->mNewNode.mPublicIp,
                        DWCi_GetControl()->mNewNode.mPublicPort, NULL, 0);
    DWCi_GetControl()->mResvProfileId = 0;
    return error;
}

// Tells the console that got the reservation of this server.
static int DWCi_SendCancel(void) {
    u32 data = 0;
    int error = 0;

    if (DWCi_GetControl()->mIsReserved && DWCi_GetControl()->mReservedProfileId != 0 &&
        DWCi_GetControl()->mReservedProfileId != DWCi_GetControl()->mProfileId) {
        error = DWCi_SendMatchCommand(COMMAND_CANCEL, DWCi_GetControl()->mReservedProfileId, DWCi_GetControl()->mNewNode.mPublicIp,
                            DWCi_GetControl()->mNewNode.mPublicPort, &data, 1);
        DWCi_GetControl()->mIsReserved = FALSE;
        DWCi_GetControl()->mReservedProfileId = 0;
        memset(&DWCi_GetControl()->mNewNode, 0, sizeof(DWCi_GetControl()->mNewNode));
    }
    return error;
}

static void DWCi_CompleteCancel(void) {
    if (fn_806C5C10(DWCi_GPSetServerStatus(STATUS_ONLINE))) {
        return;
    }

    DWCi_CloseMatch();
    DWCi_GetControl()->mConnectCallback(0, TRUE, DWCi_GetControl()->mClientProfileId == 0 ? TRUE : FALSE,
                               DWCi_GetControl()->mClientProfileId != 0 ? TRUE : DWCi_GetControl()->mUnk014 == 2,
                               DWCi_GetFriendListIndex(DWCi_GetControl()->mClientProfileId), DWCi_GetControl()->mConnectParam);
    DWCi_GetControl()->mIsCanceling = FALSE;
}

void DWCi_DoCancelMatch(void) {
    BOOL isConnected;

    DWC_Printf(DWC_DEBUG, "CANCEL! state %d, numHost=%d.\n", DWCi_GetControl()->mState, DWCi_GetControl()->mNodeList.mNodeNum);
    DWCi_GetControl()->mClientProfileId = 0;
    if (DWCi_GetControl()->mState == DWC_MATCH_STATE_SEARCH_OWN) {
        DWCi_CompleteCancel();
        return;
    }

    isConnected = DWCi_GT2GetConnectionListIdx() != 0;
    DWCi_GetControl()->mIsCanceling = TRUE;
    if (DWCi_GetControl()->mUnk014 == 3) {
        DWCi_CancelNN();
        DWCi_GetControl()->mIsCanceling = TRUE;
        if (isConnected) {
            gt2CloseAllConnectionsHard(*DWCi_GetControl()->mGt2Socket);
        } else if (DWCi_HandleError(DWCi_SendCancelReserve())) {
            return;
        }
        DWCi_CompleteCancel();
        return;
    }

    if (DWCi_GetControl()->mState == DWC_MATCH_STATE_CL_WAIT_RESV || DWCi_GetControl()->mState == DWC_MATCH_STATE_CL_SEARCH_EVAL_HOST ||
        DWCi_GetControl()->mState == DWC_MATCH_STATE_CL_NN || DWCi_GetControl()->mState == DWC_MATCH_STATE_CL_GT2 ||
        DWCi_GetControl()->mState == DWC_MATCH_STATE_SV_OWN_NN || DWCi_GetControl()->mState == DWC_MATCH_STATE_SV_OWN_GT2) {
        if (DWCi_GetControl()->mResvProfileId != 0) {
            if (DWCi_HandleError(DWCi_SendCancelReserve())) {
                return;
            }
        }
        if (DWCi_HandleError(DWCi_SendCancel())) {
            return;
        }
    }

    DWCi_CancelNN();
    if (isConnected) {
        DWCi_GetControl()->mIsCanceling = TRUE;
        gt2CloseAllConnectionsHard(*DWCi_GetControl()->mGt2Socket);
    }
    DWCi_CompleteCancel();
}

void DWCi_RestartFromCancel(int level) {
    if (level == 0) {
        DWCi_CompleteCancel();
        return;
    }

    DWCi_ResetMatchParam(level);
    if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_SERVER || DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_CLIENT) {
        DWCi_GetControl()->mConnectCallback(0, TRUE, DWCi_GetControl()->mClientProfileId == 0 ? TRUE : FALSE, FALSE,
                                   DWCi_GetFriendListIndex(DWCi_GetControl()->mClientProfileId), DWCi_GetControl()->mConnectParam);
    } else if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_ANYBODY) {
        if (DWCi_GetControl()->mIsConnected) {
            DWCi_GetControl()->mConnectCallback(0, TRUE, DWCi_GetControl()->mClientProfileId == 0 ? TRUE : FALSE, FALSE,
                                       DWCi_GetFriendListIndex(DWCi_GetControl()->mClientProfileId), DWCi_GetControl()->mConnectParam);
        }
        if (level == 1) {
            DWCi_SetRole(DWC_MATCH_ROLE_NONE);
            DWCi_SetMatchStatus(DWC_MATCH_STATE_SEARCH_OWN);
            if (DWCi_HandleSBError(DWCi_SBUpdateAsync(DWCi_GetControl()->mProfileId))) {
                return;
            }
        }
    } else if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_FRIENDS) {
        if (DWCi_GetControl()->mIsConnected) {
            DWCi_GetControl()->mConnectCallback(0, TRUE, DWCi_GetControl()->mClientProfileId == 0 ? TRUE : FALSE, FALSE,
                                       DWCi_GetFriendListIndex(DWCi_GetControl()->mClientProfileId), DWCi_GetControl()->mConnectParam);
        }
        if (level == 1) {
            DWCi_SetRole(DWC_MATCH_ROLE_NONE);
            DWCi_GetControl()->mUnk8C8 = FALSE;
            DWCi_SetMatchStatus(DWC_MATCH_STATE_SEARCH_OWN);
            if (DWCi_HandleSBError(DWCi_SBUpdateAsync(DWCi_GetControl()->mProfileId))) {
                return;
            }
        }
    } else {
        DWC_Printf(DWC_ERROR, "ERROR - DWCi_RestartFromCancel : matchType %d, level %d\n", DWCi_GetControl()->mUnk014, level);
    }
}

static u8 DWCi_GetAid(int profileId) {
    DWCNodeInfo* node = DWCi_NodeInfoList_GetNodeInfoForProfileID(profileId);

    if (node == NULL) {
        return INVALID_AID;
    }
    return node->mAid;
}

// Closes the connections to all consoles that are not in the bitmap.
BOOL DWCi_CloseShutdownClientSC(u32 bitmap) {
    u32 deadProfileIds[DWC_NODE_MAX];
    int profileIds[DWC_NODE_MAX];
    int deadNum = 0;
    int num = 0;
    BOOL isNewNodeDead = FALSE;
    BOOL result = TRUE;
    int i;

    for (i = 1; i < DWCi_GetControl()->mNodeList.mNodeNum; i++) {
        DWCNodeInfo* node = DWCi_NodeInfoList_GetNodeInfoForIndex(i);

        if (node != NULL) {
            if (bitmap & (1 << node->mAid)) {
                profileIds[num] = node->mProfileId;
                num++;
            } else {
                deadProfileIds[deadNum] = DWCi_SwapEndian(node->mProfileId);
                deadNum++;
            }
        }
    }
    if (DWCi_GetControl()->mNewNode.mProfileId != 0) {
        if (bitmap & (1 << DWCi_GetControl()->mNewNode.mAid)) {
            profileIds[num] = DWCi_GetControl()->mNewNode.mProfileId;
            num++;
        } else {
            isNewNodeDead = TRUE;
            deadProfileIds[deadNum] = DWCi_SwapEndian(DWCi_GetControl()->mNewNode.mProfileId);
            deadNum++;
        }
    }

    for (i = 0; i < num; i++) {
        DWCNodeInfo* node = DWCi_NodeInfoList_GetNodeInfoForProfileID(profileIds[i]);

        if (DWCi_GetControl()->mNewNode.mProfileId != 0 && node == NULL && profileIds[i] == DWCi_GetControl()->mNewNode.mProfileId) {
            node = &DWCi_GetControl()->mNewNode;
        }
        if (node != NULL && DWCi_HandleError(DWCi_SendMatchCommand(COMMAND_CLOSE_CLIENT, profileIds[i], node->mPublicIp,
                                                         node->mPublicPort, deadProfileIds, deadNum))) {
            result = FALSE;
        }
    }

    DWCi_GetControl()->mIsClosing = TRUE;
    if (isNewNodeDead) {
        DWCi_CloseConnectionHard(DWCi_GetControl()->mNewNode.mAid);
        memset(&DWCi_GetControl()->mNewNode, 0, sizeof(DWCi_GetControl()->mNewNode));
    }
    for (i = 0; i < deadNum; i++) {
        u8 aid = DWCi_GetAid(DWCi_SwapEndian(deadProfileIds[i]));

        if (aid != INVALID_AID) {
            DWCi_CloseConnectionHard(aid);
        }
    }
    DWCi_GetControl()->mIsClosing = FALSE;
    return result;
}

void DWCi_SendMatchSynPacket(u8 aid, u16 type) {
    int size = sizeof(u32);
    u32 data[2];
    u32* message = data;

    DWC_Printf(DWC_MATCH_GT2, "Sent SYN %d packet to aid %d.\n", type - SYN, aid);
    switch (type) {
        case SYN:
            if (DWCi_GetControl()->mNewNode.mProfileId != 0 && aid == DWCi_GetControl()->mNewNode.mAid) {
                message[0] = DWCi_SwapEndian(1);
            } else {
                const DWCNodeInfo* node;
                u32* buffer;

                size = 7 * sizeof(u32);
                buffer = DWC_Alloc(4, size);
                if (buffer == NULL) {
                    return;
                }
                buffer[0] = 0;
                node = &DWCi_GetControl()->mNewNode;
                buffer[1] = DWCi_SwapEndian((node->mHasPrivateAddress << 16) | node->mAid);
                buffer[2] = DWCi_SwapEndian(node->mProfileId);
                buffer[3] = node->mPublicIp;
                buffer[4] = node->mPrivateIp;
                buffer[5] = DWCi_SwapEndian((node->mPublicPort << 16) | node->mPrivatePort);
                buffer[6] = *(const u32*)node->mUserData;
                message = buffer;
            }
            break;
        case SYN_ACK:
            ((u8*)data)[0] = DWCi_GetControl()->mLatency & 0xFF;
            ((u8*)data)[1] = (DWCi_GetControl()->mLatency >> 8) & 0xFF;
            break;
        case ACK:
            if (DWCi_GetControl()->mNewNode.mProfileId != 0 && aid == DWCi_GetControl()->mNewNode.mAid) {
                int num;

                if (DWCi_GetControl()->mConnectionType == 2) {
                    num = 0;
                } else {
                    num = DWCi_GetControl()->mNodeList.mNodeNum - 1;
                }

                if (num == 0) {
                    size = 2 * sizeof(u32);
                    ((u8*)data)[0] = 0;
                    ((u8*)data)[1] = 0;
                    ((u8*)data)[2] = 0;
                    ((u8*)data)[3] = 0;
                    message[1] = DWCi_SwapEndian(DWCi_GetControl()->mServerPollingId);
                } else {
                    u32* buffer;
                    u8 i;
                    int index;

                    size = num * (6 * sizeof(u32)) + 2 * sizeof(u32);
                    buffer = DWC_Alloc(4, size);
                    if (buffer == NULL) {
                        return;
                    }
                    index = 1;
                    buffer[0] = DWCi_SwapEndian(num);
                    for (i = 0; i < num; i++) {
                        const DWCNodeInfo* node = DWCi_NodeInfoList_GetNodeInfoForIndex(i + 1);

                        buffer[index++] = DWCi_SwapEndian((node->mHasPrivateAddress << 16) | node->mAid);
                        buffer[index++] = DWCi_SwapEndian(node->mProfileId);
                        buffer[index++] = node->mPublicIp;
                        buffer[index++] = node->mPrivateIp;
                        buffer[index++] = DWCi_SwapEndian((node->mPublicPort << 16) | node->mPrivatePort);
                        buffer[index++] = *(const u32*)node->mUserData;
                    }
                    buffer[index] = DWCi_SwapEndian(DWCi_GetControl()->mServerPollingId);
                    message = buffer;
                }
            } else {
                size = 2 * sizeof(u32);
                ((u8*)data)[0] = 0;
                ((u8*)data)[1] = 0;
                ((u8*)data)[2] = 0;
                ((u8*)data)[3] = 0;
                message[1] = DWCi_SwapEndian(DWCi_GetControl()->mServerPollingId);
            }
            break;
    }

    DWCi_SendReliable(type, aid, message, size);
    if (message != (u32*)data) {
        DWC_Free(4, message, 0);
    }
    DWCi_GetControl()->mUnk788 = DWCi_GetTick();
}

BOOL DWCi_ProcessMatchSynTimeout(void) {
    u64 time;
    int i;

    if (DWCi_GetControl()->mState == DWC_MATCH_STATE_CL_SYN || DWCi_GetControl()->mState == DWC_MATCH_STATE_SV_SYN ||
        DWCi_GetControl()->mState == DWC_MATCH_STATE_SV_SYN_CLOSE_WAIT || DWCi_GetControl()->mState == DWC_MATCH_STATE_SV_SYN_WAIT) {
        time = DWC_TICKS_TO_MSEC(DWCi_GetTick() - DWCi_GetControl()->mUnk788);
    } else {
        return TRUE;
    }

    switch (DWCi_GetControl()->mState) {
        case DWC_MATCH_STATE_CL_SYN:
            if (time > DWCi_GetControl()->mPollingTime) {
                DWC_Printf(DWC_MATCH_GT2, "Timeout: [SYN] Connection to server was shut down.\n");
                DWCi_GetControl()->mNextNode.mProfileId = 0;
                if (!DWCi_CancelPreConnectedClientProcess(DWCi_NodeInfoList_GetServerNodeInfo()->mProfileId)) {
                    return FALSE;
                }
            }
            break;
        case DWC_MATCH_STATE_SV_SYN:
            if (time > SYN_TIMEOUT) {
                DWCi_GetControl()->mUnk754++;
                if (DWCi_GetControl()->mUnk754 > SYN_RETRY_MAX) {
                    DWC_Printf(DWC_MATCH_NN, "Timeout: wait SYN-ACK (aidbitmap 0x%x). Restart matching.\n",
                                DWCi_GetControl()->mUnk780);
                    DWCi_GetControl()->mUnk754 = 0;
                    DWCi_GetControl()->mUnk788 = DWCi_GetTick();
                    if (DWCi_CloseShutdownClientSC(DWCi_GetControl()->mUnk780)) {
                        if (DWCi_GetControl()->mNodeList.mNodeNum > 1 || DWCi_GetControl()->mNewNode.mProfileId != 0) {
                            DWC_Printf(DWC_DEBUG, "DWCi_ServerSynTimeoutExec: Continue Syn exec.\n");
                            DWCi_GetControl()->mUnk788 = DWCi_GetTick();
                            DWCi_SetMatchStatus(DWC_MATCH_STATE_SV_SYN_CLOSE_WAIT);
                        } else {
                            DWC_Printf(DWC_DEBUG, "DWCi_ServerSynTimeoutExec: Restart match.\n");
                            DWCi_CancelConnection(DWCi_GetControl()->mClientProfileId);
                        }
                    }
                } else {
                    DWCNodeInfo* node;

                    DWC_Printf(DWC_MATCH_NN, "** Timeout: resent SYN-ACK...(%d/%d)\n", DWCi_GetControl()->mUnk754, SYN_RETRY_MAX);
                    for (i = 1; i < DWCi_GetControl()->mNodeList.mNodeNum; i++) {
                        node = DWCi_NodeInfoList_GetNodeInfoForIndex(i);
                        if (!(DWCi_GetControl()->mUnk780 & (1 << node->mAid))) {
                            DWC_Printf(DWC_MATCH_NN, "resent SYN-ACK to aid(%d).\n", node->mAid);
                            DWCi_SendMatchSynPacket(node->mAid, SYN);
                        }
                    }
                    node = &DWCi_GetControl()->mNewNode;
                    if (!(DWCi_GetControl()->mUnk780 & (1 << node->mAid))) {
                        DWC_Printf(DWC_MATCH_NN, "resent SYN-ACK to aid(%d)(new client).\n", node->mAid);
                        DWCi_SendMatchSynPacket(node->mAid, SYN);
                    }
                }
            }
            break;
        case DWC_MATCH_STATE_SV_SYN_CLOSE_WAIT:
            if (time > SYN_CLOSE_TIMEOUT) {
                DWC_Printf(DWC_MATCH_NN, "DWC_MATCH_STATE_SV_SYN_CLOSE_WAIT: send ack command.\n");
                DWCi_SendTypeMatchAck();
            }
            break;
        case DWC_MATCH_STATE_SV_SYN_WAIT:
            if (time > DWCi_GetControl()->mLatency) {
                DWCi_PostProcessConnection(3);
            }
            break;
    }
    return TRUE;
}

BOOL DWCi_ProcessCancelMatchSynCommand(int profileId, int command, int clientProfileId) {
    DWC_Printf(DWC_MATCH_GT2, "Received CANCEL SYN %d command from %u.\n", command - COMMAND_CANCEL_SYN, profileId);
    if (DWC_GetState() != 5) {
        DWC_Printf(DWC_MATCH_GT2, "Ignore delayed CANCEL SYN.\n");
        return TRUE;
    }

    switch (command) {
        case COMMAND_CANCEL_SYN:
            if (DWCi_GetControl()->mState != DWC_MATCH_STATE_CL_CANCEL_SYN) {
                DWCi_SetMatchStatus(DWC_MATCH_STATE_CL_CANCEL_SYN);
                DWCi_GetControl()->mClientProfileId = clientProfileId;
                if (DWCi_GetControl()->mNextNode.mProfileId != 0) {
                    DWC_Printf(DWC_MATCH_NN, "Clear temp new client info.\n");
                    DWCi_GetControl()->mNextNode.mProfileId = 0;
                }
                memset(&DWCi_GetControl()->mNewNode, 0, sizeof(DWCi_GetControl()->mNewNode));
            }
            if (!DWCi_SendCancelSyn(profileId, 1)) {
                return FALSE;
            }
            break;
        case COMMAND_CANCEL_SYN + 1:
            if (DWCi_GetControl()->mState == DWC_MATCH_STATE_SV_CANCEL_SYN) {
                u64 time = DWCi_GetTick();
                u32 bitmap;
                u8 aid;
                int i;

                time = DWC_TICKS_TO_MSEC(time - DWCi_GetControl()->mCancelSynTime) / 2;
                if (time > 300) {
                    u64 latency = time - 300;

                    if (latency > DWCi_GetControl()->mUnk75A) {
                        DWCi_GetControl()->mUnk75A = latency;
                    }
                }

                aid = DWCi_GetAid(profileId);
                if (aid != INVALID_AID) {
                    DWCi_GetControl()->mUnk784 |= 1 << aid;
                }
                bitmap = DWCi_GetClientBitmap(FALSE);
                if (bitmap == DWCi_GetControl()->mUnk784) {
                    for (i = 1; i < DWCi_GetControl()->mNodeList.mNodeNum; i++) {
                        if (!DWCi_SendCancelSyn(DWCi_NodeInfoList_GetNodeInfoForIndex(i)->mProfileId, 2)) {
                            return FALSE;
                        }
                    }
                    DWCi_SetMatchStatus(DWC_MATCH_STATE_SV_CANCEL_SYN_WAIT);
                    DWC_Printf(DWC_MATCH_GT2, "Wait max latency %d msec.\n", DWCi_GetControl()->mUnk75A);
                }
            } else if (!DWCi_SendCancelSyn(profileId, 2)) {
                return FALSE;
            }
            break;
        case COMMAND_CANCEL_SYN + 2:
            if (DWCi_GetControl()->mState == DWC_MATCH_STATE_CL_CANCEL_SYN) {
                DWCi_RestartFromCancel(2);
            }
            break;
    }
    return TRUE;
}

BOOL DWCi_ProcessCancelMatchSynTimeout(void) {
    u64 time;
    int i;

    if (DWCi_GetControl()->mState == DWC_MATCH_STATE_CL_CANCEL_SYN || DWCi_GetControl()->mState == DWC_MATCH_STATE_SV_CANCEL_SYN ||
        DWCi_GetControl()->mState == DWC_MATCH_STATE_SV_CANCEL_SYN_WAIT) {
        time = DWC_TICKS_TO_MSEC(DWCi_GetTick() - DWCi_GetControl()->mCancelSynTime);
    } else {
        return TRUE;
    }

    switch (DWCi_GetControl()->mState) {
        case DWC_MATCH_STATE_CL_CANCEL_SYN:
            if (time > SYN_TIMEOUT) {
                if (!DWCi_SendCancelSyn(DWCi_NodeInfoList_GetNodeInfoForIndex(0)->mProfileId, 1)) {
                    return FALSE;
                }
            }
            break;
        case DWC_MATCH_STATE_SV_CANCEL_SYN:
            if (time > SYN_TIMEOUT) {
                DWCi_GetControl()->mUnk755++;
                if (DWCi_GetControl()->mUnk755 > SYN_RETRY_MAX) {
                    DWC_Printf(DWC_MATCH_NN, "Timeout: wait cancel SYN-ACK (aidbitmap 0x%x).\n", DWCi_GetControl()->mUnk784);
                    if (!DWCi_CloseShutdownClientSC(DWCi_GetControl()->mUnk784)) {
                        return FALSE;
                    }
                    if (DWCi_GetControl()->mNodeList.mNodeNum > 1) {
                        DWCi_GetControl()->mUnk755 = 0;
                        DWCi_GetControl()->mCancelSynTime = DWCi_GetTick();
                    } else {
                        DWCi_RestartFromCancel(2);
                    }
                } else {
                    for (i = 1; i < DWCi_GetControl()->mNodeList.mNodeNum; i++) {
                        DWCNodeInfo* node = DWCi_NodeInfoList_GetNodeInfoForIndex(i);

                        if (!(DWCi_GetControl()->mUnk784 & (1 << node->mAid)) && !DWCi_SendCancelSyn(node->mProfileId, 0)) {
                            return FALSE;
                        }
                    }
                }
            }
            break;
        case DWC_MATCH_STATE_SV_CANCEL_SYN_WAIT:
            if (time > DWCi_GetControl()->mUnk75A) {
                DWCi_RestartFromCancel(2);
            }
            break;
    }
    return TRUE;
}

int fn_806C5C10(int result) {
    int code;
    DWCErrorType error;

    if (result == GP_NO_ERROR) {
        return 0;
    }

    DWC_Printf(DWC_ERROR, "Match, GP error %d\n", result);
    switch (result) {
        case GP_MEMORY_ERROR:
            error = DWC_ERROR_FATAL;
            code = -1;
            break;
        case GP_PARAMETER_ERROR:
            error = DWC_ERROR_FATAL;
            code = -2;
            break;
        case GP_NETWORK_ERROR:
            error = DWC_ERROR_NETWORK;
            code = -10;
            break;
        case GP_SERVER_ERROR:
            error = DWC_ERROR_NETWORK;
            code = -20;
            break;
    }
    DWCi_StopMatching(error, code - 81000);
    return result;
}

int DWCi_HandleSBError(int result) {
    int code;
    DWCErrorType error;

    if (result == sbe_noerror) {
        return 0;
    }

    DWC_Printf(DWC_ERROR, "Match, SB error %d\n", result);
    switch (result) {
        case sbe_socketerror:
            error = DWC_ERROR_NETWORK;
            code = -50;
            break;
        case sbe_dnserror:
            error = DWC_ERROR_NETWORK;
            code = -30;
            break;
        case sbe_connecterror:
            error = DWC_ERROR_NETWORK;
            code = -20;
            break;
        case sbe_dataerror:
            error = DWC_ERROR_NETWORK;
            code = -40;
            break;
        case sbe_allocerror:
            error = DWC_ERROR_FATAL;
            code = -1;
            break;
        case sbe_paramerror:
            error = DWC_ERROR_FATAL;
            code = -2;
            break;
    }
    DWCi_StopMatching(error, code - 85000);
    return result;
}

int DWCi_HandleQR2Error(int result) {
    int code;
    DWCErrorType error;

    if (result == e_qrnoerror) {
        return 0;
    }

    DWC_Printf(DWC_ERROR, "Match, QR2 error %d\n", result);
    switch (result) {
        case e_qrwsockerror:
            error = DWC_ERROR_NETWORK;
            code = -50;
            break;
        case e_qrbinderror:
            error = DWC_ERROR_NETWORK;
            code = -60;
            break;
        case e_qrdnserror:
            error = DWC_ERROR_NETWORK;
            code = -30;
            break;
        case e_qrconnerror:
            error = DWC_ERROR_NETWORK;
            code = -80;
            break;
        case e_qrnochallengeerror:
            error = DWC_ERROR_NETWORK;
            code = -20;
            break;
    }

    switch (DWC_GetState()) {
        case 2:
            DWCi_StopLogin(error, code - 64000);
            break;
        case 4:
            DWCi_StopMatching(error, code - 84000);
            break;
        default:
            DWCi_SetError(error, code - 94000);
            break;
    }
    return result;
}

int fn_806C6470(int result) {
    int code;
    DWCErrorType error;

    if (result == GT2Success) {
        return 0;
    }

    DWC_Printf(DWC_ERROR, "Match, GT2 error %d\n", result);
    switch (result) {
        case GT2OutOfMemory:
            error = DWC_ERROR_FATAL;
            code = -1;
            break;
        case GT2Rejected:
        case GT2DuplicateAddress:
            error = DWC_ERROR_NONE;
            code = 0;
            result = 0;
            break;
        case GT2NetworkError:
            error = DWC_ERROR_NETWORK;
            code = -10;
            break;
        case GT2AddressError:
            error = DWC_ERROR_NETWORK;
            code = -30;
            break;
        case GT2TimedOut:
            error = DWC_ERROR_NETWORK;
            code = -70;
            break;
        case GT2NegotiationError:
            error = DWC_ERROR_NETWORK;
            code = -80;
            break;
    }
    if (error != DWC_ERROR_NONE) {
        DWCi_StopMatching(error, code - 87000);
    }
    return result;
}

static int DWCi_HandleNNError(int result) {
    int code;
    DWCErrorType error;

    if (result == ne_noerror) {
        return 0;
    }

    DWC_Printf(DWC_ERROR, "Match, NN error %d\n", result);
    switch (result) {
        case ne_allocerror:
            error = DWC_ERROR_FATAL;
            code = -1;
            break;
        case ne_socketerror:
            error = DWC_ERROR_NETWORK;
            code = -50;
            break;
        case ne_dnserror:
            error = DWC_ERROR_NETWORK;
            code = -30;
            break;
    }
    DWCi_StopMatching(error, code - 86000);
    return result;
}

// TRUE if the server reported the keys that every match needs.
static BOOL DWCi_IsServerValid(SBServer server) {
    if (SBServerGetIntValueA(server, "numplayers", -1) == -1) {
        return FALSE;
    }
    if (SBServerGetIntValueA(server, "maxplayers", -1) == -1) {
        return FALSE;
    }
    if (SBServerGetIntValueA(server, "dwc_mtype", -1) == -1) {
        return FALSE;
    }
    if (SBServerGetIntValueA(server, "dwc_mver", -1) == -1) {
        return FALSE;
    }
    return SBServerGetIntValueA(server, "dwc_pid", 0);
}

static void DWCi_ReadServer(SBServer server) {
    memset(&DWCi_GetControl()->mNewNode, 0, sizeof(DWCi_GetControl()->mNewNode));
    DWCi_GetControl()->mNewNode.mProfileId = SBServerGetIntValueA(server, "dwc_pid", 0);
    DWCi_GetControl()->mNewNode.mAid = INVALID_AID;
    DWCi_GetControl()->mNewNode.mPublicIp = SBServerGetPublicInetAddress(server);
    DWCi_GetControl()->mNewNode.mPublicPort = SBServerGetPublicQueryPort(server);
    DWCi_GetControl()->mNewNode.mPrivateIp = SBServerGetPrivateInetAddress(server);
    DWCi_GetControl()->mNewNode.mPrivatePort = SBServerGetPrivateQueryPort(server);
    DWCi_GetControl()->mNewNode.mHasPrivateAddress = SBServerHasPrivateAddress(server);
}

// Callback of the server browser
void DWCi_SBCallback(ServerBrowser browser, SBCallbackReason reason, SBServer server, void* param) {
    int i;

    DWC_Printf(DWC_MATCH_NN, "SBCallback : reason %d (state = %d)\n", reason, DWCi_GetControl()->mState);
    sIsInBrowserCallback++;

    if (DWCi_GetControl()->mSearchTimeout != 0) {
        if (reason == sbc_updatecomplete || reason == sbc_queryerror) {
            DWCi_GetControl()->mSearchTimeout = 0;
            DWC_Printf(DWC_DEBUG, "ServerBrowserLimitUpdate timeout reset.(%s)\n", __FUNCTION__);
        } else {
            DWCi_GetControl()->mSearchTimeout = DWCi_GetTick() + DWC_MSEC_TO_TICKS(SEARCH_TIMEOUT);
            DWC_Printf(DWC_DEBUG, "ServerBrowserLimitUpdate timeout update.(%s)\n", __FUNCTION__);
        }
    }

    switch (reason) {
        case sbc_serveradded:
            DWCi_SBPrintServerData(server);
            break;
        case sbc_updatecomplete:
            DWCi_GetControl()->mSearchTimeout = 0;
            for (i = 0; i < ServerBrowserCount(browser); i++) {
                server = ServerBrowserGetServer(browser, i);
                if (!DWCi_IsServerValid(server)) {
                    ServerBrowserRemoveServer(browser, server);
                    DWC_Printf(DWC_SB_UPDATE, "Deleted server [%d].\n", i);
                    i--;
                }
            }

            switch (DWCi_GetControl()->mState) {
                case DWC_MATCH_STATE_SEARCH_OWN:
                    for (i = 0; i < ServerBrowserCount(browser); i++) {
                        server = ServerBrowserGetServer(browser, i);
                        if (DWCi_GetControl()->mQr2Ip != 0 && DWCi_GetControl()->mQr2Ip == SBServerGetPublicInetAddress(server) &&
                            DWCi_GetControl()->mQr2Port != 0 && DWCi_GetControl()->mQr2Port == SBServerGetPublicQueryPort(server)) {
                            break;
                        }
                    }

                    if (i < ServerBrowserCount(browser)) {
                        DWCNodeInfo node;

                        memset(&node, 0, sizeof(node));
                        node.mProfileId = DWCi_GetControl()->mProfileId;
                        node.mAid = INVALID_AID;
                        node.mPublicIp = DWCi_GetControl()->mQr2Ip;
                        node.mPublicPort = DWCi_GetControl()->mQr2Port;
                        node.mPrivateIp = SBServerGetPrivateInetAddress(server);
                        node.mPrivatePort = SBServerGetPrivateQueryPort(server);
                        node.mHasPrivateAddress = SBServerHasPrivateAddress(server);
                        DWCi_Np_CPUCopyFast(node.mUserData, DWCi_GetControl()->mUserData, sizeof(node.mUserData));

                        if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_ANYBODY) {
                            DWCi_InsertNode(&node);
                            DWCi_StartMatch();
                        } else if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_FRIENDS) {
                            DWCi_InsertNode(&node);
                            DWCi_StartMatch();
                        } else if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_SERVER) {
                            node.mAid = DWCi_GetNewAid();
                            DWCi_InsertNode(&node);
                            DWCi_StartMatch();
                        } else if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_CLIENT) {
                            DWCi_InsertNode(&node);
                            DWCi_StartMatch();
                        }
                    } else {
                        DWCi_GetControl()->mUnk708 = 2;
                        DWCi_GetControl()->mUnk710 = DWCi_GetTick();
                    }
                    break;
                case DWC_MATCH_STATE_CL_SEARCH_HOST:
                    DWCi_EvaluateServers(TRUE);
                    DWCi_RandomizeServers();
                    if (ServerBrowserCount(browser) != 0) {
                        SBServer selected = ServerBrowserGetServer(browser, 0);

                        DWCi_ReadServer(selected);
                        DWCi_GetControl()->mUnk014 = 3;
                        DWCi_InitServerBrowser();
                        if (DWCi_GetControl()->mServerBrowser == NULL && DWCi_HandleSBError(sbe_allocerror)) {
                            break;
                        }
                        DWCi_SetMatchStatus(DWC_MATCH_STATE_CL_WAIT_RESV);
                        if (DWCi_HandleError(DWCi_SendResvCommand(DWCi_GetControl()->mNewNode.mProfileId, FALSE))) {
                            break;
                        }
                    } else {
                        DWCi_GetControl()->mUnk708 = 2;
                        DWCi_GetControl()->mUnk710 = DWCi_GetTick();
                        memset(&DWCi_GetControl()->mNewNode, 0, sizeof(DWCi_GetControl()->mNewNode));
                    }
                    break;
                case DWC_MATCH_STATE_CL_SEARCH_EVAL_HOST: {
                    struct in_addr address;

                    address.s_addr = DWCi_GetControl()->mNewNode.mPublicIp;
                    DWC_Printf(DWC_DEBUG, "searchIP: %s, searchPort: %d\n", inet_ntoa(address),
                                DWCi_GetControl()->mNewNode.mPublicPort);
                    while (ServerBrowserCount(browser) != 0) {
                        server = ServerBrowserGetServer(browser, 0);
                        if (SBServerGetPublicInetAddress(server) == DWCi_GetControl()->mNewNode.mPublicIp &&
                            SBServerGetPublicQueryPort(server) == DWCi_GetControl()->mNewNode.mPublicPort) {
                            break;
                        }
                        ServerBrowserRemoveServer(browser, server);
                    }

                    if (ServerBrowserCount(browser) != 0) {
                        int profileId = SBServerGetIntValueA(ServerBrowserGetServer(browser, 0), "dwc_pid", 0);

                        if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_FRIENDS) {
                            if (profileId != DWCi_GetControl()->mResvProfileId) {
                                DWC_Printf(DWC_MATCH_NN,
                                            "@@@@ @@@ BAD **** profileID != DWCi_GetMatchCnt()->reqProfileID ****.\n");
                            }
                            if (profileId != DWCi_GetControl()->mResvProfileId || !DWCi_EvaluateServers(FALSE)) {
                                if (DWCi_HandleError(DWCi_SendCancelReserve())) {
                                    break;
                                }
                                DWCi_SetMatchStatus(DWC_MATCH_STATE_CL_WAIT_RESV);
                                memset(&DWCi_GetControl()->mNewNode, 0, sizeof(DWCi_GetControl()->mNewNode));
                                if (DWCi_HandleError(DWCi_SendResvCommandToFriend(FALSE, FALSE, DWCi_GetControl()->mResvProfileId))) {
                                    break;
                                }
                                break;
                            }
                        }

                        DWCi_SetMatchStatus(DWC_MATCH_STATE_CL_NN);
                        ServerBrowserGetServer(browser, 0);
                        if (DWCi_HandleNNError(DWCi_NNStartupAsync(FALSE, 0, &DWCi_GetControl()->mNewNode))) {
                            break;
                        }
                    } else {
                        DWCi_GetControl()->mUnk708 = 2;
                        DWCi_GetControl()->mUnk710 = DWCi_GetTick();
                    }
                    break;
                }
                case DWC_MATCH_STATE_CL_SEARCH_GROUPID_HOST: {
                    int num = ServerBrowserCount(browser);
                    int playerNum;
                    SBServer selected;

                    if (num != 0) {
                        if (num > 1) {
                            int maxPlayerNum = -1;

                            for (i = 0; i < num; i++) {
                                SBServer candidate = ServerBrowserGetServer(browser, i);
                                playerNum = SBServerGetIntValueA(candidate, "numplayers", -1);

                                DWC_Printf(DWC_SB_UPDATE,
                                            "*** groupID search *** groupID: find server numplayers: %d.\n",
                                            playerNum);
                                if (maxPlayerNum < playerNum) {
                                    selected = candidate;
                                    maxPlayerNum = playerNum;
                                    DWC_Printf(DWC_SB_UPDATE, "*** groupID search *** select this server(%d).\n",
                                                playerNum);
                                }
                            }
                        } else {
                            selected = ServerBrowserGetServer(browser, 0);
                        }

                        DWCi_ReadServer(selected);
                        DWCi_GetControl()->mMatchType = SBServerGetIntValueA(selected, "dwc_mtype", -1);
                        DWC_Printf(DWC_SB_UPDATE, "Find server num by groupID: %d.\n", num);
                        DWCi_ConnectToGameServerAsync(DWCi_GetConnectionType(), SBServerGetIntValueA(selected, "dwc_pid", 0),
                                    DWCi_GetControl()->mConnectCallback, DWCi_GetControl()->mConnectParam, DWCi_GetControl()->mNewClientCallback,
                                    DWCi_GetControl()->mNewClientParam, DWCi_GetControl()->mAttemptCallback, DWCi_GetControl()->mUserData,
                                    DWCi_GetControl()->mAttemptParam);
                    } else {
                        DWCi_GetControl()->mUnk708 = 2;
                        DWCi_GetControl()->mUnk710 = DWCi_GetTick();
                        DWC_Printf(DWC_SB_UPDATE, "Find server: host not found.\n");
                    }
                    break;
                }
            }
            break;
    }

    sIsInBrowserCallback--;
}

void DWCi_SBPrintServerData(SBServer server) {
    int i;

    DWC_Printf(DWC_SB_UPDATE, "SBServerGetPrivateAddress     = %s\n", SBServerGetPrivateAddress(server));
    DWC_Printf(DWC_SB_UPDATE, "SBServerGetPrivateInetAddress = %x\n", SBServerGetPrivateInetAddress(server));
    DWC_Printf(DWC_SB_UPDATE, "SBServerGetPrivateQueryPort   = %d\n", SBServerGetPrivateQueryPort(server));
    DWC_Printf(DWC_SB_UPDATE, "SBServerGetPublicAddress      = %s\n", SBServerGetPublicAddress(server));
    DWC_Printf(DWC_SB_UPDATE, "SBServerGetPublicInetAddres   = %x\n", SBServerGetPublicInetAddress(server));
    DWC_Printf(DWC_SB_UPDATE, "SBServerGetPublicQueryPort    = %d\n", SBServerGetPublicQueryPort(server));
    DWC_Printf(DWC_SB_UPDATE, "SBServerHasPrivateAddress     = %d\n", SBServerHasPrivateAddress(server));
    DWC_Printf(DWC_SB_UPDATE, "numplayers  = %d\n", SBServerGetIntValueA(server, "numplayers", -1));
    DWC_Printf(DWC_SB_UPDATE, "maxplayers  = %d\n", SBServerGetIntValueA(server, "maxplayers", -1));
    DWC_Printf(DWC_SB_UPDATE, "%s     = %u\n", "dwc_pid", SBServerGetIntValueA(server, "dwc_pid", 0));
    DWC_Printf(DWC_SB_UPDATE, "%s   = %d\n", "dwc_mtype", SBServerGetIntValueA(server, "dwc_mtype", -1));
    DWC_Printf(DWC_SB_UPDATE, "%s   = %d\n", "dwc_mver", SBServerGetIntValueA(server, "dwc_mver", -1));
    DWC_Printf(DWC_SB_UPDATE, "%s   = %d\n", "dwc_groupid", SBServerGetIntValueA(server, "dwc_groupid", -1));
    DWC_Printf(DWC_SB_UPDATE, "%s   = %d\n", "dwc_hoststate", SBServerGetIntValueA(server, "dwc_hoststate", -1));
    DWC_Printf(DWC_SB_UPDATE, "%s   = %d\n", "dwc_suspend", SBServerGetIntValueA(server, "dwc_suspend", -1));

    for (i = 0; i < KEY_USER_NUM; i++) {
        if (sKeys[i].mId != 0) {
            if (sKeys[i].mIsString) {
                DWC_Printf(DWC_SB_UPDATE, "%s  = %s\n", sKeys[i].mName,
                            SBServerGetStringValueA(server, sKeys[i].mName, "NONE"));
            } else {
                DWC_Printf(DWC_SB_UPDATE, "%s  = %d\n", sKeys[i].mName, SBServerGetIntValueA(server, sKeys[i].mName, -1));
            }
        }
    }
}

BOOL DWCi_EvaluateServers(BOOL mustSort) {
    BOOL isDeleted = FALSE;
    int i;

    for (i = 0; i < ServerBrowserCount(DWCi_GetControl()->mServerBrowser); i++) {
        SBServer server = ServerBrowserGetServer(DWCi_GetControl()->mServerBrowser, i);

        if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_ANYBODY) {
            int profileId = SBServerGetIntValueA(server, "dwc_pid", 0);
            BOOL isMember = FALSE;

            if (DWCi_NodeInfoList_GetNodeInfoForProfileID(profileId) != NULL) {
                ServerBrowserRemoveServer(DWCi_GetControl()->mServerBrowser, server);
                isMember = TRUE;
                i--;
            }
            if (isMember) {
                continue;
            }
        }

        if (DWCi_GetControl()->mEvalCallback != NULL) {
            int eval = DWCi_GetControl()->mEvalCallback(i, DWCi_GetControl()->mEvalParam);

            if (eval > 0) {
                if (eval > EVAL_MAX) {
                    eval = EVAL_MAX;
                }
                SBServerAddIntKeyValue(server, "dwc_eval", DWCi_GetMathRand32(0x100) | (eval << 8));
            } else {
                ServerBrowserRemoveServer(DWCi_GetControl()->mServerBrowser, server);
                DWC_Printf(DWC_SB_UPDATE, "Deleted server [%d] (eval point is %d).\n", i, eval);
                isDeleted = TRUE;
                i--;
            }
        } else {
            SBServerAddIntKeyValue(server, "dwc_eval", DWCi_GetMathRand32(0x80));
        }
    }

    if (mustSort && ServerBrowserCount(DWCi_GetControl()->mServerBrowser) != 0) {
        ServerBrowserSortA(DWCi_GetControl()->mServerBrowser, SBFalse, "dwc_eval", sbcm_int);
    }
    if (isDeleted && ServerBrowserCount(DWCi_GetControl()->mServerBrowser) == 0) {
        return FALSE;
    }
    return TRUE;
}

// Selects one of the servers by chance, the first ones more often.
void DWCi_RandomizeServers(void) {
    u32 random;
    int maxEval = 0;
    int sum = 0;
    int rates[6];
    int i;

    if (ServerBrowserCount(DWCi_GetControl()->mServerBrowser) <= 1) {
        return;
    }

    for (i = 0; i < ServerBrowserCount(DWCi_GetControl()->mServerBrowser); i++) {
        int eval = SBServerGetIntValueA(ServerBrowserGetServer(DWCi_GetControl()->mServerBrowser, i), "dwc_eval", -1);

        if (eval > maxEval) {
            maxEval = eval;
        }
        sum += sSelectRates[i];
    }

    random = DWCi_GetMathRand32(100);
    for (i = 0; i < ServerBrowserCount(DWCi_GetControl()->mServerBrowser); i++) {
        if (i == ServerBrowserCount(DWCi_GetControl()->mServerBrowser) - 1) {
            rates[i] = 100;
            break;
        }
        rates[i] = sSelectRates[i] * 100 / sum + (i > 0 ? rates[i - 1] : 0);
        if (random < rates[i]) {
            break;
        }
    }

    DWC_Printf(DWC_MATCH_NN, "Server[%d] is selected (%d/100: rand %d)\n", i, rates[i], random);
    if (maxEval < 0x7FFFFFFF) {
        maxEval++;
    }
    SBServerAddIntKeyValue(ServerBrowserGetServer(DWCi_GetControl()->mServerBrowser, i), "dwc_eval", maxEval);
    ServerBrowserSortA(DWCi_GetControl()->mServerBrowser, SBFalse, "dwc_eval", sbcm_int);
}

static const char* DWCi_GetKeyName(int key) {
    switch (key) {
        case NUMPLAYERS_ID:
            return "NUMPLAYERS";
        case MAXPLAYERS_ID:
            return "MAXPLAYERS";
        case KEY_PID:
            return "PID";
        case KEY_MATCH_TYPE:
            return "TYPE";
        case KEY_MATCH_VERSION:
            return "VER";
        case KEY_EVAL:
            return "EVAL";
        case KEY_GROUP_ID:
            return "GROUPID";
        case KEY_HOST_STATE:
            return "HOST";
        case KEY_SUSPEND:
            return "SUSPEND";
        default:
            return "Unknown";
    }
}

void DWCi_QR2ServerKeyCallback(int key, qr2_buffer_t buffer, void* param) {
    switch (key) {
        case NUMPLAYERS_ID: {
            int num = DWCi_GetControl()->mNodeList.mNodeNum;

            num--;
            if (num < 0) {
                num = 0;
            }
            qr2_buffer_add_int(buffer, num);
            DWC_Printf(DWC_QR2_REQ, "QR2, Received ServerKeyReq : keyID %d(%s) - %d\n", key, DWCi_GetKeyName(key),
                        num);
            break;
        }
        case MAXPLAYERS_ID:
            qr2_buffer_add_int(buffer, DWCi_GetControl()->mMaxNodeNum);
            DWC_Printf(DWC_QR2_REQ, "QR2, Received ServerKeyReq : keyID %d(%s) - %d\n", key, DWCi_GetKeyName(key),
                        DWCi_GetControl()->mMaxNodeNum);
            break;
        case KEY_PID:
            qr2_buffer_add_int(buffer, DWCi_GetControl()->mProfileId);
            DWC_Printf(DWC_QR2_REQ, "QR2, Received ServerKeyReq : keyID %d(%s) - %d\n", key, DWCi_GetKeyName(key),
                        DWCi_GetControl()->mProfileId);
            break;
        case KEY_MATCH_TYPE:
            qr2_buffer_add_int(buffer, DWCi_GetControl()->mMatchType);
            DWC_Printf(DWC_QR2_REQ, "QR2, Received ServerKeyReq : keyID %d(%s) - %d\n", key, DWCi_GetKeyName(key),
                        DWCi_GetControl()->mMatchType);
            break;
        case KEY_MATCH_VERSION:
            qr2_buffer_add_int(buffer, MATCH_VERSION);
            DWC_Printf(DWC_QR2_REQ, "QR2, Received ServerKeyReq : keyID %d(%s) - %d\n", key, DWCi_GetKeyName(key),
                        MATCH_VERSION);
            break;
        case KEY_EVAL:
            qr2_buffer_add_int(buffer, 1);
            DWC_Printf(DWC_QR2_REQ, "QR2, Received ServerKeyReq : keyID %d(%s) - %d\n", key, DWCi_GetKeyName(key),
                        1);
            break;
        case KEY_GROUP_ID:
            qr2_buffer_add_int(buffer, DWCi_GetRole() == DWC_MATCH_ROLE_SERVER ? DWCi_GetControl()->mGroupId : 0);
            DWC_Printf(DWC_QR2_REQ, "QR2, Received ServerKeyReq : keyID %d(%s) - %d\n", key, DWCi_GetKeyName(key),
                        DWCi_GetRole() == DWC_MATCH_ROLE_SERVER ? DWCi_GetControl()->mGroupId : 0);
            break;
        case KEY_HOST_STATE:
            qr2_buffer_add_int(buffer, DWCi_GetControl()->mRole);
            DWC_Printf(DWC_QR2_REQ, "QR2, Received ServerKeyReq : keyID %d(%s) - %d\n", key, DWCi_GetKeyName(key),
                        DWCi_GetControl()->mRole);
            break;
        case KEY_SUSPEND: {
            BOOL isSuspended = DWCi_GetControl()->mIsSuspended;

            qr2_buffer_add_int(buffer, isSuspended);
            DWC_Printf(DWC_QR2_REQ, "QR2, Received ServerKeyReq : keyID %d(%s) - %d\n", key, DWCi_GetKeyName(key),
                        isSuspended);
            break;
        }
        default:
            if (key >= KEY_USER && key < KEY_USER + KEY_USER_NUM && sKeys[key - KEY_USER].mId != 0) {
                if (sKeys[key - KEY_USER].mIsString) {
                    qr2_buffer_add(buffer, (const char*)sKeys[key - KEY_USER].mValue);
                } else {
                    qr2_buffer_add_int(buffer, *(const int*)sKeys[key - KEY_USER].mValue);
                }
            }
            break;
    }
}

void DWCi_QR2PlayerKeyCallback(int key, int index, qr2_buffer_t buffer, void* param) {
}

void DWCi_QR2TeamKeyCallback(int key, int index, qr2_buffer_t buffer, void* param) {
}

void DWCi_QR2KeyListCallback(qr2_key_type type, qr2_keybuffer_t buffer, void* param) {
    int i;

    if (type == key_server) {
        qr2_keybuffer_add(buffer, NUMPLAYERS_ID);
        qr2_keybuffer_add(buffer, MAXPLAYERS_ID);
        qr2_keybuffer_add(buffer, KEY_PID);
        qr2_keybuffer_add(buffer, KEY_MATCH_TYPE);
        qr2_keybuffer_add(buffer, KEY_MATCH_VERSION);
        qr2_keybuffer_add(buffer, KEY_EVAL);
        qr2_keybuffer_add(buffer, KEY_GROUP_ID);
        qr2_keybuffer_add(buffer, KEY_HOST_STATE);
        qr2_keybuffer_add(buffer, KEY_SUSPEND);
        for (i = 0; i < KEY_USER_NUM; i++) {
            if (sKeys[i].mId != 0) {
                qr2_keybuffer_add(buffer, sKeys[i].mId);
            }
        }
    }
    DWC_Printf(DWC_QR2_REQ, "QR2, Received KeyListReq : keytype %d\n", type);
}

int DWCi_QR2CountCallback(qr2_key_type type, void* param) {
    return 0;
}

void DWCi_QR2AddErrorCallback(qr2_error_t error, char* message, void* param) {
    DWC_Printf(DWC_ERROR, "QR2 Failed query addition to master server %d\n", error);
    DWC_Printf(DWC_ERROR, "%s\n", message);
    DWCi_HandleQR2Error(error);
}

void DWCi_QR2PublicAddrCallback(unsigned int ip, unsigned short port, void* param) {
    DWC_Printf(DWC_MATCH_NN, "Got my query IP %s & port %d.\n", inet_ntoa(*(struct in_addr*)&ip), port);
    DWCi_GetControl()->mQr2Ip = ip;
    DWCi_GetControl()->mQr2Port = port;
}

void DWCi_QR2NatnegCallback(int cookie, void* param) {
    int result;

    DWC_Printf(DWC_MATCH_NN, "Got NN request, cookie = %x.\n", cookie);
    if (!DWC_IsServerMyself() && DWCi_GetControl()->mNextNode.mProfileId != 0) {
        DWC_Printf(DWC_MATCH_NN, "But I'm waiting new client...\n", cookie);
        return;
    }

    if (DWCi_GetControl()->mState == DWC_MATCH_STATE_CL_WAITING) {
        if (DWCi_GetControl()->mConnectionType == 2) {
            DWCi_SetMatchStatus(DWC_MATCH_STATE_CL_NN);
        } else {
            DWC_Printf(DWC_MATCH_NN, "I'm in CL_WAITING stat..ignore.\n");
            return;
        }
    } else if (DWCi_GetControl()->mState != DWC_MATCH_STATE_CL_NN && DWCi_GetControl()->mState != DWC_MATCH_STATE_SV_OWN_NN) {
        DWC_Printf(DWC_MATCH_NN, "But already canceled reservation.\n");
        return;
    }

    if (cookie == DWCi_GetControl()->mUnk724) {
        DWCi_GetControl()->mUnk720++;
    } else {
        DWCi_GetControl()->mUnk720 = 0;
        DWCi_GetControl()->mUnk724 = cookie;
    }
    DWCi_GetControl()->mUnk728 = 0;
    result = DWCi_NNStartupAsync(TRUE, cookie, &DWCi_GetControl()->mNewNode);
    if (DWCi_HandleNNError(result) == 0) {
        DWCi_GetControl()->mLastCommand.mCommand = 0xFF;
    }
}

static u32 DWCi_GetCommandSize(const MatchCommandData* command) {
    return command->mSize + COMMAND_HEADER_SIZE;
}

static void DWCi_SwapCommandHeader(MatchCommandData* command) {
    command->mVersion = DWCi_SwapEndian(command->mVersion);
    command->mPort = DWCi_SwapEndian16(command->mPort);
    command->mProfileId = DWCi_SwapEndian(command->mProfileId);
}

static void DWCi_ReadCommandHeader(MatchCommandData* command, const void* message) {
    DWCi_Np_CPUCopyFast(command, message, COMMAND_HEADER_SIZE);
    DWCi_SwapCommandHeader(command);
}

void DWCi_HandleGT2UnreliableMatchCommandMessage(const u8* message, u32 size) {
    MatchCommandData command;

    if (DWC_GetState() != 4 &&
        !(DWC_GetState() == 5 && (DWCi_GetControl()->mUnk014 == 2 || DWCi_GetControl()->mUnk014 == 3))) {
        DWC_Printf(DWC_DEBUG, "Ignore delayed GT2 matching command.\n");
        return;
    }

    DWCi_ReadCommandHeader(&command, message);
    if (command.mVersion != MATCH_VERSION) {
        DWC_Printf(DWC_WARN, "Got different version GT2 command.\n");
        return;
    }
    if (size != command.mSize + COMMAND_HEADER_SIZE) {
        DWC_Printf(DWC_WARN, "Got wrong data size GT2 command.\n");
        return;
    }

    DWCi_Np_CPUCopyFast(command.mData, message + COMMAND_HEADER_SIZE, command.mSize);
    DWC_Printf(DWC_MATCH_NN, "<GT2> RECV-0x%02x <- [--------:-----] [pid=%u]\n", command.mCommand,
                command.mProfileId);
    DWCi_ProcessRecvMatchCommand(command.mCommand, command.mProfileId, command.mIp, command.mPort, command.mData, command.mSize >> 2);
}

void DWCi_QR2ClientMsgCallback(char* message, int length, void* param) {
    int offset = 0;

    if (DWC_GetState() != 4 &&
        !(DWC_GetState() == 5 && (DWCi_GetControl()->mUnk014 == 2 || DWCi_GetControl()->mUnk014 == 3))) {
        DWC_Printf(DWC_DEBUG, "Ignore delayed SB matching command.\n");
        return;
    }

    while (offset + COMMAND_HEADER_SIZE <= length) {
        MatchCommandData command;

        DWCi_ReadCommandHeader(&command, message);
        if (strncmp(command.mMagic, COMMAND_MAGIC, sizeof(command.mMagic)) != 0) {
            DWC_Printf(DWC_WARN, "Got undefined SBcommand.\n");
            break;
        }
        if (command.mVersion != MATCH_VERSION) {
            DWC_Printf(DWC_WARN, "Got different version SBcommand.\n");
            break;
        }

        DWCi_Np_CPUCopyFast(command.mData, message + COMMAND_HEADER_SIZE, command.mSize);
        DWC_Printf(DWC_MATCH_NN, "<SB> RECV-0x%02x <- [%08x:%d] [pid=%u]\n", command.mCommand, command.mIp,
                    command.mPort, command.mProfileId);
        if (!DWCi_ProcessRecvMatchCommand(command.mCommand, command.mProfileId, command.mIp, command.mPort, command.mData,
                         command.mSize >> 2)) {
            break;
        }
        offset += DWCi_GetCommandSize(&command);
    }
}

void DWCi_NNProgressCallback(NegotiateState state, void* param) {
    DWC_Printf(DWC_MATCH_NN, "NN, Got state update: %d\n", state);
}

static void DWCi_StopMeshNN(int profileId) {
    DWCi_NodeInfoList_GetNodeInfoForProfileID(profileId)->mNNFailNum++;
    DWC_Printf(DWC_MATCH_NN, "Mesh NN Count++.\n");
    DWCi_StopMeshMaking();
    DWCi_SetMatchStatus(DWC_MATCH_STATE_CL_WAITING);
}

static int DWCi_HandleNNResult(int result) {
    DWCErrorType error;
    int code;

    if (result == nr_success) {
        return 0;
    }

    DWC_Printf(DWC_WARN, "Match, NN result %d\n", result);
    switch (result) {
        case nr_deadbeatpartner:
            return nr_deadbeatpartner;
        case nr_inittimeout:
            return nr_inittimeout;
        case nr_pingtimeout:
            return nr_pingtimeout;
        default:
            error = DWC_ERROR_NETWORK;
            code = -9;
            break;
    }
    if (error != DWC_ERROR_NONE) {
        DWCi_StopMatching(error, code - 86000);
    }
    return result;
}

// Counts the failed negotiations; FALSE if there were too many.
static BOOL DWCi_CountNNFailure(const struct sockaddr_in* address) {
    if (DWCi_GetControl()->mMatchType != DWC_MATCH_TYPE_CLIENT) {
        DWCi_GetControl()->mUnk721++;
        DWC_Printf(DWC_MATCH_NN, "NN failure %d/%d.\n", DWCi_GetControl()->mUnk721, NN_FAILURE_MAX);
    }
    if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_CLIENT || DWCi_GetControl()->mUnk8C8 || DWCi_GetControl()->mUnk721 >= NN_FAILURE_MAX) {
        if (address != NULL) {
            sIsInBrowserCallback++;
        }
        DWCi_StopMatching(6, -86420);
        if (address != NULL) {
            sIsInBrowserCallback--;
        }
        return FALSE;
    }
    return TRUE;
}

void DWCi_NNCompletedCallback(NegotiateResult result, SOCKET socket, struct sockaddr_in* address, void* param) {
    DWCNNInfo* info = (DWCNNInfo*)param;
    int error;

    DWC_Printf(DWC_MATCH_NN, "NN, Complete NAT Negotiation. result : %d\n", result);
    if (info != NULL) {
        DWC_Printf(DWC_MATCH_NN, "NN cookie = %x.\n", info->mCookie);
    }
    if ((DWCi_GetControl()->mState != DWC_MATCH_STATE_CL_NN && DWCi_GetControl()->mState != DWC_MATCH_STATE_SV_OWN_NN) || info == NULL) {
        DWC_Printf(DWC_DEBUG, "Ignore delayed NN after cancel.\n");
        return;
    }

    if (result == nr_success) {
        if (address != NULL) {
            DWC_Printf(DWC_MATCH_NN, "NN, remote address : %s\n",
                        gt2AddressToString(address->sin_addr.s_addr, ntohs(address->sin_port), NULL));
        }

        if (info->mIsChild) {
            char message[24];

            DWCi_GetControl()->mNewNode.mConnectIp = address->sin_addr.s_addr;
            DWCi_GetControl()->mNewNode.mConnectPort = ntohs(address->sin_port);
            DWC_Printf(DWC_MATCH_NN, "NN child finished Nat Negotiation.\n");
            DWCi_GetControl()->mUnk720 = 0;
            DWCi_GetControl()->mUnk724 = 0;
            DWCi_GetControl()->mUnk728 = 0;
            if (DWCi_GetControl()->mState == DWC_MATCH_STATE_SV_OWN_NN) {
                DWCi_SetMatchStatus(DWC_MATCH_STATE_SV_OWN_GT2);
            } else {
                DWCi_SetMatchStatus(DWC_MATCH_STATE_CL_GT2);
            }
            DWCi_GetControl()->mConnectCount = 0;
            DWC_Printf(DWC_MATCH_GT2, "gt2Connect() to (%s)\n",
                        gt2AddressToString(DWCi_GetControl()->mNewNode.mConnectIp, DWCi_GetControl()->mNewNode.mConnectPort, NULL));
            snprintf(message, sizeof(message), "%u", DWCi_GetControl()->mProfileId);
            error = gt2Connect(*DWCi_GetControl()->mGt2Socket, NULL,
                               gt2AddressToString(DWCi_GetControl()->mNewNode.mConnectIp, DWCi_GetControl()->mNewNode.mConnectPort, NULL),
                               (const GT2Byte*)message, -1, GT2_CONNECT_TIMEOUT, DWCi_GetControl()->mGt2Callbacks, GT2False);
            if (DWCi_GetControl()->mIsMeshMaking && error != GT2Success) {
                DWCi_StopMeshNN(DWCi_GetControl()->mNewNode.mProfileId);
                return;
            }
            if (error == GT2OutOfMemory) {
                fn_806C6470(error);
            } else if (error != GT2Success) {
                if (!DWCi_CancelConnection(DWCi_GetControl()->mNewNode.mProfileId)) {
                    return;
                }
            }
        } else {
            DWC_Printf(DWC_MATCH_NN, "NN parent finished Nat Negotiation.\n");
            if (address != NULL) {
                DWCi_GetControl()->mNewNode.mConnectIp = address->sin_addr.s_addr;
                DWCi_GetControl()->mNewNode.mConnectPort = ntohs(address->sin_port);
            }
            DWCi_GetControl()->mConnectTime = DWCi_GetTick();
            DWCi_SetMatchStatus(DWC_MATCH_STATE_CL_GT2);
        }
        return;
    }

    if (info->mCookie == 0) {
        DWC_Printf(DWC_DEBUG, "Ignore delayed NN error after cancel.\n");
        return;
    }
    if (DWCi_GetControl()->mIsMeshMaking) {
        DWCi_StopMeshNN(DWCi_GetControl()->mNewNode.mProfileId);
        return;
    }

    error = DWCi_HandleNNResult(result);
    switch (error) {
        case nr_deadbeatpartner:
        case nr_inittimeout:
        case nr_pingtimeout:
            if (!info->mIsChild) {
                DWC_Printf(DWC_MATCH_NN, "Failed %d/%d NN send.\n", info->mUnk1, NN_RETRY_MAX);
                if (error == nr_deadbeatpartner || error == nr_pingtimeout ||
                    (error == nr_inittimeout && info->mUnk1 >= NN_RETRY_MAX)) {
                    DWC_Printf(DWC_MATCH_NN, "Abort NN.\n");
                    NNCancel(DWCi_GetControl()->mNNInfo.mCookie);
                    info->mCookie = 0;
                    if (DWCi_CountNNFailure(address)) {
                        if (!DWCi_CancelPreConnectedClientProcess(DWCi_GetControl()->mNewNode.mProfileId)) {
                            return;
                        }
                    }
                } else {
                    info->mUnk1++;
                    if (DWCi_HandleNNError(DWCi_StartNN(info))) {
                        return;
                    }
                }
            } else {
                DWC_Printf(DWC_MATCH_NN, "Failed %d/%d NN recv.\n", DWCi_GetControl()->mUnk720, NN_RETRY_MAX);
                DWCi_GetControl()->mUnk728 = DWCi_GetTick();
                if (error == nr_deadbeatpartner || error == nr_pingtimeout ||
                    (error == nr_inittimeout && DWCi_GetControl()->mUnk720 >= NN_RETRY_MAX)) {
                    DWC_Printf(DWC_MATCH_NN, "Abort NN.\n");
                    NNCancel(DWCi_GetControl()->mNNInfo.mCookie);
                    info->mCookie = 0;
                    if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_CLIENT || DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_SERVER ||
                        DWCi_CountNNFailure(address)) {
                        DWCi_GetControl()->mUnk720 = 0;
                        DWCi_GetControl()->mUnk724 = 0;
                        DWCi_GetControl()->mUnk728 = 0;
                        if (!DWCi_CancelConnection(DWCi_GetControl()->mNewNode.mProfileId)) {
                            return;
                        }
                    }
                }
            }
            break;
    }
}

// Tells the clients which consoles the server reaches.
BOOL DWCi_SendServerDownQuery(void) {
    int i;
    int num = DWCi_GetControl()->mNodeList.mNodeNum;

    for (i = 1; i < num; i++) {
        DWCNodeInfo* node = DWCi_NodeInfoList_GetNodeInfoForIndex(i);
        u32 bitmap = DWCi_SwapEndian(DWC_GetAIDBitmap());
        u8 command;

        if ((1 << node->mAid) & DWCi_GetControl()->mUnk8B8) {
            command = COMMAND_SVDOWN_KEEP;
        } else {
            command = COMMAND_SVDOWN_QUERY;
        }
        if (DWCi_HandleError(
                DWCi_SendMatchCommand(command, node->mProfileId, node->mPublicIp, node->mPublicPort, &bitmap, 1))) {
            return FALSE;
        }
    }
    DWCi_GetControl()->mUnk756 = 0;
    DWCi_GetControl()->mPollingTime = DWCi_GetTick();
    return TRUE;
}

BOOL DWCi_IsBackupMine(void) {
    DWCNodeInfo* server = DWCi_NodeInfoList_GetNodeInfoForIndex(0);

    if (server == NULL) {
        DWC_Printf(DWC_INFO, "*** DWCi_IsBackupMine. ignored(state=%d)\n", DWCi_GetState(gControl));
        return FALSE;
    }
    return server->mProfileId == DWCi_GetControl()->mProfileId;
}

// This console becomes the server.
void DWCi_SetupGameServer_InterChange(BOOL isNewGroup) {
    int status;

    if (isNewGroup) {
        DWCi_CreateGroupId();
        DWCi_GetOwnNode()->mAid = 0;
        DWCi_GetControl()->mIsLocked = TRUE;
    }

    DWCi_GetControl()->mUnk014 = 2;
    DWCi_SetMatchStatus(DWC_MATCH_STATE_SV_WAITING);
    DWCi_SetRole(DWC_MATCH_ROLE_SERVER);
    DWCi_GetControl()->mReservedProfileId = 0;
    DWCi_GetControl()->mIsReserved = FALSE;
    if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_ANYBODY) {
        status = STATUS_ANYBODY;
    } else if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_FRIENDS) {
        status = STATUS_FRIENDS;
    } else {
        status = STATUS_SERVER;
    }
    if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_CLIENT) {
        DWCi_GetControl()->mMatchType = DWC_MATCH_TYPE_SERVER;
    }
    fn_806C5C10(DWCi_GPSetServerStatus(status));
    DWCi_GetControl()->mResvProfileId = 0;
}

int DWCi_SendServerPolling(BOOL isForced) {
    if (!DWC_IsServerMyself()) {
        return 1;
    }
    if (DWCi_GetControl()->mState == DWC_MATCH_STATE_SV_SYN || DWCi_GetControl()->mState == DWC_MATCH_STATE_SV_SYN_WAIT) {
        return 1;
    }

    if (isForced || DWC_TICKS_TO_MSEC(DWCi_GetTick() - DWCi_GetControl()->mServerPollingTime) > POLLING_INTERVAL) {
        u32 data[3];
        int i;

        data[0] = DWCi_SwapEndian(DWCi_GetControl()->mProfileId);
        data[1] = DWCi_SwapEndian(DWC_GetAIDBitmap());
        data[2] = DWCi_SwapEndian(DWCi_GetControl()->mServerPollingId);
        for (i = 0; i < DWCi_GetControl()->mNodeList.mNodeNum; i++) {
            DWCNodeInfo* node = DWCi_NodeInfoList_GetNodeInfoForIndex(i);

            if (node != DWCi_GetOwnNode() &&
                DWCi_HandleError(
                    DWCi_SendMatchCommand(COMMAND_POLLING, node->mProfileId, node->mPublicIp, node->mPublicPort, data, 3))) {
                return -1;
            }
        }
        DWCi_GetControl()->mServerPollingTime = DWCi_GetTick();
    }
    return 1;
}

BOOL DWCi_ProcessRequestMatch(u8 aid, BOOL suspend, int reply) {
    DWCNodeInfo* server = DWCi_NodeInfoList_GetNodeInfoForIndex(0);
    u8 serverAid = server->mAid;
    u32 oldBitmap = DWCi_GetControl()->mSuspendBitmap;
    u32 bitmap;
    BOOL isSuspended;
    BOOL isCompleted;
    u32 data[4];

    if (suspend) {
        DWCi_GetControl()->mSuspendBitmap |= 1 << aid;
    } else {
        DWCi_GetControl()->mSuspendBitmap &= ~(1 << aid);
    }
    if (oldBitmap != DWCi_GetControl()->mSuspendBitmap) {
        if (aid == serverAid) {
            DWC_Printf(DWC_RECV, "**Server** AID(%u) suspend(%u) bitmap(%u->%u).\n", aid, suspend, oldBitmap,
                        DWCi_GetControl()->mSuspendBitmap);
        }
        DWCi_GPSetServerStatus(STATUS_KEEP);
    }

    bitmap = DWCi_GetControl()->mSuspendBitmap;
    if (!DWCi_IsWaiting()) {
        bitmap &= ~(1 << DWC_GetMyAID());
    }

    isSuspended = DWC_GetSuspendMatch();
    isCompleted = TRUE;
    if ((suspend && isSuspended) == FALSE && (suspend || isSuspended) != FALSE) {
        isCompleted = FALSE;
    }

    if (reply == 1) {
        DWCNodeInfo* node = DWCi_NodeInfoList_GetNodeInfoForAID(aid);
        int dataNum = 2;

        data[0] = DWCi_SwapEndian(DWCi_GetControl()->mProfileId);
        data[1] = DWCi_SwapEndian(1);
        if (isCompleted && DWCi_GetControl()->mIsSuspendSent) {
            data[2] = DWCi_SwapEndian(suspend);
            data[3] = DWCi_SwapEndian(bitmap);
            dataNum = 4;
        }
        if (DWCi_HandleError(DWCi_SendMatchCommand(COMMAND_SUSPEND_MATCH, node->mProfileId, node->mPublicIp, node->mPublicPort,
                                         data, dataNum))) {
            return FALSE;
        }
    }

    if (isCompleted && DWCi_GetControl()->mIsSuspendSent != TRUE) {
        int i;

        DWCi_GetControl()->mIsSuspendSent = TRUE;
        data[0] = DWCi_SwapEndian(DWCi_GetControl()->mProfileId);
        data[1] = DWCi_SwapEndian(1);
        data[2] = DWCi_SwapEndian(suspend);
        data[3] = DWCi_SwapEndian(bitmap);
        for (i = 0; i < DWCi_GetControl()->mNodeList.mNodeNum; i++) {
            DWCNodeInfo* node = DWCi_NodeInfoList_GetNodeInfoForIndex(i);

            if (node != server && DWCi_HandleError(DWCi_SendMatchCommand(COMMAND_SUSPEND_MATCH, node->mProfileId, node->mPublicIp,
                                                               node->mPublicPort, data, 4))) {
                return FALSE;
            }
        }
    }
    return TRUE;
}

// Continues with the search after this console found itself.
BOOL DWCi_StartMatch(void) {
    if (DWCi_GetControl()->mServerBrowser != NULL) {
        ServerBrowserClear(DWCi_GetControl()->mServerBrowser);
    }

    if (DWCi_GetControl()->mUnk8C8) {
        DWCi_SetMatchStatus(DWC_MATCH_STATE_CL_SEARCH_GROUPID_HOST);
    } else if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_ANYBODY) {
        DWCi_SetMatchStatus(DWC_MATCH_STATE_CL_SEARCH_HOST);
    } else if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_FRIENDS) {
        DWCi_SetMatchStatus(DWC_MATCH_STATE_CL_WAIT_RESV);
        if (DWCi_HandleError(DWCi_SendResvCommandToFriend(FALSE, TRUE, 0))) {
            return FALSE;
        }
        return TRUE;
    } else if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_SERVER) {
        DWCi_SetMatchStatus(DWC_MATCH_STATE_SV_WAITING);
        DWCi_GetControl()->mIsConnected = TRUE;
        return TRUE;
    } else if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_CLIENT) {
        if (gpIsBuddy(DWCi_GetControl()->mGpConnection, DWCi_GetControl()->mNewNode.mProfileId)) {
            DWCi_SetMatchStatus(DWC_MATCH_STATE_CL_WAIT_RESV);
            if (DWCi_HandleError(DWCi_SendResvCommand(DWCi_GetControl()->mNewNode.mProfileId, FALSE))) {
                return FALSE;
            }
        }
        return TRUE;
    }

    DWCi_GetControl()->mResvProfileId = 0;
    return DWCi_HandleSBError(DWCi_SBUpdateAsync(DWCi_GetControl()->mResvProfileId)) == 0;
}

static void DWCi_SetSuspendRequest(int suspend, DWCSuspendCallback callback, void* param) {

    DWCi_GetControl()->mIsSuspendSent = FALSE;
    DWCi_GetControl()->mSuspendRequest = suspend;
    DWCi_GetControl()->mSuspendCallback = callback;
    DWCi_GetControl()->mSuspendParam = param;
    DWCi_GetControl()->mSuspendSendTime = 0;
    DWCi_GetControl()->mSuspendTime = DWCi_GetTick();
    DWCi_GetControl()->mIsSuspending = TRUE;
}

BOOL DWCi_RequestSuspendMatchAsync(BOOL suspend, DWCSuspendCallback callback, void* param) {
    if (DWCi_IsError() || gControl == NULL || DWCi_GetRole() == DWC_MATCH_ROLE_NONE ||
        (DWC_GetState() != 4 && DWC_GetState() != 5) || DWCi_GetRole() == DWC_MATCH_ROLE_NONE ||
        (DWCi_GetControl()->mState != DWC_MATCH_STATE_SV_WAITING && DWCi_GetControl()->mState != DWC_MATCH_STATE_CL_WAITING) ||
        callback == NULL || !DWCi_GetControl()->mIsConnected) {
        DWC_Printf(DWC_ERROR, "but ignored.\n");
        return FALSE;
    }

    if (DWCi_GetControl()->mIsSuspending) {
        DWC_Printf(DWC_ERROR, "***<SUSPEND> suspend process(%s) has not ended yet!\n",
                    DWCi_GetControl()->mSuspendRequest ? "TRUE" : "FALSE");
        return FALSE;
    }
    if (suspend != DWCi_GetControl()->mSuspendRequest) {
        DWCi_SetSuspendRequest(suspend, callback, param);
    }
    return TRUE;
}

BOOL DWCi_RequestSuspendMatchProcess(void) {
    int request;
    BOOL isSuspended;

    if (!DWCi_GetControl()->mIsSuspending) {
        return FALSE;
    }
    if (DWCi_GetControl()->mMustRestartSuspend) {
        DWCi_SetSuspendRequest(DWCi_GetControl()->mSuspendRequest, DWCi_GetControl()->mSuspendCallback, DWCi_GetControl()->mSuspendParam);
        DWCi_GetControl()->mMustRestartSuspend = FALSE;
    }

    request = DWCi_GetControl()->mSuspendRequest;
    if (request == SUSPEND_NONE) {
        return FALSE;
    }

    isSuspended = DWC_GetSuspendMatch();
    if ((request && isSuspended) || (!request && !isSuspended)) {
        DWC_Printf(DWC_RECV, "suspend Match(%s) completed!\n", request ? "TRUE" : "FALSE");
        if (DWCi_GetControl()->mSuspendCallback != NULL) {
            DWCi_GetControl()->mSuspendCallback(0, DWCi_GetControl()->mSuspendRequest, DWCi_GetControl()->mSuspendParam);
        }
        qr2_send_statechanged(DWCi_GetControl()->mQr2);
        DWCi_GetControl()->mSuspendRequest = SUSPEND_NONE;
        DWCi_GetControl()->mIsSuspending = FALSE;
        return TRUE;
    }

    DWCi_RequestSuspendMatch(request);
    return TRUE;
}

BOOL DWCi_RequestSuspendMatch(BOOL suspend) {
    if (DWCi_GetRole() == DWC_MATCH_ROLE_SERVER) {
        return DWCi_ProcessRequestMatch(DWCi_GetOwnNode()->mAid, suspend, 0);
    }
    if (DWCi_GetControl()->mState != DWC_MATCH_STATE_CL_WAITING) {
        return TRUE;
    }
    if (DWCi_GetControl()->mIsSuspendSent &&
        DWC_TICKS_TO_MSEC(DWCi_GetTick() - DWCi_GetControl()->mSuspendSendTime) < DWCi_GetControl()->mSuspendRetryTime) {
        return TRUE;
    }

    if (DWC_TICKS_TO_MSEC(DWCi_GetTick() - DWCi_GetControl()->mSuspendSendTime) > SUSPEND_RETRY_TIME) {
        const DWCMatchControl* control = DWCi_GetControl();
        DWCNodeInfo* ownNode = DWCi_NodeInfoList_GetNodeInfoForProfileID(control->mProfileId);
        DWCNodeInfo* server = DWCi_NodeInfoList_GetNodeInfoForIndex(0);
        u32 data[4];

        data[0] = DWCi_SwapEndian(control->mProfileId);
        data[1] = 0;
        data[2] = DWCi_SwapEndian(suspend);
        data[3] = DWCi_SwapEndian(ownNode->mAid);
        if (DWCi_HandleError(DWCi_SendMatchCommand(COMMAND_SUSPEND_MATCH, server->mProfileId, server->mPublicIp,
                                         server->mPublicPort, data, 4))) {
            return FALSE;
        }
        DWCi_GetControl()->mSuspendSendTime = DWCi_GetTick();
        DWCi_GetControl()->mSuspendRetryTime = SUSPEND_RETRY_TIME;
    }
    return TRUE;
}

// TRUE while the clients look for a new server.
BOOL DWCi_IsServerChanging(void) {
    return DWCi_GetControl()->mState == DWC_MATCH_STATE_CL_SVDOWN_1 || DWCi_GetControl()->mState == DWC_MATCH_STATE_CL_SVDOWN_2 ||
           DWCi_GetControl()->mState == DWC_MATCH_STATE_CL_SVDOWN_3;
}

void DWCi_SetMatchStatus(DWCMatchState state) {
    DWCMatchControl* control = DWCi_GetControl();

    if (control->mState != state) {
        DWCMatchState oldState = DWCi_GetControl()->mState;
        s64 oldTime = sStateTime;
        int time;
        int seconds;

        sStateTime = DWCi_GetTick();
        time = DWC_TICKS_TO_MSEC(sStateTime - oldTime);
        seconds = time / 1000;
        time = (time - seconds + 50) / 100;
        DWC_Printf(DWC_INFO, "status changed %s(%d.%d sec) -> %s\n", DWCi_GetStateName(oldState), seconds, time, DWCi_GetStateName(state));
    }
    DWCi_GetControl()->mState = state;
}

BOOL DWCi_IsServerChangeEnabled(void) {
    return DWCi_GetControl()->mConnectionType != 1;
}

void DWCi_NodeInfoList_Clear(void) {
    memset(&DWCi_GetControl()->mNodeList, 0, sizeof(DWCi_GetControl()->mNodeList));
}

int DWCi_NodeInfoList_GetCount(void) {
    return DWCi_GetControl()->mNodeList.mNodeNum;
}

BOOL DWCi_NodeInfoList_RemoveAID(u8 aid) {
    int i;
    int j;

    if (DWCi_GetControl()->mNodeList.mNodeNum == 0) {
        return FALSE;
    }

    for (i = 0; i < DWCi_GetControl()->mNodeList.mNodeNum; i++) {
        if (aid == DWCi_GetControl()->mNodeList.mNodes[i].mAid) {
            break;
        }
    }
    if (i == DWCi_GetControl()->mNodeList.mNodeNum) {
        return FALSE;
    }

    for (j = i; j < DWCi_GetControl()->mNodeList.mNodeNum - 1; j++) {
        DWCi_GetControl()->mNodeList.mNodes[j] = DWCi_GetControl()->mNodeList.mNodes[j + 1];
    }
    DWCi_GetControl()->mNodeList.mNodeNum--;
    return TRUE;
}

BOOL DWCi_NodeInfoList_RemoveProfileID(int profileId) {
    int i;
    int j;

    if (DWCi_GetControl()->mNodeList.mNodeNum == 0) {
        return FALSE;
    }

    for (i = 0; i < DWCi_GetControl()->mNodeList.mNodeNum; i++) {
        if (profileId == DWCi_GetControl()->mNodeList.mNodes[i].mProfileId) {
            break;
        }
    }
    if (i == DWCi_GetControl()->mNodeList.mNodeNum) {
        return FALSE;
    }

    for (j = i; j < DWCi_GetControl()->mNodeList.mNodeNum - 1; j++) {
        DWCi_GetControl()->mNodeList.mNodes[j] = DWCi_GetControl()->mNodeList.mNodes[j + 1];
    }
    DWCi_GetControl()->mNodeList.mNodeNum--;
    return TRUE;
}

DWCNodeInfo* DWCi_NodeInfoList_GetServerNodeInfo(void) {
    if (DWCi_GetControl()->mNodeList.mNodeNum >= 1) {
        return &DWCi_GetControl()->mNodeList.mNodes[0];
    }
    return NULL;
}

DWCNodeInfo* DWCi_NodeInfoList_GetNodeInfoForIndex(int index) {
    if (index < DWCi_GetControl()->mNodeList.mNodeNum) {
        return &DWCi_GetControl()->mNodeList.mNodes[index];
    }
    return NULL;
}

DWCNodeInfo* DWCi_NodeInfoList_GetNodeInfoForProfileID(int profileId) {
    int i;

    for (i = 0; i < DWCi_GetControl()->mNodeList.mNodeNum; i++) {
        if (profileId == DWCi_GetControl()->mNodeList.mNodes[i].mProfileId) {
            return &DWCi_GetControl()->mNodeList.mNodes[i];
        }
    }
    return NULL;
}

DWCNodeInfo* DWCi_NodeInfoList_GetNodeInfoForAID(u8 aid) {
    int i;

    for (i = 0; i < DWCi_GetControl()->mNodeList.mNodeNum; i++) {
        if (aid == DWCi_GetControl()->mNodeList.mNodes[i].mAid) {
            return &DWCi_GetControl()->mNodeList.mNodes[i];
        }
    }
    return NULL;
}

// Time at which this console gives up the server; later for the consoles that joined last.
s64 DWCi_GetNextMeshMakeTryTick(void) {
    DWCNodeInfo* ownNode = DWCi_GetOwnNode();
    s64 time = DWCi_GetTick();
    int connectedNum = 0;
    int ownIndex = 0;

    time += DWC_MSEC_TO_TICKS(3000);
    if (DWCi_GetControl()->mNodeList.mNodeNum > 2) {
        int i;

        for (i = 1; i < DWCi_GetControl()->mNodeList.mNodeNum; i++) {
            DWCNodeInfo* node = DWCi_NodeInfoList_GetNodeInfoForIndex(i);

            if (ownNode == node) {
                ownIndex = i;
            } else {
                DWCi_GetGT2Connection(node->mAid);
                if (DWCi_GetGT2Connection(node->mAid) != NULL) {
                    connectedNum++;
                }
            }
        }
    }
    time += connectedNum * DWC_MSEC_TO_TICKS(3000);
    time += DWC_MSEC_TO_TICKS((DWCi_GetControl()->mNodeList.mNodeNum - 1 - ownIndex) * 6000);
    return time;
}

// Ends the connection between two clients. TRUE if there was one.
BOOL DWCi_StopMeshMaking(void) {
    DWC_Printf(DWC_INFO, "mesh making stat(%d)\n", DWCi_GetControl()->mIsMeshMaking);
    if (!DWCi_GetControl()->mIsMeshMaking) {
        return FALSE;
    }

    DWCi_GetControl()->mIsMeshMaking = FALSE;
    DWCi_GetControl()->mMeshState = DWCi_GetControl()->mState;
    DWC_Printf(DWC_INFO, "temp new node info validity(%d)\n", DWCi_GetControl()->mNewNode.mProfileId != 0 ? 1 : 0);
    if (DWCi_GetControl()->mNewNode.mProfileId != 0) {
        DWC_Printf(DWC_INFO, "stop mesh create.(aid:%2d pid:%u)\n", DWCi_GetControl()->mNewNode.mAid,
                    DWCi_GetControl()->mNewNode.mProfileId);
        DWCi_GetControl()->mMeshNode = DWCi_GetControl()->mNewNode;
    } else {
        memset(&DWCi_GetControl()->mMeshNode, 0, sizeof(DWCi_GetControl()->mMeshNode));
    }

    if (DWCi_GetControl()->mNNInfo.mCookie != 0) {
        NNCancel(DWCi_GetControl()->mNNInfo.mCookie);
        DWCi_GetControl()->mNNInfo.mCookie = 0;
        DWCi_GetControl()->mUnk720 = 0;
        DWCi_GetControl()->mUnk724 = 0;
        DWCi_GetControl()->mUnk728 = 0;
    }

    if (DWCi_GetControl()->mState == DWC_MATCH_STATE_CL_WAIT_RESV || DWCi_GetControl()->mState == DWC_MATCH_STATE_CL_NN ||
        DWCi_GetControl()->mState == DWC_MATCH_STATE_CL_GT2 || DWCi_GetControl()->mState == DWC_MATCH_STATE_SV_OWN_NN ||
        DWCi_GetControl()->mState == DWC_MATCH_STATE_SV_OWN_GT2) {
        if (DWCi_GetControl()->mResvProfileId != 0 && DWCi_HandleError(DWCi_SendCancelReserve())) {
            memset(&DWCi_GetControl()->mNewNode, 0, sizeof(DWCi_GetControl()->mNewNode));
            return TRUE;
        }
        DWCi_GetControl()->mIsReserved = FALSE;
        DWCi_GetControl()->mReservedProfileId = 0;
    }
    memset(&DWCi_GetControl()->mNewNode, 0, sizeof(DWCi_GetControl()->mNewNode));
    return TRUE;
}

static const char* DWCi_GetStateName(DWCMatchState state) {
    static const char* sNames[DWC_MATCH_STATE_NUM] = {
        "DWC_MATCH_STATE_INIT",
        "DWC_MATCH_STATE_CL_WAITING",
        "DWC_MATCH_STATE_CL_SEARCH_HOST",
        "DWC_MATCH_STATE_CL_WAIT_RESV",
        "DWC_MATCH_STATE_CL_SEARCH_EVAL_HOST",
        "DWC_MATCH_STATE_CL_NN",
        "DWC_MATCH_STATE_CL_GT2",
        "DWC_MATCH_STATE_CL_CANCEL_SYN",
        "DWC_MATCH_STATE_CL_SYN",
        "DWC_MATCH_STATE_CL_SVDOWN_1",
        "DWC_MATCH_STATE_CL_SVDOWN_2",
        "DWC_MATCH_STATE_CL_SVDOWN_3",
        "DWC_MATCH_STATE_CL_SEARCH_GROUPID_HOST",
        "DWC_MATCH_STATE_SV_WAITING",
        "DWC_MATCH_STATE_SV_OWN_NN",
        "DWC_MATCH_STATE_SV_OWN_GT2",
        "DWC_MATCH_STATE_SV_WAIT_CL_LINK",
        "DWC_MATCH_STATE_SV_CANCEL_SYN",
        "DWC_MATCH_STATE_SV_CANCEL_SYN_WAIT",
        "DWC_MATCH_STATE_SV_SYN",
        "DWC_MATCH_STATE_SV_SYN_WAIT",
        "DWC_MATCH_STATE_WAIT_CLOSE",
        "DWC_MATCH_STATE_SEARCH_OWN",
        "DWC_MATCH_STATE_SV_SYN_CLOSE_WAIT",
    };

    return sNames[state];
}

BOOL DWCi_IsFullMesh(void) {
    return DWCi_GetControl()->mConnectionType == 2;
}

BOOL DWCi_IsLockedBuddyStatus(const GPBuddyStatus* status) {
    char value[4] = { 0 };

    if (DWC_GetCommonValueString("LCK", value, status->statusString, '/') > 0) {
        return (u8)strtoul(value, NULL, 10);
    }
    return FALSE;
}

void fn_806CD450(int profileId) {
    DWCi_GetControl()->mProfileId = profileId;
}

void fn_806CD460(void) {
    qr2_register_keyA(KEY_PID, "dwc_pid");
    qr2_register_keyA(KEY_MATCH_TYPE, "dwc_mtype");
    qr2_register_keyA(KEY_MATCH_VERSION, "dwc_mver");
    qr2_register_keyA(KEY_EVAL, "dwc_eval");
    qr2_register_keyA(KEY_GROUP_ID, "dwc_groupid");
    qr2_register_keyA(KEY_HOST_STATE, "dwc_hoststate");
    qr2_register_keyA(KEY_SUSPEND, "dwc_suspend");
}

DWCMatchControl* gControl = NULL;

void fn_806CD4E0(void) {
    NNCancel(DWCi_GetControl()->mNNInfo.mCookie);
    if (!sIsInNNCallback) {
        NNFreeNegotiateList();
    } else {
        sMustFreeNN = TRUE;
    }
}
