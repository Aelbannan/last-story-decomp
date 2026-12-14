#include "gmk/PlayEffect.h"

namespace gmk {

PlayEffect::~PlayEffect() {
    mSub.Reset(0, 0);
    if (mEffect != 0) {
        delete mEffect;
    }
    DestroyPlayEffectSub(&mSub, -1);
    __destroy_arr(&mContainer, &DestroyPlayEffectElem, 0x38, 2);
}

bool PlayEffect::Query() {
    return !CheckCommonState();
}

void PlayEffect::LoopExecute() {
    if (mState == 0) {
        BeginPlayEffect(gPlayEffectGlobal, this, 0, 1);
        mSub.Reset(10, 0);
        mFieldF4 = 0;
        Slot8();
    }

    if (mEffect != 0) {
        UpdateCommonEffect(mEffect, 1);
    }
    switch (mState) {
    case 1:
        if (mFieldF4 != 0) {
            UpdateEffect(1);
        }
        break;
    case 2:
    case 3:
        if (mFieldF4 == 0) {
            UpdateEffect(0);
        }
        break;
    default:
        break;
    }
}

void PlayEffect::Draw() {
    if (gPlayEffectDrawGlobal->mField74 != 0) {
        DrawPlayEffect(this, gPlayEffectDrawGlobal);
    }
}

bool PlayEffect::Slot5() {
    int i;

    for (i = 0; i < 2; i++) {
        if (mContainer.mItems[i].mPartA.IsActiveA() || mContainer.mItems[i].mPartB.IsActiveB()) {
            return true;
        }
    }
    if (mEffect != 0) {
        if (CheckEffectActive(mEffect)) {
            return true;
        }
    }
    return false;
}

void PlayEffect::Slot6() {
}

void PlayEffect::Slot8() {
    GimmickParam16 param;

    Slot9();
    param.mField00 = 0;
    param.mField04 = 0;
    param.mField08 = 0;
    param.mField0C = 0;
    param.mField10 = 0;
    param.mFloat14 = 0.01f;
    param.mFloat18 = 0.01f;
    param.mFloat1C = 0.01f;
    param.mField00 = (mField58 == 0) ? mField170 : 3;
    Slot14(&param.mField00);
}

int PlayEffect::Slot14(int* arg) {
    if (arg == 0) {
        return 0;
    }
    int value = *arg;
    mState = value;
    return value;
}

void PlayEffect::Slot26(int arg) {
    GimmickParam16 param;

    param.mField00 = arg;
    param.mField04 = 0;
    param.mField08 = 0;
    param.mField0C = 0;
    param.mField10 = 0;
    param.mFloat14 = 0.01f;
    param.mFloat18 = 0.01f;
    param.mFloat1C = 0.01f;
    Slot14(&param.mField00);
}

void PlayEffect::UpdateEffect(int mode) {
    (void)mode;
}

} // namespace gmk
