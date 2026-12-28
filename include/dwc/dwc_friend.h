// Friend list of the DWC library: keeps it in step with the buddy list of the GameSpy server.
#ifndef DWC_FRIEND_H
#define DWC_FRIEND_H

#include "dwc/dwc.h"
#include "dwc/dwc_account.h"

#include "gp.h"
#include <types.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef void (*DWCSaveToServerCallback)(BOOL success, BOOL isPublic, void* param);

// 0x68 bytes
typedef struct DWCFriendControl {
    /* 0x00 */ int mState; // 1 while the servers are updated, 2 when that is complete
    /* 0x04 */ GPConnection* mGpConnection;
    /* 0x08 */ int mProcessCount;
    /* 0x10 */ s64 mLastProcess;
    /* 0x18 */ int mListLength;
    /* 0x1C */ DWCAccount* mList;
    /* 0x20 */ u8 mIndex; // next entry to send to the server
    /* 0x21 */ u8 mChanged;
    /* 0x22 */ u8 mListState;
    /* 0x23 */ u8 mListCount;
    /* 0x24 */ u32 mSaveCount;
    /* 0x28 */ int mProfileId;
    /* 0x2C */ const u16* mPlayerName;
    /* 0x30 */ DWCUpdateServersCallback mUpdateCallback;
    /* 0x34 */ void* mUpdateParam;
    /* 0x38 */ DWCFriendStatusCallback mStatusCallback;
    /* 0x3C */ void* mStatusParam;
    /* 0x40 */ DWCDeleteFriendCallback mDeleteCallback;
    /* 0x44 */ void* mDeleteParam;
    /* 0x48 */ DWCBuddyFriendCallback mBuddyCallback;
    /* 0x4C */ void* mBuddyParam;
    /* 0x50 */ void* mUnk50;
    /* 0x54 */ void* mUnk54;
    /* 0x58 */ DWCSaveToServerCallback mSaveCallback;
    /* 0x5C */ void* mUnk5C;
    /* 0x60 */ GPProfile* mProfiles; // argument of the search for reverse buddies
} DWCFriendControl;

u8 DWC_GetFriendStatusSC(const DWCAccount* account, u8* maxEntry, u8* numEntry, char* statusString);
void DWCi_FriendInit(DWCFriendControl* control, GPConnection* connection, const u16* playerName, DWCAccount* list,
                 int listLength);
void DWCi_FriendProcess(void);
BOOL fn_806AC820(void);
void DWCi_UpdateServersAsync(const char* authToken, const char* partnerChallenge, DWCUpdateServersCallback updateCallback, void* updateParam,
                 DWCFriendStatusCallback statusCallback, void* statusParam, DWCDeleteFriendCallback deleteCallback,
                 void* deleteParam);
void DWCi_StopFriendProcess(int error, int code);
void DWCi_GPRecvBuddyRequestCallback(GPConnection* connection, GPRecvBuddyRequestArg* arg, void* param);
BOOL DWCi_GPRecvBuddyAuthCallback(GPConnection* connection, GPRecvBuddyAuthArg* arg, void* param);
void DWCi_GPRecvBuddyStatusCallback(GPConnection* connection, GPRecvBuddyStatusArg* arg, void* param);
int DWCi_GetProfileIDFromList(int index);
int DWCi_GetFriendListIndex(int profileId);
void DWCi_InitGPProcessCount(void);
GPResult DWCi_SetGPStatus(int status, const char* statusString, const char* locationString);
void DWCi_ShutdownFriend(void);
BOOL DWCi_GetFriendBuddyStatus(const DWCAccount* account, GPBuddyStatus* status);
void DWCi_BeginCloseStatsConnection(void);
void DWCi_EndCloseStatsConnection(void);

#ifdef __cplusplus
}
#endif

#endif
