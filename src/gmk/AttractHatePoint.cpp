#include "gmk/AttractHatePoint.h"
#include "Config.h"
#include "MemoryTag.h"

namespace gmk {

AttractHatePoint* AttractHatePoint::SetTask(atn::Task* parent, const gs::GimmickPoint* point) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) AttractHatePoint(parent, point);
    }
    return 0;
}

AttractHatePoint::~AttractHatePoint() {
    mUnk104.Stop(0, 0);
}

bool AttractHatePoint::Slot5() {
    if (mUnkF8.IsLoading() || mUnk108.IsLoading() || mUnk114.IsLoading()) {
        return true;
    }
    return false;
}

bool AttractHatePoint::Query() {
    if (CheckCommonState() == 0) {
        mState = 0;
        return true;
    }
    return false;
}

void AttractHatePoint::Slot8() {
    mPosition = mPoint->mPosition;
    mRotation.y = mPoint->mRotationY;
    mCheckRadius = mPoint->mFloatParams[0];
    ScriptParam param(1);
    ScriptTrigger(&param);
}

void AttractHatePoint::Draw() {}

bool AttractHatePoint::Slot22() {
    if (Config::instance_->mUnk194 != 0) {
        return false;
    }
    return mState >= 2 && mPoint->mUnk7C != 0;
}

void AttractHatePoint::Slot26(int state) {
    ScriptParam param(state);
    ScriptTrigger(&param);
    if (mStateCommand != 0) {
        mStateCommand->mUnk58 = 1;
    }
}

}  // namespace gmk
