// Main module of the DWC library: connections between the consoles of a match.
#ifndef DWC_MAIN_H
#define DWC_MAIN_H

#include "dwc/dwc_account.h"
#include "dwc/dwc_friend.h"
#include "dwc/dwc_login.h"
#include "dwc/dwc_match.h"

#include "gt2.h"
#include <types.h>

#ifdef __cplusplus
extern "C" {
#endif

enum DWCState {
    DWC_STATE_INIT = 0,
    DWC_STATE_AVAILABLE_CHECK = 1,
    DWC_STATE_LOGIN = 2,
    DWC_STATE_ONLINE = 3,
    DWC_STATE_MATCHING = 4,
    DWC_STATE_CONNECTED = 5
};

typedef void (*DWCConnectionClosedCallback)(int error, BOOL isLocal, BOOL isServer, u8 aid, int index, void* param);

// User data of a GT2 connection
typedef struct DWCConnectionInfo {
    /* 0x00 */ u8 mIndex;
    /* 0x01 */ u8 mAid;
    /* 0x04 */ int mProfileId;
} DWCConnectionInfo;

void fn_806AF6A0(DWCUserData* userData, int productId, const char* secretKey, int sendSize, int recvSize,
                 DWCAccount* list, int listLength);
void fn_806AF910(void);
void fn_806AFAA0(void); // process
BOOL fn_806AFDB0(const wchar_t* playerName, const char* reserved, DWCLoginCallback callback, void* param);
BOOL fn_806B0180(const wchar_t* reserved, DWCUpdateServersCallback updateCallback, void* updateParam,
                 DWCFriendStatusCallback statusCallback, void* statusParam, DWCDeleteFriendCallback deleteCallback,
                 void* deleteParam);
BOOL fn_806B0260(u8 type, u8 playerNum, const char* filter, DWCConnectCallback callback, void* param,
                 DWCNewClientCallback newClientCallback, void* newClientParam,
                 DWCEvalCallback evalCallback, void* evalParam,
                 DWCAttemptCallback attemptCallback, const u8* userData, void* attemptParam);
BOOL fn_806B0410(u8 type, u8 playerNum, DWCConnectCallback callback, void* param,
                 DWCNewClientCallback newClientCallback, void* newClientParam,
                 DWCAttemptCallback attemptCallback, const u8* userData, void* attemptParam);
BOOL fn_806B05B0(u8 type, int serverIndex, DWCConnectCallback callback, void* param,
                 DWCNewClientCallback newClientCallback, void* newClientParam,
                 DWCAttemptCallback attemptCallback, const u8* userData, void* attemptParam);
BOOL fn_806B0950(DWCConnectionClosedCallback callback, void* param);
int fn_806B0980(void);
int fn_806B0CF0(u8 aid);

// A console of a match has an id ("aid"). 0xFF: none.
int fn_806B0DE0(void);     // number of consoles
u8 fn_806B0E30(void);      // this console
int fn_806B0EB0(u8** aids); // all consoles that are connected
u32 fn_806B0F80(void);     // one bit for each console
BOOL fn_806B1170(u8 aid);  // TRUE if the console can be used
int fn_806B1230(void);     // DWCState
u8 fn_806B1250(void);      // the server
BOOL fn_806B12F0(void);    // TRUE if this console is the server

// Makes the GT2 socket. Returns 0 if it exists afterwards.
int fn_806B13C0(void);

GT2Connection fn_806B14D0(u8 aid); // NULL if there is none
u8 fn_806B1570(GT2Connection connection);
int fn_806B15B0(void); // free entry of the list, or -1
GT2Connection* fn_806B1660(int index);
GT2Connection* fn_806B1680(int profileId, BOOL unk);
DWCConnectionInfo* fn_806B1710(int index);
BOOL fn_806B1730(u8 aid);
int fn_806B17B0(int result); // GPResult
int fn_806B1910(int result); // GT2Result
int fn_806B1A00(u8 aid);     // closes the connection at once

void fn_806B25F0(GT2Connection connection, GT2Byte* message, int size, GT2Bool reliable);
void fn_806B2600(GT2Connection connection, int reason, BOOL hasNoConnection, int aid);

u8 fn_806B30A0(void); // the server, also while the match is being made

#ifdef __cplusplus
}
#endif

#endif
