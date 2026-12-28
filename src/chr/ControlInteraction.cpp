#include "chr/ControlInteraction.h"

#include <stdlib.h>

#include "BattleTask.h"
#include "GameTask.h"
#include "GameVoice.h"
#include "atn/ColliUtil.h"
#include "atn/MatrixUtil.h"

namespace chr {

ControlInteractionBase::ControlInteractionBase(CharaTask* owner, int action, int motionNo) : ControlBase(owner) {
    owner->mCtrlModeSub = action;
    atn::Model& model = mOwner->mModel;
    model.mActiveSetNum = 1;
    model.mMotionSets[0].mWeight = 1.0f;
    model.SetMotion(0, motionNo, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
}

int ControlInteractionBase::VFunc01() {
    CharaTask* owner = mOwner;
    atn::Model& model = owner->mModel;
    if (mUnk08 > 0) {
        mUnk08--;
        float rate = (float)mUnk08 / 3.0f;
        owner->SetPosition(atn::Lerp(mUnk0C, mUnk18, rate));
        mUnk0C += mUnk24 * mUnk3C;
        mUnk18 += mUnk24 * mUnk3C;
    }
    mOwner->SetPosition(mOwner->GetPosition() + mUnk24 * mUnk3C);
    if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
        return 1;
    }
    return 0;
}

void ControlInteractionBase::Init(const atn::Vector3& start, const atn::Vector3& end, float speed) {
    atn::Vector3 dir = end - start;
    dir.GetLength();
    dir.Normalize();
    mUnk18 = mOwner->mPosition;
    mUnk0C = start;
    mUnk30 = end;
    mUnk24 = dir;
    mUnk3C = speed;
    mUnk08 = 3;
    mOwner->mRotation = atn::GetRotationFromDirection(mUnk24);
    mOwner->fn_801446F0();
}

ControlDuckUnderA::ControlDuckUnderA(CharaTask* owner) : ControlInteractionBase(owner, 0x18, 0x49) {}

int ControlDuckUnderA::VFunc01() {
    int result = 0;
    atn::Model& model = mOwner->mModel;
    if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
        result = 1;
    }
    if (mOwner->CheckFlag(0x08000000)) {
        mOwner->mUnk54C |= 0x200;
    }
    mOwner->fn_8013CB68(1.0f, mOwner->mRotation, 1.0f, 1);
    if (mOwner->CheckFlag(0x08000000)) {
        mOwner->mUnk54C &= ~0x200;
    }
    return result;
}

ControlDuckUnderB::ControlDuckUnderB(CharaTask* owner, const atn::Vector3& start, const atn::Vector3& end)
    : ControlInteractionBase(owner, 0x19, 0x4A) {
    mUnk24 = mOwner->GetFront();
    mUnk3C = 0.5f;
    mUnk08 = 3;
    mUnk18 = mOwner->mPosition;
    atn::ColliSegment segment;
    segment.mStart = start;
    segment.mEnd = end;
    atn::GetSquareDistance(mUnk18, segment, &mUnk0C);
    mUnk0C += mUnk24 * -5.0f;
    mOwner->fn_801446F0();
    if (GameVoice::instance_ != 0 && rand() % 2 == 0) {
        GameVoice::instance_->PlayBattleVoice(mOwner, 12, 0, 1.0f, 10.0f);
    }
}

ControlDuckJoist::ControlDuckJoist(CharaTask* owner, const atn::Vector3& rotation)
    : ControlInteractionBase(owner, 0x1A, 0x200) {
    mOwner->mRotation = rotation;
    mUnk24 = mOwner->GetFront();
    mUnk3C = 0.5f;
    mUnk08 = 0;
    mOwner->fn_801446F0();
}

ControlConstrict::ControlConstrict(CharaTask* owner, const atn::Vector3& start, const atn::Vector3& end, float c)
    : ControlInteractionBase(owner, 0x29, 0x4E) {
    Init(start, end, c);
    if (GameVoice::instance_ != 0 && rand() % 2 == 0) {
        GameVoice::instance_->PlayBattleVoice(mOwner, 12, 0, 1.0f, 10.0f);
    }
}

