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
int fn_806A7150(int server, const char* gameName, u32 gameCode, DWCAllocFunc alloc, DWCFreeFunc free) {
    OSRegisterVersion("<< RVL_SDK - DWC \trelease build: Aug 27 2010 19:01:14 (0x4302_172) >>");
    fn_806A72C0(alloc, free);

    if (!fn_806D08E0(server)) {
        fn_806A76B0(DWC_WARN, "Failed to initialize auth interface.\n");
        return -1;
    }

    sGameCode = gameCode;
    gsiMemoryCallbacksSet(fn_806A7420, fn_806A75C0, fn_806A74C0, fn_806A75F0);
    strcpy(gcd_gamename, gameName);
    if (server == 0) {
        strcpy(StatsServerHostname, "sdkdev.gamespy.com");
    } else {
        strcpy(StatsServerHostname, "gamestats.gs.nintendowifi.net");
    }

    sIsInitialized = TRUE;
    fn_806AA690();

    return 0;
}

// 0x806A7250: ends the library
void fn_806A7250(void) {
    gsiMemoryCallbacksSet(fn_806A7420, fn_806A75C0, fn_806A74C0, fn_806A75F0);
    gethostbyname("clear");
    fn_806CF030();
    sIsInitialized = FALSE;
}

u32 fn_806A72B0(void) {
    return sGameCode;
}
