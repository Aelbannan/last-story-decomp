#include "dwc/dwc_alloc.h"
#include "dwc/dwc_auth_interface.h"
#include "dwc/dwc_common.h"
#include "dwc/dwc_console.h"
#include "dwc/dwc_gamespy.h"
#include "dwc/dwc_init.h"

#include <string.h>

extern char StatsServerHostname[64];

static u32 sGameCode;
static BOOL sIsInitialized;

// 0x806A7150: starts the library. The server is 0 for the one of the development.
int DWC_Init(int server, const char* gameName, u32 gameCode, DWCAllocFunc alloc, DWCFreeFunc free) {
    OSRegisterVersion("<< RVL_SDK - DWC \trelease build: Aug 27 2010 19:01:14 (0x4302_172) >>");
    DWCi_SetMemFunc(alloc, free);

    if (!DWCi_Auth_InitInterface(server)) {
        DWC_Printf(DWC_WARN, "Failed to initialize auth interface.\n");
        return -1;
    }

    sGameCode = gameCode;
    gsiMemoryCallbacksSet(DWCi_GsMalloc, DWCi_GsFree, DWCi_GsRealloc, DWCi_GsMemalign);
    strcpy(gcd_gamename, gameName);
    if (server == 0) {
        strcpy(StatsServerHostname, "sdkdev.gamespy.com");
    } else {
        strcpy(StatsServerHostname, "gamestats.gs.nintendowifi.net");
    }

    sIsInitialized = TRUE;
    DWCi_Np_GetConsoleId();

    return 0;
}

// 0x806A7250: ends the library
void DWC_Shutdown(void) {
    gsiMemoryCallbacksSet(DWCi_GsMalloc, DWCi_GsFree, DWCi_GsRealloc, DWCi_GsMemalign);
    gethostbyname("clear");
    fn_806CF030();
    sIsInitialized = FALSE;
}

u32 DWCi_GetGamecode(void) {
    return sGameCode;
}
