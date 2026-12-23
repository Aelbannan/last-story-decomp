#include "Em403WarLion.h"

bool Em403WarLion::vfunc55() {
    if (mActionMode == 16 && mModel.GetMotionFrame(0) < 42.0f) {
        return true;
    }
    return false;
}

float Em403WarLion::GetConditionEffScale() const {
    return 3.6f;
}
