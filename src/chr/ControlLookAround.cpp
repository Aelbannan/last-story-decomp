#include "chr/ControlLookAround.h"

#include "Random.h"

namespace chr {

ControlLookAround::ControlLookAround(CharaTask* owner, int time) : ControlBase(owner), mTimer(time) {
    mOwner->mCtrlModeSub = CharaTask::CTRL_SUB_LOOK_AROUND;
    atn::Model& model = mOwner->mModel;
    model.SetActiveSetNum(1);
    model.SetMotionWeight(0, 1.0f);
    model.SetMotionSpeed(0, 1.0f);
    model.SetMotion(0, 0x45, 0.0f, 1, 0, 0.1f, 1);
    model.SetMotionFrame(0, RANDOM_RATE() * 40.0f);
    if (mOwner->mHide != 0) {
        mOwner->EndHide();
    }
    if (mOwner->mCrouch != 0) {
        mOwner->SetCrouch(0);
    }
    mOwner->ClearChant();
    mOwner->mGuard = 0;
}

int ControlLookAround::Execute() {
    if (--mTimer <= 0) {
        return 1;
    }
    mOwner->ControlActionSub(0.0f, mOwner->mRotation, 1.0f, 0);
    return 0;
}

ControlLookAroundEgg::ControlLookAroundEgg(CharaTask* owner, int time) : ControlBase(owner), mUnk08(time) {
    atn::Model& model = owner->mModel;
    owner->mActionMode = CharaTask::ACTION_MODE_ATTACK_SETUP;
    model.SetActiveSetNum(1);
    model.SetMotionWeight(0, 1.0f);
    model.SetMotionSpeed(0, 1.0f);
    model.SetMotion(0, 0x142, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionFrame(0, RANDOM_RATE() * 40.0f);
}

int ControlLookAroundEgg::Execute() {
    mOwner->ControlActionSub(0.0f, mOwner->mRotation, 1.0f, 0);
    return 0;
}

}  // namespace chr
