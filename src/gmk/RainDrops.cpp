#include "gmk/RainDrops.h"

namespace gmk {

RainDrops::~RainDrops() {
}

bool RainDrops::Query() {
    int i;

    if (CheckCommonState() == 0 && CheckCommonTask()) {
        for (i = 0; i < 9; i++) {
            if (mPtrArray[i] != 0) {
                mPtrArray[i]->SetTaskPause(0);
                mPtrArray[i]->mFlags |= 4;
            }
        }
        return true;
    }
    return false;
}

void RainDrops::LoopExecute() {
    RainDropsParam param;
    RainDropsElem* elem;

    if (mState == mPrevState) {
        return;
    }

    BeginPlayEffect(gPlayEffectGlobal, this, mPrevState, 1);
    elem = &mContainer.mItems[mState];
    if (elem->mField00 != 0) {
        gPlayEffectGlobal->mFieldB8 = 1;
        RainDropsOnState(this, mState);
        param.mFloat08 = 1.0f;
        param.mFloat0C = 1.0f;
        param.mFloat10 = 1.0f;
        param.mFloat14 = 1.0f;
        param.mField00 = -1;
        param.mField04 = 1;
        PlayRainDropsEffect(gPlayEffectGlobal, elem, 0, 0, &mPoseObj.mVec0C.xy.x, &mPoseObj.mFloats18[0], &param, -1, mPoseObj.mVec30[0]);
        gPlayEffectGlobal->mFieldB8 = 0;
    }

    if (mPtrArray[mState] != 0) {
        mPtrArray[mState]->mFlags &= ~4;
    }
    if (mPtrArray[mPrevState] != 0) {
        mPtrArray[mPrevState]->mFlags |= 4;
    }
    mPrevState = mState;
}

void RainDrops::Draw() {
}

bool RainDrops::Slot5() {
    int i;

    for (i = 0; i < 9; i++) {
        if (mContainer.mItems[i].IsActiveB()) {
            return true;
        }
    }
    return false;
}

void RainDrops::Slot6() {
}

void RainDrops::Slot8() {
    GimmickParam16 param;

    if (mField58 > 0) {
        param.mField00 = mField58;
        param.mField04 = 0;
        param.mField08 = 0;
        param.mField0C = 0;
        param.mField10 = 0;
        param.mFloat14 = 0.0f;
        param.mFloat18 = 0.0f;
        param.mFloat1C = 0.0f;
        Slot14(&param.mField00);
    }
}

int RainDrops::Slot14(int* arg) {
    int value;

    if (arg == 0) {
        return 0;
    }
    value = *arg;
    mState = value;
    return value;
}

} // namespace gmk
