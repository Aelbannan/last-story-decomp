#include "chr/ControlCaught.h"

#include <boost/bind.hpp>

#include "Config.h"
#include "GameUI.h"
#include "MemoryTag.h"
#include "chr/ControlDamage.h"
#include "revolution/mtx.h"

namespace chr {

ControlCaught::ControlCaught(CharaTask* owner, atn::Matrix3x4* node, int releaseSwingCount, int motionNo,
                             int releaseMotionNo)
    : ControlBase(owner), mRestSwingCount(releaseSwingCount), mMotionNo(motionNo), mReleaseMotionNo(releaseMotionNo),
      mLeverEnabled(true), mReleaseEnabled(true), mShowLever(true) {
    if (mMotionNo < 0) {
        mMotionNo = 0x20C;
    }
    if (mReleaseMotionNo < 0) {
        mReleaseMotionNo = 0x68;
    }
    mOwner->mActionMode = CharaTask::ACTION_MODE_NORMAL;
    mOwner->mCtrlModeSub = CharaTask::CTRL_SUB_CAUGHT;
    mOwner->ClearChant();
    mOwner->EndAttractHate(1);
    if (mOwner->GetHide()) {
        mOwner->mHide = 0;
    }
    if (mOwner->HasCannonball()) {
        mOwner->ReleaseCannonball();
    }
    if (mOwner->IsHidingAtSide()) {
        mOwner->EndHideSide();
    }
    if (mOwner->mCrouch) {
        mOwner->SetCrouch(0);
    }
    atn::Model& model = mOwner->mModel;
    model.mActiveSetNum = 1;
    model.mMotionSets[0].mWeight = 1.0f;
    model.SetMotion(0, mMotionNo, 0.0f, 1, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
    mUnk08 = node;
    mOwner->mAttachMatrix = node;
}

int ControlCaught::Execute() {
    if (mOwner->mType == CharaTask::TYPE_PLAYER) {
        if (mShowLever) {
            GameUI::instance_->mIsLeverShown = 1;
        }
        if (mRestSwingCount > 0 && mLeverEnabled &&
            Config::instance_->mKeyInput.IsShaken(CharaPadData::ACTION_SHAKE) != 0) {
            mRestSwingCount--;
        }
    }
    if ((mOwner->mStatus.mCondition & CharaStatus::COND_DEAD) == CharaStatus::COND_DEAD) {
        return 1;
    }
    if (mRestSwingCount <= 0 && mReleaseEnabled) {
        return 1;
    }
    return 0;
}

void ControlCaught::Cancel() {}

boost::function<void()> ControlCaught::GetNextFunc() const {
    if (mRestSwingCount <= 0) {
        return boost::bind(&CharaTask::SetProgramControl, mOwner,
                           new (MEMORY_TAG_0, "", "", 0) ControlRelease(mOwner, mReleaseMotionNo));
    }
    if (mOwner != 0 && (mOwner->mStatus.mCondition & CharaStatus::COND_DEAD) == CharaStatus::COND_DEAD) {
        mOwner->SetDead();
        atn::Vector3 direction(0.0f, 0.0f, -0.01f);
        atn::Matrix3x4 matrix = atn::RotMatrix('y', mOwner->mRotation.y);
        direction.Transform(matrix);
        return boost::bind(&CharaTask::SetProgramControl, mOwner,
                           new (MEMORY_TAG_0, "", "", 0) ControlKnockdown(mOwner, direction, -1, 0));
    }
    return ControlBase::GetNextFunc();
}

ControlRelease::ControlRelease(CharaTask* owner, int motionNo) : ControlBase(owner), mDead(0) {
    mDead = mOwner->mStatus.IsDead();
    if (mDead != 0) {
        if (motionNo < 0) {
            motionNo = 0x2E;
        }
        atn::Model& model = mOwner->mModel;
        model.mActiveSetNum = 1;
        model.mMotionSets[0].mWeight = 1.0f;
        model.SetMotion(0, motionNo, 0.0f, 0, 0, 0.1f, 1);
        model.SetMotionSpeed(0, 1.0f);
    } else {
        if (motionNo < 0) {
            motionNo = 0x68;
        }
        atn::Model& model = mOwner->mModel;
        model.mActiveSetNum = 1;
        model.mMotionSets[0].mWeight = 1.0f;
        model.SetMotion(0, motionNo, 0.0f, 0, 0, 0.1f, 1);
        model.SetMotionSpeed(0, 1.0f);
    }
    mOwner->mCtrlModeSub = CharaTask::CTRL_SUB_RELEASE;
    mOwner->mAttachMatrix = 0;
}

int ControlRelease::Execute() {
    atn::Model& model = mOwner->mModel;
    int result = 0;
    if (mDead != 0) {
        if (model.mMotionSets[0].mMotionNo == 0x2E && mOwner->mVelocity.y > -0.01f) {
            model.SetMotion(0, 0x31, 0.0f, 1, 0, 0.1f, 1);
            result = 1;
        }
    } else if (model.mMotionSets[0].mMotionNo == 0x68) {
        if (mOwner->mVelocity.y > -0.01f) {
            model.SetMotion(0, 0x69, 0.0f, 0, 0, 0.1f, 1);
        }
    } else if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
        result = 1;
    }
    mOwner->fn_8013CB68(0.0f, mOwner->mRotation, 1.0f, 0);
    return result;
}

}  // namespace chr
