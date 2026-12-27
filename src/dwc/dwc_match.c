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
// The name is descriptive. fn_806BC860 compares the result of the only try with sbe_dnserror.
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

// The game reads it before the calls in the other arguments of fn_806B4D20. Its name is descriptive.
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
    return fn_806CCF00(DWCi_GetControl()->mProfileId);
}
static BOOL DWCi_CancelConnection(int profileId);
static u8 DWCi_GetAid(int profileId);
static int DWCi_HandleNNError(int result);

static inline u16 DWCi_SwapEndian16(u16 value) {
    return (value >> 8) | (value << 8);
}

static BOOL DWCi_CanCancel(void) {
    if (fn_806A7110()) {
        return FALSE;
    }
    if (gControl == NULL || fn_806B1230() != 4 || DWCi_GetControl()->mIsCanceling) {
        return FALSE;
    }
    return TRUE;
}

// Removed by the linker. Reconstructed from the texts at 0x807BE9D8 and 0x807BEA04; the name and body are not proven.
// Nothing else changes the switch that lets friends see if the match is locked.
BOOL DWC_RegisterMatchStatus(BOOL isRegistered) {
    fn_806A76B0(DWC_DEBUG, "!!DWC_RegisterMatchStatus() was called!!\n");

    if (gControl == NULL || fn_806A7110()) {
        fn_806A76B0(DWC_DEBUG, "But ignored.\n");
        return FALSE;
    }

    DWCi_GetControl()->mUnk908 = isRegistered;
    return TRUE;
}

