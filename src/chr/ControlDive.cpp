#include "chr/ControlDive.h"

#include "BattleTask.h"
#include "GameTask.h"
#include "chr/ControlExtern.h"

namespace chr {

void ControlDive::VFunc05() { mOwner->mStatus.mUnk18 &= ~0x20000; }

ControlStool::ControlStool(CharaTask* owner) : ControlBase(owner) {
    mOwner->mUnk560 = 0x47;
    CharaTask* chara = mOwner;
    mUnk08 = 0x1E;
    atn::Model& model = chara->mModel;
    chara->mModel.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    model.SetMotion(0, mOwner->mUnk484[4], 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
}

int ControlStool::VFunc01() { return --mUnk08 <= 0; }

void ControlBackStep::VFunc05() {
    if (BattleTask::instance_ != 0) {
        BattleTask::instance_->fn_801065E4(mOwner);
        mOwner->mPosition = mUnk08;
    }
}

int ControlWarp::VFunc01() {
    atn::Model& model = mOwner->mModel;
    int result = 0;
    switch (mUnk20) {
    case 0:
        if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
            model.SetMotionFrame(0, 0.0f);
            mUnk20 = 1;
            mOwner->mPosition = mUnk08;
            mOwner->mRotation = mUnk14;
        }
        break;
    case 1:
        if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
            CharaTask* owner = mOwner;
            if (owner->mPrevCtrlMode == 2) {
                GameScene* scene = GameTask::instance_->mUnk10D8;
                mOwner->mAIData.mPointMove.mUnk00 =
                    scene->fn_803C1560(owner->mPosition, owner->fn_80179D44(), owner->mAIData.mUnkB4,
                                owner->mAIData.mPointMove.mUnkA0, -1.0f, 1);
            }
            if (BattleTask::instance_ != 0) {
                BattleTask::instance_->fn_801065E4(mOwner);
            }
            result = 1;
        }
        break;
    }
    return result;
}

void ControlWarp::VFunc05() {
    if (BattleTask::instance_ != 0) {
        BattleTask::instance_->fn_801065E4(mOwner);
    }
}

// The original destructors are implicit and come out with the vtable. These classes have no vtable
// here until VFunc01 is decompiled, so their destructors are written out.

ControlDive::~ControlDive() {}

ControlSwatTurn::~ControlSwatTurn() {}

ControlCoverSlip::~ControlCoverSlip() {}

ControlSwapPos::~ControlSwapPos() {}

ControlBackStep::~ControlBackStep() {}

}  // namespace chr
