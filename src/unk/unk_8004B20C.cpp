#include <revolution/os/OSTime.h>

extern "C" {
OSCalendarTime fn_8004B20C();
}

// The present date and time.
OSCalendarTime fn_8004B20C() {
    OSCalendarTime time;
    OSTicksToCalendarTime(OSGetTime(), &time);
    return time;
}
