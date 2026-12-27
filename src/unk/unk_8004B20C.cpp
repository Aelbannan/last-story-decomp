#include "Unk8004B20C.h"

// The present date and time.
OSCalendarTime fn_8004B20C() {
    OSCalendarTime time;
    OSTicksToCalendarTime(OSGetTime(), &time);
    return time;
}
