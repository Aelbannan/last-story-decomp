#include "chr/ControlLookAround.h"

#include <stdlib.h>

#include "chr/ControlExtern.h"

namespace chr {

ControlLookAround::ControlLookAround(CharaTask* owner, int time) : ControlBase(owner), mUnk08(time) {
    mOwner->mCtrlModeSub = 0x60;
    atn::Model& model = mOwner->mModel;
    model.mActiveSetNum = 1;
    model.mMotionSets[0].mWeight = 1.0f;
    model.SetMotionSpeed(0, 1.0f);
    model.SetMotion(0, 0x45, 0.0f, 1, 0, 0.1f, 1);
    model.SetMotionFrame(0, (float)(rand() % 1001) / 1000.0f * 40.0f);
    if (mOwner->mHide != 0) {
        mOwner->fn_801539E0();
    }
    if (mOwner->mCrouch != 0) {
        mOwner->SetCrouch(0);
    }
    mOwner->fn_8016DA4C();
    mOwner->mGuard = 0;
}

int ControlLookAround::VFunc01() {
    if (--mUnk08 <= 0) {
        return 1;
    }
    mOwner->ControlActionSub(0.0f, mOwner->mRotation, 1.0f, 0);
    return 0;
}

ControlLookAroundEgg::ControlLookAroundEgg(CharaTask* owner, int time) : ControlBase(owner), mUnk08(time) {
    atn::Model& model = owner->mModel;
    owner->mActionMode = 5;
    model.mActiveSetNum = 1;
    model.mMotionSets[0].mWeight = 1.0f;
    model.SetMotionSpeed(0, 1.0f);
    model.SetMotion(0, 0x142, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionFrame(0, (float)(rand() % 1001) / 1000.0f * 40.0f);
}

int ControlLookAroundEgg::VFunc01() {
    mOwner->ControlActionSub(0.0f, mOwner->mRotation, 1.0f, 0);
    return 0;
}

}  // namespace chr
