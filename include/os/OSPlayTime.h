#pragma once
#ifndef OS_OSPLAYTIME_H
#define OS_OSPLAYTIME_H

#include "os/OSTypes.h"

#define __OS_BUS_CLOCK_ADDR 0x800000F8

typedef struct OSAlarm OSAlarm;
typedef void (*OSAlarmHandler)(OSAlarm* alarm, u32 context);

struct OSAlarm {
    OSAlarm* next;     // 0x00
    OSAlarm* prev;     // 0x04
    s64 end;           // 0x08
    u8 pad[0x18];      // 0x10..0x2F (alarm is 0x30 bytes in retail)
};

typedef struct ESTicketView {
    u32 ticket[0x38];  // 0xE0 bytes
} ESTicketView;

void OSPanic(const char* file, u32 line, const char* format, ...);
void OSReport(const char* format, ...);

s32 ESP_InitLib(void);
s32 ESP_CloseLib(void);
s32 ESP_DiGetTicketView(s32 device, ESTicketView* ticketView);
s32 __OSGetPlayTime(ESTicketView* ticketView, s32* outType, u32* outRemaining);

void OSCreateAlarm(OSAlarm* alarm);
void OSSetAlarm(OSAlarm* alarm, s64 tick, OSAlarmHandler handler);
extern void __OSPlayTimeAlarmExpired_805F8060(OSAlarm* alarm, u32 context);

extern s64 __OSExpireTime;
extern u32 __OSExpireCallback;
extern u32 __OSExpireSetExpiredFlag;
extern OSAlarm __OSExpireAlarm;

BOOL OSPlayTimeIsLimited(void);
void __OSInitPlayTime(void);

#endif  // OS_OSPLAYTIME_H
