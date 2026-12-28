// Measures what goes over the net. The names of the file and of its class are descriptive.
#include <revolution/os/OSTime.h>

#include "atn/net/Manager.h"

namespace atn {
namespace net {

Profiler::Profiler() : mInterval(OS_TIME_SPEED), mTime(0) {}

void Profiler::fn_8050E6D0(int interval) {
    mInterval = OS_MSEC_TO_TICKS(interval);
}

void Profiler::fn_8050E6F8() {
    s64 now = OSGetTime();
    if (now - mTime > mInterval) {
        mSent.Update();
        mReceived.Update();
        mSentNum.Update();
        mReceivedNum.Update();
        mTime = now;
    }
}

float Profiler::fn_8050E7E0(float value, int unit) const {
    float result = 0.0f;
    switch (unit) {
        case 0:
            result = value;
            break;
        case 1:
            result = value / mInterval;
            break;
        case 2:
            result = value / OS_TICKS_TO_MSEC((s64)mInterval);
            break;
        case 3:
            result = value / OS_TICKS_TO_SEC((s64)mInterval);
            break;
    }
    return result;
}

}  // namespace net
}  // namespace atn
