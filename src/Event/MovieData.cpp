#include "Event/MovieData.h"

extern "C" void fn_800D2338(Event::CommonObject*);

namespace Event {

void MovieData::load() {}

void MovieData::release() {
    bool flag = ((mOwner->mFlags >> 26) & 1) != 0;
    if (mObject != 0) {
        if (flag) {
            fn_800D2338(mObject);
        }
        mObject = 0;
    }
}

int MovieData::check() {
    return 1;
}

}  // namespace Event
