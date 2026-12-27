// Friend list of the DWC library: keeps it in step with the buddy list of the GameSpy server.
#ifndef DWC_FRIEND_H
#define DWC_FRIEND_H

#include "dwc/dwc_account.h"

#include "gp.h"
#include <types.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef void (*DWCUpdateServersCallback)(int error, BOOL changed, void* param);
typedef void (*DWCFriendStatusCallback)(int index, u8 status, const char* statusString, void* param);
typedef void (*DWCDeleteFriendCallback)(int deletedIndex, int sourceIndex, void* param);
typedef void (*DWCBuddyFriendCallback)(int index, void* param);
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

u8 fn_806ABCF0(const DWCAccount* account, char* statusString);
u8 fn_806ABD00(const DWCAccount* account, u8* maxEntry, u8* numEntry, char* statusString);
BOOL fn_806ABE70(const char* statusString);
BOOL fn_806ABEE0(char* statusString);
BOOL fn_806ABF40(void);
void DWC_DeleteBuddyFriendData(DWCAccount* account);
BOOL fn_806AC070(DWCBuddyFriendCallback callback, void* param);
BOOL fn_806AC0A0(char* data, void* param);
void fn_806AC210(DWCFriendControl* control, GPConnection* connection, const u16* playerName, DWCAccount* list,
                 int listLength);
void fn_806AC360(void);
BOOL fn_806AC820(void);
void fn_806AC850(const char* authToken, const char* partnerChallenge, DWCUpdateServersCallback updateCallback, void* updateParam,
                 DWCFriendStatusCallback statusCallback, void* statusParam, DWCDeleteFriendCallback deleteCallback,
                 void* deleteParam);
void fn_806AC8F0(int error, int code);
void fn_806AC9E0(GPConnection* connection, GPRecvBuddyRequestArg* arg, void* param);
BOOL fn_806ACA80(GPConnection* connection, GPRecvBuddyAuthArg* arg, void* param);
void fn_806ACB10(GPConnection* connection, GPRecvBuddyStatusArg* arg, void* param);
int fn_806ACC80(int index);
int fn_806ACCF0(int profileId);
void fn_806ACDB0(void);
GPResult fn_806ACE00(int status, const char* statusString, const char* locationString);
void fn_806ACF20(void);
BOOL fn_806AD690(const DWCAccount* account, GPBuddyStatus* status);
void fn_806AE4A0(void);
void fn_806AE4B0(void);

#ifdef __cplusplus
}
#endif

#endif
