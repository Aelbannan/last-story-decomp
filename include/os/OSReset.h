#pragma once
#ifndef OS_OSRESET_H
#define OS_OSRESET_H

#include "os/OSTypes.h"
#include "os/OSPlayTime.h"
#include "os/OSStateTM.h"

typedef struct OSStateFlags {
    u32 checksum;    // 0x00
    u8 reserved4;    // 0x04
    u8 version;      // 0x05
    u8 discState;    // 0x06
    u8 menuMode;     // 0x07
    u32 word8;       // 0x08
    u32 wordC;       // 0x0C
    u32 word10;      // 0x10
    u32 word14;      // 0x14
    u32 word18;      // 0x18
    u32 word1C;      // 0x1C
} OSStateFlags;

typedef struct OSRebootParams {
    u32 valid;       // 0x00
    u32 resetCode;   // 0x04
    u8 pad[0x14];    // 0x08..0x1B (params block is 0x1C bytes in retail)
} OSRebootParams;

ESTicketView* memset(ESTicketView* dest, s32 value, u32 size);

void __OSStopPlayRecord(void);
void __DVDPrepareReset(void);
u32 __DVDGetCoverStatus(void);
BOOL __OSReadStateFlags(OSStateFlags* flags);
BOOL __OSWriteStateFlags(OSStateFlags* flags);
BOOL __OSClearRTCFlags(void);
BOOL __OSGetRTCFlags(u32* flags);
void __OSShutdownDevices(u32 event);
void OSDisableScheduler(void);
void OSEnableScheduler(void);
void __OSLaunchMenu(void);
void __VISetRGBModeImm(void);
BOOL __OSInitSTM(void);
ESTicketView* OSAllocFromMEM1ArenaLo(u32 size, u32 alignment);
void OSSetArenaLo(u32 address);
void OSSetArenaHi(u32 address);
void __OSWriteExpiredFlagIfSet(void);
u32 fn_805EC060(u32 arg);
void fn_805F86B0(u32 arg);
void fn_805F3430(u32 arg, u32 value);

extern BOOL __OSInNandBoot;
extern BOOL __OSInReboot;
extern OSRebootParams __OSRebootParams;
extern u32 lbl_8087FC48;

void fn_805F38A0(u32 arg);
void __OSReturnToMenu(u8 menuMode);
void OSReturnToMenu(void);
void OSReturnToDataManager(void);
void fn_805F3C90(void);
void __OSHotResetForError(void);
u32 OSGetResetCode(void);
void OSResetSystem(BOOL reset, u32 resetCode, BOOL forceMenu);

#endif  // OS_OSRESET_H
