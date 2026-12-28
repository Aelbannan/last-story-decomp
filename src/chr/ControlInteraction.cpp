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
    model.SetActiveSetNum(1);
    model.SetMotionWeight(0, 1.0f);
    model.SetMotion(0, motionNo, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
}

int ControlInteractionBase::Execute() {
    CharaTask* owner = mOwner;
    atn::Model& model = owner->mModel;
    if (mBlendTimer > 0) {
        mBlendTimer--;
        float rate = (float)mBlendTimer / 3.0f;
        owner->SetPosition(atn::Lerp(mStartPosition, mPrevPosition, rate));
        mStartPosition += mDirection * mSpeed;
        mPrevPosition += mDirection * mSpeed;
    }
    mOwner->SetPosition(mOwner->GetPosition() + mDirection * mSpeed);
    if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
        return 1;
    }
    return 0;
}

void ControlInteractionBase::Init(const atn::Vector3& start, const atn::Vector3& end, float speed) {
    atn::Vector3 dir = end - start;
    dir.GetLength();  // the result is not used
    dir.Normalize();
    mPrevPosition = mOwner->mPosition;
    mStartPosition = start;
    mUnk30 = end;
    mDirection = dir;
    mSpeed = speed;
    mBlendTimer = 3;
    mOwner->mRotation = atn::GetRotationFromDirection(mDirection);
    mOwner->StopMove();
}

ControlDuckUnderA::ControlDuckUnderA(CharaTask* owner) : ControlInteractionBase(owner, CharaTask::CTRL_SUB_DUCK_UNDER_A,
                                                                                0x49) {}

int ControlDuckUnderA::Execute() {
    int result = 0;
    atn::Model& model = mOwner->mModel;
    if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
        result = 1;
    }
    if (mOwner->CheckFlag(CharaTask::CHARA_FLAG_DUCK_PASS_WALLS)) {
        mOwner->mCharaFlags |= CharaTask::CHARA_FLAG_PASS_WALLS;
    }
    mOwner->MoveWithTurn(1.0f, mOwner->mRotation, 1.0f, 1);
    if (mOwner->CheckFlag(CharaTask::CHARA_FLAG_DUCK_PASS_WALLS)) {
        mOwner->mCharaFlags &= ~CharaTask::CHARA_FLAG_PASS_WALLS;
    }
    return result;
}

ControlDuckUnderB::ControlDuckUnderB(CharaTask* owner, const atn::Vector3& start, const atn::Vector3& end)
    : ControlInteractionBase(owner, CharaTask::CTRL_SUB_DUCK_UNDER_B, 0x4A) {
    mDirection = mOwner->GetDirection();
    mSpeed = 0.5f;
    mBlendTimer = 3;
    mPrevPosition = mOwner->mPosition;
    atn::Segment segment;
    segment.mStart = start;
    segment.mEnd = end;
    atn::GetSquareDistance(mPrevPosition, segment, &mStartPosition);
    mStartPosition += mDirection * -5.0f;
    mOwner->StopMove();
    if (GameVoice::instance_ != 0 && rand() % 2 == 0) {
        GameVoice::instance_->PlayBattleVoice(mOwner, db::VoiceTable::VOICE_STEP_1, 0, 1.0f, 10.0f);
    }
}

ControlDuckJoist::ControlDuckJoist(CharaTask* owner, const atn::Vector3& rotation)
    : ControlInteractionBase(owner, CharaTask::CTRL_SUB_DUCK_JOIST, 0x200) {
    mOwner->mRotation = rotation;
    mDirection = mOwner->GetDirection();
    mSpeed = 0.5f;
    mBlendTimer = 0;
    mOwner->StopMove();
}

ControlConstrict::ControlConstrict(CharaTask* owner, const atn::Vector3& start, const atn::Vector3& end, float speed)
    : ControlInteractionBase(owner, CharaTask::CTRL_SUB_CONSTRICT, 0x4E) {
    Init(start, end, speed);
    if (GameVoice::instance_ != 0 && rand() % 2 == 0) {
        GameVoice::instance_->PlayBattleVoice(mOwner, db::VoiceTable::VOICE_STEP_1, 0, 1.0f, 10.0f);
    }
}

ControlBumpHead::ControlBumpHead(CharaTask* owner, const atn::Vector3& start, const atn::Vector3& end)
    : ControlInteractionBase(owner, CharaTask::CTRL_SUB_BUMP_HEAD, 0x4F) {
    Init(start, end, 0.52f);
    if (GameVoice::instance_ != 0 && rand() % 2 == 0) {
        GameVoice::instance_->PlayBattleVoice(mOwner, db::VoiceTable::VOICE_FALL_OVER, 0, 1.0f, 10.0f);
    }
    if (GameVoice::instance_ != 0 && rand() % 2 == 0) {
        GameVoice::instance_->PlayBattleVoice(mOwner, db::VoiceTable::VOICE_AFTER_FALL_OVER, 0x2D, 1.0f, 10.0f);
    }
    if (mOwner->mType == CharaTask::TYPE_PLAYER && GameTask::instance_ != 0) {
        int val = GameTask::instance_->GetGlobalFlag(GLOBAL_FLAG_HEAD_BUMP_NUM) + 1 < 999
                      ? GameTask::instance_->GetGlobalFlag(GLOBAL_FLAG_HEAD_BUMP_NUM) + 1
                      : 999;
        GameTask::instance_->SetGlobalFlag(GLOBAL_FLAG_HEAD_BUMP_NUM, val, 0);
    }
}

ControlStepOn::ControlStepOn(CharaTask* owner, const atn::Vector3& start, const atn::Vector3& end)
    : ControlInteractionBase(owner, CharaTask::CTRL_SUB_STEP_ON, 0x50) {
    Init(start, end, 0.52f);
}

ControlThroughRope::ControlThroughRope(CharaTask* owner, const atn::Vector3& start, const atn::Vector3& end)
    : ControlInteractionBase(owner, CharaTask::CTRL_SUB_THROUGH_ROPE, 0x201) {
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
    : ControlInteractionBase(owner, CharaTask::CTRL_SUB_DIVE, 0x5F) {
    mDirection = end - start;
    mDirection.y = 0.0f;
    if (!(atn::Abs(mDirection.GetSquareLength()) < FLT_EPSILON)) {
        mDirection.Normalize();
    }
    mOwner->mRotation =
        atn::Vector3(mOwner->mRotation.x, atn::GetRotationFromDirection(mDirection).y, mOwner->mRotation.z);
    mPrevPosition = GetBodyPos();
}

int ControlDiveIntoWater::Execute() {
    int result = 0;
    if (mOwner->mModel.GetMotionFrame(0) >= mOwner->mModel.GetMotionEndFrame(0)) {
        mOwner->SetPosition(mOwner->mModel.GetNodeMatrix(mOwner->GetReferenceNodeNo())->GetTranslation());
        mOwner->mModel.SetMotion(0, 0x5D, 1.0f, 1, 0, 0.1f, 1);
        result = 1;
    }
    atn::Vector3 pos = GetBodyPos();
    if (mOwner->mModel.GetMotionFrame(0) < 30.0f && BattleTask::instance_ != 0) {
        BattleTask::instance_->PlaySplash(mPrevPosition, pos, mOwner->mCollisionRadius);
    }
    mPrevPosition = pos;
    return result;
}

atn::Vector3 ControlDiveIntoWater::GetPosition() const {
    return mOwner->mModel.GetNodeMatrix(mOwner->mReferenceNodeNo)->GetTranslation();
}

}  // namespace chr
