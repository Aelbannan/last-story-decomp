#ifndef DWC_MATCH_H
#define DWC_MATCH_H

#include "dwc/dwc.h"
#include "dwc/dwc_account.h"

#include "gp.h"
#include "gt2.h"
#include "natneg.h"
#include "qr2.h"
#include "sb_serverbrowsing.h"
#include <types.h>

#ifdef __cplusplus
extern "C" {
#endif

#define DWC_NODE_MAX 32

// Console of a match, 0x30 bytes
typedef struct DWCNodeInfo {
    /* 0x00 */ int mProfileId;
    /* 0x04 */ u32 mPublicIp;
    /* 0x08 */ u32 mPrivateIp;
    /* 0x0C */ u16 mPublicPort;
    /* 0x0E */ u16 mPrivatePort;
    /* 0x10 */ u32 mConnectIp; // address that reaches the console
    /* 0x14 */ u16 mConnectPort;
    /* 0x16 */ u8 mAid;
    /* 0x17 */ u8 mHasPrivateAddress;
    /* 0x18 */ int mNNFailNum; // failed negotiations between two clients
    /* 0x20 */ s64 mUnk20;
    /* 0x28 */ u8 mUserData[4]; // of the application
    /* 0x2C */ u32 mUnk2C;
} DWCNodeInfo;

typedef struct DWCNodeInfoList {
    /* 0x000 */ int mNodeNum;
    /* 0x008 */ DWCNodeInfo mNodes[DWC_NODE_MAX];
} DWCNodeInfoList;

// How this console takes part in a match
enum DWCMatchType {
    DWC_MATCH_TYPE_ANYBODY = 0,
    DWC_MATCH_TYPE_FRIENDS = 1,
    DWC_MATCH_TYPE_SERVER = 2,
    DWC_MATCH_TYPE_CLIENT = 3
};

// Role of this console while the consoles connect
enum DWCMatchRole {
    DWC_MATCH_ROLE_NONE = 0,
    DWC_MATCH_ROLE_CLIENT = 1,
    DWC_MATCH_ROLE_SERVER = 2
};

// The names are those in the log messages.
typedef enum DWCMatchState {
    DWC_MATCH_STATE_INIT = 0,
    DWC_MATCH_STATE_CL_WAITING = 1,
    DWC_MATCH_STATE_CL_SEARCH_HOST = 2,
    DWC_MATCH_STATE_CL_WAIT_RESV = 3,
    DWC_MATCH_STATE_CL_SEARCH_EVAL_HOST = 4,
    DWC_MATCH_STATE_CL_NN = 5,
    DWC_MATCH_STATE_CL_GT2 = 6,
    DWC_MATCH_STATE_CL_CANCEL_SYN = 7,
    DWC_MATCH_STATE_CL_SYN = 8,
    DWC_MATCH_STATE_CL_SVDOWN_1 = 9,
    DWC_MATCH_STATE_CL_SVDOWN_2 = 10,
    DWC_MATCH_STATE_CL_SVDOWN_3 = 11,
    DWC_MATCH_STATE_CL_SEARCH_GROUPID_HOST = 12,
    DWC_MATCH_STATE_SV_WAITING = 13,
    DWC_MATCH_STATE_SV_OWN_NN = 14,
    DWC_MATCH_STATE_SV_OWN_GT2 = 15,
    DWC_MATCH_STATE_SV_WAIT_CL_LINK = 16,
    DWC_MATCH_STATE_SV_CANCEL_SYN = 17,
    DWC_MATCH_STATE_SV_CANCEL_SYN_WAIT = 18,
    DWC_MATCH_STATE_SV_SYN = 19,
    DWC_MATCH_STATE_SV_SYN_WAIT = 20,
    DWC_MATCH_STATE_WAIT_CLOSE = 21,
    DWC_MATCH_STATE_SEARCH_OWN = 22,
    DWC_MATCH_STATE_SV_SYN_CLOSE_WAIT = 23,
    DWC_MATCH_STATE_NUM = 24
} DWCMatchState;

// NAT negotiation in progress, 0xC bytes
typedef struct DWCNNInfo {
    /* 0x0 */ u8 mIsChild;
    /* 0x1 */ u8 mUnk1;
    /* 0x2 */ u16 mPort;
    /* 0x4 */ u32 mIp;
    /* 0x8 */ int mCookie; // 0: no negotiation
} DWCNNInfo;

#define DWC_COMMAND_DATA_MAX 32 // words
#define DWC_MATCH_INDEX_MAX 64

// Last command that may have to be sent again, 0x98 bytes
typedef struct DWCLastCommand {
    /* 0x00 */ u8 mCommand;
    /* 0x01 */ u8 mCount;
    /* 0x02 */ u16 mPort;
    /* 0x04 */ u32 mIp;
    /* 0x08 */ u32 mData[DWC_COMMAND_DATA_MAX];
    /* 0x88 */ int mProfileId;
    /* 0x8C */ int mDataNum;
    /* 0x90 */ s64 mTime;
} DWCLastCommand;

// 0x910 bytes
typedef struct DWCMatchControl {
    /* 0x000 */ GPConnection* mGpConnection;
    /* 0x004 */ GT2Socket* mGt2Socket;
    /* 0x008 */ GT2ConnectionCallbacks* mGt2Callbacks;
    /* 0x00C */ u8 mConnectCount;
    /* 0x00D */ u8 mIsConnected;
    /* 0x010 */ qr2_t mQr2;
    /* 0x014 */ volatile u8 mUnk014;    // 2: server, 3: client, 0: neither
    /* 0x015 */ volatile u8 mMatchType; // DWCMatchType
    /* 0x016 */ volatile u8 mRole;      // DWCMatchRole
    /* 0x017 */ u8 mMaxNodeNum;         // without this console
    /* 0x018 */ u8 mIsReserved;
    /* 0x019 */ u8 mUnk019;
    /* 0x01C */ u32 mSuspendBitmap; // consoles that wait
    /* 0x020 */ s64 mSuspendSendTime;
    /* 0x028 */ BOOL mIsSuspended;
    /* 0x02C */ int mSuspendRequest; // 0xFF: none
    /* 0x030 */ u8 mIsSuspendSent;
    /* 0x034 */ DWCSuspendCallback mSuspendCallback;
    /* 0x038 */ void* mSuspendParam;
    /* 0x040 */ s64 mSuspendTime;
    /* 0x048 */ BOOL mMustRestartSuspend;
    /* 0x04C */ BOOL mIsSuspending;
    /* 0x050 */ u8 mMustCloseQr2;
    /* 0x058 */ DWCNodeInfoList mNodeList;
    /* 0x660 */ DWCNodeInfo mNewNode;
    /* 0x690 */ DWCNodeInfo mNextNode;
    /* 0x6C0 */ BOOL mIsMeshMaking;
    /* 0x6C4 */ DWCMatchState mMeshState;
    /* 0x6C8 */ DWCNodeInfo mMeshNode;
    /* 0x6F8 */ u16 mQr2Port;
    /* 0x6FC */ u32 mQr2Ip;
    /* 0x700 */ volatile int mReservedProfileId;
    /* 0x704 */ ServerBrowser mServerBrowser;
    /* 0x708 */ int mUnk708; // 0: no search is due, 1: soon, 2: after a failed search
    /* 0x710 */ s64 mUnk710;
    /* 0x718 */ s64 mSearchTimeout;
    /* 0x720 */ u8 mUnk720;
    /* 0x721 */ u8 mUnk721;
    /* 0x722 */ u16 mCookieBase;
    /* 0x724 */ int mUnk724;
    /* 0x728 */ s64 mUnk728;
    /* 0x730 */ s64 mConnectTime;
    /* 0x738 */ DWCNNInfo mNNInfo;
    /* 0x744 */ DWCMatchState mState;
    /* 0x748 */ u8 mUnk748;
    /* 0x749 */ u8 mFriendIndex;
    /* 0x74A */ u8 mUnk74A[6];
    /* 0x750 */ u8 mUnk750;
    /* 0x751 */ u8 mIsClosing; // no reaction to closed connections
    /* 0x752 */ u8 mIsCanceling;
    /* 0x753 */ u8 mResvRetryNum;
    /* 0x754 */ u8 mUnk754;
    /* 0x755 */ u8 mUnk755;
    /* 0x756 */ u8 mUnk756;
    /* 0x757 */ u8 mUnk757;
    /* 0x758 */ u16 mLatency;
    /* 0x75A */ u16 mUnk75A;
    /* 0x75C */ int mResvCheckValue;
    /* 0x760 */ BOOL mIsResvDelayed;
    /* 0x768 */ s64 mResvDelayTime;
    /* 0x770 */ u32 mResvTimeout; // ms
    /* 0x778 */ s64 mResvTime;
    /* 0x780 */ int mUnk780;
    /* 0x784 */ int mUnk784;
    /* 0x788 */ s64 mUnk788;
    /* 0x790 */ s64 mCancelSynTime;
    /* 0x798 */ s64 mWaitCloseTime;
    /* 0x7A0 */ s64 mPollingTime;
    /* 0x7A8 */ volatile int mProfileId; // of this console
    /* 0x7AC */ int mResvProfileId;   // server that got the reservation
    /* 0x7B0 */ int mClientProfileId; // console that joined last, 0: this one
    /* 0x7B4 */ const char* mGameName;
    /* 0x7B8 */ const char* mSecretKey;
    /* 0x7BC */ DWCAccount* mFriendList;
    /* 0x7C0 */ int mFriendListLength;
    /* 0x7C4 */ u8 mFriendIndices[0x40];
    /* 0x804 */ int mFriendNum;
    /* 0x808 */ DWCLastCommand mLastCommand;
    /* 0x8A0 */ DWCConnectCallback mConnectCallback;
    /* 0x8A4 */ void* mConnectParam;
    /* 0x8A8 */ DWCNewClientCallback mNewClientCallback;
    /* 0x8AC */ void* mNewClientParam;
    /* 0x8B0 */ DWCEvalCallback mEvalCallback;
    /* 0x8B4 */ void* mEvalParam;
    /* 0x8B8 */ u32 mUnk8B8; // one bit for each console
    /* 0x8BC */ u32 mServerDownBitmap;
    /* 0x8C0 */ u32 mGroupId;
    /* 0x8C4 */ u8 mUnk8C4;
    /* 0x8C8 */ BOOL mUnk8C8;
    /* 0x8CC */ u8 mUnk8CC;
    /* 0x8CD */ u8 mUnk8CD;
    /* 0x8D0 */ s64 mServerPollingTime;
    /* 0x8D8 */ u8 mUnk8D8;
    /* 0x8DC */ u32 mSearchCount;
    /* 0x8E0 */ int mConnectionType;
    /* 0x8E4 */ u8 mDenyReason; // of the last reservation
    /* 0x8E5 */ u8 mIsClosingAll;
    /* 0x8E6 */ u8 mResvRetryMax;
    /* 0x8E8 */ DWCAttemptCallback mAttemptCallback;
    /* 0x8EC */ u8 mUserData[4];
    /* 0x8F0 */ void* mAttemptParam;
    /* 0x8F4 */ BOOL mIsLocked;
    /* 0x8F8 */ u32 mServerPollingId;
    /* 0x900 */ s64 mSuspendRetryTime; // ms
    /* 0x908 */ BOOL mUnk908;
} DWCMatchControl;

BOOL DWC_CancelMatching(void); // cancels the matching

void DWCi_MatchInit(DWCMatchControl* control, GPConnection* connection, GT2Socket* socket,
                 GT2ConnectionCallbacks* callbacks, const char* gameName, const char* secretKey, DWCAccount* list,
                 int listLength);

// Start a match with anybody, as a server, and as a client of a server
void DWCi_ConnectToAnybodyAsync(int type, u8 maxNodeNum, const char* filter, DWCConnectCallback callback, void* param,
                 DWCNewClientCallback newClientCallback, void* newClientParam, DWCEvalCallback evalCallback,
                 void* evalParam, DWCAttemptCallback attemptCallback, const u8* userData, void* attemptParam);
void DWCi_ConnectToFriendsAsync(int type, const u8* friendIndices, int friendNum, u8 maxNodeNum,
                                DWCConnectCallback callback, void* param, DWCNewClientCallback newClientCallback,
                                void* newClientParam, DWCEvalCallback evalCallback, void* evalParam,
                                DWCAttemptCallback attemptCallback, const u8* userData, void* attemptParam);
void DWCi_ConnectToGameServerByGroupID(int type, u32 groupId, DWCConnectCallback callback, void* param,
                                       DWCNewClientCallback newClientCallback, void* newClientParam,
                                       DWCAttemptCallback attemptCallback, const u8* userData, void* attemptParam);
void DWCi_SetupGameServer(int type, u8 maxNodeNum, DWCConnectCallback callback, void* param,
                 DWCNewClientCallback newClientCallback, void* newClientParam, DWCAttemptCallback attemptCallback,
                 const u8* userData, void* attemptParam);
void DWCi_ConnectToGameServerAsync(int type, int serverProfileId, DWCConnectCallback callback, void* param,
                 DWCNewClientCallback newClientCallback, void* newClientParam, DWCAttemptCallback attemptCallback,
                 const u8* userData, void* attemptParam);
void DWCi_MatchProcess(BOOL isMatching); // process

// Callbacks of the GT2 socket
GT2Bool DWCi_GT2UnrecognizedMessageCallback(GT2Socket socket, unsigned int ip, unsigned short port, GT2Byte* message, int size);
void DWCi_GT2ConnectAttemptCallback(GT2Socket socket, GT2Connection connection, unsigned int ip, unsigned short port, int latency,
                 GT2Byte* message, int size);
void DWCi_GT2ConnectedCallback(GT2Connection connection, GT2Result result, GT2Byte* message, int size);

void DWCi_MatchGPRecvBuddyMsgCallback(GPConnection* connection, int profileId, char* message);
void DWCi_StopMatching(int error, int code);
void DWCi_ClearQR2Key(void); // clears the keys of the reporting library

BOOL DWCi_ProcessMatchClosing(int error, int code, int profileId);
// Sends the state of the matching as the status of the player.
GPResult DWCi_GPSetServerStatus(int status);

void DWCi_ProcessMatchSCClosing(int profileId);
void DWCi_ShutdownMatch(void); // end of the module
BOOL DWCi_IsShutdownMatch(void); // TRUE if the module is not initialised
void DWCi_CloseMatch(void);

// TRUE if the matching of a friend is locked.
BOOL DWCi_IsLockedBuddyStatus(const GPBuddyStatus* status);

// Data and unreliable commands of the library from another console
void DWCi_ProcessMatchSynPacket(u8 aid, u16 type, u32* message);
void DWCi_ProcessMatchSynPacketSub_Hybrid(u8 aid, u16 type, u32* message);
void DWCi_HandleGT2UnreliableMatchCommandMessage(const u8* message, u32 size);

BOOL DWCi_IsBackupMine(void); // TRUE if this console is the backup of the server
int DWCi_SendServerPolling(BOOL isForced); // tells the clients which consoles are alive
BOOL DWCi_IsServerChanging(void);
void DWCi_SetMatchStatus(DWCMatchState state);
BOOL DWCi_IsServerChangeEnabled(void);
void DWCi_NodeInfoList_Clear(void); // forgets all consoles
int DWCi_NodeInfoList_GetCount(void); // number of consoles
BOOL DWCi_NodeInfoList_RemoveAID(u8 aid); // forgets a console
DWCNodeInfo* DWCi_NodeInfoList_GetServerNodeInfo(void); // the server
DWCNodeInfo* DWCi_NodeInfoList_GetNodeInfoForIndex(int index);
DWCNodeInfo* DWCi_NodeInfoList_GetNodeInfoForProfileID(int profileId);
DWCNodeInfo* DWCi_NodeInfoList_GetNodeInfoForAID(u8 aid);
int DWCi_StopMeshMaking(void);
BOOL DWCi_IsFullMesh(void);
void fn_806CD4E0(void);

int DWCi_QR2Startup(int profileId); // starts the reporting library
void DWCi_ProcessMatchPollingPacket(const u32* data);
void DWCi_ResetMatchParam(int level);
void DWCi_SetMatchCommonParam(u8 connectMode, u8 maxNodeNum, DWCConnectCallback callback, void* param);
SBError DWCi_SBUpdateAsync(int profileId);
NegotiateError DWCi_NNStartupAsync(BOOL isChild, int cookie, DWCNodeInfo* node);

// Commands to and from the other consoles
int DWCi_SendMatchCommand(u8 command, int profileId, u32 ip, u16 port, const u32* data, int dataNum);
BOOL DWCi_ProcessRecvMatchCommand(u8 command, int profileId, u32 ip, u16 port, const u32* data, int dataNum);

// Answer to a console that wants to connect
u8 DWCi_CheckResvCommand(int profileId, u32 qr2Ip, u32 qr2Port, u32 matchType, BOOL isGroupId, u32 connectionType,
               u8* userData, BOOL isMesh);
u8 DWCi_CheckResvCommand_Sub(int profileId, u32 qr2Ip, u32 qr2Port, u32 matchType, BOOL isGroupId, u32 connectionType,
               u8* userData, BOOL isMesh);
int DWCi_ProcessResvOK(int profileId, u32 ip, u16 port);
int DWCi_SendResvCommand(int profileId, BOOL isDelayed);
int DWCi_SendResvCommandToFriend(BOOL isDelayed, BOOL keepIndex, int lastProfileId);
BOOL DWCi_RetryReserving(int lastProfileId);
BOOL DWCi_CancelPreConnectedServerProcessWithResetLevel(int profileId, int level);
BOOL DWCi_CancelPreConnectedClientProcess(int profileId);
void DWCi_PostProcessConnection(int step);
void fn_806C2880(void);
BOOL DWCi_PostProcessSVConnectionHybrid(void);
BOOL DWCi_PostProcessSVConnectionFullmesh(void);
void DWCi_DoCancelMatch(void);
void DWCi_RestartFromCancel(int level);
BOOL DWCi_CloseShutdownClientSC(u32 bitmap);
void DWCi_SendMatchSynPacket(u8 aid, u16 type);
BOOL DWCi_ProcessMatchSynTimeout(void);
BOOL DWCi_ProcessCancelMatchSynCommand(int profileId, int command, int clientProfileId);
BOOL DWCi_ProcessCancelMatchSynTimeout(void);

// Errors of the GameSpy SDK; they return the error, or 0 if the matching can go on.
int fn_806C5C10(int result); // GP
int DWCi_HandleSBError(int result); // server browsing
int DWCi_HandleQR2Error(int result); // query and reporting
int fn_806C6470(int result); // GT2

void DWCi_SBCallback(ServerBrowser browser, SBCallbackReason reason, SBServer server, void* param);
void DWCi_SBPrintServerData(SBServer server); // logs the server
BOOL DWCi_EvaluateServers(BOOL mustSort);   // evaluates the servers, FALSE if none is left
void DWCi_RandomizeServers(void);

// Callbacks of the reporting library
void DWCi_QR2ServerKeyCallback(int key, qr2_buffer_t buffer, void* param);
void DWCi_QR2PlayerKeyCallback(int key, int index, qr2_buffer_t buffer, void* param);
void DWCi_QR2TeamKeyCallback(int key, int index, qr2_buffer_t buffer, void* param);
void DWCi_QR2KeyListCallback(qr2_key_type type, qr2_keybuffer_t buffer, void* param);
int DWCi_QR2CountCallback(qr2_key_type type, void* param);
void DWCi_QR2AddErrorCallback(qr2_error_t error, char* message, void* param);
void DWCi_QR2PublicAddrCallback(unsigned int ip, unsigned short port, void* param);
void DWCi_QR2NatnegCallback(int cookie, void* param);
void DWCi_QR2ClientMsgCallback(char* message, int length, void* param);

// Callbacks of the NAT negotiation
void DWCi_NNProgressCallback(NegotiateState state, void* param);
void DWCi_NNCompletedCallback(NegotiateResult result, SOCKET socket, struct sockaddr_in* address, void* param);

BOOL DWCi_SendServerDownQuery(void);
void DWCi_SetupGameServer_InterChange(BOOL isNewGroup);
BOOL DWCi_ProcessRequestMatch(u8 aid, BOOL suspend, int reply);
BOOL DWCi_StartMatch(void);
BOOL DWCi_RequestSuspendMatchAsync(BOOL suspend, DWCSuspendCallback callback, void* param);
BOOL DWCi_RequestSuspendMatchProcess(void);
BOOL DWCi_RequestSuspendMatch(BOOL suspend);
BOOL DWCi_NodeInfoList_RemoveProfileID(int profileId); // forgets a console
s64 DWCi_GetNextMeshMakeTryTick(void);

void fn_806CD450(int profileId);
void fn_806CD460(void);

#ifdef __cplusplus
}
#endif

#endif
