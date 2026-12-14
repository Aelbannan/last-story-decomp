#include "os/OSStateTM.h"

static const char lbl_807A9928[] = "OSStateTM.c";
static const char lbl_807A9934[] = "Error: The firmware doesn't support shutdown feature.";
static const char lbl_807A996C[] = "Error: The firmware doesn't support reboot feature.";
static const char lbl_807A99A4[] = "Error on STM state event handler";

void __OSShutdownToSBY(void) {
    *(u16*)0xCC002002 = 0;
    if (StmReady_8087FC74 == FALSE) {
        OSPanic(lbl_807A9928, 0x15C, lbl_807A9934);
    }
    lbl_807CC0A0[0] = 0;
    fn_8061D080(StmImDesc_8087FC78, 0x2003, lbl_807CC0A0, 0x20, lbl_807CC0C0, 0x20);
    OSDisableInterrupts();
    ICFlashInvalidate();
    while (1)
        ;
}

void __OSHotReset(void) {
    *(u16*)0xCC002002 = 0;
    if (StmReady_8087FC74 == FALSE) {
        OSPanic(lbl_807A9928, 0x19C, lbl_807A996C);
    }
    fn_8061D080(StmImDesc_8087FC78, 0x2001, lbl_807CC0A0, 0x20, lbl_807CC0C0, 0x20);
    OSDisableInterrupts();
    ICFlashInvalidate();
    while (1)
        ;
}

BOOL __OSSetVIForceDimming(u32 arg0, u32 arg1, u32 arg2) {
    s32 result;

    if (StmReady_8087FC74 == FALSE) {
        return -10;
    }
    {
        u32 mask = OSDisableInterrupts();
        if (StmVdInUse_8087FC84 != FALSE) {
            OSRestoreInterrupts(mask);
            return FALSE;
        }
        StmVdInUse_8087FC84 = TRUE;
        OSRestoreInterrupts(mask);
    }

    lbl_807CC0E0[0] = (arg0 << 7) | arg2 | (arg1 << 3);
    lbl_807CC0E0[1] = 0;
    lbl_807CC0E0[2] = 0;
    lbl_807CC0E0[3] = 0;
    lbl_807CC0E0[4] = 0;
    lbl_807CC0E0[5] = -1;
    lbl_807CC0E0[6] = 0xFFFF0000;
    lbl_807CC0E0[7] = 0;

    result = IOS_IoctlAsync(StmImDesc_8087FC78, 0x5001, lbl_807CC0E0, 0x20, lbl_807CC100, 0x20, fn_805F6EB0, 0);
    if (result != 0) {
        return result;
    }
    return TRUE;
}

s32 __OSSetIdleLEDMode(u32 mode) {
    if (StmReady_8087FC74 == FALSE) {
        return -6;
    }
    lbl_807CC0A0[0] = mode;
    return fn_8061D080(StmImDesc_8087FC78, 0x6002, lbl_807CC0A0, 0x20, lbl_807CC0C0, 0x20);
}

s32 __OSUnRegisterStateEvent(void) {
    s32 result;

    if (StmEhRegistered_8087FC80 == FALSE) {
        return 0;
    }
    if (StmReady_8087FC74 == FALSE) {
        return -6;
    }
    result = fn_8061D080(StmImDesc_8087FC78, 0x3002, lbl_807CC0A0, 0x20, lbl_807CC0C0, 0x20);
    if (result == 0) {
        StmEhRegistered_8087FC80 = FALSE;
    }
    return result;
}

s32 fn_805F6EB0(s32 result, u32 userData) {
    (void)result;
    (void)userData;
    StmVdInUse_8087FC84 = FALSE;
    return 0;
}

void __OSDefaultResetCallback_805F6EC0(void) {
}

void __OSDefaultPowerCallback_805F6ED0(void) {
}

s32 __OSStateEventHandler_805F6EE0(s32 result, u32 userData) {
    u32 event;
    BOOL resetPressed;
    (void)userData;
    if (result != 0) {
        OSPanic(lbl_807A9928, 0x334, lbl_807A99A4);
    }
    event = StmEhOutBuf_807CC080[0];
    StmEhRegistered_8087FC80 = FALSE;
    if ((event - 2) == 0) {
        resetPressed = ((*(u32*)0xCC003000 & 0x10000) == 0);
        if (resetPressed != FALSE) {
            u32 mask = OSDisableInterrupts();
            OSStateCallback callback = ResetCallback_8087FC8C;
            ResetDown_8087FC70 = TRUE;
            ResetCallback_8087FC8C = __OSDefaultResetCallback_805F6EC0;
            callback();
            OSRestoreInterrupts(mask);
            fn_806056A0(mask);
        }
        {
            u32 mask = OSDisableInterrupts();
            if (IOS_IoctlAsync(StmEhDesc_8087FC7C, 0x1000, StmEhInBuf_807CC060, 0x20, StmEhOutBuf_807CC080, 0x20,
                               __OSStateEventHandler_805F6EE0, 0) == 0) {
                StmEhRegistered_8087FC80 = TRUE;
            } else {
                StmEhRegistered_8087FC80 = FALSE;
            }
            OSRestoreInterrupts(mask);
        }
    }
    if (StmEhOutBuf_807CC080[0] == 0x800) {
        u32 mask = OSDisableInterrupts();
        OSStateCallback callback = PowerCallback_8087FC88;
        PowerCallback_8087FC88 = __OSDefaultPowerCallback_805F6ED0;
        callback();
        OSRestoreInterrupts(mask);
    }
    return 0;
}