BOOL fn_806B3160(void) {
    BOOL result;

    if (DWCi_CanCancel()) {
        fn_806C3670();
        result = TRUE;
    } else {
        if (!DWCi_GetControl()->mIsClosingAll) {
            fn_806A76B0(DWC_DEBUG, "Now unable to cancel.\n");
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
    if (fn_806B12F0() &&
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
    fn_806AB920("SCM", number, statusString, '/');
    snprintf(number, sizeof(number), "%u", DWCi_GetEntryNum());
    fn_806AB980("SCN", number, statusString, '/');
    snprintf(number, sizeof(number), "%u", MATCH_VERSION);
    fn_806AB980("VER", number, statusString, '/');
    snprintf(number, sizeof(number), "%u", DWCi_IsServerLocked() ? 1 : 0);
    fn_806AB980("LCK", number, statusString, '/');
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

u8 fn_806B3220(u8 id, const char* name, const int* value) {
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
        fn_806A7400(4, sKeys[id - KEY_USER].mName, 0);
    }
    sKeys[id - KEY_USER].mName = fn_806A72E0(4, strlen(name) + 1);
    if (sKeys[id - KEY_USER].mName == NULL) {
        fn_806B9500(9, -80001);
        return 0;
    }
    strcpy(sKeys[id - KEY_USER].mName, name);
    fn_806A76B0(DWC_DEBUG, "DWC_AddMatchKeyInt: key='%s', value=%d\n", name, *value);
    sKeys[id - KEY_USER].mValue = value;
    qr2_register_keyA(id, sKeys[id - KEY_USER].mName);
    return id;
}

u8 fn_806B3680(u8 id, const char* name, const char* value) {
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
        fn_806A7400(4, sKeys[id - KEY_USER].mName, 0);
    }
    sKeys[id - KEY_USER].mName = fn_806A72E0(4, strlen(name) + 1);
    if (sKeys[id - KEY_USER].mName == NULL) {
        fn_806B9500(9, -80001);
        return 0;
    }
    strcpy(sKeys[id - KEY_USER].mName, name);
    fn_806A76B0(DWC_DEBUG, "DWC_AddMatchKeyString: key='%s' value='%s'\n", name, value);
    sKeys[id - KEY_USER].mValue = value;
    qr2_register_keyA(id, sKeys[id - KEY_USER].mName);
    return id;
}

int fn_806B3AE0(int index, const char* key, int defaultValue) {
    SBServer server;

    if (gControl == NULL || fn_806A7110()) {
        return defaultValue;
    }

    server = ServerBrowserGetServer(DWCi_GetControl()->mServerBrowser, index);
    if (server != NULL) {
        return SBServerGetIntValueA(server, key, defaultValue);
    }
    return defaultValue;
}

const char* fn_806B3B80(int index, const char* key, const char* defaultValue) {
    SBServer server;

    if (gControl == NULL || fn_806A7110()) {
        return defaultValue;
    }

    server = ServerBrowserGetServer(DWCi_GetControl()->mServerBrowser, index);
    if (server != NULL) {
        return SBServerGetStringValueA(server, key, defaultValue);
    }
    return defaultValue;
}

u32 fn_806B3C20(void) {
    if (gControl == NULL) {
        return 0;
    }

    return DWCi_GetControl()->mGroupId;
}

// All consoles of the list count as alive now. The name is descriptive.
static void DWCi_ResetAliveTimes(void) {
    int i;

    for (i = 0; i < DWCi_GetControl()->mNodeList.mNodeNum; i++) {
        fn_806CE700(fn_806CCED0(i)->mAid);
    }
}

BOOL fn_806B3C40(BOOL suspend, DWCSuspendCallback callback, void* param) {
    fn_806A76B0(DWC_DEBUG, "!!DWC_RequestSuspendMatchAsync(%s) was called!!\n", suspend ? "TRUE" : "FALSE");
    return fn_806CC550(suspend, callback, param);
}

// TRUE if this console waits like the others.
static BOOL DWCi_IsWaiting(void) {
    if (fn_806B12F0()) {
        if (DWCi_GetControl()->mState == DWC_MATCH_STATE_SV_WAITING || DWCi_GetControl()->mState == DWC_MATCH_STATE_SEARCH_OWN) {
            return TRUE;
        }
        return FALSE;
    }
    return TRUE;
}

BOOL fn_806B3CC0(void) {
    int isSuspended = -1;
    u32 bitmap;

    if (gControl == NULL) {
        return FALSE;
    }
    if (DWCi_GetRole() == DWC_MATCH_ROLE_NONE) {
        return FALSE;
    }
    if (fn_806B0DE0() == 0) {
        return FALSE;
    }

    bitmap = DWCi_GetControl()->mSuspendBitmap;
    bitmap &= fn_806B0F80();
    if (!DWCi_IsWaiting()) {
        bitmap &= ~(1 << fn_806B0E30());
    }

    if ((bitmap ^ fn_806B0F80()) == 0) {
        isSuspended = TRUE;
    } else if ((bitmap & fn_806B0F80()) == 0) {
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
            fn_806A7400(4, sKeys[i].mName, 0);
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
    fn_806CCB70(DWC_MATCH_STATE_INIT);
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
    fn_806A76B0(DWC_DEBUG, "ServerBrowserLimitUpdate timeout reset.(%s)\n", __FUNCTION__);
    DWCi_GetControl()->mConnectionType = 0;
    memset(&DWCi_GetControl()->mNodeList, 0, sizeof(DWCi_GetControl()->mNodeList));
    memset(&DWCi_GetControl()->mNewNode, 0, sizeof(DWCi_GetControl()->mNewNode));
    DWCi_ClearKeys();
    fn_806BB6C0(0);
}

int fn_806B40C0(int profileId) {
    int error;
    int retry;

    if (DWCi_GetControl()->mQr2 != NULL) {
        fn_806A76B0(DWC_MATCH_NN, "QR2 is already set up.\n");
        return 0;
    }

    for (retry = 0; retry <= QR2_RETRY_MAX; retry++) {
        error = qr2_init_socketA(&DWCi_GetControl()->mQr2, gt2GetSocketSOCKET(*DWCi_GetControl()->mGt2Socket),
                                 gt2GetLocalPort(*DWCi_GetControl()->mGt2Socket), DWCi_GetControl()->mGameName,
                                 DWCi_GetControl()->mSecretKey, 1, 1, fn_806C8DB0, fn_806C9670, fn_806C9680,
                                 fn_806C9690, fn_806C9790, fn_806C97A0, NULL);
        if (error == e_qrnoerror) {
            break;
        }
        qr2_shutdown(DWCi_GetControl()->mQr2);
        DWCi_GetControl()->mQr2 = NULL;
        if (error != e_qrdnserror || retry == QR2_RETRY_MAX) {
            fn_806C6180(error);
            return error;
        }
    }

    DWCi_GetControl()->mQr2Ip = 0;
    DWCi_GetControl()->mQr2Port = 0;
    qr2_register_publicaddress_callback(DWCi_GetControl()->mQr2, fn_806C9810);
    qr2_register_natneg_callback(DWCi_GetControl()->mQr2, fn_806C9880);
    qr2_register_clientmessage_callback(DWCi_GetControl()->mQr2, fn_806C9E60);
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
        return fn_806C5EB0(error);
    } else {
        return fn_806C5C10(error);
    }
}

void fn_806B42B0(int type, u8 maxNodeNum, const char* filter, DWCConnectCallback callback, void* param,
                 DWCNewClientCallback newClientCallback, void* newClientParam, DWCEvalCallback evalCallback,
                 void* evalParam, DWCAttemptCallback attemptCallback, const u8* userData, void* attemptParam) {
    if (sFilter != NULL) {
        fn_806A7400(4, sFilter, 0);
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
        sFilter = fn_806A72E0(4, size);
        if (sFilter == NULL) {
            fn_806B9500(9, -80001);
            return;
        }
        fn_806A9CA0(sFilter, filter, size);
        sFilter[size - 1] = '\0';
    }

    fn_806BBBA0(0, maxNodeNum, callback, param);
    DWCi_GetControl()->mNewClientCallback = newClientCallback;
    DWCi_GetControl()->mNewClientParam = newClientParam;
    DWCi_GetControl()->mEvalCallback = evalCallback;
    DWCi_GetControl()->mEvalParam = evalParam;
    DWCi_GetControl()->mConnectionType = type;
    DWCi_GetControl()->mAttemptCallback = attemptCallback;
    DWCi_SetUserData(userData);
    DWCi_GetControl()->mAttemptParam = attemptParam;
    fn_806CCB70(DWC_MATCH_STATE_SEARCH_OWN);
    DWCi_InitServerBrowser();
    if (DWCi_GetControl()->mServerBrowser == NULL) {
        if (fn_806C5EB0(5)) {
            return;
        }
    }

    fn_806BB440(STATUS_ANYBODY);
    if (DWCi_GetControl()->mQr2 == NULL) {
        if (fn_806B40C0(DWCi_GetControl()->mProfileId)) {
            return;
        }
    } else {
        qr2_send_statechanged(DWCi_GetControl()->mQr2);
    }
    if (fn_806C5EB0(DWCi_SBUpdateAsync(DWCi_GetControl()->mProfileId))) {
        return;
    }
}

static void DWCi_CreateGroupId(void) {
    u32 groupId = DWCi_GetControl()->mProfileId + fn_806ABB70(10000000) + 100000000;

    fn_806A76B0(DWC_INFO, "Create New Group ID:%u\n", groupId);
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

    fn_806BBBA0(1, maxNodeNum, callback, param);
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
    fn_806CCB70(DWC_MATCH_STATE_SEARCH_OWN);
    DWCi_InitServerBrowser();
    if (DWCi_GetControl()->mServerBrowser == NULL) {
        if (fn_806C5EB0(5)) {
            return;
        }
    }

    if (fn_806C5C10(fn_806BB440(STATUS_FRIENDS))) {
        return;
    }
    if (DWCi_GetControl()->mQr2 == NULL) {
        if (fn_806B40C0(DWCi_GetControl()->mProfileId)) {
            return;
        }
    } else {
        qr2_send_statechanged(DWCi_GetControl()->mQr2);
    }
    if (fn_806C5EB0(DWCi_SBUpdateAsync(DWCi_GetControl()->mProfileId))) {
        return;
    }
}

void fn_806B4940(int type, u8 maxNodeNum, DWCConnectCallback callback, void* param,
                 DWCNewClientCallback newClientCallback, void* newClientParam, DWCAttemptCallback attemptCallback,
                 const u8* userData, void* attemptParam) {
    fn_806BBBA0(2, maxNodeNum, callback, param);
    DWCi_GetControl()->mNewClientCallback = newClientCallback;
    DWCi_GetControl()->mNewClientParam = newClientParam;
    DWCi_GetControl()->mConnectionType = type;
    DWCi_GetControl()->mAttemptCallback = attemptCallback;
    DWCi_SetUserData(userData);
    DWCi_GetControl()->mAttemptParam = attemptParam;
    fn_806CCB70(DWC_MATCH_STATE_SEARCH_OWN);
    if (fn_806C5C10(fn_806BB440(STATUS_SERVER))) {
        return;
    }

    DWCi_SetRole(DWC_MATCH_ROLE_SERVER);
    DWCi_GetControl()->mIsLocked = TRUE;
    if (DWCi_GetControl()->mQr2 == NULL && fn_806B40C0(DWCi_GetControl()->mProfileId)) {
        return;
    }
    DWCi_CreateGroupId();
    DWCi_InitServerBrowser();
    qr2_send_statechanged(DWCi_GetControl()->mQr2);
    if (fn_806C5EB0(DWCi_SBUpdateAsync(DWCi_GetControl()->mProfileId))) {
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

void fn_806B4D20(int type, int serverProfileId, DWCConnectCallback callback, void* param,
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

    fn_806BBBA0(3, 0, callback, param);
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
        fn_806A9CA0(DWCi_GetControl()->mUserData, ownNode.mUserData, sizeof(ownNode.mUserData));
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
        fn_806CCB70(DWC_MATCH_STATE_SEARCH_OWN);
    }

    DWCi_InitServerBrowser();
    if (DWCi_GetControl()->mServerBrowser == NULL) {
        if (fn_806C5EB0(5)) {
            return;
        }
    }

    if (fn_806C5C10(fn_806BB440(STATUS_SERVER_CLIENT))) {
        return;
    }
    if (DWCi_GetControl()->mQr2 == NULL) {
        if (fn_806B40C0(DWCi_GetControl()->mProfileId)) {
            return;
        }
    } else {
        qr2_send_statechanged(DWCi_GetControl()->mQr2);
    }

    if (!DWCi_GetControl()->mUnk8C8) {
        if (fn_806C5EB0(DWCi_SBUpdateAsync(DWCi_GetControl()->mProfileId))) {
            return;
        }
    } else {
        qr2_send_statechanged(DWCi_GetControl()->mQr2);
        fn_806CCB70(DWC_MATCH_STATE_CL_WAIT_RESV);
        if (DWCi_HandleError(fn_806C05F0(serverProfileId, FALSE))) {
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
    fn_806BBBA0(3, 0, callback, param);
    DWCi_GetControl()->mUnk8C8 = TRUE;
    DWCi_GetControl()->mGroupId = groupId;
    DWCi_GetControl()->mNewClientCallback = newClientCallback;
    DWCi_GetControl()->mNewClientParam = newClientParam;
    DWCi_GetControl()->mConnectionType = type;
    DWCi_GetControl()->mAttemptCallback = attemptCallback;
    DWCi_SetUserData(userData);
    DWCi_GetControl()->mAttemptParam = attemptParam;
    fn_806CCB70(DWC_MATCH_STATE_SEARCH_OWN);
    DWCi_InitServerBrowser();
    if (DWCi_GetControl()->mServerBrowser == NULL) {
        if (fn_806C5EB0(5)) {
            return;
        }
    }

    if (DWCi_GetControl()->mQr2 == NULL) {
        if (fn_806B40C0(DWCi_GetControl()->mProfileId)) {
            return;
        }
    } else {
        qr2_send_statechanged(DWCi_GetControl()->mQr2);
    }
    if (fn_806C5EB0(DWCi_SBUpdateAsync(DWCi_GetControl()->mProfileId))) {
        return;
    }
}

static void DWCi_ClearNewNode(void) {
    memset(&DWCi_GetControl()->mNewNode, 0, sizeof(DWCi_GetControl()->mNewNode));
}

static void DWCi_StopResending(int command) {
    DWCi_GetControl()->mLastCommand.mCommand = 0xFF;
    DWCi_GetControl()->mLastCommand.mCount = 0;
    fn_806A76B0(DWC_MATCH_NN, "Stop resending command %d.\n", command);
}

// The new server ends the suspend request that the old one did not answer.
static void DWCi_AutoSuspendComplete(void) {
    if (DWCi_GetControl()->mSuspendRequest == TRUE) {
        DWCi_GetControl()->mSuspendBitmap = fn_806B0F80();
    } else {
        DWCi_GetControl()->mSuspendBitmap = 0;
    }
    fn_806A76B0(DWC_INFO, "DWCi_AutoSuspendComplete - suspend is %s.\n",
                DWCi_GetControl()->mSuspendRequest ? "TRUE" : "FALSE");
    if (DWCi_GetControl()->mSuspendCallback != NULL) {
        DWCi_GetControl()->mSuspendCallback(0, DWCi_GetControl()->mSuspendRequest, DWCi_GetControl()->mSuspendParam);
    }
    qr2_send_statechanged(DWCi_GetControl()->mQr2);
    DWCi_GetControl()->mSuspendRequest = SUSPEND_NONE;
    DWCi_GetControl()->mIsSuspending = FALSE;
}

void fn_806B5860(BOOL isMatching) {
    qr2_t qr2;

    if (gControl == NULL || fn_806A7110()) {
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
                        fn_806A76B0(DWC_MATCH_NN, "GroupID Timeout: wait server response %d/%d.\n", DWCi_GetControl()->mResvRetryNum,
                                    DWCi_GetControl()->mResvRetryMax);
                    }
                    DWCi_GetControl()->mResvRetryNum++;
                    if (DWCi_GetControl()->mResvRetryNum > DWCi_GetControl()->mResvRetryMax) {
                        fn_806B9500(25, -80432);
                    } else {
                        fn_806C0C20(0);
                    }
                    return;
                }

                if (fn_806CD150() == TRUE) {
                    fn_806A76B0(DWC_MATCH_NN, "Mesh NN resv timed out.\n");
                    fn_806CCB70(DWC_MATCH_STATE_CL_WAITING);
                    break;
                }

                if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_CLIENT) {
                    if (DWCi_GetControl()->mResvRetryMax != 0) {
                        fn_806A76B0(DWC_MATCH_NN, "Timeout: wait server response %d/%d.\n", DWCi_GetControl()->mResvRetryNum,
                                    DWCi_GetControl()->mResvRetryMax);
                    }
                    DWCi_GetControl()->mResvRetryNum++;
                    if (DWCi_GetControl()->mResvRetryNum > DWCi_GetControl()->mResvRetryMax) {
                        fn_806B9500(25, -80430);
                        return;
                    }
                    if (DWCi_HandleError(fn_806C05F0(DWCi_GetControl()->mNewNode.mProfileId, FALSE))) {
                        return;
                    }
                } else if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_FRIENDS) {
                    fn_806A76B0(DWC_MATCH_NN, "<FRIEND> NN resv(with %u) timed out. Try next server.\n",
                                DWCi_GetControl()->mNewNode.mProfileId);
                    DWCi_ClearNewNode();
                    if (!fn_806C0C20(0)) {
                        return;
                    }
                } else {
                    fn_806A76B0(DWC_MATCH_NN, "NN resv(with %u) timed out. Try next server.\n",
                                DWCi_GetControl()->mNewNode.mProfileId);
                    DWCi_ClearNewNode();
                    if (!fn_806C0C20(0)) {
                        return;
                    }
                }
            }

            if (DWCi_GetControl()->mIsResvDelayed && DWC_TICKS_TO_MSEC(DWCi_GetTick() - DWCi_GetControl()->mResvDelayTime) >= 3000) {
                if (DWCi_HandleError(fn_806C05F0(DWCi_GetControl()->mNewNode.mProfileId, FALSE))) {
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
                    if (fn_806C5EB0(DWCi_SBUpdateAsync(DWCi_GetControl()->mResvProfileId))) {
                        return;
                    }
                    DWCi_GetControl()->mUnk708 = 0;
                }
            }
            break;

        case DWC_MATCH_STATE_CL_GT2:
            if (DWCi_GetControl()->mConnectTime != 0) {
                if (DWC_TICKS_TO_MSEC(DWCi_GetTick() - DWCi_GetControl()->mConnectTime) > 25000) {
                    fn_806A76B0(DWC_MATCH_NN, "Timeout: wait gt2Connect().\n");
                    DWCi_GetControl()->mConnectTime = 0;
                    if (fn_806CD150() == TRUE) {
                        fn_806A76B0(DWC_MATCH_NN, "Mesh NN resv timed out.\n");
                        fn_806CCB70(DWC_MATCH_STATE_CL_WAITING);
                    } else if (!fn_806C1430(DWCi_GetControl()->mNewNode.mProfileId)) {
                        DWCi_ClearNewNode();
                        return;
                    }
                }
            } else if (DWCi_GetControl()->mLastCommand.mCommand == COMMAND_SERVER_ADDRESS &&
                       DWC_TICKS_TO_MSEC(DWCi_GetTick() - DWCi_GetControl()->mLastCommand.mTime) > 6000) {
                fn_806A76B0(DWC_DEBUG, "RTT Timeout with DWC_MATCH_STATE_CL_GT2.\n");
                if (fn_806CD150() == TRUE) {
                    DWCi_StopResending(COMMAND_SERVER_ADDRESS);
                    fn_806A76B0(DWC_MATCH_NN, "Mesh NN resv timed out.\n");
                    fn_806CCB70(DWC_MATCH_STATE_CL_WAITING);
                    break;
                }

                DWCi_GetControl()->mLastCommand.mCount++;
                if (DWCi_GetControl()->mLastCommand.mCount > 5) {
                    DWCi_StopResending(COMMAND_SERVER_ADDRESS);
                    if (!fn_806C1430(DWCi_GetControl()->mNewNode.mProfileId)) {
                        DWCi_ClearNewNode();
                        return;
                    }
                } else if (DWCi_HandleError(fn_806BC860(COMMAND_SERVER_ADDRESS, DWCi_GetControl()->mLastCommand.mProfileId,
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
                fn_806A76B0(DWC_MATCH_NN, "Reservation timeout. Cancel reservation.\n");
                DWCi_GetControl()->mLastCommand.mCommand = 0xFF;
                DWCi_GetControl()->mLastCommand.mCount = 0;
                if (fn_806CD150() == TRUE) {
                    fn_806CCB70(DWC_MATCH_STATE_CL_WAITING);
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
                    fn_806A76B0(DWC_MATCH_NN, "Wait clients connecting timeout.\n");
                    if (!DWCi_CancelConnection(DWCi_GetControl()->mNewNode.mProfileId)) {
                        return;
                    }
                }
            }
            break;

        case DWC_MATCH_STATE_CL_WAITING:
            if (fn_806B1230() == 4 && DWCi_GetControl()->mUnk757 && DWC_TICKS_TO_MSEC(DWCi_GetTick() - DWCi_GetControl()->mPollingTime) > 30000) {
                DWCNodeInfo* server = &DWCi_GetControl()->mNewNode;

                fn_806A76B0(DWC_MATCH_NN, "No data from server %d/%d.\n", DWCi_GetControl()->mUnk756, 5);
                if (DWCi_GetControl()->mUnk756 >= 5) {
                    fn_806A76B0(DWC_MATCH_NN, "Timeout: Connection to server was shut down.\n");
                    if (!fn_806C1430(server->mProfileId)) {
                        return;
                    }
                } else {
                    if (DWCi_HandleError(fn_806BC860(COMMAND_KEEP_ALIVE, server->mProfileId, server->mPublicIp,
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

            fn_806CD150();
            control = DWCi_GetControl();
            control->mUnk8B8 = 0;
            control->mUnk8CC = 0;
            control->mUnk8CD = 0;
            if (!fn_806CB4C0() && fn_806B14D0(fn_806CCED0(0)->mAid) == NULL) {
                fn_806A76B0(DWC_INFO, "[shutdown myself] It doesn't have the GT2 connection with next server.\n");
                fn_806B9500(25, -80431);
                return;
            }

            control->mUnk8B8 |= 1 << DWCi_GetAid(control->mProfileId);
            if (fn_806CB4C0()) {
                if (DWCi_GetControl()->mConnectionType == 1) {
                    fn_806B9500(25, -80431);
                } else {
                    fn_806A76B0(DWC_INFO, "Reserve: I am Next Server!!\n");
                    fn_806CB3A0();
                    fn_806CCB70(DWC_MATCH_STATE_CL_SVDOWN_2);
                    qr2_send_statechanged(DWCi_GetControl()->mQr2);
                    DWCi_GetControl()->mUnk756 = 0;
                    DWCi_GetControl()->mPollingTime = DWCi_GetTick();
                }
            } else {
                qr2_send_statechanged(DWCi_GetControl()->mQr2);
                fn_806CCB70(DWC_MATCH_STATE_CL_SVDOWN_2);
                DWCi_GetControl()->mUnk756 = 0;
                DWCi_GetControl()->mPollingTime = DWCi_GetTick();
            }
            break;
        }

        case DWC_MATCH_STATE_CL_SVDOWN_2:
            if (fn_806CB4C0()) {
                if (DWC_TICKS_TO_MSEC(DWCi_GetTick() - DWCi_GetControl()->mPollingTime) > 5000) {
                    fn_806CB3A0();
                    if (++DWCi_GetControl()->mUnk8CC > 5) {
                        u32 bitmap = ~(DWCi_GetControl()->mUnk8B8 & DWCi_GetControl()->mServerDownBitmap);
                        int i;

                        for (i = 0; i < DWCi_GetControl()->mNodeList.mNodeNum; i++) {
                            DWCNodeInfo* node = fn_806CCED0(i);

                            if (bitmap & (1 << node->mAid)) {
                                fn_806A76B0(DWC_INFO, "**** [SV Changing] shutdown no response host(PID:%u aid:%d)\n",
                                            node->mProfileId, node->mAid);
                                fn_806B1A00(node->mAid);
                            }
                        }
                        DWCi_GetControl()->mUnk8B8 = DWCi_GetControl()->mServerDownBitmap;
                    }
                }
                if ((DWCi_GetControl()->mUnk8B8 ^ DWCi_GetControl()->mServerDownBitmap) == 0) {
                    fn_806CCB70(DWC_MATCH_STATE_CL_SVDOWN_3);
                }
            } else if (DWC_TICKS_TO_MSEC(DWCi_GetTick() - DWCi_GetControl()->mPollingTime) > 60000) {
                fn_806A76B0(DWC_INFO, "Backup message timed out.\n");
                fn_806B9500(25, -80431);
            }
            break;

        case DWC_MATCH_STATE_CL_SVDOWN_3:
            if (fn_806CB4C0()) {
                if (DWCi_GetControl()->mConnectionType == 1) {
                    fn_806B9500(25, -80431);
                } else {
                    fn_806A76B0(DWC_INFO, "Server Down Detected!!\n");
                    fn_806CB550(FALSE);
                    fn_806A76B0(DWC_INFO, "I am New Server!!\n");
                    DWCi_GetControl()->mServerPollingTime = 0;
                    DWCi_ResetAliveTimes();
                    if (DWCi_GetControl()->mSuspendRequest != SUSPEND_NONE) {
                        DWCi_AutoSuspendComplete();
                    }
                    qr2_send_statechanged(DWCi_GetControl()->mQr2);
                }
            } else if (DWC_TICKS_TO_MSEC(DWCi_GetTick() - DWCi_GetControl()->mPollingTime) > 20000) {
                fn_806CCB70(DWC_MATCH_STATE_CL_WAITING);
            }
            break;

        case DWC_MATCH_STATE_CL_SEARCH_GROUPID_HOST:
            if (DWCi_GetControl()->mUnk708 > 0 && DWC_TICKS_TO_MSEC(DWCi_GetTick() - DWCi_GetControl()->mUnk710) > 8000) {
                if (++DWCi_GetControl()->mUnk8C4 > 15) {
                    fn_806B9500(25, -80432);
                } else {
                    fn_806A76B0(DWC_SB_UPDATE, "Retry search host by groupID[%d/%d].\n", DWCi_GetControl()->mUnk8C4, 15);
                    if (fn_806C5EB0(DWCi_SBUpdateAsync(0))) {
                        return;
                    }
                    DWCi_GetControl()->mUnk708 = 0;
                }
            }
            break;
    }

    if ((DWCi_GetControl()->mState == DWC_MATCH_STATE_SV_OWN_NN || DWCi_GetControl()->mState == DWC_MATCH_STATE_CL_NN) &&
        DWCi_GetControl()->mUnk728 != 0 && DWC_TICKS_TO_MSEC(DWCi_GetTick() - DWCi_GetControl()->mUnk728) > 10000) {
        fn_806A76B0(DWC_MATCH_NN, "Timeout : wait NN retry.\n");
        fn_806CA040(nr_deadbeatpartner, 0, NULL, &DWCi_GetControl()->mNNInfo);
    }

    // connect to the other clients
    if (DWCi_GetControl()->mConnectionType == 0 && !DWCi_GetControl()->mIsMeshMaking && DWCi_GetControl()->mState == DWC_MATCH_STATE_CL_WAITING &&
        DWCi_GetControl()->mNextNode.mProfileId == 0 && DWCi_GetControl()->mNodeList.mNodeNum > 2) {
        int i;

        for (i = 1; i < DWCi_GetControl()->mNodeList.mNodeNum; i++) {
            DWCNodeInfo* node = fn_806CCED0(i);

            if (DWCi_GetOwnNode() == node || fn_806B14D0(node->mAid) != NULL) {
                continue;
            }
            if (node->mUnk20 == 0) {
                node->mUnk20 = fn_806CCFA0();
            }
            if (DWCi_GetTick() > node->mUnk20 && node->mNNFailNum <= sUnk) {
                fn_806A76B0(DWC_MATCH_NN, "*** TRY mesh create: aid(%d)\n", node->mAid);
                node->mUnk20 = fn_806CCFA0();
                DWCi_GetControl()->mNewNode = *node;
                DWCi_GetControl()->mIsMeshMaking = TRUE;
                if (DWCi_HandleError(fn_806C05F0(node->mProfileId, FALSE))) {
                    DWCi_GetControl()->mIsMeshMaking = FALSE;
                    DWCi_ClearNewNode();
                } else {
                    DWCi_GetControl()->mMeshState = DWC_MATCH_STATE_INIT;
                    memset(&DWCi_GetControl()->mMeshNode, 0, sizeof(DWCi_GetControl()->mMeshNode));
                    fn_806CCB70(DWC_MATCH_STATE_CL_WAIT_RESV);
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
            fn_806B9500(6, -85010);
            fn_806A76B0(DWC_SB_UPDATE, "ServerBrowserLimitUpdate timeout.\n");
        }
    }

    sMustFreeNN = FALSE;
    sIsInNNCallback = TRUE;
    qr2 = DWCi_GetControl()->mQr2;
    if (qr2 != NULL) {
        qr2_think(qr2);
        // Unmatched: here the game reads qr2->userstatechangerequested and, if that is 0, control->mUnk014, and
        // uses neither. The code that needed them is not known.
    }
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
        fn_806A76B0(DWC_DEBUG, "RTT Timeout with DWCi_MatchProcess.\n");
        fn_806A76B0(DWC_MATCH_NN, "Timeout : Wait prior profileID.\n");
        DWCi_GetControl()->mIsReserved = FALSE;
        DWCi_GetControl()->mReservedProfileId = 0;
        DWCi_GetControl()->mIsClosing = FALSE;
        fn_806C3ED0(1);
    }

    fn_806CC6D0();
    fn_806CB8F0(FALSE);
    if (!fn_806C4B30()) {
        return;
    }
    if (!fn_806C57F0()) {
        return;
    }
}

GT2Bool fn_806B8430(GT2Socket socket, unsigned int ip, unsigned short port, GT2Byte* message, int size) {
    SOCKADDR_IN address;

    if (size == 0 || message == NULL) {
        return GT2False;
    }

    memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = ip;
    address.sin_port = htons(port);

    if ((message[0] == 0xFE && message[1] == 0xFD) || message[0] == '\\') {
        fn_806A76B0(DWC_MATCH_NN, "GT2 Unrecognized : Received QR2 data.\n");
        if (DWCi_GetControl()->mQr2 != NULL) {
            qr2_parse_queryA(DWCi_GetControl()->mQr2, (char*)message, size, (struct sockaddr*)&address);
        } else {
            fn_806A76B0(DWC_MATCH_NN, "  ignore qr2 message.\n");
        }
    } else if (memcmp(message, NNMagicData, NATNEG_MAGIC_LEN) == 0) {
        fn_806A76B0(DWC_MATCH_NN, "GT2 Unrecognized : Received NN data.\n");
        NNProcessData((char*)message, size, &address);
    } else if (message[0] == 0xFE && message[1] == 0xFE) {
        fn_806A76B0(DWC_MATCH_GT2, "GT2 Unrecognized : Not Connected gt2 data.\n");
        return GT2False;
    } else {
        fn_806A76B0(DWC_WARN, "GT2 Unrecognized : Received unrecognized data.\n");
        return GT2False;
    }

    return GT2True;
}

void fn_806B85B0(GT2Socket socket, GT2Connection connection, unsigned int ip, unsigned short port, int latency,
                 GT2Byte* message, int size) {
    int profileId = 0;
    int index;
    GT2Connection* connectionSlot;
    DWCConnectionInfo* info;

    if (gControl != NULL && DWCi_GetControl()->mState == DWC_MATCH_STATE_CL_NN) {
        fn_806A76B0(DWC_MATCH_GT2, "DWCi_GT2ConnectAttemptCallback in DWC_MATCH_STATE_CL_NN\n");
        return;
    }
    if (gControl == NULL || DWCi_GetControl()->mState != DWC_MATCH_STATE_CL_GT2 || DWCi_GetControl()->mIsCanceling) {
        gt2Reject(connection, (GT2Byte*)"Init state", -1);
        fn_806A76B0(DWC_MATCH_GT2, "gt2Reject was called : Init state\n");
        return;
    }

    fn_806A76B0(DWC_MATCH_GT2, "Got DWCi_GT2ConnectAttemptCallback latency(%d) msg(%s)\n", latency, message);
    if (message != NULL && size != 0) {
        profileId = strtoul((char*)message, NULL, 10);
    }
    fn_806A76B0(DWC_MATCH_GT2, "remote PID = %d\n", profileId);

    index = fn_806B15B0();
    if (index == -1) {
        gt2Reject(connection, (GT2Byte*)"Server full", -1);
        fn_806A76B0(DWC_MATCH_GT2, "gt2Reject was called : Server full\n");
        if (fn_806CD150() == 1) {
            DWCi_GetControl()->mLastCommand.mCommand = 0xFF;
            DWCi_GetControl()->mLastCommand.mCount = 0;
            fn_806A76B0(DWC_MATCH_GT2, "Mesh stop.\n");
            fn_806CCB70(DWC_MATCH_STATE_CL_WAITING);
        } else {
            fn_806B9500(6, -87100);
        }
        return;
    }

    if (ip != DWCi_GetControl()->mNewNode.mConnectIp || ntohs(port) != DWCi_GetControl()->mNewNode.mConnectPort) {
        if (profileId == DWCi_GetControl()->mNewNode.mProfileId) {
            fn_806A76B0(DWC_WARN, "gt2Connect() came before NN complete.\n");
            DWCi_GetControl()->mNewNode.mConnectIp = ip;
            DWCi_GetControl()->mNewNode.mConnectPort = ntohs(port);
        } else {
            gt2Reject(connection, (GT2Byte*)"Unknown connect attempt", -1);
            fn_806A76B0(DWC_WARN, "gt2Reject was called : Unknown connect attempt from %s\n",
                        gt2AddressToString(ip, port, NULL));
            return;
        }
    }

    DWCi_GetControl()->mConnectTime = 0;
    if (!gt2Accept(connection, DWCi_GetControl()->mGt2Callbacks)) {
        fn_806A76B0(DWC_WARN, "Unexpected failure to gt2Accept.\n");
        fn_806B9500(6, -80410);
        return;
    }

    fn_806A76B0(DWC_MATCH_GT2, "Accepted connection from %s (latency %d)\n", gt2AddressToString(ip, port, NULL),
                latency);
    DWCi_GetControl()->mLastCommand.mCommand = 0xFF;
    DWCi_GetControl()->mLastCommand.mCount = 0;
    if (!DWCi_GetControl()->mIsMeshMaking && DWCi_GetControl()->mNodeList.mNodeNum == 1) {
        DWCi_GetControl()->mLatency = MIN(latency >> 1, LATENCY_MAX);
    }

    connectionSlot = fn_806B1660(index);
    info = fn_806B1710(index);
    *connectionSlot = connection;
    info->mIndex = index;
    info->mAid = DWCi_GetControl()->mNewNode.mAid;
    info->mProfileId = DWCi_GetControl()->mNewNode.mProfileId;
    fn_806CE700(info->mAid);
    gt2SetConnectionData(connection, info);
    fn_806C1AC0(2);
}

// Gives up the connection to the console. A client goes further back if it has never been connected.
static BOOL DWCi_CancelConnection(int profileId) {
    int level = 2;

    if ((DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_ANYBODY || DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_FRIENDS) &&
        !DWCi_GetControl()->mIsConnected) {
        level = 1;
    }
    return fn_806C10C0(profileId, level);
}

void fn_806B8D60(GT2Connection connection, GT2Result result, GT2Byte* message, int size) {
    int index;
    GT2Connection* connectionSlot;
    DWCConnectionInfo* info;

    fn_806A76B0(DWC_MATCH_GT2, "DWCi_GT2ConnectedCallback(port=%d,result=%d,msg=[%s])\n", gt2GetRemotePort(connection),
                result, message != NULL ? (char*)message : "");
    if (gControl == NULL ||
        (DWCi_GetControl()->mState != DWC_MATCH_STATE_CL_GT2 && DWCi_GetControl()->mState != DWC_MATCH_STATE_SV_OWN_GT2)) {
        fn_806A76B0(DWC_MATCH_GT2, "gt2ConnectedCallback: Already cancel(port=%d,result=%d,msg=[%s]).\n",
                    gt2GetRemotePort(connection), result, message != NULL ? (char*)message : "");
        if (DWCi_GetControl()->mMeshState == DWC_MATCH_STATE_SV_OWN_GT2) {
            fn_806A76B0(DWC_MATCH_GT2, "gt2ConnectedCallback: mesh creating.. go next process.\n");
        } else {
            fn_806A76B0(DWC_MATCH_GT2, "@@@@@ gt2ConnectedCallback: but ignored.\n");
            return;
        }
    }

    if (result != GT2Success) {
        if (message == NULL) {
            message = (GT2Byte*)"";
        }
        fn_806A76B0(DWC_MATCH_GT2, "GT2 connect failed %d: %s\n", result, message);
        if (fn_806CD150() == 1) {
            fn_806A76B0(DWC_MATCH_NN, "Mesh NN resv timed out.\n");
            fn_806CCB70(DWC_MATCH_STATE_CL_WAITING);
            return;
        }
        if (DWCi_GetControl()->mMeshState == DWC_MATCH_STATE_SV_OWN_GT2) {
            DWCi_GetControl()->mMeshState = DWC_MATCH_STATE_INIT;
            memset(&DWCi_GetControl()->mMeshNode, 0, sizeof(DWCi_GetControl()->mMeshNode));
            fn_806A76B0(DWC_MATCH_NN, "Mesh gt2 failed.\n");
            return;
        }
        if (result == GT2DuplicateAddress) {
            return;
        }
        if (result == GT2TimedOut) {
            DWCi_GetControl()->mConnectCount++;
            if (DWCi_GetControl()->mConnectCount > GT2_CONNECT_MAX) {
                fn_806A76B0(DWC_MATCH_GT2, "gt2Connect() retry over.\n");
                DWCi_GetControl()->mConnectCount = 0;
                DWCi_CancelConnection(DWCi_GetControl()->mNewNode.mProfileId);
            } else {
                char number[24];
                GT2Result connectResult;

                fn_806A76B0(DWC_MATCH_GT2, "Retry to gt2Connect.\n");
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
        fn_806A76B0(DWC_MATCH_GT2, "GT2 connected.\n");
        index = fn_806B15B0();
        if (index == -1) {
            fn_806A76B0(DWC_WARN, "Don't continue matching without closing connections!!\n");
            fn_806B9500(6, -87100);
            return;
        }

        connectionSlot = fn_806B1660(index);
        info = fn_806B1710(index);
        *connectionSlot = connection;
        info->mIndex = index;
        if (DWCi_GetControl()->mMeshState != DWC_MATCH_STATE_SV_OWN_GT2) {
            info->mAid = DWCi_GetControl()->mNewNode.mAid;
            info->mProfileId = DWCi_GetControl()->mNewNode.mProfileId;
        } else {
            info->mAid = DWCi_GetControl()->mMeshNode.mAid;
            info->mProfileId = DWCi_GetControl()->mMeshNode.mProfileId;
        }
        fn_806CE700(info->mAid);
        gt2SetConnectionData(connection, info);

        if (DWCi_GetControl()->mState == DWC_MATCH_STATE_SV_OWN_GT2 || DWCi_GetControl()->mMeshState == DWC_MATCH_STATE_SV_OWN_GT2) {
            fn_806C1AC0(0);
        } else {
            fn_806C1AC0(1);
        }
    }
}

void fn_806B9410(GPConnection* connection, int profileId, char* message) {
    u32 data[BUDDY_MESSAGE_SIZE / sizeof(u32)];
    int size;
    int length;

    fn_806A76B0(DWC_MATCH_NN, "<GP> RECV-0x%02x <- [--------:-----] [pid=%u]\n", (u8)message[0], profileId);
    length = strlen(message) - 1;
    if (length == 0) {
        size = 0;
    } else {
        size = fn_806A6E40(message + 1, length, data, sizeof(data));
        if (size == -1 || size % 4 != 0 || size > (int)sizeof(data)) {
            fn_806A76B0(DWC_DEBUG, "Ignore illegal data(%d,%d).\n", length, size);
            return;
        }
        size /= 4;
    }

    fn_806BCD40(message[0], profileId, 0, 0, data, size);
}

static void DWCi_CloseAllConnections(void) {
    DWCi_GetControl()->mIsClosing = TRUE;
    gt2CloseAllConnectionsHard(*DWCi_GetControl()->mGt2Socket);
    DWCi_GetControl()->mIsClosing = FALSE;
}

void fn_806B9500(int error, int code) {
    if (gControl == NULL || error == 0) {
        return;
    }

    DWCi_CloseAllConnections();
    fn_806A7130(error, code);
    fn_806BB440(STATUS_ONLINE);
    DWCi_GetControl()->mConnectCallback(error, FALSE, DWCi_GetControl()->mClientProfileId == 0 ? TRUE : FALSE, DWCi_GetControl()->mUnk014 == 2,
                               fn_806ACCF0(DWCi_GetControl()->mClientProfileId), DWCi_GetControl()->mConnectParam);
    fn_806BBCA0();
}

void fn_806B9740(void) {
    if (fn_806B1230() == 3) {
        DWCi_GetControl()->mMaxNodeNum = 0;
        DWCi_GetControl()->mGroupId = 0;
        qr2_send_statechanged(DWCi_GetControl()->mQr2);
    } else {
        fn_806A76B0(DWC_DEBUG, "DWCi_ClearQR2Key ignored.\n");
    }
}

void fn_806B97B0(u8 aid, u16 type, u32* message) {
    fn_806A76B0(DWC_MATCH_GT2, "Received SYN %d packet from aid %d.\n", type - 2, aid);
    fn_806B9820(aid, type, message);
}

// Reads the description of a console in the SYN and ACK messages.
static void DWCi_ReadNode(u32* message, DWCNodeInfo* node) {
    memset(node, 0, sizeof(*node));
    node->mAid = DWCi_SwapEndian(message[1]) & 0xFF;
    node->mHasPrivateAddress = DWCi_SwapEndian(message[1]) >> 16;
    node->mProfileId = DWCi_SwapEndian(message[2]);
    node->mPublicIp = message[3];
    node->mPrivateIp = message[4];
    node->mPublicPort = DWCi_SwapEndian(message[5]) >> 16;
    node->mPrivatePort = DWCi_SwapEndian(message[5]) & 0xFFFF;
    memcpy(node->mUserData, &message[6], sizeof(node->mUserData));
}

// Bitmap of the consoles that must answer the server
static u32 DWCi_GetClientBitmap(BOOL hasNewNode) {
    u32 bitmap = 0;
    int i;
    int num = DWCi_GetControl()->mNodeList.mNodeNum;

    for (i = 1; i < num; i++) {
        bitmap |= 1 << fn_806CCED0(i)->mAid;
    }
    if (hasNewNode) {
        bitmap |= 1 << DWCi_GetControl()->mNewNode.mAid;
    }
    return bitmap;
}

static void DWCi_SendTypeMatchAck(void) {
    int i;

    if (DWCi_GetRole() != DWC_MATCH_ROLE_SERVER) {
        fn_806A76B0(DWC_MATCH_GT2, "[WARN] DWCi_SendTypeMatchAck: I'm not server!!\n");
        return;
    }

    for (i = 1; i < DWCi_GetControl()->mNodeList.mNodeNum; i++) {
        fn_806C4740(fn_806CCED0(i)->mAid, ACK);
    }
    if (DWCi_GetControl()->mNewNode.mProfileId != 0) {
        fn_806C4740(DWCi_GetControl()->mNewNode.mAid, ACK);
    }
    fn_806CCB70(DWC_MATCH_STATE_SV_SYN_WAIT);
    fn_806A76B0(DWC_MATCH_GT2, "Wait max latency %d msec.\n", DWCi_GetControl()->mLatency);
}

void fn_806B9820(u8 aid, u16 type, u32* message) {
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
                DWCi_ReadNode(message, &node);
                DWCi_GetControl()->mNextNode = node;
                DWCi_GetControl()->mServerPollingId = DWCi_SwapEndian(message[7]);
                DWCi_GetControl()->mClientProfileId = node.mProfileId;
            }

            DWCi_GetControl()->mPollingTime = DWCi_GetControl()->mNodeList.mNodeNum == 1 ? 90000 : DWCi_GetControl()->mNodeList.mNodeNum * 12000;
            fn_806A76B0(DWC_MATCH_GT2, "SYN wait time = %d\n", DWCi_GetControl()->mPollingTime);
            DWCi_GetControl()->mUnk756 = 0;
            fn_806CCB70(DWC_MATCH_STATE_CL_SYN);
            fn_806C4740(aid, SYN_ACK);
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
                    DWCi_GetControl()->mServerPollingId = fn_806ABB70(0xFFFFFFFE) + 1;
                    DWCi_SendTypeMatchAck();
                    DWCi_GetControl()->mUnk754 = 0;
                    DWCi_GetControl()->mUnk788 = DWCi_GetTick();
                }
            } else {
                fn_806C4740(aid, ACK);
            }
            break;
        case ACK: {
            int i;
            int num;
            u32* data;

            if (DWCi_GetControl()->mState != DWC_MATCH_STATE_CL_SYN) {
                return;
            }
            num = DWCi_SwapEndian(message[0]);
            if (num != 0) {
                for (i = 0; i < num; i++) {
                    DWCNodeInfo node;

                    data = &message[(num - 1 - i) * 6];
                    DWCi_ReadNode(data, &node);
                    DWCi_InsertNode(&node);
                }
                data = &message[num * 6];
                DWCi_GetControl()->mServerPollingId = DWCi_SwapEndian(data[1]);
                DWCi_InsertNode(&DWCi_GetControl()->mNewNode);
                memset(&DWCi_GetControl()->mNewNode, 0, sizeof(DWCi_GetControl()->mNewNode));
            } else {
                DWCi_GetControl()->mServerPollingId = DWCi_SwapEndian(message[1]);
            }
            fn_806C1AC0(3);
            break;
        }
    }
}

// Closes the consoles that the server does not see any more. The name is descriptive.
static void DWCi_CheckDeadAid(u32 bitmap) {
    u32 deadBitmap;
    u8 aid;

    deadBitmap = fn_806B0F80();
    deadBitmap = deadBitmap & (deadBitmap ^ bitmap);
    if (deadBitmap != 0) {
        fn_806A76B0(DWC_RECV, "check dead aid: dead aidBitmap is %08x.\n", deadBitmap);
        for (aid = 0; aid < DWC_NODE_MAX; aid++) {
            if (deadBitmap & (1 << aid)) {
                fn_806B1A00(aid);
            }
        }
    }
}

void fn_806BAC80(const u32* data) {
    u32 profileId = DWCi_SwapEndian(data[0]);
    u32 bitmap = DWCi_SwapEndian(data[1]);
    u32 pollingId = DWCi_SwapEndian(data[2]);
    DWCNodeInfo* server;

    fn_806A76B0(DWC_RECV, "Received Polling packet from pid %d(%08x).\n", profileId, bitmap);
    if (fn_806B12F0()) {
        fn_806A76B0(DWC_RECV, "I'm a server. ignore.\n");
        return;
    }
    if (pollingId != DWCi_GetControl()->mServerPollingId) {
        fn_806A76B0(DWC_INFO, "ignore serverPollingUID(%d).\n", pollingId);
        return;
    }
    server = fn_806CCEA0();
    if (server == NULL || server->mProfileId != profileId) {
        fn_806A76B0(DWC_RECV, "command from wrong server. ignore.\n");
        return;
    }

    DWCi_CheckDeadAid(bitmap);
}

BOOL fn_806BAE10(int error, int code, int profileId) {
    if (fn_806B1230() != 4) {
        return FALSE;
    }
    if (DWCi_GetControl()->mUnk014 == 2) {
        fn_806A76B0(DWC_DEBUG, "DWCi_ProcessMatchClosing: SC_SV.\n");
        return TRUE;
    }
    if (error != 0) {
        fn_806B9500(error, code - 80000);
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
        fn_806B9500(25, -80430);
    } else if (DWCi_GetControl()->mState == DWC_MATCH_STATE_CL_WAITING) {
        fn_806A76B0(DWC_MATCH_NN, "Wait prior profileID.\n");
        fn_806CCB70(DWC_MATCH_STATE_WAIT_CLOSE);
        DWCi_GetControl()->mWaitCloseTime = DWCi_GetTick();
    } else {
        fn_806A76B0(DWC_MATCH_NN, "Restart matching immediately.\n");
        fn_806C3ED0(1);
    }

    return TRUE;
}

void fn_806BB3F0(int profileId) {
    if (DWCi_GetControl()->mIsClosing == TRUE) {
        return;
    }

    DWCi_CancelConnection(profileId);
}

GPResult fn_806BB440(int status) {
    char statusString[39];  // 37 to 39 give the same code

    DWCi_MakeStatusString(statusString);
    return fn_806ACE00(status, statusString, NULL);
}

void fn_806BB5E0(void) {
    gControl = NULL;
    sStateTime = DWCi_GetTick();
    if (sFilter != NULL) {
        fn_806A7400(4, sFilter, 0);
        sFilter = NULL;
    }
    DWCi_ClearKeys();
}

BOOL fn_806BB6A0(void) {
    return !gControl;
}

void fn_806BB6C0(int level) {
    DWCi_GetControl()->mConnectCount = 0;
    DWCi_GetControl()->mUnk720 = 0;
    DWCi_GetControl()->mCookieBase = fn_806ABB70(0x10000);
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
            fn_806CCB70(DWC_MATCH_STATE_SV_WAITING);
        } else if (DWCi_GetRole() == DWC_MATCH_ROLE_CLIENT) {
            fn_806CCB70(DWC_MATCH_STATE_CL_WAITING);
        } else {
            fn_806A76B0(DWC_WARN, "DWCi_ResetMatchParam: Host is Free!\n");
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
            fn_806CCB70(DWC_MATCH_STATE_SEARCH_OWN);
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

void fn_806BBBA0(u8 connectMode, u8 maxNodeNum, DWCConnectCallback callback, void* param) {
    fn_806BB6C0(0);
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

void fn_806BBCA0(void) {
    fn_806A76B0(DWC_MATCH_NN, " Close Match....\n");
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
    fn_806CCB70(DWC_MATCH_STATE_INIT);
    if (sFilter != NULL) {
        fn_806A7400(4, sFilter, 0);
        sFilter = NULL;
    }
    DWCi_ClearKeys();
    DWCi_GetControl()->mMustCloseQr2 = TRUE;
    memset(&DWCi_GetControl()->mNodeList, 0, sizeof(DWCi_GetControl()->mNodeList));
    memset(&DWCi_GetControl()->mNewNode, 0, sizeof(DWCi_GetControl()->mNewNode));
    DWCi_GetControl()->mIsLocked = TRUE;
    fn_806BB440(STATUS_ONLINE);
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
                int random = fn_806ABB70(100);

                hostState = random < ratio ? DWC_MATCH_ROLE_SERVER : DWC_MATCH_ROLE_NONE;
                fn_806A76B0(DWC_MATCH_NN, "ServerSearchRatio=%d %% (next search->%d)\n", ratio, hostState);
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
            fn_806A76B0(DWC_ERROR, "---DWCi_SBUpdateAsync() illegal state %d.\n", DWCi_GetControl()->mState);
            break;
    }

    fn_806A76B0(DWC_MATCH_NN, "ServerBrowserFilter : %s\n", filter);
    ServerBrowserClear(DWCi_GetControl()->mServerBrowser);
    for (i = 0; i < SB_RETRY_MAX; i++) {
        error = ServerBrowserLimitUpdateA(DWCi_GetControl()->mServerBrowser, async, SBFalse, fields, fieldNum, filter,
                                          DWCi_GetControl()->mState == DWC_MATCH_STATE_SEARCH_OWN ? 1 : 6);
        if (error != sbe_dnserror) {
            break;
        }
        fn_806A76B0(DWC_SB_UPDATE, "Retry\n");
    }
    if (error == sbe_noerror) {
        DWCi_GetControl()->mSearchTimeout = DWCi_GetTick() + DWC_MSEC_TO_TICKS(SEARCH_TIMEOUT);
        fn_806A76B0(DWC_DEBUG, "ServerBrowserLimitUpdate timeout set.(%s)\n", __FUNCTION__);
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
        if (fn_806C5EB0(ServerBrowserSendNatNegotiateCookieToServerA(DWCi_GetControl()->mServerBrowser, gt2AddressToString(info->mIp, 0, NULL), info->mPort,
                                    info->mCookie))) {
            return ne_socketerror;
        }
        fn_806A76B0(DWC_MATCH_NN, "Send NN cookie = %x.\n", info->mCookie);
    }
    for (i = 0; i < NN_BEGIN_MAX; i++) {
        error = NNBeginNegotiationWithSocket(gt2GetSocketSOCKET(*DWCi_GetControl()->mGt2Socket), info->mCookie,
                                             info->mIsChild, fn_806CA020, fn_806CA040, info);
        if (error != ne_dnserror) {
            break;
        }
        fn_806A76B0(DWC_DEBUG, " dns error occurs when NatNegotiation begin... retry\n");
    }
    return error;
}

// Starts to connect to the console.
NegotiateError fn_806BC4C0(BOOL isChild, int cookie, DWCNodeInfo* node) {
    BOOL needNN;
    NegotiateError error = ne_noerror;

    NNCancel(DWCi_GetControl()->mNNInfo.mCookie);
    if (!isChild) {
        cookie = (DWCi_GetControl()->mProfileId & 0xFFFF) | (DWCi_GetControl()->mCookieBase << 16);
        if (node->mHasPrivateAddress) {
            if (node->mPublicIp == ServerBrowserGetMyPublicIPAddr(DWCi_GetControl()->mServerBrowser)) {
                fn_806A76B0(DWC_MATCH_NN, "Server[%u] is behind same NAT as me.\n", node->mProfileId);
                needNN = FALSE;
                node->mConnectIp = node->mPrivateIp;
                node->mConnectPort = node->mPrivatePort;
            } else {
                fn_806A76B0(DWC_MATCH_NN, "Server[%u] is behind NAT.\n", node->mProfileId);
                needNN = TRUE;
            }
        } else if (DWCi_IsPrivateAddress(SONtoHl(SOGetHostID()))) {
            fn_806A76B0(DWC_MATCH_NN, "Server[%u] is not behind NAT. But I'm behind NAT.\n", node->mProfileId);
            needNN = TRUE;
        } else {
            fn_806A76B0(DWC_MATCH_NN, "Both I and Server[%u] are not behind NAT.\n", node->mProfileId);
            needNN = FALSE;
            node->mConnectIp = node->mPublicIp;
            node->mConnectPort = node->mPublicPort;
        }

        if (needNN) {
            DWCi_GetControl()->mCookieBase = fn_806ABB70(0x10000);
            DWCi_GetControl()->mNNInfo.mCookie = cookie;
        } else {
            u32 data[2];
            int sendError;

            data[0] = SOGetHostID();
            data[1] = DWCi_SwapEndian(gt2GetLocalPort(*DWCi_GetControl()->mGt2Socket));
            sendError = fn_806BC860(COMMAND_SERVER_ADDRESS, node->mProfileId, node->mPublicIp, node->mPublicPort, data,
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
        fn_806CA040(nr_success, gt2GetSocketSOCKET(*DWCi_GetControl()->mGt2Socket), NULL, &DWCi_GetControl()->mNNInfo);
        DWCi_GetControl()->mConnectTime = 0;
    }
    return error;
}

static BOOL DWCi_IsConnectedNode(int profileId) {
    if (fn_806B1680(profileId, TRUE) == NULL) {
        return FALSE;
    }
    return fn_806CCF00(profileId) != NULL;
}

static void DWCi_SetCommand(MatchCommandData* message, u8 command, const u32* data, int dataNum) {
    if (data != NULL && dataNum != 0) {
        fn_806A9CA0(message->mData, data, dataNum * sizeof(u32));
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
    fn_806A76B0(DWC_MATCH_NN, "<GT2> SEND-0x%02x -> [--------:-----] [pid=%u]\n", command, profileId);
    fn_806CE750(fn_806B0E30(), node->mAid, &message, message.mSize + COMMAND_HEADER_SIZE, FALSE);
    return 0;
}

static GPResult DWCi_SendBuddyCommand(GPConnection* connection, u8 command, int profileId, const char* data) {
    char message[BUDDY_MESSAGE_SIZE];
    int length = snprintf(message, sizeof(message), "%s%dv%s", "GPCM", MATCH_VERSION, "MAT");
    char* body;
    int dataLength;
    GPResult result;

    message[length] = command;
    body = message + 1 + length;
    body[0] = '\0';
    dataLength = strlen(data);
    fn_806A9CA0(body, data, dataLength);
    body[dataLength] = '\0';
    result = gpSendBuddyMessageA(connection, profileId, message);
    fn_806A76B0(DWC_MATCH_NN, "<GP> SEND-0x%02x -> [--------:-----] [pid=%u]\n", command, profileId);
    return result;
}

static SBError DWCi_SendSBCommand(u8 command, u32 ip, u16 port, const u32* data, int dataNum) {
    MatchCommandData message;
    SBError error;
    int i;

    DWCi_SetCommand(&message, command, data, dataNum);
    fn_806A76B0(DWC_MATCH_NN, "<SB> SEND-0x%02x -> [%08x:%d] [pid=--------]\n", command, ip, port);
    for (i = 0; i < SB_RETRY_MAX; i++) {
        error = ServerBrowserSendMessageToServerA(DWCi_GetControl()->mServerBrowser, gt2AddressToString(ip, 0, NULL), port, (const char*)&message,
                           message.mSize + COMMAND_HEADER_SIZE);
        if (error != sbe_dnserror) {
            break;
        }
    }
    return error;
}

int fn_806BC860(u8 command, int profileId, u32 ip, u16 port, const u32* data, int dataNum) {
    int error;

    if (DWCi_IsConnectedNode(profileId)) {
        fn_806A76B0(DWC_DEBUG, "SEND GT2 MSG TO PID:%u\n", profileId);
        error = DWCi_SendGT2Command(fn_806CCF00(profileId), command, profileId, data, dataNum);
    } else if (gpIsBuddy(DWCi_GetControl()->mGpConnection, profileId)) {
        char text[BUDDY_MESSAGE_SIZE];
        int length = 0;

        fn_806A76B0(DWC_DEBUG, "SEND BUDDY MSG TO PID:%u\n", profileId);
        if (data != NULL && dataNum != 0) {
            length = fn_806A6CA0(data, dataNum * sizeof(u32), text, sizeof(text));
        }
        text[length] = '\0';
        error = DWCi_SendBuddyCommand(DWCi_GetControl()->mGpConnection, command, profileId, text);
    } else {
        if (ip == 0) {
            DWCNodeInfo* node = fn_806CCF00(profileId);

            ip = node->mPublicIp;
            port = node->mPublicPort;
            fn_806A76B0(DWC_DEBUG, "FROM BM but peer is not buddy.\n");
        }
        fn_806A76B0(DWC_DEBUG, "SEND SB MSG TO IP/PORT:(%08x:%d)\n", ip, port);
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
            fn_806A9CA0(DWCi_GetControl()->mLastCommand.mData, data, dataNum * sizeof(u32));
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
    fn_806A76B0(DWC_DEBUG, "DWCi_TempNewNodeInfo_Clear()\n");
    memset(&DWCi_GetControl()->mNewNode, 0, sizeof(DWCi_GetControl()->mNewNode));
}

// Handles a command from another console.
BOOL fn_806BCD40(u8 command, int profileId, u32 ip, u16 port, const u32* data, int dataNum) {
    int i;
    int replyNum = 0;

    if (gControl == NULL || DWCi_GetControl()->mState == DWC_MATCH_STATE_INIT) {
        return TRUE;
    }
    if (fn_806B1230() == 4 && DWCi_GetControl()->mState == DWC_MATCH_STATE_CL_WAITING && DWCi_GetControl()->mNodeList.mNodeNum >= 1 &&
        profileId == DWCi_GetControl()->mNodeList.mNodes[0].mProfileId) {
        DWCi_GetControl()->mUnk756 = 0;
        DWCi_GetControl()->mPollingTime = DWCi_GetTick();
    }

    switch (command) {
        case COMMAND_RESERVE: {
            u32 reply[DWC_COMMAND_DATA_MAX];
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

            result = fn_806BFBA0(node.mProfileId, node.mPublicIp, node.mPublicPort, matchType, isGroupId != 0,
                                 connectionType, node.mUserData, isMesh);
            if (result == COMMAND_RESV_OK) {
                DWCNodeInfo* ownNode;

                DWCi_ClearNewNode();
                DWCi_GetControl()->mNewNode = node;
                if (DWCi_HandleError(fn_806C03B0(profileId, ip, port))) {
                    return FALSE;
                }
                if (DWCi_GetControl()->mIsMeshMaking) {
                    DWCi_GetControl()->mNewNode.mAid = fn_806CCF00(DWCi_GetControl()->mNewNode.mProfileId)->mAid;
                }
                if (!DWCi_GetControl()->mIsMeshMaking && DWCi_GetControl()->mUnk014 == 2 &&
                    DWCi_GetControl()->mState != DWC_MATCH_STATE_SV_OWN_NN &&
                    ((DWCi_GetControl()->mMatchType != DWC_MATCH_TYPE_ANYBODY && DWCi_GetControl()->mMatchType != DWC_MATCH_TYPE_FRIENDS) ||
                     DWCi_GetControl()->mIsConnected) &&
                    DWCi_GetControl()->mNewClientCallback != NULL) {
                    DWCi_GetControl()->mNewClientCallback(fn_806ACCF0(profileId), DWCi_GetControl()->mNewClientParam);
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
                fn_806A76B0(DWC_INFO, "Send <DWC_MATCH_COMMAND_RESV_OK> to: [%u]\n", node.mProfileId);
                fn_806A76B0(DWC_INFO, "Send Server AID(%d)\n", ownNode->mAid);
                fn_806A76B0(DWC_INFO, "Send Group ID(%d)\n", DWCi_GetControl()->mGroupId);
                fn_806A76B0(DWC_INFO, "Send Max Entry(%d)\n", DWCi_GetControl()->mMaxNodeNum);
                fn_806A76B0(DWC_INFO, "new client aid: [%u]\n", DWCi_GetControl()->mNewNode.mAid);
                fn_806CCB70(DWC_MATCH_STATE_SV_OWN_NN);
            } else if (result == COMMAND_RESV_DENY) {
                fn_806A76B0(DWC_INFO, "send RESV_DENY. %s\n", DWCi_GetDenyMessage(DWCi_GetControl()->mDenyReason));
                reply[replyNum++] = DWCi_SwapEndian(DWCi_GetControl()->mDenyReason);
            }

            if (result != 0xFF) {
                if (DWCi_HandleError(
                        fn_806BC860(result, node.mProfileId, node.mPublicIp, node.mPublicPort, reply, replyNum))) {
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
                fn_806A76B0(DWC_MATCH_NN, "****** Ignore NN reservation ****** \n");
                break;
            }
            fn_806A76B0(DWC_MATCH_NN, "Succeeded NN reservation.\n");
            if (profileId != DWCi_GetControl()->mResvProfileId) {
                // The game passes no profile id here, although the message asks for one.
                fn_806A76B0(DWC_MATCH_NN, "****** Ignore RESV_OK. from wrong server(%d). ****** \n");
                break;
            }
            if (profileId != DWCi_SwapEndian(data[2])) {
                fn_806A76B0(DWC_MATCH_NN, "****** Ignore RESV_OK. wrong server info. ****** \n");
                break;
            }
            if (DWCi_GetControl()->mResvCheckValue != DWCi_SwapEndian(data[11])) {
                fn_806A76B0(DWC_MATCH_NN, "****** Ignore RESV_OK. wrong resvCheckValue. ****** \n");
                fn_806A76B0(DWC_MATCH_NN, "****** myvalue:%u  wrong value:%u. ****** \n", DWCi_GetControl()->mResvCheckValue,
                            DWCi_SwapEndian(data[11]));
                break;
            }
            if (dataNum >= 14) {
                BOOL isMesh = DWCi_SwapEndian(data[13]) == 1;

                if (isMesh != DWCi_GetControl()->mIsMeshMaking) {
                    fn_806A76B0(DWC_MATCH_NN, "****** Ignore RESV_OK. wrong meshReserve. ****** \n");
                    fn_806A76B0(DWC_MATCH_NN, "****** my(%u) reserved:%s target(%u) reserved:%s. ****** \n",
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
            fn_806A76B0(DWC_DEBUG, "Server IP:%x, port:%d\n", node.mPublicIp, node.mPrivatePort);

            if (DWCi_GetControl()->mUnk014 == 3) {
                DWCi_GetControl()->mGroupId = groupId;
                DWCi_GetControl()->mMaxNodeNum = maxNodeNum;
                fn_806A76B0(DWC_DEBUG, "Recv Server AID:%d\n", node.mAid);
                fn_806A76B0(DWC_RECV, "Recv GroupID:%u.\n", DWCi_GetControl()->mGroupId);
                fn_806A76B0(DWC_RECV, "Recv Max Entry:%d.\n", DWCi_GetControl()->mMaxNodeNum);
                fn_806A76B0(DWC_RECV, "Recv User Data: 0[%d] 1[%d] 2[%d] 3[%d].\n", DWCi_GetControl()->mNewNode.mUserData[0],
                            DWCi_GetControl()->mNewNode.mUserData[1], DWCi_GetControl()->mNewNode.mUserData[2],
                            DWCi_GetControl()->mNewNode.mUserData[3]);
                if (ownNode != NULL) {
                    fn_806A76B0(DWC_RECV, "My AID:%d.\n", ownNode->mAid);
                }
            }

            if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_FRIENDS && DWCi_GetControl()->mEvalCallback != NULL &&
                !DWCi_GetControl()->mIsMeshMaking && !DWCi_GetControl()->mUnk8C8) {
                fn_806CCB70(DWC_MATCH_STATE_CL_SEARCH_EVAL_HOST);
                if (fn_806C5EB0(DWCi_SBUpdateAsync(profileId))) {
                    return FALSE;
                }
            } else {
                fn_806CCB70(DWC_MATCH_STATE_CL_NN);
                if (DWCi_HandleNNError(fn_806BC4C0(FALSE, 0, &DWCi_GetControl()->mNewNode))) {
                    return FALSE;
                }
            }
            break;
        }

        case COMMAND_RESV_DENY:
            if (DWCi_GetControl()->mState == DWC_MATCH_STATE_CL_WAIT_RESV && profileId == DWCi_GetControl()->mResvProfileId) {
                u32 reason;

                fn_806A76B0(DWC_MATCH_NN, "Reservation was denied by %u.\n", profileId);
                reason = DWCi_SwapEndian(data[0]);
                fn_806A76B0(DWC_MATCH_NN, "%s\n", DWCi_GetDenyMessage(reason));
                if (fn_806CD150() == TRUE) {
                    fn_806CCB70(DWC_MATCH_STATE_CL_WAITING);
                    break;
                }
                if (DWCi_GetControl()->mUnk8C8 || DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_CLIENT) {
                    int error = 24;

                    if (reason == DENY_FULL) {
                        error = 12;
                    }
                    fn_806B9500(error, 0);
                    return FALSE;
                }
                return fn_806C0C20(DWCi_GetControl()->mResvProfileId);
            }
            break;

        case COMMAND_RESV_WAIT:
            if (DWCi_GetControl()->mState != DWC_MATCH_STATE_CL_WAIT_RESV) {
                break;
            }
            if (fn_806CD150() == TRUE) {
                fn_806CCB70(DWC_MATCH_STATE_CL_WAITING);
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
                    fn_806CCB70(DWC_MATCH_STATE_CL_SEARCH_HOST);
                    DWCi_GetControl()->mUnk708 = 1;
                    DWCi_GetControl()->mUnk710 = DWCi_GetTick();
                } else if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_FRIENDS) {
                    DWCi_TempNewNodeInfo_Clear();
                    fn_806C0980(TRUE, FALSE, 0);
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
                if (fn_806CD150() == TRUE) {
                    fn_806CCB70(DWC_MATCH_STATE_CL_WAITING);
                    break;
                }
                if (DWCi_GetControl()->mUnk014 == 2 && DWCi_GetControl()->mNewNode.mProfileId != 0 &&
                    fn_806B1680(DWCi_GetControl()->mNewNode.mProfileId, FALSE) != NULL &&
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
            u32 serverIp = data[0];
            u16 serverPort = DWCi_SwapEndian(data[1]);

            if (DWCi_GetControl()->mNewNode.mProfileId == 0) {
                fn_806A76B0(DWC_MATCH_NN, "new node info is invaild. ignore.\n");
                break;
            }
            fn_806A76B0(DWC_MATCH_NN, "NN parent is behind same NAT as me. Received IP %x & port %d\n", serverIp,
                        serverPort);
            if (DWCi_GetControl()->mConnectionType != 2 && DWCi_GetControl()->mUnk014 == 3 && !DWCi_GetControl()->mIsMeshMaking) {
                fn_806A76B0(DWC_MATCH_NN, "I'm client. not in mesh making..ignore.\n");
                break;
            }

            if (DWCi_GetControl()->mState == DWC_MATCH_STATE_CL_WAITING) {
                fn_806CCB70(DWC_MATCH_STATE_CL_NN);
            } else if ((DWCi_GetControl()->mState != DWC_MATCH_STATE_CL_NN && DWCi_GetControl()->mState != DWC_MATCH_STATE_SV_OWN_NN) ||
                       profileId != DWCi_GetControl()->mReservedProfileId) {
                fn_806A76B0(DWC_MATCH_NN, "But already canceled reservation.\n");
                break;
            }

            DWCi_GetControl()->mLastCommand.mCommand = 0xFF;
            address.sin_addr.s_addr = serverIp;
            address.sin_port = htons(serverPort);
            DWCi_GetControl()->mNNInfo.mIsChild = TRUE;
            fn_806CA040(nr_success, gt2GetSocketSOCKET(*DWCi_GetControl()->mGt2Socket), &address, &DWCi_GetControl()->mNNInfo);
            DWCi_GetControl()->mConnectTime = 0;
            break;
        }

        case COMMAND_NEW_PID_AID: {
            u8 aid;
            int clientProfileId;

            if (fn_806CD150() == TRUE) {
                fn_806CCB70(DWC_MATCH_STATE_CL_WAITING);
            }
            if (DWCi_GetControl()->mState != DWC_MATCH_STATE_CL_WAITING || profileId != fn_806CCED0(0)->mProfileId) {
                fn_806A76B0(DWC_DEBUG, "Ignore delayed NEW_PID_AID command.\n");
                break;
            }

            clientProfileId = DWCi_SwapEndian(data[0]);
            aid = DWCi_SwapEndian(data[1]);
            if (DWCi_GetControl()->mNextNode.mProfileId != 0) {
                fn_806A76B0(DWC_DEBUG, "Ignore dup NEW_PID_AID command. I'm waiting pid(%u)..\n",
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
                DWCi_GetControl()->mNewClientCallback(fn_806ACCF0(clientProfileId), DWCi_GetControl()->mNewClientParam);
            }
            fn_806A76B0(DWC_MATCH_NN, "Received new client's profileID = %u & aid = %d.\n", clientProfileId, aid);
            break;
        }

        case COMMAND_LINK_CLS_SUC: {
            DWCNodeInfo* node = fn_806CCED0(DWCi_GetControl()->mNodeList.mNodeNum - 1 - DWCi_GetControl()->mUnk748);

            if (DWCi_GetControl()->mState == DWC_MATCH_STATE_SV_WAIT_CL_LINK && node != NULL && node->mProfileId == DWCi_SwapEndian(data[0])) {
                DWCi_GetControl()->mUnk748++;
                fn_806C1AC0(0);
            } else {
                fn_806A76B0(DWC_MATCH_NN, "Ignore delayed LINK_CLS_SUC command %d.\n", COMMAND_LINK_CLS_SUC);
            }
            break;
        }

        case COMMAND_LINK_CLS_REQ: {
            u8 aid;
            DWCNodeInfo* node;
            int clientProfileId;

            if (DWCi_GetControl()->mState != DWC_MATCH_STATE_CL_WAITING || profileId != DWCi_GetControl()->mNewNode.mProfileId) {
                fn_806A76B0(DWC_DEBUG, "Ignore delayed LINK_CLS_REQ command.\n");
                break;
            }

            node = &DWCi_GetControl()->mNewNode;
            clientProfileId = DWCi_SwapEndian(data[0]);
            aid = DWCi_SwapEndian(data[2]);
            if (fn_806B14D0(aid) != NULL) {
                u32 reply = DWCi_SwapEndian(clientProfileId);

                fn_806A76B0(DWC_MATCH_NN, "Resend command %d for delayed command %d.\n", COMMAND_LINK_CLS_SUC,
                            COMMAND_LINK_CLS_REQ);
                if (DWCi_HandleError(fn_806BC860(COMMAND_LINK_CLS_SUC, profileId, node->mPublicIp, node->mPublicPort,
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
                fn_806A76B0(DWC_DEBUG, "Client IP:%s, port:%d\n", inet_ntoa(address), node->mPublicPort);
                fn_806CCB70(DWC_MATCH_STATE_CL_NN);
                DWCi_GetControl()->mResvTimeout = 0;
                DWCi_GetControl()->mIsResvDelayed = FALSE;
                fn_806BC4C0(FALSE, 0, node);
            }
            break;
        }

        case COMMAND_LINK_CLS_REP: {
            int clientProfileId;
            u8 aid;

            if (DWCi_GetControl()->mState != DWC_MATCH_STATE_CL_WAITING || profileId != fn_806CCEA0()->mProfileId) {
                fn_806A76B0(DWC_DEBUG, "Ignore delayed LINK_CLS_REP command.\n");
                break;
            }

            clientProfileId = DWCi_SwapEndian(data[0]);
            aid = DWCi_SwapEndian(data[1]);
            if (clientProfileId != DWCi_GetControl()->mNewNode.mProfileId || aid != DWCi_GetControl()->mNewNode.mAid) {
                fn_806A76B0(DWC_INFO, "LINK_CLS_REP: recovery aid(%d->%d) and profileid(%d->%d).\n",
                            DWCi_GetControl()->mNewNode.mAid, aid, DWCi_GetControl()->mNewNode.mProfileId, clientProfileId);
                DWCi_GetControl()->mNewNode.mAid = aid;
                DWCi_GetControl()->mNewNode.mProfileId = clientProfileId;
            } else {
                fn_806A76B0(DWC_INFO, "LINK_CLS_REP: client info is valid.\n");
            }
            break;
        }

        case COMMAND_CANCEL:
            if (profileId != DWCi_GetControl()->mNewNode.mProfileId) {
                fn_806A76B0(DWC_DEBUG, "Ignore delayed CANCEL command.\n");
                break;
            }
            fn_806A76B0(DWC_MATCH_NN, "Received cancel command from %u data[0] = %d.\n", profileId, DWCi_SwapEndian(data[0]));
            if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_ANYBODY || DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_FRIENDS) {
                if (!fn_806C1430(profileId)) {
                    return FALSE;
                }
            } else if (DWCi_GetControl()->mUnk014 == 3) {
                DWCi_GetControl()->mClientProfileId = profileId;
                DWCi_CloseAllConnections();
                fn_806C3ED0(0);
            }
            break;

        case COMMAND_CANCEL_SYN:
        case COMMAND_CANCEL_SYN + 1:
        case COMMAND_CANCEL_SYN + 2:
            if (!fn_806C50A0(profileId, command, DWCi_SwapEndian(data[0]))) {
                return FALSE;
            }
            break;

        case COMMAND_CLOSE_CLIENT: {
            DWCNodeInfo* server = fn_806CCEA0();
            u8 isClosing;

            if (server == NULL) {
                fn_806A76B0(DWC_DEBUG, "server node is NULL!!\n");
                return TRUE;
            }
            if (profileId != server->mProfileId) {
                return TRUE;
            }

            fn_806A76B0(DWC_DEBUG, "Close shutdown client.\n");
            isClosing = DWCi_GetControl()->mIsClosing;
            DWCi_GetControl()->mIsClosing = TRUE;
            for (i = 0; i < dataNum; i++) {
                DWCNodeInfo* node = fn_806CCF00(DWCi_SwapEndian(data[i]));

                if (node == NULL && DWCi_GetControl()->mNextNode.mProfileId == (int)DWCi_SwapEndian(data[i])) {
                    fn_806B1A00(DWCi_GetControl()->mNextNode.mAid);
                    DWCi_GetControl()->mNextNode.mProfileId = 0;
                } else if (node != NULL) {
                    fn_806B1A00(node->mAid);
                }
            }
            DWCi_GetControl()->mIsClosing = isClosing;
            break;
        }

        case COMMAND_KEEP_ALIVE:
            if (DWCi_GetControl()->mNewNode.mProfileId != 0 && profileId == DWCi_GetControl()->mNewNode.mProfileId) {
                if (DWCi_HandleError(fn_806BC860(COMMAND_KEEP_ALIVE_ACK, profileId, ip, port, NULL, 0))) {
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

                if (fn_806CB4C0()) {
                    fn_806A76B0(DWC_RECV, "WARN!! SVDOWNQUERY to Next server!!\n");
                    return FALSE;
                }
                ownAid = DWCi_GetAid(DWCi_GetControl()->mProfileId);
                if (ownAid == INVALID_AID) {
                    return FALSE;
                }
                if (DWCi_GetAid(profileId) == INVALID_AID) {
                    fn_806A76B0(DWC_RECV, "already next server downed[%u].\n", profileId);
                    return FALSE;
                }

                if (profileId != fn_806CCED0(0)->mProfileId) {
                    isDown = FALSE;
                } else {
                    isDown = (DWCi_GetControl()->mUnk8B8 & (1 << ownAid)) != 0;
                }
                if (DWCi_HandleError(fn_806BC860(isDown ? COMMAND_SVDOWN_ACK : COMMAND_SVDOWN_NAK, profileId, ip, port,
                                                 NULL, 0))) {
                    return FALSE;
                }
                fn_806A76B0(DWC_RECV, "Send ServerDown is %s:%u.\n", isDown ? "down" : "alive", profileId);
                DWCi_GetControl()->mPollingTime = DWCi_GetTick();
                if (isDown && DWCi_GetControl()->mState == DWC_MATCH_STATE_CL_SVDOWN_2) {
                    fn_806CCB70(DWC_MATCH_STATE_CL_WAITING);
                    DWCi_ResetAliveTimes();
                }
            }
            break;

        case COMMAND_SVDOWN_ACK:
            if (DWCi_GetControl()->mIsConnected) {
                if (fn_806CB4C0()) {
                    u8 aid = DWCi_GetAid(profileId);
                    int error;

                    if (aid == INVALID_AID) {
                        fn_806A76B0(DWC_RECV, "WARN!! idx of PID %u is 0xff.\n", profileId);
                        return FALSE;
                    }
                    DWCi_GetControl()->mUnk8B8 |= 1 << aid;
                    fn_806A76B0(DWC_RECV, "Recv ServerDown State: ACK:%u.\n", profileId);
                    error = fn_806BC860(COMMAND_SVDOWN_ACK, profileId, ip, port, NULL, 0);
                    fn_806A76B0(DWC_RECV, "Send ACK to [%u]: IP:%d Port:%d\n", profileId, ip, port);
                    if (DWCi_HandleError(error)) {
                        fn_806A76B0(DWC_RECV, "Send Failed!\n");
                        return FALSE;
                    }
                } else {
                    fn_806A76B0(DWC_RECV, "Recv ACK From Backup.\n");
                }
            }
            break;

        case COMMAND_SVDOWN_NAK:
            if (DWCi_GetControl()->mIsConnected) {
                if (++DWCi_GetControl()->mUnk8CD > fn_806CCCB0() * 5) {
                    fn_806B0980();
                } else {
                    fn_806A76B0(DWC_RECV, "Recv ServerDown State: NAK:%u.\n", profileId);
                    DWCi_GetControl()->mPollingTime = DWCi_GetTick();
                }
            }
            break;

        case COMMAND_SVDOWN_KEEP:
            if (DWCi_GetControl()->mIsConnected) {
                fn_806A76B0(DWC_RECV, "recv SVDOWN_KEEP.\n");
            }
            break;

        case COMMAND_SEARCH_GROUPID:
            DWCi_SBUpdateAsync(0);
            DWCi_GetControl()->mUnk756 = 0;
            DWCi_GetControl()->mPollingTime = DWCi_GetTick();
            fn_806CCB70(DWC_MATCH_STATE_CL_SEARCH_GROUPID_HOST);
            fn_806A76B0(DWC_RECV, "Retry SB Search.\n");
            break;

        case COMMAND_SUSPEND_MATCH: {
            int fromProfileId = DWCi_SwapEndian(data[0]);
            u8 isFromServer = DWCi_SwapEndian(data[1]);
            u8 suspend = DWCi_SwapEndian(data[2]);

            if (fn_806CCF00(fromProfileId) == NULL) {
                fn_806A76B0(DWC_DEBUG, "Ignore suspend cmd(from [%u] who isn't in list).\n", fromProfileId);
                break;
            }

            if (DWCi_GetRole() == DWC_MATCH_ROLE_SERVER) {
                u8 aid = DWCi_SwapEndian(data[3]);

                if (isFromServer == TRUE) {
                    fn_806A76B0(DWC_DEBUG, "Ignore suspend cmd(from SV[%u],I'm SV).\n", fromProfileId);
                    break;
                }
                fn_806A76B0(DWC_RECV, "Server: AID(%u) suspend(%u).\n", aid, suspend);
                fn_806CBB20(aid, suspend, 1);
            } else if (DWCi_GetRole() == DWC_MATCH_ROLE_CLIENT) {
                if (!isFromServer) {
                    fn_806A76B0(DWC_DEBUG, "Ignore suspend cmd(from CL[%u],I'm CL).\n", fromProfileId);
                    break;
                }
                if (dataNum == 2) {
                    if (DWCi_GetControl()->mIsSuspendSent != TRUE) {
                        DWCi_GetControl()->mIsSuspendSent = TRUE;
                        DWCi_GetControl()->mSuspendRetryTime = 8000;
                        DWCi_GetControl()->mSuspendSendTime = DWCi_GetTick();
                        fn_806A76B0(DWC_DEBUG, "*** DWC_MATCH_COMMAND_SUSPEND_MATCH: get server responce.\n");
                    } else {
                        fn_806A76B0(DWC_DEBUG, "*** DWC_MATCH_COMMAND_SUSPEND_MATCH: It has not completed it yet.\n");
                    }
                } else {
                    u32 bitmap;

                    DWCi_GetControl()->mIsSuspendSent = TRUE;
                    bitmap = DWCi_SwapEndian(data[3]);
                    fn_806A76B0(DWC_RECV, "Client: suspend(%u). Bitmap(%u)\n", suspend, bitmap);
                    DWCi_GetControl()->mSuspendBitmap = bitmap;
                }
            }
            break;
        }

        case COMMAND_POLLING:
            fn_806BAC80(data);
            break;

        default:
            fn_806A76B0(DWC_ERROR, "Received unexpected matching command 0x%02x.\n", command);
            break;
    }
    return TRUE;
}

// TRUE if the console is a member of the match that is not connected yet.
static BOOL DWCi_IsUnconnectedNode(int profileId) {
    DWCNodeInfo* node = fn_806CCF00(profileId);

    if (node == NULL) {
        return FALSE;
    }
    if (node == DWCi_GetOwnNode()) {
        return FALSE;
    }
    return fn_806B14D0(node->mAid) == NULL;
}

u8 fn_806BFBA0(int profileId, u32 qr2Ip, u32 qr2Port, u32 matchType, BOOL isGroupId, u32 connectionType,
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
                            fn_806A76B0(DWC_MATCH_NN, "*** 1-A\n");
                        } else {
                            result = 4;
                            fn_806A76B0(DWC_MATCH_NN, "*** 1-B\n");
                        }
                    } else {
                        result = 4;
                        fn_806A76B0(DWC_MATCH_NN, "*** 2\n");
                    }
                } else if (DWCi_GetControl()->mState == DWC_MATCH_STATE_CL_WAIT_RESV) {
                    DWCNodeInfo* ownNode = DWCi_GetOwnNode();

                    if (profileId == DWCi_GetControl()->mNewNode.mProfileId) {
                        if (ownNode->mProfileId < profileId) {
                            result = 2;
                            DWCi_GetControl()->mLastCommand.mTime = DWCi_GetTick();
                            fn_806A76B0(DWC_MATCH_NN, "*** 3\n");
                        } else {
                            result = 0xFF;
                            fn_806A76B0(DWC_MATCH_NN, "*** 4\n");
                        }
                    } else {
                        result = 4;
                        fn_806A76B0(DWC_MATCH_NN, "*** 5\n");
                    }
                } else {
                    result = 4;
                    fn_806A76B0(DWC_MATCH_NN, "*** 6\n");
                }
            } else {
                result = 3;
                DWCi_GetControl()->mDenyReason = DENY_CLIENT;
            }
            break;
        case DWC_MATCH_ROLE_NONE:
        case DWC_MATCH_ROLE_SERVER:
            result = fn_806BFEA0(profileId, qr2Ip, qr2Port, matchType, isGroupId, connectionType, userData, isMesh);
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
        int friendProfileId = fn_806ACC80(DWCi_GetControl()->mFriendIndices[i]);

        if (friendProfileId > 0 && friendProfileId == profileId) {
            return TRUE;
        }
    }
    return FALSE;
}

u8 fn_806BFEA0(int profileId, u32 qr2Ip, u32 qr2Port, u32 matchType, BOOL isGroupId, u32 connectionType,
                u8* userData, BOOL isMesh) {
    u8 result;
    int connectedNum;
    int maxNum;

    if (DWCi_IsServerLocked()) {
        fn_806A76B0(DWC_DEBUG, "*** this server is locked!!!\n");
        DWCi_GetControl()->mDenyReason = DENY_LOCKED;
        return 3;
    }
    if (isMesh) {
        fn_806A76B0(DWC_DEBUG, "*** illegal mesh reserve command(%u).\n", profileId);
        DWCi_GetControl()->mDenyReason = DENY_MESH;
        return 3;
    }

    if (!isGroupId) {
        if ((matchType == DWC_MATCH_TYPE_ANYBODY && DWCi_GetControl()->mMatchType != DWC_MATCH_TYPE_ANYBODY) ||
            (matchType == DWC_MATCH_TYPE_FRIENDS && DWCi_GetControl()->mMatchType != DWC_MATCH_TYPE_FRIENDS) ||
            (matchType == DWC_MATCH_TYPE_CLIENT && DWCi_GetControl()->mMatchType != DWC_MATCH_TYPE_SERVER)) {
            fn_806A76B0(DWC_MATCH_NN, "*** my match type(%d) resv match type(%d).\n", DWCi_GetControl()->mMatchType, matchType);
            DWCi_GetControl()->mDenyReason = DENY_CONDITION;
            return 3;
        }

        if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_FRIENDS) {
            if (!gpIsBuddy(DWCi_GetControl()->mGpConnection, profileId) || fn_806ACCF0(profileId) == -1) {
                return 0xFF;
            }
            if (!DWCi_IsInFriendList(profileId)) {
                DWCi_GetControl()->mDenyReason = DENY_NOT_IN_LIST;
                fn_806A76B0(DWC_MATCH_NN, "This friend doesn't exist in friendIdxList.\n");
                return 3;
            }
        } else if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_SERVER) {
            if (!gpIsBuddy(DWCi_GetControl()->mGpConnection, profileId) || fn_806ACCF0(profileId) == -1) {
                return 0xFF;
            }
        }
    }

    connectedNum = fn_806B0DE0();
    maxNum = DWCi_GetControl()->mMaxNodeNum + 1;
    if (maxNum == connectedNum) {
        DWCi_GetControl()->mDenyReason = DENY_FULL;
        result = 3;
    } else if (DWCi_GetControl()->mState == DWC_MATCH_STATE_SEARCH_OWN) {
        result = 4;
    } else if (fn_806B3CC0() || DWCi_GetControl()->mIsSuspending) {
        DWCi_GetControl()->mDenyReason = DENY_CLOSED;
        result = 3;
    } else if (connectionType != DWCi_GetControl()->mConnectionType) {
        result = 3;
        fn_806A76B0(DWC_MATCH_NN, "*** my topology(%d) resv topology(%d).\n", DWCi_GetControl()->mConnectionType,
                    connectionType);
        DWCi_GetControl()->mDenyReason = DENY_CONDITION;
    } else if (fn_806CCF00(profileId) != NULL) {
        fn_806A76B0(DWC_MATCH_NN, "*** pid(%u) has already been in list.\n", profileId);
        result = 0xFF;
    } else if ((DWCi_GetControl()->mState != DWC_MATCH_STATE_SV_WAITING &&
                DWCi_GetControl()->mState != DWC_MATCH_STATE_CL_SEARCH_HOST &&
                DWCi_GetControl()->mState != DWC_MATCH_STATE_CL_WAIT_RESV) ||
               (DWCi_GetControl()->mQr2Ip == 0 && DWCi_GetControl()->mQr2Port == 0) || (qr2Ip == 0 && qr2Port == 0)) {
        if (DWCi_GetControl()->mState == DWC_MATCH_STATE_SV_OWN_NN &&
            profileId == DWCi_GetControl()->mReservedProfileId) {
            result = 0xFF;
        } else {
            fn_806A76B0(DWC_MATCH_NN, "please wait: qr2IP:%u qr2Port:%u qr2IPM:%u qr2PortM: %u\n", qr2Ip, qr2Port,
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
            fn_806CB550(TRUE);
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

int fn_806C03B0(int profileId, u32 ip, u16 port) {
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
            DWCNodeInfo* node = fn_806CCED0(i);

            if (ownNode->mProfileId != node->mProfileId) {
                int error = fn_806BC860(COMMAND_NEW_PID_AID, node->mProfileId, node->mPublicIp, node->mPublicPort, data, 2);

                if (error != 0) {
                    return error;
                }
            }
        }
    }
    return 0;
}

int fn_806C05F0(int profileId, BOOL isDelayed) {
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
            fn_806A76B0(DWC_DEBUG, "Delay ResvCommand - qr2IP & qr2Port = 0.\n");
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
    DWCi_GetControl()->mResvCheckValue = fn_806ABB70(0xFFFFFFFE) + 1;
    data[dataNum++] = DWCi_SwapEndian(DWCi_GetControl()->mResvCheckValue);
    data[dataNum++] = DWCi_SwapEndian(DWCi_GetControl()->mIsMeshMaking ? 1 : 0);
    return fn_806BC860(COMMAND_RESERVE, profileId, ip, port, data, dataNum);
}

int fn_806C0980(BOOL isDelayed, BOOL keepIndex, int lastProfileId) {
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
        profileId = fn_806D0060(fn_806AEAF0(),
                                &DWCi_GetControl()->mFriendList[DWCi_GetControl()->mFriendIndices[DWCi_GetControl()->mFriendIndex]]);
        if (profileId != 0 && profileId != -1 &&
            fn_806CFAE0(&DWCi_GetControl()->mFriendList[DWCi_GetControl()->mFriendIndices[DWCi_GetControl()->mFriendIndex]]) &&
            fn_806CCF00(profileId) == NULL) {
            GPBuddyStatus status;
            int index;
            GPResult result;

            result = gpGetBuddyIndex(DWCi_GetControl()->mGpConnection, profileId, &index);
            result |= gpGetBuddyStatus(DWCi_GetControl()->mGpConnection, index, &status);
            if (fn_806CD3E0(&status)) {
                fn_806A76B0(DWC_DEBUG, "this buddy is locked. search next buddy...\n");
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
        return fn_806C05F0(profileId, isDelayed);
    }

    DWCi_GetControl()->mResvTimeout = 3000;
    DWCi_GetControl()->mResvTime = DWCi_GetTick();
    DWCi_GetControl()->mIsResvDelayed = FALSE;
    return 0;
}

BOOL fn_806C0C20(int lastProfileId) {
    DWCi_GetControl()->mResvProfileId = 0;
    DWCi_GetControl()->mUnk750 = 0;
    DWCi_GetControl()->mResvTime = DWCi_GetTick();
    memset(&DWCi_GetControl()->mNewNode, 0, sizeof(DWCi_GetControl()->mNewNode));

    if (DWCi_GetControl()->mUnk8C8) {
        fn_806CCB70(DWC_MATCH_STATE_CL_SEARCH_GROUPID_HOST);
        if (fn_806C5EB0(DWCi_SBUpdateAsync(0))) {
            return FALSE;
        }
    } else if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_ANYBODY) {
        fn_806CCB70(DWC_MATCH_STATE_CL_SEARCH_HOST);
        if (lastProfileId != 0) {
            DWCi_GetControl()->mUnk708 = TRUE;
            DWCi_GetControl()->mUnk710 = DWCi_GetTick();
        } else if (fn_806C5EB0(DWCi_SBUpdateAsync(0))) {
            return FALSE;
        }
    } else if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_FRIENDS) {
        if (DWCi_HandleError(fn_806C0980(TRUE, FALSE, lastProfileId))) {
            return FALSE;
        }
    } else if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_CLIENT) {
        fn_806B9500(6, -80410);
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

    fn_806A76B0(DWC_MATCH_GT2, "Sent CANCEL SYN %d command to %u.\n", type, profileId);
    if (type == 0) {
        clientProfileId = DWCi_SwapEndian(DWCi_GetControl()->mClientProfileId);
    }

    node = fn_806CCF00(profileId);
    if (node == NULL) {
        fn_806A76B0(DWC_MATCH_GT2, "DWCi_NodeInfoList_GetNodeInfoForProfileID is NULL\n");
        return FALSE;
    }
    if (DWCi_HandleError(fn_806BC860(COMMAND_CANCEL_SYN + type, profileId, node->mPublicIp, node->mPublicPort,
                                     &clientProfileId, type == 0 ? 1 : 0))) {
        return FALSE;
    }

    DWCi_GetControl()->mCancelSynTime = DWCi_GetTick();
    return TRUE;
}

BOOL fn_806C10C0(int profileId, int level) {
    if (DWCi_GetControl()->mNewNode.mProfileId != 0) {
        memset(&DWCi_GetControl()->mNewNode, 0, sizeof(DWCi_GetControl()->mNewNode));
    }
    DWCi_GetControl()->mLastCommand.mCommand = 0xFF;
    DWCi_CancelNN();
    DWCi_GetControl()->mResvProfileId = 0;

    if (DWCi_GetRole() == DWC_MATCH_ROLE_SERVER) {
        GT2Connection* connection;
        int i;

        fn_806A76B0(DWC_DEBUG, "DWCi_CancelPreConnectedServerProcess : server\n");
        DWCi_GetControl()->mIsReserved = FALSE;
        DWCi_GetControl()->mReservedProfileId = 0;
        fn_806CCB70(DWC_MATCH_STATE_SV_CANCEL_SYN);
        DWCi_GetControl()->mUnk784 = 0;
        DWCi_GetControl()->mUnk75A = 0;
        DWCi_GetControl()->mClientProfileId = profileId;
        connection = fn_806B1680(profileId, FALSE);
        if (connection != NULL) {
            DWCi_GetControl()->mIsClosing = TRUE;
            gt2CloseConnectionHard(*connection);
            DWCi_GetControl()->mIsClosing = FALSE;
            fn_806CCDB0(profileId);
        } else {
            fn_806CCDB0(profileId);
        }

        for (i = 1; i < DWCi_GetControl()->mNodeList.mNodeNum; i++) {
            if (!DWCi_SendCancelSyn(fn_806CCED0(i)->mProfileId, 0)) {
                return FALSE;
            }
        }
        if (DWCi_GetControl()->mNodeList.mNodeNum == 1) {
            fn_806C3ED0(level);
        }
    } else {
        fn_806A76B0(DWC_DEBUG, "DWCi_CancelPreConnectedServerProcess : client\n");
        fn_806CD150();
    }
    return TRUE;
}

BOOL fn_806C1430(int profileId) {
    BOOL result = TRUE;

    if (DWCi_GetControl()->mUnk8C8 || DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_CLIENT) {
        if (DWCi_GetControl()->mNodeList.mNodeNum > 1) {
            DWCi_CloseAllConnections();
        }
        if (DWCi_GetControl()->mUnk8C8) {
            fn_806B9500(25, -80432);
        } else {
            fn_806B9500(25, -80430);
        }
        return FALSE;
    }

    if (fn_806CD150() == TRUE) {
        return TRUE;
    }
    if (DWCi_GetControl()->mNextNode.mProfileId != 0) {
        fn_806A76B0(DWC_MATCH_NN, "Clear temp new client info.\n");
        DWCi_GetControl()->mNextNode.mProfileId = 0;
    }
    DWCi_CancelNN();

    if ((DWCi_GetControl()->mConnectionType == 2 && DWCi_GetControl()->mUnk757) ||
        (DWCi_GetControl()->mNewNode.mProfileId != 0 && fn_806B1680(DWCi_GetControl()->mNewNode.mProfileId, TRUE) != NULL) ||
        DWCi_GetControl()->mNodeList.mNodeNum > 1) {
        fn_806A76B0(DWC_MATCH_NN, "Close all connection and restart matching.\n");
        if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_SERVER || DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_CLIENT) {
            fn_806A76B0(DWC_WARN, "DWCi_RestartFromTimeout() shouldn't be called.\n");
        } else {
            DWCi_CloseAllConnections();
            fn_806A76B0(DWC_MATCH_NN, "Closed all connections and restart matching.\n");
            fn_806C3ED0(1);
        }
    } else {
        fn_806A76B0(DWC_MATCH_NN, "Cancel and restart client process.\n");
        fn_806CCB70(DWC_MATCH_STATE_CL_WAIT_RESV);
        fn_806A76B0(DWC_MATCH_NN, "Cancel and retry to reserve.\n");
        result = fn_806C0C20(0);
    }
    return result;
}

void fn_806C1AC0(int step) {
    switch (step) {
        case 0:
            if (DWCi_GetControl()->mConnectionType == 2) {
                fn_806C3270();
            } else {
                fn_806C2F70();
            }
            break;
        case 1:
            fn_806CCB70(DWC_MATCH_STATE_CL_WAITING);
            if (DWCi_GetControl()->mUnk014 == 3) {
                DWCi_GetControl()->mClientProfileId = DWCi_GetControl()->mNewNode.mProfileId;
            }
            break;
        case 2:
            fn_806CCB70(DWC_MATCH_STATE_CL_WAITING);
            if (fn_806CD150() == TRUE) {
                fn_806A76B0(DWC_MATCH_NN, "Mesh create completed.\n");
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
                    error = fn_806BC860(COMMAND_LINK_CLS_SUC, DWCi_GetControl()->mNewNode.mProfileId, DWCi_GetControl()->mNewNode.mPublicIp,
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
            fn_806A76B0(DWC_MATCH_NN, "Accepted connectionCompleted matching!\n");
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
                                       fn_806ACCF0(DWCi_GetControl()->mClientProfileId), DWCi_GetControl()->mConnectParam);
            if (DWCi_GetControl()->mUnk014 == 2) {
                if (fn_806C5C10(fn_806BB440(STATUS_KEEP))) {
                    return;
                }
                fn_806CCB70(DWC_MATCH_STATE_SV_WAITING);
            } else {
                fn_806BB440(STATUS_PLAYING);
                fn_806CCB70(DWC_MATCH_STATE_CL_WAITING);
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
        DWCNodeInfo* node = fn_806CCF00(nextNode->mProfileId);

        if (node != NULL) {
            fn_806A76B0(DWC_DEBUG, "*** WARNING *** pid(%u) aid(%d) is in list..close\n", node->mProfileId, node->mAid);
            fn_806B1A00(node->mAid);
        }
        node = fn_806CCF50(nextNode->mAid);
        if (node != NULL) {
            fn_806A76B0(DWC_DEBUG, "*** WARNING *** pid(%u) aid(%d) is in list..close\n", node->mProfileId, node->mAid);
            fn_806B1A00(node->mAid);
        }
        DWCi_AppendNode(nextNode);
        nextNode->mProfileId = 0;
    }
}

BOOL fn_806C2F70(void) {
    BOOL result = FALSE;
    int i;

    if (DWCi_GetControl()->mIsMeshMaking || DWCi_GetControl()->mMeshState == DWC_MATCH_STATE_SV_OWN_GT2) {
        DWCi_GetControl()->mIsReserved = FALSE;
        DWCi_GetControl()->mReservedProfileId = 0;
        fn_806CCB70(DWC_MATCH_STATE_CL_WAITING);
        fn_806CD150();
        fn_806A76B0(DWC_MATCH_NN, "Mesh create completed.\n");
        return FALSE;
    }

    fn_806A76B0(DWC_MATCH_NN, "Tell new client completion of matching.\n");
    DWCi_GetControl()->mIsReserved = FALSE;
    DWCi_GetControl()->mReservedProfileId = 0;
    if (!DWCi_GetControl()->mIsConnected && DWCi_GetControl()->mNodeList.mNodeNum == 1) {
        DWCi_GetControl()->mServerPollingTime = DWCi_GetTick();
    }
    qr2_send_statechanged(DWCi_GetControl()->mQr2);
    if (DWCi_GetControl()->mUnk014 == 2) {
        DWCi_GetControl()->mClientProfileId = DWCi_GetControl()->mNewNode.mProfileId;
    }
    fn_806CCB70(DWC_MATCH_STATE_SV_SYN);
    DWCi_GetControl()->mUnk780 = 0;
    for (i = 1; i < DWCi_GetControl()->mNodeList.mNodeNum; i++) {
        fn_806C4740(fn_806CCED0(i)->mAid, SYN);
    }
    fn_806C4740(DWCi_GetControl()->mNewNode.mAid, SYN);
    if (DWCi_GetControl()->mUnk014 != 2) {
        result = TRUE;
    }
    return result;
}

BOOL fn_806C3270(void) {
    u32 data[16];
    DWCNodeInfo newNode = DWCi_GetControl()->mNewNode;
    DWCNodeInfo* node;
    u8 index;
    int dataNum = 0;
    int nodeNum = DWCi_GetControl()->mNodeList.mNodeNum;

    if (DWCi_GetControl()->mUnk748 < nodeNum - 1) {
        index = nodeNum - 1 - DWCi_GetControl()->mUnk748;
        fn_806A76B0(DWC_MATCH_NN, "Send client-client link request(%d).\n", index);
        fn_806CCB70(DWC_MATCH_STATE_SV_WAIT_CL_LINK);
        node = fn_806CCED0(index);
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
        return fn_806C2F70();
    }

    if (DWCi_GetControl()->mState != DWC_MATCH_STATE_SV_SYN) {
        if (DWCi_HandleError(fn_806BC860(COMMAND_LINK_CLS_REQ, newNode.mProfileId, newNode.mPublicIp,
                                         newNode.mPublicPort, data, dataNum))) {
            return FALSE;
        }
        node = fn_806CCED0(index);
        dataNum = 0;
        data[dataNum++] = DWCi_SwapEndian(newNode.mProfileId);
        data[dataNum++] = DWCi_SwapEndian(newNode.mAid);
        if (DWCi_HandleError(
                fn_806BC860(COMMAND_LINK_CLS_REP, node->mProfileId, node->mPublicIp, node->mPublicPort, data, dataNum))) {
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
    error = fn_806BC860(COMMAND_CANCEL_RESERVE, DWCi_GetControl()->mNewNode.mProfileId, DWCi_GetControl()->mNewNode.mPublicIp,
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
        error = fn_806BC860(COMMAND_CANCEL, DWCi_GetControl()->mReservedProfileId, DWCi_GetControl()->mNewNode.mPublicIp,
                            DWCi_GetControl()->mNewNode.mPublicPort, &data, 1);
        DWCi_GetControl()->mIsReserved = FALSE;
        DWCi_GetControl()->mReservedProfileId = 0;
        memset(&DWCi_GetControl()->mNewNode, 0, sizeof(DWCi_GetControl()->mNewNode));
    }
    return error;
}

static void DWCi_CompleteCancel(void) {
    if (fn_806C5C10(fn_806BB440(STATUS_ONLINE))) {
        return;
    }

    fn_806BBCA0();
    DWCi_GetControl()->mConnectCallback(0, TRUE, DWCi_GetControl()->mClientProfileId == 0 ? TRUE : FALSE,
                               DWCi_GetControl()->mClientProfileId != 0 ? TRUE : DWCi_GetControl()->mUnk014 == 2,
                               fn_806ACCF0(DWCi_GetControl()->mClientProfileId), DWCi_GetControl()->mConnectParam);
    DWCi_GetControl()->mIsCanceling = FALSE;
}

void fn_806C3670(void) {
    BOOL isConnected;

    fn_806A76B0(DWC_DEBUG, "CANCEL! state %d, numHost=%d.\n", DWCi_GetControl()->mState, DWCi_GetControl()->mNodeList.mNodeNum);
    DWCi_GetControl()->mClientProfileId = 0;
    if (DWCi_GetControl()->mState == DWC_MATCH_STATE_SEARCH_OWN) {
        DWCi_CompleteCancel();
        return;
    }

    isConnected = fn_806B15B0() != 0;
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

void fn_806C3ED0(int level) {
    if (level == 0) {
        DWCi_CompleteCancel();
        return;
    }

    fn_806BB6C0(level);
    if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_SERVER || DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_CLIENT) {
        DWCi_GetControl()->mConnectCallback(0, TRUE, DWCi_GetControl()->mClientProfileId == 0 ? TRUE : FALSE, FALSE,
                                   fn_806ACCF0(DWCi_GetControl()->mClientProfileId), DWCi_GetControl()->mConnectParam);
    } else if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_ANYBODY) {
        if (DWCi_GetControl()->mIsConnected) {
            DWCi_GetControl()->mConnectCallback(0, TRUE, DWCi_GetControl()->mClientProfileId == 0 ? TRUE : FALSE, FALSE,
                                       fn_806ACCF0(DWCi_GetControl()->mClientProfileId), DWCi_GetControl()->mConnectParam);
        }
        if (level == 1) {
            DWCi_SetRole(DWC_MATCH_ROLE_NONE);
            fn_806CCB70(DWC_MATCH_STATE_SEARCH_OWN);
            if (fn_806C5EB0(DWCi_SBUpdateAsync(DWCi_GetControl()->mProfileId))) {
                return;
            }
        }
    } else if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_FRIENDS) {
        if (DWCi_GetControl()->mIsConnected) {
            DWCi_GetControl()->mConnectCallback(0, TRUE, DWCi_GetControl()->mClientProfileId == 0 ? TRUE : FALSE, FALSE,
                                       fn_806ACCF0(DWCi_GetControl()->mClientProfileId), DWCi_GetControl()->mConnectParam);
        }
        if (level == 1) {
            DWCi_SetRole(DWC_MATCH_ROLE_NONE);
            DWCi_GetControl()->mUnk8C8 = FALSE;
            fn_806CCB70(DWC_MATCH_STATE_SEARCH_OWN);
            if (fn_806C5EB0(DWCi_SBUpdateAsync(DWCi_GetControl()->mProfileId))) {
                return;
            }
        }
    } else {
        fn_806A76B0(DWC_ERROR, "ERROR - DWCi_RestartFromCancel : matchType %d, level %d\n", DWCi_GetControl()->mUnk014, level);
    }
}

static u8 DWCi_GetAid(int profileId) {
    DWCNodeInfo* node = fn_806CCF00(profileId);

    if (node == NULL) {
        return INVALID_AID;
    }
    return node->mAid;
}

// Closes the connections to all consoles that are not in the bitmap.
BOOL fn_806C4430(u32 bitmap) {
    u32 deadProfileIds[DWC_NODE_MAX];
    int profileIds[DWC_NODE_MAX];
    int deadNum = 0;
    int num = 0;
    BOOL isNewNodeDead = FALSE;
    BOOL result = TRUE;
    int i;

    for (i = 1; i < DWCi_GetControl()->mNodeList.mNodeNum; i++) {
        DWCNodeInfo* node = fn_806CCED0(i);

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
        DWCNodeInfo* node = fn_806CCF00(profileIds[i]);

        if (DWCi_GetControl()->mNewNode.mProfileId != 0 && node == NULL && profileIds[i] == DWCi_GetControl()->mNewNode.mProfileId) {
            node = &DWCi_GetControl()->mNewNode;
        }
        if (node != NULL && DWCi_HandleError(fn_806BC860(COMMAND_CLOSE_CLIENT, profileIds[i], node->mPublicIp,
                                                         node->mPublicPort, deadProfileIds, deadNum))) {
            result = FALSE;
        }
    }

    DWCi_GetControl()->mIsClosing = TRUE;
    if (isNewNodeDead) {
        fn_806B1A00(DWCi_GetControl()->mNewNode.mAid);
        memset(&DWCi_GetControl()->mNewNode, 0, sizeof(DWCi_GetControl()->mNewNode));
    }
    for (i = 0; i < deadNum; i++) {
        u8 aid = DWCi_GetAid(DWCi_SwapEndian(deadProfileIds[i]));

        if (aid != INVALID_AID) {
            fn_806B1A00(aid);
        }
    }
    DWCi_GetControl()->mIsClosing = FALSE;
    return result;
}

void fn_806C4740(u8 aid, u16 type) {
    int size = sizeof(u32);
    u32 data[2];
    u32* message = data;

    fn_806A76B0(DWC_MATCH_GT2, "Sent SYN %d packet to aid %d.\n", type - SYN, aid);
    switch (type) {
        case SYN:
            if (DWCi_GetControl()->mNewNode.mProfileId != 0 && aid == DWCi_GetControl()->mNewNode.mAid) {
                message[0] = DWCi_SwapEndian(1);
            } else {
                const DWCNodeInfo* node;
                u32* buffer;

                size = 7 * sizeof(u32);
                buffer = fn_806A72E0(4, size);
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
                    buffer = fn_806A72E0(4, size);
                    if (buffer == NULL) {
                        return;
                    }
                    index = 1;
                    buffer[0] = DWCi_SwapEndian(num);
                    for (i = 0; i < num; i++) {
                        const DWCNodeInfo* node = fn_806CCED0(i + 1);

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

    fn_806CDAB0(type, aid, message, size);
    if (message != (u32*)data) {
        fn_806A7400(4, message, 0);
    }
    DWCi_GetControl()->mUnk788 = DWCi_GetTick();
}

BOOL fn_806C4B30(void) {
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
                fn_806A76B0(DWC_MATCH_GT2, "Timeout: [SYN] Connection to server was shut down.\n");
                DWCi_GetControl()->mNextNode.mProfileId = 0;
                if (!fn_806C1430(fn_806CCEA0()->mProfileId)) {
                    return FALSE;
                }
            }
            break;
        case DWC_MATCH_STATE_SV_SYN:
            if (time > SYN_TIMEOUT) {
                DWCi_GetControl()->mUnk754++;
                if (DWCi_GetControl()->mUnk754 > SYN_RETRY_MAX) {
                    fn_806A76B0(DWC_MATCH_NN, "Timeout: wait SYN-ACK (aidbitmap 0x%x). Restart matching.\n",
                                DWCi_GetControl()->mUnk780);
                    DWCi_GetControl()->mUnk754 = 0;
                    DWCi_GetControl()->mUnk788 = DWCi_GetTick();
                    if (fn_806C4430(DWCi_GetControl()->mUnk780)) {
                        if (DWCi_GetControl()->mNodeList.mNodeNum > 1 || DWCi_GetControl()->mNewNode.mProfileId != 0) {
                            fn_806A76B0(DWC_DEBUG, "DWCi_ServerSynTimeoutExec: Continue Syn exec.\n");
                            DWCi_GetControl()->mUnk788 = DWCi_GetTick();
                            fn_806CCB70(DWC_MATCH_STATE_SV_SYN_CLOSE_WAIT);
                        } else {
                            fn_806A76B0(DWC_DEBUG, "DWCi_ServerSynTimeoutExec: Restart match.\n");
                            DWCi_CancelConnection(DWCi_GetControl()->mClientProfileId);
                        }
                    }
                } else {
                    DWCNodeInfo* node;

                    fn_806A76B0(DWC_MATCH_NN, "** Timeout: resent SYN-ACK...(%d/%d)\n", DWCi_GetControl()->mUnk754, SYN_RETRY_MAX);
                    for (i = 1; i < DWCi_GetControl()->mNodeList.mNodeNum; i++) {
                        node = fn_806CCED0(i);
                        if (!(DWCi_GetControl()->mUnk780 & (1 << node->mAid))) {
                            fn_806A76B0(DWC_MATCH_NN, "resent SYN-ACK to aid(%d).\n", node->mAid);
                            fn_806C4740(node->mAid, SYN);
                        }
                    }
                    node = &DWCi_GetControl()->mNewNode;
                    if (!(DWCi_GetControl()->mUnk780 & (1 << node->mAid))) {
                        fn_806A76B0(DWC_MATCH_NN, "resent SYN-ACK to aid(%d)(new client).\n", node->mAid);
                        fn_806C4740(node->mAid, SYN);
                    }
                }
            }
            break;
        case DWC_MATCH_STATE_SV_SYN_CLOSE_WAIT:
            if (time > SYN_CLOSE_TIMEOUT) {
                fn_806A76B0(DWC_MATCH_NN, "DWC_MATCH_STATE_SV_SYN_CLOSE_WAIT: send ack command.\n");
                DWCi_SendTypeMatchAck();
            }
            break;
        case DWC_MATCH_STATE_SV_SYN_WAIT:
            if (time > DWCi_GetControl()->mLatency) {
                fn_806C1AC0(3);
            }
            break;
    }
    return TRUE;
}

BOOL fn_806C50A0(int profileId, int command, int clientProfileId) {
    fn_806A76B0(DWC_MATCH_GT2, "Received CANCEL SYN %d command from %u.\n", command - COMMAND_CANCEL_SYN, profileId);
    if (fn_806B1230() != 5) {
        fn_806A76B0(DWC_MATCH_GT2, "Ignore delayed CANCEL SYN.\n");
        return TRUE;
    }

    switch (command) {
        case COMMAND_CANCEL_SYN:
            if (DWCi_GetControl()->mState != DWC_MATCH_STATE_CL_CANCEL_SYN) {
                fn_806CCB70(DWC_MATCH_STATE_CL_CANCEL_SYN);
                DWCi_GetControl()->mClientProfileId = clientProfileId;
                if (DWCi_GetControl()->mNextNode.mProfileId != 0) {
                    fn_806A76B0(DWC_MATCH_NN, "Clear temp new client info.\n");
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
                        if (!DWCi_SendCancelSyn(fn_806CCED0(i)->mProfileId, 2)) {
                            return FALSE;
                        }
                    }
                    fn_806CCB70(DWC_MATCH_STATE_SV_CANCEL_SYN_WAIT);
                    fn_806A76B0(DWC_MATCH_GT2, "Wait max latency %d msec.\n", DWCi_GetControl()->mUnk75A);
                }
            } else if (!DWCi_SendCancelSyn(profileId, 2)) {
                return FALSE;
            }
            break;
        case COMMAND_CANCEL_SYN + 2:
            if (DWCi_GetControl()->mState == DWC_MATCH_STATE_CL_CANCEL_SYN) {
                fn_806C3ED0(2);
            }
            break;
    }
    return TRUE;
}

BOOL fn_806C57F0(void) {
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
                if (!DWCi_SendCancelSyn(fn_806CCED0(0)->mProfileId, 1)) {
                    return FALSE;
                }
            }
            break;
        case DWC_MATCH_STATE_SV_CANCEL_SYN:
            if (time > SYN_TIMEOUT) {
                DWCi_GetControl()->mUnk755++;
                if (DWCi_GetControl()->mUnk755 > SYN_RETRY_MAX) {
                    fn_806A76B0(DWC_MATCH_NN, "Timeout: wait cancel SYN-ACK (aidbitmap 0x%x).\n", DWCi_GetControl()->mUnk784);
                    if (!fn_806C4430(DWCi_GetControl()->mUnk784)) {
                        return FALSE;
                    }
                    if (DWCi_GetControl()->mNodeList.mNodeNum > 1) {
                        DWCi_GetControl()->mUnk755 = 0;
                        DWCi_GetControl()->mCancelSynTime = DWCi_GetTick();
                    } else {
                        fn_806C3ED0(2);
                    }
                } else {
                    for (i = 1; i < DWCi_GetControl()->mNodeList.mNodeNum; i++) {
                        DWCNodeInfo* node = fn_806CCED0(i);

                        if (!(DWCi_GetControl()->mUnk784 & (1 << node->mAid)) && !DWCi_SendCancelSyn(node->mProfileId, 0)) {
                            return FALSE;
                        }
                    }
                }
            }
            break;
        case DWC_MATCH_STATE_SV_CANCEL_SYN_WAIT:
            if (time > DWCi_GetControl()->mUnk75A) {
                fn_806C3ED0(2);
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

    fn_806A76B0(DWC_ERROR, "Match, GP error %d\n", result);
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
    fn_806B9500(error, code - 81000);
    return result;
}

int fn_806C5EB0(int result) {
    int code;
    DWCErrorType error;

    if (result == sbe_noerror) {
        return 0;
    }

    fn_806A76B0(DWC_ERROR, "Match, SB error %d\n", result);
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
    fn_806B9500(error, code - 85000);
    return result;
}

int fn_806C6180(int result) {
    int code;
    DWCErrorType error;

    if (result == e_qrnoerror) {
        return 0;
    }

    fn_806A76B0(DWC_ERROR, "Match, QR2 error %d\n", result);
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

    switch (fn_806B1230()) {
        case 2:
            fn_806AEB10(error, code - 64000);
            break;
        case 4:
            fn_806B9500(error, code - 84000);
            break;
        default:
            fn_806A7130(error, code - 94000);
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

    fn_806A76B0(DWC_ERROR, "Match, GT2 error %d\n", result);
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
        fn_806B9500(error, code - 87000);
    }
    return result;
}

static int DWCi_HandleNNError(int result) {
    int code;
    DWCErrorType error;

    if (result == ne_noerror) {
        return 0;
    }

    fn_806A76B0(DWC_ERROR, "Match, NN error %d\n", result);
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
    fn_806B9500(error, code - 86000);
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

    fn_806A76B0(DWC_MATCH_NN, "SBCallback : reason %d (state = %d)\n", reason, DWCi_GetControl()->mState);
    sIsInBrowserCallback++;

    if (DWCi_GetControl()->mSearchTimeout != 0) {
        if (reason == sbc_updatecomplete || reason == sbc_queryerror) {
            DWCi_GetControl()->mSearchTimeout = 0;
            fn_806A76B0(DWC_DEBUG, "ServerBrowserLimitUpdate timeout reset.(%s)\n", __FUNCTION__);
        } else {
            DWCi_GetControl()->mSearchTimeout = DWCi_GetTick() + DWC_MSEC_TO_TICKS(SEARCH_TIMEOUT);
            fn_806A76B0(DWC_DEBUG, "ServerBrowserLimitUpdate timeout update.(%s)\n", __FUNCTION__);
        }
    }

    switch (reason) {
        case sbc_serveradded:
            fn_806C8700(server);
            break;
        case sbc_updatecomplete:
            DWCi_GetControl()->mSearchTimeout = 0;
            for (i = 0; i < ServerBrowserCount(browser); i++) {
                server = ServerBrowserGetServer(browser, i);
                if (!DWCi_IsServerValid(server)) {
                    ServerBrowserRemoveServer(browser, server);
                    fn_806A76B0(DWC_SB_UPDATE, "Deleted server [%d].\n", i);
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
                        fn_806A9CA0(node.mUserData, DWCi_GetControl()->mUserData, sizeof(node.mUserData));

                        if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_ANYBODY) {
                            DWCi_InsertNode(&node);
                            fn_806CC020();
                        } else if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_FRIENDS) {
                            DWCi_InsertNode(&node);
                            fn_806CC020();
                        } else if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_SERVER) {
                            node.mAid = DWCi_GetNewAid();
                            DWCi_InsertNode(&node);
                            fn_806CC020();
                        } else if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_CLIENT) {
                            DWCi_InsertNode(&node);
                            fn_806CC020();
                        }
                    } else {
                        DWCi_GetControl()->mUnk708 = 2;
                        DWCi_GetControl()->mUnk710 = DWCi_GetTick();
                    }
                    break;
                case DWC_MATCH_STATE_CL_SEARCH_HOST:
                    fn_806C89D0(TRUE);
                    fn_806C8BE0();
                    if (ServerBrowserCount(browser) != 0) {
                        SBServer selected = ServerBrowserGetServer(browser, 0);

                        DWCi_ReadServer(selected);
                        DWCi_GetControl()->mUnk014 = 3;
                        DWCi_InitServerBrowser();
                        if (DWCi_GetControl()->mServerBrowser == NULL && fn_806C5EB0(sbe_allocerror)) {
                            break;
                        }
                        fn_806CCB70(DWC_MATCH_STATE_CL_WAIT_RESV);
                        if (DWCi_HandleError(fn_806C05F0(DWCi_GetControl()->mNewNode.mProfileId, FALSE))) {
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
                    fn_806A76B0(DWC_DEBUG, "searchIP: %s, searchPort: %d\n", inet_ntoa(address),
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
                                fn_806A76B0(DWC_MATCH_NN,
                                            "@@@@ @@@ BAD **** profileID != DWCi_GetMatchCnt()->reqProfileID ****.\n");
                            }
                            if (profileId != DWCi_GetControl()->mResvProfileId || !fn_806C89D0(FALSE)) {
                                if (DWCi_HandleError(DWCi_SendCancelReserve())) {
                                    break;
                                }
                                fn_806CCB70(DWC_MATCH_STATE_CL_WAIT_RESV);
                                memset(&DWCi_GetControl()->mNewNode, 0, sizeof(DWCi_GetControl()->mNewNode));
                                if (DWCi_HandleError(fn_806C0980(FALSE, FALSE, DWCi_GetControl()->mResvProfileId))) {
                                    break;
                                }
                                break;
                            }
                        }

                        fn_806CCB70(DWC_MATCH_STATE_CL_NN);
                        ServerBrowserGetServer(browser, 0);
                        if (DWCi_HandleNNError(fn_806BC4C0(FALSE, 0, &DWCi_GetControl()->mNewNode))) {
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

                                fn_806A76B0(DWC_SB_UPDATE,
                                            "*** groupID search *** groupID: find server numplayers: %d.\n",
                                            playerNum);
                                if (maxPlayerNum < playerNum) {
                                    selected = candidate;
                                    maxPlayerNum = playerNum;
                                    fn_806A76B0(DWC_SB_UPDATE, "*** groupID search *** select this server(%d).\n",
                                                playerNum);
                                }
                            }
                        } else {
                            selected = ServerBrowserGetServer(browser, 0);
                        }

                        DWCi_ReadServer(selected);
                        DWCi_GetControl()->mMatchType = SBServerGetIntValueA(selected, "dwc_mtype", -1);
                        fn_806A76B0(DWC_SB_UPDATE, "Find server num by groupID: %d.\n", num);
                        fn_806B4D20(DWCi_GetConnectionType(), SBServerGetIntValueA(selected, "dwc_pid", 0),
                                    DWCi_GetControl()->mConnectCallback, DWCi_GetControl()->mConnectParam, DWCi_GetControl()->mNewClientCallback,
                                    DWCi_GetControl()->mNewClientParam, DWCi_GetControl()->mAttemptCallback, DWCi_GetControl()->mUserData,
                                    DWCi_GetControl()->mAttemptParam);
                    } else {
                        DWCi_GetControl()->mUnk708 = 2;
                        DWCi_GetControl()->mUnk710 = DWCi_GetTick();
                        fn_806A76B0(DWC_SB_UPDATE, "Find server: host not found.\n");
                    }
                    break;
                }
            }
            break;
    }

    sIsInBrowserCallback--;
}

void fn_806C8700(SBServer server) {
    int i;

    fn_806A76B0(DWC_SB_UPDATE, "SBServerGetPrivateAddress     = %s\n", SBServerGetPrivateAddress(server));
    fn_806A76B0(DWC_SB_UPDATE, "SBServerGetPrivateInetAddress = %x\n", SBServerGetPrivateInetAddress(server));
    fn_806A76B0(DWC_SB_UPDATE, "SBServerGetPrivateQueryPort   = %d\n", SBServerGetPrivateQueryPort(server));
    fn_806A76B0(DWC_SB_UPDATE, "SBServerGetPublicAddress      = %s\n", SBServerGetPublicAddress(server));
    fn_806A76B0(DWC_SB_UPDATE, "SBServerGetPublicInetAddres   = %x\n", SBServerGetPublicInetAddress(server));
    fn_806A76B0(DWC_SB_UPDATE, "SBServerGetPublicQueryPort    = %d\n", SBServerGetPublicQueryPort(server));
    fn_806A76B0(DWC_SB_UPDATE, "SBServerHasPrivateAddress     = %d\n", SBServerHasPrivateAddress(server));
    fn_806A76B0(DWC_SB_UPDATE, "numplayers  = %d\n", SBServerGetIntValueA(server, "numplayers", -1));
    fn_806A76B0(DWC_SB_UPDATE, "maxplayers  = %d\n", SBServerGetIntValueA(server, "maxplayers", -1));
    fn_806A76B0(DWC_SB_UPDATE, "%s     = %u\n", "dwc_pid", SBServerGetIntValueA(server, "dwc_pid", 0));
    fn_806A76B0(DWC_SB_UPDATE, "%s   = %d\n", "dwc_mtype", SBServerGetIntValueA(server, "dwc_mtype", -1));
    fn_806A76B0(DWC_SB_UPDATE, "%s   = %d\n", "dwc_mver", SBServerGetIntValueA(server, "dwc_mver", -1));
    fn_806A76B0(DWC_SB_UPDATE, "%s   = %d\n", "dwc_groupid", SBServerGetIntValueA(server, "dwc_groupid", -1));
    fn_806A76B0(DWC_SB_UPDATE, "%s   = %d\n", "dwc_hoststate", SBServerGetIntValueA(server, "dwc_hoststate", -1));
    fn_806A76B0(DWC_SB_UPDATE, "%s   = %d\n", "dwc_suspend", SBServerGetIntValueA(server, "dwc_suspend", -1));

    for (i = 0; i < KEY_USER_NUM; i++) {
        if (sKeys[i].mId != 0) {
            if (sKeys[i].mIsString) {
                fn_806A76B0(DWC_SB_UPDATE, "%s  = %s\n", sKeys[i].mName,
                            SBServerGetStringValueA(server, sKeys[i].mName, "NONE"));
            } else {
                fn_806A76B0(DWC_SB_UPDATE, "%s  = %d\n", sKeys[i].mName, SBServerGetIntValueA(server, sKeys[i].mName, -1));
            }
        }
    }
}

BOOL fn_806C89D0(BOOL mustSort) {
    BOOL isDeleted = FALSE;
    int i;

    for (i = 0; i < ServerBrowserCount(DWCi_GetControl()->mServerBrowser); i++) {
        SBServer server = ServerBrowserGetServer(DWCi_GetControl()->mServerBrowser, i);

        if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_ANYBODY) {
            int profileId = SBServerGetIntValueA(server, "dwc_pid", 0);
            BOOL isMember = FALSE;

            if (fn_806CCF00(profileId) != NULL) {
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
                SBServerAddIntKeyValue(server, "dwc_eval", fn_806ABB70(0x100) | (eval << 8));
            } else {
                ServerBrowserRemoveServer(DWCi_GetControl()->mServerBrowser, server);
                fn_806A76B0(DWC_SB_UPDATE, "Deleted server [%d] (eval point is %d).\n", i, eval);
                isDeleted = TRUE;
                i--;
            }
        } else {
            SBServerAddIntKeyValue(server, "dwc_eval", fn_806ABB70(0x80));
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
void fn_806C8BE0(void) {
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

    random = fn_806ABB70(100);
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

    fn_806A76B0(DWC_MATCH_NN, "Server[%d] is selected (%d/100: rand %d)\n", i, rates[i], random);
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

void fn_806C8DB0(int key, qr2_buffer_t buffer, void* param) {
    switch (key) {
        case NUMPLAYERS_ID: {
            int num = DWCi_GetControl()->mNodeList.mNodeNum;

            num--;
            if (num < 0) {
                num = 0;
            }
            qr2_buffer_add_int(buffer, num);
            fn_806A76B0(DWC_QR2_REQ, "QR2, Received ServerKeyReq : keyID %d(%s) - %d\n", key, DWCi_GetKeyName(key),
                        num);
            break;
        }
        case MAXPLAYERS_ID:
            qr2_buffer_add_int(buffer, DWCi_GetControl()->mMaxNodeNum);
            fn_806A76B0(DWC_QR2_REQ, "QR2, Received ServerKeyReq : keyID %d(%s) - %d\n", key, DWCi_GetKeyName(key),
                        DWCi_GetControl()->mMaxNodeNum);
            break;
        case KEY_PID:
            qr2_buffer_add_int(buffer, DWCi_GetControl()->mProfileId);
            fn_806A76B0(DWC_QR2_REQ, "QR2, Received ServerKeyReq : keyID %d(%s) - %d\n", key, DWCi_GetKeyName(key),
                        DWCi_GetControl()->mProfileId);
            break;
        case KEY_MATCH_TYPE:
            qr2_buffer_add_int(buffer, DWCi_GetControl()->mMatchType);
            fn_806A76B0(DWC_QR2_REQ, "QR2, Received ServerKeyReq : keyID %d(%s) - %d\n", key, DWCi_GetKeyName(key),
                        DWCi_GetControl()->mMatchType);
            break;
        case KEY_MATCH_VERSION:
            qr2_buffer_add_int(buffer, MATCH_VERSION);
            fn_806A76B0(DWC_QR2_REQ, "QR2, Received ServerKeyReq : keyID %d(%s) - %d\n", key, DWCi_GetKeyName(key),
                        MATCH_VERSION);
            break;
        case KEY_EVAL:
            qr2_buffer_add_int(buffer, 1);
            fn_806A76B0(DWC_QR2_REQ, "QR2, Received ServerKeyReq : keyID %d(%s) - %d\n", key, DWCi_GetKeyName(key),
                        1);
            break;
        case KEY_GROUP_ID:
            qr2_buffer_add_int(buffer, DWCi_GetRole() == DWC_MATCH_ROLE_SERVER ? DWCi_GetControl()->mGroupId : 0);
            fn_806A76B0(DWC_QR2_REQ, "QR2, Received ServerKeyReq : keyID %d(%s) - %d\n", key, DWCi_GetKeyName(key),
                        DWCi_GetRole() == DWC_MATCH_ROLE_SERVER ? DWCi_GetControl()->mGroupId : 0);
            break;
        case KEY_HOST_STATE:
            qr2_buffer_add_int(buffer, DWCi_GetControl()->mRole);
            fn_806A76B0(DWC_QR2_REQ, "QR2, Received ServerKeyReq : keyID %d(%s) - %d\n", key, DWCi_GetKeyName(key),
                        DWCi_GetControl()->mRole);
            break;
        case KEY_SUSPEND: {
            BOOL isSuspended = DWCi_GetControl()->mIsSuspended;

            qr2_buffer_add_int(buffer, isSuspended);
            fn_806A76B0(DWC_QR2_REQ, "QR2, Received ServerKeyReq : keyID %d(%s) - %d\n", key, DWCi_GetKeyName(key),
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

void fn_806C9670(int key, int index, qr2_buffer_t buffer, void* param) {
}

void fn_806C9680(int key, int index, qr2_buffer_t buffer, void* param) {
}

void fn_806C9690(qr2_key_type type, qr2_keybuffer_t buffer, void* param) {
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
    fn_806A76B0(DWC_QR2_REQ, "QR2, Received KeyListReq : keytype %d\n", type);
}

int fn_806C9790(qr2_key_type type, void* param) {
    return 0;
}

void fn_806C97A0(qr2_error_t error, char* message, void* param) {
    fn_806A76B0(DWC_ERROR, "QR2 Failed query addition to master server %d\n", error);
    fn_806A76B0(DWC_ERROR, "%s\n", message);
    fn_806C6180(error);
}

void fn_806C9810(unsigned int ip, unsigned short port, void* param) {
    fn_806A76B0(DWC_MATCH_NN, "Got my query IP %s & port %d.\n", inet_ntoa(*(struct in_addr*)&ip), port);
    DWCi_GetControl()->mQr2Ip = ip;
    DWCi_GetControl()->mQr2Port = port;
}

void fn_806C9880(int cookie, void* param) {
    int result;

    fn_806A76B0(DWC_MATCH_NN, "Got NN request, cookie = %x.\n", cookie);
    if (!fn_806B12F0() && DWCi_GetControl()->mNextNode.mProfileId != 0) {
        fn_806A76B0(DWC_MATCH_NN, "But I'm waiting new client...\n", cookie);
        return;
    }

    if (DWCi_GetControl()->mState == DWC_MATCH_STATE_CL_WAITING) {
        if (DWCi_GetControl()->mConnectionType == 2) {
            fn_806CCB70(DWC_MATCH_STATE_CL_NN);
        } else {
            fn_806A76B0(DWC_MATCH_NN, "I'm in CL_WAITING stat..ignore.\n");
            return;
        }
    } else if (DWCi_GetControl()->mState != DWC_MATCH_STATE_CL_NN && DWCi_GetControl()->mState != DWC_MATCH_STATE_SV_OWN_NN) {
        fn_806A76B0(DWC_MATCH_NN, "But already canceled reservation.\n");
        return;
    }

    if (cookie == DWCi_GetControl()->mUnk724) {
        DWCi_GetControl()->mUnk720++;
    } else {
        DWCi_GetControl()->mUnk720 = 0;
        DWCi_GetControl()->mUnk724 = cookie;
    }
    DWCi_GetControl()->mUnk728 = 0;
    result = fn_806BC4C0(TRUE, cookie, &DWCi_GetControl()->mNewNode);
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
    fn_806A9CA0(command, message, COMMAND_HEADER_SIZE);
    DWCi_SwapCommandHeader(command);
}

void fn_806C9CE0(const u8* message, u32 size) {
    MatchCommandData command;

    if (fn_806B1230() != 4 &&
        !(fn_806B1230() == 5 && (DWCi_GetControl()->mUnk014 == 2 || DWCi_GetControl()->mUnk014 == 3))) {
        fn_806A76B0(DWC_DEBUG, "Ignore delayed GT2 matching command.\n");
        return;
    }

    DWCi_ReadCommandHeader(&command, message);
    if (command.mVersion != MATCH_VERSION) {
        fn_806A76B0(DWC_WARN, "Got different version GT2 command.\n");
        return;
    }
    if (size != command.mSize + COMMAND_HEADER_SIZE) {
        fn_806A76B0(DWC_WARN, "Got wrong data size GT2 command.\n");
        return;
    }

    fn_806A9CA0(command.mData, message + COMMAND_HEADER_SIZE, command.mSize);
    fn_806A76B0(DWC_MATCH_NN, "<GT2> RECV-0x%02x <- [--------:-----] [pid=%u]\n", command.mCommand,
                command.mProfileId);
    fn_806BCD40(command.mCommand, command.mProfileId, command.mIp, command.mPort, command.mData, command.mSize >> 2);
}

void fn_806C9E60(char* message, int length, void* param) {
    int offset = 0;

    if (fn_806B1230() != 4 &&
        !(fn_806B1230() == 5 && (DWCi_GetControl()->mUnk014 == 2 || DWCi_GetControl()->mUnk014 == 3))) {
        fn_806A76B0(DWC_DEBUG, "Ignore delayed SB matching command.\n");
        return;
    }

    while (offset + COMMAND_HEADER_SIZE <= length) {
        MatchCommandData command;

        DWCi_ReadCommandHeader(&command, message);
        if (strncmp(command.mMagic, COMMAND_MAGIC, sizeof(command.mMagic)) != 0) {
            fn_806A76B0(DWC_WARN, "Got undefined SBcommand.\n");
            break;
        }
        if (command.mVersion != MATCH_VERSION) {
            fn_806A76B0(DWC_WARN, "Got different version SBcommand.\n");
            break;
        }

        fn_806A9CA0(command.mData, message + COMMAND_HEADER_SIZE, command.mSize);
        fn_806A76B0(DWC_MATCH_NN, "<SB> RECV-0x%02x <- [%08x:%d] [pid=%u]\n", command.mCommand, command.mIp,
                    command.mPort, command.mProfileId);
        if (!fn_806BCD40(command.mCommand, command.mProfileId, command.mIp, command.mPort, command.mData,
                         command.mSize >> 2)) {
            break;
        }
        offset += DWCi_GetCommandSize(&command);
    }
}

void fn_806CA020(NegotiateState state, void* param) {
    fn_806A76B0(DWC_MATCH_NN, "NN, Got state update: %d\n", state);
}

static void DWCi_StopMeshNN(int profileId) {
    fn_806CCF00(profileId)->mNNFailNum++;
    fn_806A76B0(DWC_MATCH_NN, "Mesh NN Count++.\n");
    fn_806CD150();
    fn_806CCB70(DWC_MATCH_STATE_CL_WAITING);
}

static int DWCi_HandleNNResult(int result) {
    DWCErrorType error;
    int code;

    if (result == nr_success) {
        return 0;
    }

    fn_806A76B0(DWC_WARN, "Match, NN result %d\n", result);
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
        fn_806B9500(error, code - 86000);
    }
    return result;
}

// Counts the failed negotiations; FALSE if there were too many.
static BOOL DWCi_CountNNFailure(const struct sockaddr_in* address) {
    if (DWCi_GetControl()->mMatchType != DWC_MATCH_TYPE_CLIENT) {
        DWCi_GetControl()->mUnk721++;
        fn_806A76B0(DWC_MATCH_NN, "NN failure %d/%d.\n", DWCi_GetControl()->mUnk721, NN_FAILURE_MAX);
    }
    if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_CLIENT || DWCi_GetControl()->mUnk8C8 || DWCi_GetControl()->mUnk721 >= NN_FAILURE_MAX) {
        if (address != NULL) {
            sIsInBrowserCallback++;
        }
        fn_806B9500(6, -86420);
        if (address != NULL) {
            sIsInBrowserCallback--;
        }
        return FALSE;
    }
    return TRUE;
}

void fn_806CA040(NegotiateResult result, SOCKET socket, struct sockaddr_in* address, void* param) {
    DWCNNInfo* info = (DWCNNInfo*)param;
    int error;

    fn_806A76B0(DWC_MATCH_NN, "NN, Complete NAT Negotiation. result : %d\n", result);
    if (info != NULL) {
        fn_806A76B0(DWC_MATCH_NN, "NN cookie = %x.\n", info->mCookie);
    }
    if ((DWCi_GetControl()->mState != DWC_MATCH_STATE_CL_NN && DWCi_GetControl()->mState != DWC_MATCH_STATE_SV_OWN_NN) || info == NULL) {
        fn_806A76B0(DWC_DEBUG, "Ignore delayed NN after cancel.\n");
        return;
    }

    if (result == nr_success) {
        if (address != NULL) {
            fn_806A76B0(DWC_MATCH_NN, "NN, remote address : %s\n",
                        gt2AddressToString(address->sin_addr.s_addr, ntohs(address->sin_port), NULL));
        }

        if (info->mIsChild) {
            char message[24];

            DWCi_GetControl()->mNewNode.mConnectIp = address->sin_addr.s_addr;
            DWCi_GetControl()->mNewNode.mConnectPort = ntohs(address->sin_port);
            fn_806A76B0(DWC_MATCH_NN, "NN child finished Nat Negotiation.\n");
            DWCi_GetControl()->mUnk720 = 0;
            DWCi_GetControl()->mUnk724 = 0;
            DWCi_GetControl()->mUnk728 = 0;
            if (DWCi_GetControl()->mState == DWC_MATCH_STATE_SV_OWN_NN) {
                fn_806CCB70(DWC_MATCH_STATE_SV_OWN_GT2);
            } else {
                fn_806CCB70(DWC_MATCH_STATE_CL_GT2);
            }
            DWCi_GetControl()->mConnectCount = 0;
            fn_806A76B0(DWC_MATCH_GT2, "gt2Connect() to (%s)\n",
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
            fn_806A76B0(DWC_MATCH_NN, "NN parent finished Nat Negotiation.\n");
            if (address != NULL) {
                DWCi_GetControl()->mNewNode.mConnectIp = address->sin_addr.s_addr;
                DWCi_GetControl()->mNewNode.mConnectPort = ntohs(address->sin_port);
            }
            DWCi_GetControl()->mConnectTime = DWCi_GetTick();
            fn_806CCB70(DWC_MATCH_STATE_CL_GT2);
        }
        return;
    }

    if (info->mCookie == 0) {
        fn_806A76B0(DWC_DEBUG, "Ignore delayed NN error after cancel.\n");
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
                fn_806A76B0(DWC_MATCH_NN, "Failed %d/%d NN send.\n", info->mUnk1, NN_RETRY_MAX);
                if (error == nr_deadbeatpartner || error == nr_pingtimeout ||
                    (error == nr_inittimeout && info->mUnk1 >= NN_RETRY_MAX)) {
                    fn_806A76B0(DWC_MATCH_NN, "Abort NN.\n");
                    NNCancel(DWCi_GetControl()->mNNInfo.mCookie);
                    info->mCookie = 0;
                    if (DWCi_CountNNFailure(address)) {
                        if (!fn_806C1430(DWCi_GetControl()->mNewNode.mProfileId)) {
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
                fn_806A76B0(DWC_MATCH_NN, "Failed %d/%d NN recv.\n", DWCi_GetControl()->mUnk720, NN_RETRY_MAX);
                DWCi_GetControl()->mUnk728 = DWCi_GetTick();
                if (error == nr_deadbeatpartner || error == nr_pingtimeout ||
                    (error == nr_inittimeout && DWCi_GetControl()->mUnk720 >= NN_RETRY_MAX)) {
                    fn_806A76B0(DWC_MATCH_NN, "Abort NN.\n");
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
BOOL fn_806CB3A0(void) {
    int i;
    int num = DWCi_GetControl()->mNodeList.mNodeNum;

    for (i = 1; i < num; i++) {
        DWCNodeInfo* node = fn_806CCED0(i);
        u32 bitmap = DWCi_SwapEndian(fn_806B0F80());
        u8 command;

        if ((1 << node->mAid) & DWCi_GetControl()->mUnk8B8) {
            command = COMMAND_SVDOWN_KEEP;
        } else {
            command = COMMAND_SVDOWN_QUERY;
        }
        if (DWCi_HandleError(
                fn_806BC860(command, node->mProfileId, node->mPublicIp, node->mPublicPort, &bitmap, 1))) {
            return FALSE;
        }
    }
    DWCi_GetControl()->mUnk756 = 0;
    DWCi_GetControl()->mPollingTime = DWCi_GetTick();
    return TRUE;
}

BOOL fn_806CB4C0(void) {
    DWCNodeInfo* server = fn_806CCED0(0);

    if (server == NULL) {
        fn_806A76B0(DWC_INFO, "*** DWCi_IsBackupMine. ignored(state=%d)\n", DWCi_GetState(gControl));
        return FALSE;
    }
    return server->mProfileId == DWCi_GetControl()->mProfileId;
}

// This console becomes the server.
void fn_806CB550(BOOL isNewGroup) {
    int status;

    if (isNewGroup) {
        DWCi_CreateGroupId();
        DWCi_GetOwnNode()->mAid = 0;
        DWCi_GetControl()->mIsLocked = TRUE;
    }

    DWCi_GetControl()->mUnk014 = 2;
    fn_806CCB70(DWC_MATCH_STATE_SV_WAITING);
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
    fn_806C5C10(fn_806BB440(status));
    DWCi_GetControl()->mResvProfileId = 0;
}

int fn_806CB8F0(BOOL isForced) {
    if (!fn_806B12F0()) {
        return 1;
    }
    if (DWCi_GetControl()->mState == DWC_MATCH_STATE_SV_SYN || DWCi_GetControl()->mState == DWC_MATCH_STATE_SV_SYN_WAIT) {
        return 1;
    }

    if (isForced || DWC_TICKS_TO_MSEC(DWCi_GetTick() - DWCi_GetControl()->mServerPollingTime) > POLLING_INTERVAL) {
        u32 data[3];
        int i;

        data[0] = DWCi_SwapEndian(DWCi_GetControl()->mProfileId);
        data[1] = DWCi_SwapEndian(fn_806B0F80());
        data[2] = DWCi_SwapEndian(DWCi_GetControl()->mServerPollingId);
        for (i = 0; i < DWCi_GetControl()->mNodeList.mNodeNum; i++) {
            DWCNodeInfo* node = fn_806CCED0(i);

            if (node != DWCi_GetOwnNode() &&
                DWCi_HandleError(
                    fn_806BC860(COMMAND_POLLING, node->mProfileId, node->mPublicIp, node->mPublicPort, data, 3))) {
                return -1;
            }
        }
        DWCi_GetControl()->mServerPollingTime = DWCi_GetTick();
    }
    return 1;
}

BOOL fn_806CBB20(u8 aid, BOOL suspend, int reply) {
    DWCNodeInfo* server = fn_806CCED0(0);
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
            fn_806A76B0(DWC_RECV, "**Server** AID(%u) suspend(%u) bitmap(%u->%u).\n", aid, suspend, oldBitmap,
                        DWCi_GetControl()->mSuspendBitmap);
        }
        fn_806BB440(STATUS_KEEP);
    }

    bitmap = DWCi_GetControl()->mSuspendBitmap;
    if (!DWCi_IsWaiting()) {
        bitmap &= ~(1 << fn_806B0E30());
    }

    isSuspended = fn_806B3CC0();
    isCompleted = TRUE;
    if ((suspend && isSuspended) == FALSE && (suspend || isSuspended) != FALSE) {
        isCompleted = FALSE;
    }

    if (reply == 1) {
        DWCNodeInfo* node = fn_806CCF50(aid);
        int dataNum = 2;

        data[0] = DWCi_SwapEndian(DWCi_GetControl()->mProfileId);
        data[1] = DWCi_SwapEndian(1);
        if (isCompleted && DWCi_GetControl()->mIsSuspendSent) {
            data[2] = DWCi_SwapEndian(suspend);
            data[3] = DWCi_SwapEndian(bitmap);
            dataNum = 4;
        }
        if (DWCi_HandleError(fn_806BC860(COMMAND_SUSPEND_MATCH, node->mProfileId, node->mPublicIp, node->mPublicPort,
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
            DWCNodeInfo* node = fn_806CCED0(i);

            if (node != server && DWCi_HandleError(fn_806BC860(COMMAND_SUSPEND_MATCH, node->mProfileId, node->mPublicIp,
                                                               node->mPublicPort, data, 4))) {
                return FALSE;
            }
        }
    }
    return TRUE;
}

// Continues with the search after this console found itself.
BOOL fn_806CC020(void) {
    if (DWCi_GetControl()->mServerBrowser != NULL) {
        ServerBrowserClear(DWCi_GetControl()->mServerBrowser);
    }

    if (DWCi_GetControl()->mUnk8C8) {
        fn_806CCB70(DWC_MATCH_STATE_CL_SEARCH_GROUPID_HOST);
    } else if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_ANYBODY) {
        fn_806CCB70(DWC_MATCH_STATE_CL_SEARCH_HOST);
    } else if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_FRIENDS) {
        fn_806CCB70(DWC_MATCH_STATE_CL_WAIT_RESV);
        if (DWCi_HandleError(fn_806C0980(FALSE, TRUE, 0))) {
            return FALSE;
        }
        return TRUE;
    } else if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_SERVER) {
        fn_806CCB70(DWC_MATCH_STATE_SV_WAITING);
        DWCi_GetControl()->mIsConnected = TRUE;
        return TRUE;
    } else if (DWCi_GetControl()->mMatchType == DWC_MATCH_TYPE_CLIENT) {
        if (gpIsBuddy(DWCi_GetControl()->mGpConnection, DWCi_GetControl()->mNewNode.mProfileId)) {
            fn_806CCB70(DWC_MATCH_STATE_CL_WAIT_RESV);
            if (DWCi_HandleError(fn_806C05F0(DWCi_GetControl()->mNewNode.mProfileId, FALSE))) {
                return FALSE;
            }
        }
        return TRUE;
    }

    DWCi_GetControl()->mResvProfileId = 0;
    return fn_806C5EB0(DWCi_SBUpdateAsync(DWCi_GetControl()->mResvProfileId)) == 0;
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

BOOL fn_806CC550(BOOL suspend, DWCSuspendCallback callback, void* param) {
    if (fn_806A7110() || gControl == NULL || DWCi_GetRole() == DWC_MATCH_ROLE_NONE ||
        (fn_806B1230() != 4 && fn_806B1230() != 5) || DWCi_GetRole() == DWC_MATCH_ROLE_NONE ||
        (DWCi_GetControl()->mState != DWC_MATCH_STATE_SV_WAITING && DWCi_GetControl()->mState != DWC_MATCH_STATE_CL_WAITING) ||
        callback == NULL || !DWCi_GetControl()->mIsConnected) {
        fn_806A76B0(DWC_ERROR, "but ignored.\n");
        return FALSE;
    }

    if (DWCi_GetControl()->mIsSuspending) {
        fn_806A76B0(DWC_ERROR, "***<SUSPEND> suspend process(%s) has not ended yet!\n",
                    DWCi_GetControl()->mSuspendRequest ? "TRUE" : "FALSE");
        return FALSE;
    }
    if (suspend != DWCi_GetControl()->mSuspendRequest) {
        DWCi_SetSuspendRequest(suspend, callback, param);
    }
    return TRUE;
}

BOOL fn_806CC6D0(void) {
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

    isSuspended = fn_806B3CC0();
    if ((request && isSuspended) || (!request && !isSuspended)) {
        fn_806A76B0(DWC_RECV, "suspend Match(%s) completed!\n", request ? "TRUE" : "FALSE");
        if (DWCi_GetControl()->mSuspendCallback != NULL) {
            DWCi_GetControl()->mSuspendCallback(0, DWCi_GetControl()->mSuspendRequest, DWCi_GetControl()->mSuspendParam);
        }
        qr2_send_statechanged(DWCi_GetControl()->mQr2);
        DWCi_GetControl()->mSuspendRequest = SUSPEND_NONE;
        DWCi_GetControl()->mIsSuspending = FALSE;
        return TRUE;
    }

    fn_806CC850(request);
    return TRUE;
}

BOOL fn_806CC850(BOOL suspend) {
    if (DWCi_GetRole() == DWC_MATCH_ROLE_SERVER) {
        return fn_806CBB20(DWCi_GetOwnNode()->mAid, suspend, 0);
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
        DWCNodeInfo* ownNode = fn_806CCF00(control->mProfileId);
        DWCNodeInfo* server = fn_806CCED0(0);
        u32 data[4];

        data[0] = DWCi_SwapEndian(control->mProfileId);
        data[1] = 0;
        data[2] = DWCi_SwapEndian(suspend);
        data[3] = DWCi_SwapEndian(ownNode->mAid);
        if (DWCi_HandleError(fn_806BC860(COMMAND_SUSPEND_MATCH, server->mProfileId, server->mPublicIp,
                                         server->mPublicPort, data, 4))) {
            return FALSE;
        }
        DWCi_GetControl()->mSuspendSendTime = DWCi_GetTick();
        DWCi_GetControl()->mSuspendRetryTime = SUSPEND_RETRY_TIME;
    }
    return TRUE;
}

// TRUE while the clients look for a new server.
BOOL fn_806CCB40(void) {
    return DWCi_GetControl()->mState == DWC_MATCH_STATE_CL_SVDOWN_1 || DWCi_GetControl()->mState == DWC_MATCH_STATE_CL_SVDOWN_2 ||
           DWCi_GetControl()->mState == DWC_MATCH_STATE_CL_SVDOWN_3;
}

void fn_806CCB70(DWCMatchState state) {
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
        fn_806A76B0(DWC_INFO, "status changed %s(%d.%d sec) -> %s\n", DWCi_GetStateName(oldState), seconds, time, DWCi_GetStateName(state));
    }
    DWCi_GetControl()->mState = state;
}

BOOL fn_806CCC70(void) {
    return DWCi_GetControl()->mConnectionType != 1;
}

void fn_806CCC90(void) {
    memset(&DWCi_GetControl()->mNodeList, 0, sizeof(DWCi_GetControl()->mNodeList));
}

int fn_806CCCB0(void) {
    return DWCi_GetControl()->mNodeList.mNodeNum;
}

BOOL fn_806CCCC0(u8 aid) {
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

BOOL fn_806CCDB0(int profileId) {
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

DWCNodeInfo* fn_806CCEA0(void) {
    if (DWCi_GetControl()->mNodeList.mNodeNum >= 1) {
        return &DWCi_GetControl()->mNodeList.mNodes[0];
    }
    return NULL;
}

DWCNodeInfo* fn_806CCED0(int index) {
    if (index < DWCi_GetControl()->mNodeList.mNodeNum) {
        return &DWCi_GetControl()->mNodeList.mNodes[index];
    }
    return NULL;
}

DWCNodeInfo* fn_806CCF00(int profileId) {
    int i;

    for (i = 0; i < DWCi_GetControl()->mNodeList.mNodeNum; i++) {
        if (profileId == DWCi_GetControl()->mNodeList.mNodes[i].mProfileId) {
            return &DWCi_GetControl()->mNodeList.mNodes[i];
        }
    }
    return NULL;
}

DWCNodeInfo* fn_806CCF50(u8 aid) {
    int i;

    for (i = 0; i < DWCi_GetControl()->mNodeList.mNodeNum; i++) {
        if (aid == DWCi_GetControl()->mNodeList.mNodes[i].mAid) {
            return &DWCi_GetControl()->mNodeList.mNodes[i];
        }
    }
    return NULL;
}

// Time at which this console gives up the server; later for the consoles that joined last.
s64 fn_806CCFA0(void) {
    DWCNodeInfo* ownNode = DWCi_GetOwnNode();
    s64 time = DWCi_GetTick();
    int connectedNum = 0;
    int ownIndex = 0;

    time += DWC_MSEC_TO_TICKS(3000);
    if (DWCi_GetControl()->mNodeList.mNodeNum > 2) {
        int i;

        for (i = 1; i < DWCi_GetControl()->mNodeList.mNodeNum; i++) {
            DWCNodeInfo* node = fn_806CCED0(i);

            if (ownNode == node) {
                ownIndex = i;
            } else {
                fn_806B14D0(node->mAid);
                if (fn_806B14D0(node->mAid) != NULL) {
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
BOOL fn_806CD150(void) {
    fn_806A76B0(DWC_INFO, "mesh making stat(%d)\n", DWCi_GetControl()->mIsMeshMaking);
    if (!DWCi_GetControl()->mIsMeshMaking) {
        return FALSE;
    }

    DWCi_GetControl()->mIsMeshMaking = FALSE;
    DWCi_GetControl()->mMeshState = DWCi_GetControl()->mState;
    fn_806A76B0(DWC_INFO, "temp new node info validity(%d)\n", DWCi_GetControl()->mNewNode.mProfileId != 0 ? 1 : 0);
    if (DWCi_GetControl()->mNewNode.mProfileId != 0) {
        fn_806A76B0(DWC_INFO, "stop mesh create.(aid:%2d pid:%u)\n", DWCi_GetControl()->mNewNode.mAid,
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

BOOL fn_806CD3C0(void) {
    return DWCi_GetControl()->mConnectionType == 2;
}

BOOL fn_806CD3E0(const GPBuddyStatus* status) {
    char value[4] = { 0 };

    if (fn_806ABA10("LCK", value, status->statusString, '/') > 0) {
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
