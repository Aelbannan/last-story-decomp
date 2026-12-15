#include "gmk/TodomeCountUp.h"

extern "C" int fn_80473F50(Event::PoseObj* pose);

namespace gmk {

bool TodomeCountUp::Query() {
    if (CheckCommonState() == 0) {
        mState = 0;
        return true;
    }
    return false;
}

bool TodomeCountUp::Slot5() {
    return fn_80473F50(&mPose2) != 0;
}

bool TodomeCountUp::Slot22() {
    return mState >= 2 && mFieldF4->mField7C != 0;
}

void TodomeCountUp::Draw() {
}

} // namespace gmk
