#include "os/OSPlayTime.h"

static const char lbl_807A9BD4[] = "OSPlayTime.c";
static const char lbl_807A9BE4[] = "PlayTime: %d seconds left\n";

void __OSInitPlayTime(void) {
    ESTicketView ticketView __attribute__((aligned(32)));
    u32 remaining;
    s32 resultType;
    s32 result;

    __OSExpireTime = 0;
    __OSExpireCallback = 0;
    __OSExpireSetExpiredFlag = TRUE;

    result = ESP_InitLib();
    switch (result) {
    case 0:
        goto get_ticket_view;
    default:
        goto close_lib;
    }

get_ticket_view:
    result = ESP_DiGetTicketView(0, &ticketView);
    if (result == -0x3F9) {
        goto check_result;
    }
    if (result == 0) {
        goto get_play_time;
    }
    if (result != 0) {
        goto check_result;
    }

get_play_time:
    result = __OSGetPlayTime(&ticketView, &resultType, &remaining);

check_result:
    if (result == 0) {
        goto type_checks;
    }
    if (result == -0x3F9) {
        goto close_lib;
    }
    if (result != 0) {
        goto close_lib;
    }

type_checks:
    if (resultType == 0 || resultType != 1) {
        goto close_lib;
    }

    if (remaining == 0) {
        OSPanic(lbl_807A9BD4, 0x2E1, "Expired");
    }

    {
        u32 busClock;
        s64 tick;

        OSCreateAlarm(&__OSExpireAlarm);

        busClock = *(u32*)__OS_BUS_CLOCK_ADDR;
        tick = ((s64)remaining + 20) * (s64)(busClock >> 2);

        OSSetAlarm(&__OSExpireAlarm, tick, __OSPlayTimeAlarmExpired_805F8060);

        __OSExpireTime = __OSExpireAlarm.end;

        OSReport(lbl_807A9BE4, remaining);
    }

close_lib:
    ESP_CloseLib();
}
