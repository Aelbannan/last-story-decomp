#include "Event/AnimationData.h"

extern "C" void fn_800D2338(Event::CommonObject*);
extern "C" void fn_800D246C(Event::CommonObject*, int);

namespace Event {

void AnimationData::load() {}

void AnimationData::release() {
    bool flag = ((mOwner->mFlags >> 26) & 1) != 0;
    if (mObject != 0) {
        if (flag && mType == 1) {
            fn_800D2338(mObject);
        }
        mObject = 0;
    }
}

int AnimationData::check() {
    int type = mType;
    if (type == 1 && (mObject->mFlags & 2) == 2) {
        fn_800D246C(mObject, 0);
        mObject->mFlags |= 4;
        return 1;
    }
    return 0;
}

}  // namespace Event
