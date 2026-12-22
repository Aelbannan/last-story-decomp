#include "gmk/TodomeCountUp.h"

namespace gmk {

bool TodomeCountUp::Query() {
    if (CheckCommonState() == 0) {
        mState = 0;
        return true;
    }
    return false;
}

bool TodomeCountUp::Slot5() {
    return mUnk108.IsLoading();
}

bool TodomeCountUp::Slot22() {
    return mState >= 2 && mPoint->mUnk7C != 0;
}

void TodomeCountUp::Draw() {
}

} // namespace gmk
