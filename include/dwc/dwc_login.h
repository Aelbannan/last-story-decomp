// Login of the DWC library: authentication and connection to the GameSpy profile server.
#ifndef DWC_LOGIN_H
#define DWC_LOGIN_H

#include "dwc/dwc.h"
#include "dwc/dwc_account.h"

#include "gp.h"
#include <types.h>

#ifdef __cplusplus
extern "C" {
#endif

enum DWCLoginState {
    DWC_LOGIN_STATE_INIT = 0,
    DWC_LOGIN_STATE_AUTH = 1,      // remote authentication
    DWC_LOGIN_STATE_CONNECT = 2,   // connects to the profile server
    DWC_LOGIN_STATE_CREATE = 3,    // connects with a new login id
    DWC_LOGIN_STATE_SET_INFO = 4,  // waits for the name of the new login id
    DWC_LOGIN_STATE_CONNECTED = 5
};

// 0x268 bytes
typedef struct DWCLoginControl {
    /* 0x000 */ GPConnection* mGpConnection;
    /* 0x004 */ int mState;
    /* 0x008 */ int mProductId; // for gpInitialize
    /* 0x00C */ u32 mGameCode;
    /* 0x010 */ const wchar_t* mPlayerName;
    /* 0x014 */ DWCLoginCallback mCallback;
    /* 0x018 */ void* mParam;
    /* 0x01C */ DWCUserData* mUserData;
    /* 0x020 */ u32 mUnk20[4];
    /* 0x030 */ BOOL mConnecting;
    /* 0x038 */ s64 mConnectStart;
    /* 0x040 */ DWCAccount mTempLoginId;
    /* 0x04C */ char mAuthToken[256];
    /* 0x14C */ char mPartnerChallenge[256];
    /* 0x24C */ char mLoginName[24];
} DWCLoginControl;

void DWCi_LoginInit(DWCLoginControl* control, DWCUserData* userData, GPConnection* connection, int productId,
                 u32 gameCode, const wchar_t* playerName, DWCLoginCallback callback, void* param);
BOOL DWCi_LoginAsync(void);
void DWCi_LoginProcess(void);

// Data of the player that is logged in, NULL before the login.
DWCUserData* DWCi_GetUserData(void);

// Ends the login with an error, and the end of the module.
void DWCi_StopLogin(int error, int code);
void DWCi_ShutdownLogin(void);

BOOL DWCi_CheckLogin(void);

#ifdef __cplusplus
}
#endif

#endif