ControlBumpHead::ControlBumpHead(CharaTask* owner, const atn::Vector3& start, const atn::Vector3& end)
    : ControlInteractionBase(owner, 0x2A, 0x4F) {
    Init(start, end, 0.52f);
    if (GameVoice::instance_ != 0 && rand() % 2 == 0) {
        GameVoice::instance_->PlayBattleVoice(mOwner, 0x11, 0, 1.0f, 10.0f);
    }
    if (GameVoice::instance_ != 0 && rand() % 2 == 0) {
        GameVoice::instance_->PlayBattleVoice(mOwner, 0x12, 0x2D, 1.0f, 10.0f);
    }
    if (mOwner->mType == 0 && GameTask::instance_ != 0) {
        int val = GameTask::instance_->GetGlobalFlag(0xF8) + 1 < 999
                      ? GameTask::instance_->GetGlobalFlag(0xF8) + 1
                      : 999;
        GameTask::instance_->SetGlobalFlag(0xF8, val, 0);
    }
}

ControlStepOn::ControlStepOn(CharaTask* owner, const atn::Vector3& start, const atn::Vector3& end)
    : ControlInteractionBase(owner, 0x2B, 0x50) {
    Init(start, end, 0.52f);
}

ControlThroughRope::ControlThroughRope(CharaTask* owner, const atn::Vector3& start, const atn::Vector3& end)
    : ControlInteractionBase(owner, 0x2C, 0x201) {
    Init(start, end, 0.467f);
}

// Inlined in 0x801B9128 and 0x801B9598; the name is descriptive.
atn::Vector3 ControlDiveIntoWater::GetBodyPos() const {
    const atn::Matrix3x4* mtx = mOwner->GetModel()->GetNodeMatrix("neck");
    if (mtx == 0) {
        mtx = mOwner->GetModel()->GetNodeMatrix("spine1");
    }
    if (mtx == 0) {
        mtx = mOwner->GetModel()->GetNodeMatrix("hips");
    }
    if (mtx == 0) {
        mtx = mOwner->GetModel()->GetNodeMatrix("reference");
    }
    if (mtx != 0) {
        return mtx->GetTranslation();
    }
    return mOwner->mPosition;
}

ControlDiveIntoWater::ControlDiveIntoWater(CharaTask* owner, const atn::Vector3& start, const atn::Vector3& end)
    : ControlInteractionBase(owner, 0x02, 0x5F) {
    mUnk24 = end - start;
    mUnk24.y = 0.0f;
    if (!(atn::Abs(mUnk24.GetSquareLength()) < FLT_EPSILON)) {
        mUnk24.Normalize();
    }
    mOwner->mRotation = atn::Vector3(mOwner->mRotation.x, atn::GetRotationFromDirection(mUnk24).y, mOwner->mRotation.z);
    mUnk18 = GetBodyPos();
}

int ControlDiveIntoWater::VFunc01() {
    int result = 0;
    if (mOwner->mModel.GetMotionFrame(0) >= mOwner->mModel.GetMotionEndFrame(0)) {
        mOwner->SetPosition(mOwner->mModel.GetNodeMatrix(mOwner->GetReferenceNodeNo())->GetTranslation());
        mOwner->mModel.SetMotion(0, 0x5D, 1.0f, 1, 0, 0.1f, 1);
        result = 1;
    }
    atn::Vector3 pos = GetBodyPos();
    if (mOwner->mModel.GetMotionFrame(0) < 30.0f && BattleTask::instance_ != 0) {
        BattleTask::instance_->fn_8010A308(mUnk18, pos, mOwner->mCollisionRadius);
    }
    mUnk18 = pos;
    return result;
}

atn::Vector3 ControlDiveIntoWater::VFunc03() const {
    return mOwner->mModel.GetNodeMatrix(mOwner->mReferenceNodeNo)->GetTranslation();
}

}  // namespace chr
