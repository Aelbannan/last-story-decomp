#pragma once
#ifndef OS_OSSTATETM_H
#define OS_OSSTATETM_H

#include "os/OSTypes.h"

typedef void (*OSStateCallback)(void);
typedef s32 (*IOSCallback)(s32 result, u32 userData);

void OSPanic(const char* file, u32 line, const char* format, ...);

u32 OSDisableInterrupts(void);
void OSRestoreInterrupts(u32 mask);
void ICFlashInvalidate(void);
s32 IOS_IoctlAsync(s32 fd, u32 request, u32* inBuffer, u32 inSize, u32* outBuffer, u32 outSize,
                   IOSCallback callback, u32 userData);
s32 fn_8061D080(s32 fd, u32 request, u32* inBuffer, u32 inSize, u32* outBuffer, u32 outSize);
void fn_806056A0(u32 mask);

extern BOOL StmReady_8087FC74;
extern s32 StmImDesc_8087FC78;
extern s32 StmEhDesc_8087FC7C;
extern BOOL StmEhRegistered_8087FC80;
extern BOOL StmVdInUse_8087FC84;
extern OSStateCallback PowerCallback_8087FC88;
extern OSStateCallback ResetCallback_8087FC8C;
extern BOOL ResetDown_8087FC70;

extern u32 lbl_807CC0A0[8];
extern u32 lbl_807CC0C0[8];
extern u32 lbl_807CC0E0[8];
extern u32 lbl_807CC100[8];
extern u32 StmEhInBuf_807CC060[8];
extern u32 StmEhOutBuf_807CC080[8];

void __OSShutdownToSBY(void);
void __OSHotReset(void);
BOOL __OSSetVIForceDimming(u32 arg0, u32 arg1, u32 arg2);
s32 __OSSetIdleLEDMode(u32 mode);
s32 __OSUnRegisterStateEvent(void);
s32 fn_805F6EB0(s32 result, u32 userData);
void __OSDefaultResetCallback_805F6EC0(void);
void __OSDefaultPowerCallback_805F6ED0(void);
s32 __OSStateEventHandler_805F6EE0(s32 result, u32 userData);

#endif  // OS_OSSTATETM_H
