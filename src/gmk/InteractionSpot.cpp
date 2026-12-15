#include "gmk/InteractionSpot.h"

namespace gmk {

InteractionSpot::~InteractionSpot() {
}

bool InteractionSpot::Query() {
    if (CheckCommonState() == 0) {
        mState = 2;
        return true;
    }
    return false;
}

void InteractionSpot::Draw() {
}

int InteractionSpot::Slot14(int* arg) {
    int value;

    if (arg == 0) {
        return 0;
    }
    value = *arg;
    if ((unsigned int)(value - 1) <= 1) {
        mState = value;
    }
    return mState;
}

bool InteractionSpot::Slot22() {
    bool ret;

    ret = false;
    if (mState == 2 && mFieldF4->mField7C != 0) {
        ret = true;
    }
    return ret;
}

} // namespace gmk
