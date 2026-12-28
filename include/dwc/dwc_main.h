// Main module of the DWC library: connections between the consoles of a match.
#ifndef DWC_MAIN_H
#define DWC_MAIN_H

#include "dwc/dwc.h"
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

// User data of a GT2 connection
typedef struct DWCConnectionInfo {
    /* 0x00 */ u8 mIndex;
    /* 0x01 */ u8 mAid;
    /* 0x04 */ int mProfileId;
} DWCConnectionInfo;

u32 DWC_GetAIDBitmap(void);     // one bit for each console
int DWC_GetState(void);     // DWCState
BOOL DWC_IsServerMyself(void);    // TRUE if this console is the server

// Makes the GT2 socket. Returns 0 if it exists afterwards.
int DWCi_GT2Startup(void);

GT2Connection DWCi_GetGT2Connection(u8 aid); // NULL if there is none
u8 DWCi_GetConnectionAID(GT2Connection connection);
int DWCi_GT2GetConnectionListIdx(void); // free entry of the list, or -1
GT2Connection* DWCi_GetGT2ConnectionByIdx(int index);
GT2Connection* DWCi_GetGT2ConnectionByProfileID(int profileId, BOOL unk);
DWCConnectionInfo* DWCi_GetConnectionInfoByIdx(int index);
BOOL DWCi_IsValidAID(u8 aid);
int fn_806B17B0(int result); // GPResult
int fn_806B1910(int result); // GT2Result
int DWCi_CloseConnectionHard(u8 aid);     // closes the connection at once

void DWCi_GT2ReceivedCallback(GT2Connection connection, GT2Byte* message, int size, GT2Bool reliable);
void DWCi_GT2ClosedProcess(GT2Connection connection, int reason, BOOL hasNoConnection, int aid);

u8 DWCi_GetServerOrSubServerAID(void); // the server, also while the match is being made

#ifdef __cplusplus
}
#endif

#endif
