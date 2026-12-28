#include "dwc/dwc_console.h"

#include "dwc/dwc_common.h"
#include "revoex/NWC24UserId.h"

#include <revolution/OS.h>
#include <revolution/VF/VFInternal.h>

#define WORK_SIZE 0x4000
#define CODE_WORK_SIZE 0x8000

static BOOL sRead;
static u64 sFriendCode;

u64 DWCi_Np_GetConsoleId(void) {
    int state;
    void* buffer;
    void* work;

    if (!sRead) {
        state = VFIsAvailable();  // 1 if the game has started the library already
        buffer = DWC_AllocEx(3, WORK_SIZE, 32);
        work = DWC_AllocEx(3, CODE_WORK_SIZE, 32);
        sRead = TRUE;

        if (state != 1) {
            VFInitEx(work, CODE_WORK_SIZE);
        }

        if (NWC24GetMyUserId(&sFriendCode) == NWC24_OK) {
            DWC_Printf(DWC_UTIL, " get console friend code = %016lld\n", sFriendCode);
        } else {
            DWC_Printf(DWC_UTIL, " failed to get console friend code.\n");
            sFriendCode = 0;
        }

        if (state != 1) {
            VFFinalize();
        }

        DWC_Free(3, buffer, 0);
        DWC_Free(3, work, 0);
    }

    return sFriendCode;
}

const char* DWCi_Np_GetConsoleName(void) {
    return "Wii";
}

const char* DWCi_Np_GetAppGameName(void) {
    return OSGetAppGamename();
}
