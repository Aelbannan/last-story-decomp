#include <revolution/OS.h>

extern s32 NWC24iPrepareShutdown(void);
extern s32 NWC24SuspendScheduler(void);
extern s32 NWC24iSynchronizeRtcCounter(BOOL val);

void __OSInitNet(void) {
    s32 error;
    OSIOSRev rev;

    __OSGetIOSRev(&rev);

    if (rev.idLo <= 4 || rev.idLo == 9) {
        return;
    }

    error = NWC24iPrepareShutdown();
    if (error != 0) {
        if (error < 0) {
            OSReport("Failed to register network shutdown function. %d\n", error);
        }
        error = NWC24SuspendScheduler();
        if (error < 0) {
            OSReport("Failed to suspend the WiiConnect24 scheduler. %d\n", error);
        }
    }

    if (!__OSInIPL) {
        error = NWC24iSynchronizeRtcCounter(FALSE);
        if (error != 0) {
            OSReport("Failed to synchronize time with network resource managers. %d\n", error);
        }
    }
}
