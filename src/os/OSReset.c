#include "os/OSReset.h"

static const char lbl_8079D894[] = "OSReturnToDataManager(): Falied to boot system menu.";

void fn_805F38A0(u32 arg) {
    u32 resetType = fn_805EC060(arg);

    __OSStopPlayRecord();
    __OSUnRegisterStateEvent();
    if ((u8)resetType == 0x81) {
        OSDisableScheduler();
        __OSShutdownDevices(4);
        OSEnableScheduler();
        fn_805F86B0(arg);
    } else if ((u8)resetType == 0x80) {
        OSDisableScheduler();
        __OSShutdownDevices(4);
        OSEnableScheduler();
        fn_805F3430(arg, lbl_8087FC48);
    }
    OSDisableScheduler();
    __OSShutdownDevices(1);
    if (__OSInNandBoot != FALSE || __OSInReboot != FALSE) {
        __OSInitSTM();
    }
    __OSHotReset();
    OSPanic("OSReset.c", 0x40A, "__OSHotReset(): Falied to reset system.");
}

void __OSReturnToMenu(u8 menuMode) {
    u8 discState;
    u8 mode;
    OSStateFlags flags;
    u32 rtcFlags;

    __OSStopPlayRecord();
    __OSUnRegisterStateEvent();
    __DVDPrepareReset();
    __OSReadStateFlags(&flags);
    discState = flags.discState;
    if (__DVDGetCoverStatus() != 2) {
        mode = 3;
    } else {
        if (discState == 1) {
            if (__OSGetRTCFlags(&rtcFlags) != FALSE && rtcFlags == 0) {
                mode = 1;
            } else {
                mode = 2;
            }
        } else {
            mode = 2;
        }
    }
    flags.discState = mode;
    flags.version = 3;
    flags.menuMode = menuMode;
    __OSClearRTCFlags();
    __OSWriteStateFlags(&flags);
    OSSetArenaLo(0x81280000);
    OSSetArenaHi(0x812F0000);
    if (ESP_InitLib() != 0) {
        OSStateFlags menuFlags;

        __OSReadStateFlags(&menuFlags);
        menuFlags.discState = 2;
        menuFlags.version = 3;
        __OSClearRTCFlags();
        __OSWriteStateFlags(&menuFlags);
        __OSLaunchMenu();
        OSDisableScheduler();
        __VISetRGBModeImm();
        if (__OSInNandBoot != FALSE || __OSInReboot != FALSE) {
            __OSInitSTM();
        }
        __OSHotReset();
        OSPanic("OSReset.c", 0x40A, "__OSHotReset(): Falied to reset system.");
        OSPanic("OSReset.c", 0x3F2, "__OSReturnToMenu(): Falied to boot system menu.");
    
    } else {
        ESTicketView* ticketView = OSAllocFromMEM1ArenaLo(0xE0, 0x20);
        if (ticketView == 0) {
            OSStateFlags menuFlags;

            __OSReadStateFlags(&menuFlags);
            menuFlags.discState = 2;
            menuFlags.version = 3;
            __OSClearRTCFlags();
            __OSWriteStateFlags(&menuFlags);
            __OSLaunchMenu();
            OSDisableScheduler();
            __VISetRGBModeImm();
            if (__OSInNandBoot != FALSE || __OSInReboot != FALSE) {
                __OSInitSTM();
            }
            __OSHotReset();
            OSPanic("OSReset.c", 0x40A, "__OSHotReset(): Falied to reset system.");
            OSPanic("OSReset.c", 0x3F2, "__OSReturnToMenu(): Falied to boot system menu.");
        }
        memset(ticketView, 0, 0xE0);
        if (ESP_DiGetTicketView(0, ticketView) == 0 && OSPlayTimeIsLimited() != FALSE) {
            u32 playTimeRemaining;
            s32 playTimeType;

            playTimeType = 0;
            playTimeRemaining = -1;
            __OSGetPlayTime(ticketView, &playTimeType, &playTimeRemaining);
            if (playTimeRemaining == 0) {
                __OSWriteExpiredFlagIfSet();
            }
        }
        OSDisableScheduler();
        __OSShutdownDevices(5);
        OSEnableScheduler();
        __OSLaunchMenu();
        OSDisableScheduler();
        __VISetRGBModeImm();
        if (__OSInNandBoot != FALSE || __OSInReboot != FALSE) {
            __OSInitSTM();
        }
        __OSHotReset();
        OSPanic("OSReset.c", 0x40A, "__OSHotReset(): Falied to reset system.");
    }
}

void OSReturnToMenu(void) {
    __OSReturnToMenu(0);
    OSPanic("OSReset.c", 0x37F, "OSReturnToMenu(): Falied to boot system menu.");
}

void OSReturnToDataManager(void) {
    __OSReturnToMenu(1);
    OSPanic("OSReset.c", 0x391, lbl_8079D894);
}

void fn_805F3C90(void) {
    OSStateFlags flags;

    __OSReadStateFlags(&flags);
    flags.discState = 2;
    flags.version = 3;
    __OSClearRTCFlags();
    __OSWriteStateFlags(&flags);
    __OSLaunchMenu();
    OSDisableScheduler();
    __VISetRGBModeImm();
    if (__OSInNandBoot != FALSE || __OSInReboot != FALSE) {
        __OSInitSTM();
    }
    __OSHotReset();
    OSPanic("OSReset.c", 0x40A, "__OSHotReset(): Falied to reset system.");
    OSPanic("OSReset.c", 0x3F2, "__OSReturnToMenu(): Falied to boot system menu.");
}

void __OSHotResetForError(void) {
    if (__OSInNandBoot != FALSE || __OSInReboot != FALSE) {
        __OSInitSTM();
    }
    __OSHotReset();
    OSPanic("OSReset.c", 0x40A, "__OSHotReset(): Falied to reset system.");
}

u32 OSGetResetCode(void) {
    if (__OSRebootParams.valid != 0) {
        return __OSRebootParams.resetCode | 0x80000000;
    }
    return (*(u32*)0xCC003024) >> 3;
}

void OSResetSystem(BOOL reset, u32 resetCode, BOOL forceMenu) {
    (void)reset;
    (void)resetCode;
    (void)forceMenu;
    OSPanic("OSReset.c", 0x4A1, "OSResetSystem() is obsoleted. It doesn't work any longer.");
}
