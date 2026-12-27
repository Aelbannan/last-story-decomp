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

u32 fn_806B0F80(void);     // one bit for each console
int fn_806B1230(void);     // DWCState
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
