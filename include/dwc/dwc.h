// Interface of the DWC library (Nintendo Wi-Fi Connection) for a game: everything that needs no type of the GameSpy SDK.
// The other headers in this folder hold the rest, which only the library uses.
#ifndef DWC_DWC_H
#define DWC_DWC_H

#include "dwc/dwc_account.h"
#include <types.h>

#ifdef __cplusplus
extern "C" {
#endif

// Friends
typedef void (*DWCUpdateServersCallback)(int error, BOOL changed, void* param);
typedef void (*DWCFriendStatusCallback)(int index, u8 status, const char* statusString, void* param);
typedef void (*DWCDeleteFriendCallback)(int deletedIndex, int sourceIndex, void* param);
typedef void (*DWCBuddyFriendCallback)(int index, void* param);

u8 fn_806ABCF0(const DWCAccount* account, char* statusString);
BOOL fn_806ABE70(const char* statusString);
BOOL fn_806ABEE0(char* statusString);
BOOL fn_806ABF40(void);
void DWC_DeleteBuddyFriendData(DWCAccount* account);
BOOL fn_806AC070(DWCBuddyFriendCallback callback, void* param);
BOOL fn_806AC0A0(char* data, void* param);

// Login, matching and connections
typedef void (*DWCLoginCallback)(int error, int profileId, void* param);
typedef void (*DWCConnectCallback)(int error, BOOL cancel, BOOL self, BOOL isServer, int index, void* param);
typedef void (*DWCSuspendCallback)(int error, int suspend, void* param);
typedef void (*DWCNewClientCallback)(int index, void* param);
typedef int (*DWCEvalCallback)(int index, void* param);
typedef BOOL (*DWCAttemptCallback)(u8* userData, void* param);
typedef void (*DWCConnectionClosedCallback)(int error, BOOL isLocal, BOOL isServer, u8 aid, int index, void* param);

void fn_806AF6A0(DWCUserData* userData, int productId, const char* secretKey, int sendSize, int recvSize,
                 DWCAccount* list, int listLength);
void fn_806AF910(void);
void fn_806AFAA0(void); // process
BOOL fn_806AFDB0(const wchar_t* playerName, const char* reserved, DWCLoginCallback callback, void* param);
BOOL fn_806B0180(const wchar_t* reserved, DWCUpdateServersCallback updateCallback, void* updateParam,
                 DWCFriendStatusCallback statusCallback, void* statusParam, DWCDeleteFriendCallback deleteCallback,
                 void* deleteParam);
BOOL fn_806B0260(int type, u8 playerNum, const char* filter, DWCConnectCallback callback, void* param,
                 DWCNewClientCallback newClientCallback, void* newClientParam,
                 DWCEvalCallback evalCallback, void* evalParam,
                 DWCAttemptCallback attemptCallback, const u8* userData, void* attemptParam);
BOOL fn_806B0410(int type, u8 playerNum, DWCConnectCallback callback, void* param,
                 DWCNewClientCallback newClientCallback, void* newClientParam,
                 DWCAttemptCallback attemptCallback, const u8* userData, void* attemptParam);
BOOL fn_806B05B0(int type, int serverIndex, DWCConnectCallback callback, void* param,
                 DWCNewClientCallback newClientCallback, void* newClientParam,
                 DWCAttemptCallback attemptCallback, const u8* userData, void* attemptParam);
BOOL fn_806B0950(DWCConnectionClosedCallback callback, void* param);
int fn_806B0980(void);
int fn_806B0CF0(u8 aid);

// A console of a match has an id ("aid"). 0xFF: none.
int fn_806B0DE0(void);     // number of consoles
u8 fn_806B0E30(void);      // this console
int fn_806B0EB0(u8** aids); // all consoles that are connected
BOOL fn_806B1170(u8 aid);  // TRUE if the console can be used
u8 fn_806B1250(void);      // the server

// Keys that the application adds to the server list, and the match
u8 fn_806B3220(u8 id, const char* name, const int* value);
u8 fn_806B3680(u8 id, const char* name, const char* value);
int fn_806B3AE0(int index, const char* key, int defaultValue);
const char* fn_806B3B80(int index, const char* key, const char* defaultValue);
u32 fn_806B3C20(void); // id of the match
BOOL fn_806B3C40(BOOL suspend, DWCSuspendCallback callback, void* param);
BOOL fn_806B3CC0(void); // TRUE if the match accepts no more consoles

// Transfer of data
typedef void (*DWCUserSendCallback)(int size, u8 aid, void* param);
typedef void (*DWCUserRecvCallback)(u8 aid, u8* buffer, int size, void* param);
typedef void (*DWCUserRecvTimeoutCallback)(u8 aid, void* param);
typedef void (*DWCUserPingCallback)(int latency, u8 aid, void* param);

BOOL fn_806CD870(u8 aid);
BOOL fn_806CDA90(u8 aid, const void* buffer, int size);
BOOL fn_806CDD00(u8 aid, const void* buffer, int size);
BOOL fn_806CDE00(u8 aid, void* buffer, int size);
BOOL fn_806CDE80(u8 aid);
BOOL fn_806CDF30(DWCUserSendCallback callback, void* param);
BOOL fn_806CDF60(DWCUserRecvCallback callback, void* param);
BOOL fn_806CDF90(DWCUserRecvTimeoutCallback callback, void* param);
BOOL fn_806CDFC0(DWCUserPingCallback callback, void* param);
BOOL fn_806CDFF0(u8 aid, u32 time);
BOOL fn_806CE060(u32 time);

// Match in the local network: start, callbacks, work of each frame and end; number of this console or -1, number of
// connected players, message to a player
void fn_806A8200(int arg0);
void fn_806A8270(void (*callback)(int player, u8* message, int size));
void fn_806A8280(void (*callback)(int size, int player));
void fn_806A8290(void);
BOOL fn_806A8D90(int playerNum, void (*callback)(int result));
void fn_806A8DB0(void);
int fn_806A8E40(void);
int fn_806A8E70(void);
BOOL fn_806A8E80(int player, const u8* message, int size, BOOL reliable);

#ifdef __cplusplus
}
#endif

#endif
