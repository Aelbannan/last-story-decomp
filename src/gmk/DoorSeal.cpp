#include "gmk/DoorSeal.h"
#include "Config.h"

namespace gmk {

bool DoorSeal::Query() {
    if (CheckCommonState() == 0) {
        mState = 1;
        mModel.mAttributes &= ~0x100;
        mModel.mAttributes &= ~0x8;
        mModel.mAttributes |= 0x100000;
        mModel4C4.mAttributes &= ~0x100;
        mModel4C4.mAttributes &= ~0x8;
        mModel4C4.mAttributes |= 0x100000;
        fn_803EDB18(&mModel);
        fn_803EDB18(&mModel4C4);
        return true;
    }
    return false;
}

atn::Model* DoorSeal::GetCurrentModel() {
    if (mState == 1) {
        return &mModel;
    }
    return &mModel4C4;
}

void DoorSeal::Draw() {
    if (Config::instance_->mUnk018 != 0) {
        if (GetCurrentModel() != 0) {
            fn_803ED774(GetCurrentModel());
        }
    }
}

bool DoorSeal::Slot5() {
    if (mModel.IsLoading() == 0) {
        if (mModel4C4.IsLoading() == 0) {
            if (mColli.IsLoading() == 0) {
                return mEfp.IsLoading() != 0;
            }
            return true;
        }
    }
    return true;
}

void DoorSeal::Slot26(int state) {
    if ((unsigned int)(state - 2) <= 2) {
        state = 4;
    } else if (state == 1 || state == 5) {
        state = 1;
    }
    ScriptParam param(state);
    ScriptTrigger(&param);
    if (mStateCommand != 0) {
        mStateCommand->mUnk58 = 1;
    }
}

} // namespace gmk
