#include "chr/ControlDive.h"

#include <stdlib.h>

#include "BattleTask.h"
#include "GameTask.h"
#include "GameVoice.h"
#include "atn/MatrixUtil.h"
#include "chr/ControlCharge.h"
#include "chr/ControlExtern.h"

namespace chr {

ControlDive::ControlDive(CharaTask* owner, const atn::Vector3& direction) : ControlBase(owner) {
    mOwner->mCtrlModeSub = 2;
    mOwner->mStatus.mImmuneCondition |= 0x20000;
    mUnk08 = direction;
    atn::Model& model = mOwner->mModel;
    if (mOwner->mHide) {
        mOwner->fn_801539E0();
    }
    mOwner->mGuard = 0;
    model.mActiveSetNum = 1;
    model.mMotionSets[0].mWeight = 1.0f;
    model.SetMotion(0, 0x61, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
    mUnk14 = mOwner->mRotation;
    if (mOwner->mType == 0 && mOwner->mInertia < 1.2f) {
        mOwner->mInertia = 1.2f;
    }
    if (GameVoice::instance_ != 0 && rand() % 2 == 0) {
        GameVoice::instance_->PlayBattleVoice(mOwner, 0, 0, 1.0f, 10.0f);
    }
}

int ControlDive::VFunc01() {
    int result = 0;
    atn::Model& model = *mOwner->GetModel();
    float speed = BattleTask::instance_->fn_8010CA3C(mOwner, 1.5f);
    model.SetMotionSpeed(0, speed / 1.5f);
    if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0) - 5.0f) {
        if (mOwner->mPrevCtrlMode == 2) {
            // compared with +0x20 of a MovePoint in 0x803C1560; the name is descriptive
            int group = mOwner->mAIData.mUnkB4;
            GameScene* scene = GameTask::Order()->GetScene();
            mOwner->mAIData.mPointMove.mNow =
                scene->FindMovePoint(mOwner->GetPosition(), mOwner->GetColliMask(), group,
                                     mOwner->mAIData.mPointMove.GetUnkA0(), -1.0f, 1);
        }
        result = 1;
        mOwner->mStatus.mImmuneCondition &= ~0x20000;
    }
    mOwner->fn_8013CB68(1.0f, atn::GetRotationFromDirection(mUnk08), speed, 0);
    return result;
}

void ControlDive::VFunc05() { mOwner->mStatus.mImmuneCondition &= ~0x20000; }

ControlSwatTurn::ControlSwatTurn(CharaTask* owner, const atn::Vector3& a, int b)
    : ControlBase(owner), mUnk14(b) {
    mOwner->mCtrlModeSub = 0;
    mUnk08 = a;
    mUnk18 = 0;
    if (mOwner->mHide) {
        mOwner->fn_801539E0();
    }
}

int ControlSwatTurn::VFunc01() {
    int result = 0;
    atn::Vector3 diff = mUnk08 - mOwner->GetPosition();
    atn::Vector3 rotation = atn::GetRotationFromDirection(diff);
    float dist = diff.GetLength();
    float speed = 1.0f;
    if (dist > 16.0f) {
        speed *= 1.5f;
    } else if (dist < 8.0f) {
        speed *= 0.7f;
    }
    GameScene::HideWall wall;
    if (dist < 5.0f && GameTask::instance_->fn_8036DAF4(&wall, mOwner, 0, mUnk14)) {
        mOwner->fn_80153698(wall, 0);
        result = 1;
    } else if (++mUnk18 > 60) {
        result = 1;
    }
    mOwner->fn_8013CB68(1.0f, rotation, speed, 0);
    return result;
}

ControlCoverSlip::ControlCoverSlip(CharaTask* owner) : ControlBase(owner) {
    mOwner->mCtrlModeSub = 1;
    atn::Model& model = mOwner->mModel;
    int side = mOwner->fn_80153B44();
    mUnk08 = mOwner->mHideDirection;
    if (side == 1) {
        mUnk08 = -mUnk08;
    }
    mUnk14 = 0;
    if (mOwner->mHide) {
        mOwner->fn_801539E0();
    }
    model.mActiveSetNum = 1;
    model.mMotionSets[0].mWeight = 1.0f;
    model.SetMotion(0, 0x61, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
}

int ControlCoverSlip::VFunc01() {
    atn::Model& model = mOwner->mModel;
    int result = 0;
    if (++mUnk14 < 7) {
        atn::Vector3 prevRot = mOwner->mRotation;
        mOwner->mRotation = atn::GetRotationFromDirection(mUnk08);
        mOwner->fn_8013CB68(1.0f, mOwner->mRotation, 1.5f, 0);
        mOwner->mRotation = prevRot;
        return 0;
    }
    if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0) - 5.0f) {
        if (mOwner->mPrevCtrlMode == 2) {
            mOwner->mAIData.mPointMove.mNow = GameTask::Order()->GetScene()->FindMovePoint(
                mOwner->GetPosition(), mOwner->GetColliMask(), mOwner->mAIData.mUnkB4,
                mOwner->mAIData.mPointMove.mMovePointType, -1.0f, 1);
        }
        result = 1;
    }
    mOwner->fn_8013CB68(1.0f, mOwner->mRotation, 1.5f, 0);
    return result;
}

ControlStool::ControlStool(CharaTask* owner) : ControlBase(owner) {
    mOwner->mCtrlModeSub = 0x47;
    CharaTask* chara = mOwner;
    mUnk08 = 0x1E;
    atn::Model& model = chara->mModel;
    chara->mModel.mActiveSetNum = 1;
    model.mMotionSets[0].mWeight = 1.0f;
    model.SetMotion(0, mOwner->mBaseMotions[4], 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
}

int ControlStool::VFunc01() { return --mUnk08 <= 0; }

ControlSwapPos::ControlSwapPos(CharaTask* owner, const atn::Vector3& position)
    : ControlBase(owner), mUnk08(position), mUnk14(0) {
    mOwner->mCtrlModeSub = 0x3F;
    CharaTask* chara = mOwner;
    atn::Model& model = chara->mModel;
    chara->mModel.mActiveSetNum = 1;
    model.mMotionSets[0].mWeight = 1.0f;
    model.SetMotion(0, 0x62, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
    if (GameVoice::instance_ != 0) {
        GameVoice::instance_->PlayBattleVoice(mOwner, 12, 0, 1.0f, 10.0f);
    }
}

int ControlSwapPos::VFunc01() {
    atn::Model& model = mOwner->mModel;
    float rate = 1.0f;
    atn::Vector3 rotation = atn::GetRotationFromDirection(mUnk08);
    if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0) - 5.0f) {
        CharaTask* owner = mOwner;
        if (owner->mPrevCtrlMode == 2) {
            mOwner->mAIData.mPointMove.mNow = GameTask::Order()->GetScene()->FindMovePoint(
                owner->mPosition, owner->GetColliMask(), owner->mAIData.mUnkB4,
                owner->mAIData.mPointMove.mMovePointType, -1.0f, 1);
        }
    } else {
        atn::Vector3 pos;
        atn::Vector3 rot;
        atn::Vector3 vel;
        atn::Vector3 savedRot;
        pos = mOwner->mPosition;
        rot = mOwner->mRotation;
        vel = mOwner->mVelocity;
        savedRot = rot;
        if (model.GetMotionFrame(0) <= 19.0f) {
            pos.y += 9.0f / 19.0f;
            vel.y = 0.0f;
        } else if (mUnk14 == 0) {
            if (mOwner->mType != 0 || Config::instance_->mKeyInput.On(7)) {
                mUnk14 = 1;
            } else {
                mUnk14 = 2;
            }
        } else if (mUnk14 == 1) {
            rot = rotation;
        }
        mOwner->SetPosition(pos);
        mOwner->SetRotation(rot);
        mOwner->SetVelocity(vel);
        mOwner->fn_8013CB68(rate, rotation, rate * mOwner->mMoveSpeed, 1);
        if (mUnk14 == 1) {
            rot = savedRot;
            rot.y = atn::NormalizeAngle(rot.y + (float)M_PI / (model.GetMotionEndFrame(0) - 19.0f));
            mOwner->mRotation = rot;
        }
        return 0;
    }
    mOwner->ControlActionSub(rate, rotation, rate, 0);
    return 1;
}

ControlBackStep::ControlBackStep(CharaTask* owner, const atn::Vector3& a, int b)
    : ControlBase(owner), mUnk08(a), mUnk20(15.0f) {
    mOwner->mCtrlModeSub = 2;
    atn::Model& model = mOwner->mModel;
    if (mOwner->mHide) {
        mOwner->fn_801539E0();
    }
    model.mActiveSetNum = 1;
    model.mMotionSets[0].mWeight = 1.0f;
    model.SetMotion(0, 0x1EA, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 0.5f);
    mUnk14 = mOwner->mPosition;
    if (b != 0) {
        fn_801A4E08(mOwner, mUnk14, mUnk08);
    }
    atn::Vector3 diff = mUnk08 - mUnk14;
    diff = -diff;
    diff.y = 0.0f;
    if (diff.GetSquareLength() > 0.00001f) {
        mOwner->mRotation = atn::GetRotationFromDirection(diff);
    }
    if (GameVoice::instance_ != 0) {
        GameVoice::instance_->PlayBattleVoice(mOwner, 12, 0, 1.0f, 10.0f);
    }
}

int ControlBackStep::VFunc01() {
    atn::Model& model = mOwner->mModel;
    int result = 0;
    mUnk20 -= atn::RenderConfig::Order()->GetFrameStep();
    float t = 0.0f > mUnk20 / 20.0f ? 0.0f : mUnk20 / 20.0f;
    mOwner->mPosition = atn::Lerp(mUnk08, mUnk14, t);
    if (mUnk20 <= 0.0f) {
        model.SetMotionSpeed(0, 1.0f);
    }
    if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
        if (mOwner->mPrevCtrlMode == 2) {
            mOwner->mAIData.mPointMove.mNow = GameTask::Order()->GetScene()->FindMovePoint(
                mOwner->GetPosition(), mOwner->GetColliMask(), mOwner->mAIData.mUnkB4,
                mOwner->mAIData.mPointMove.mMovePointType, -1.0f, 1);
        }
        result = 1;
    }
    return result;
}

void ControlBackStep::VFunc05() {
    if (BattleTask::instance_ != 0) {
        BattleTask::instance_->fn_801065E4(mOwner);
    }
    mOwner->mPosition = mUnk08;
}

ControlWarp::ControlWarp(CharaTask* owner, const atn::Vector3& position, const atn::Vector3& rotation)
    : ControlBase(owner), mUnk08(position), mUnk14(rotation), mUnk20(0) {
    mOwner->mCtrlModeSub = 2;
    atn::Model& model = mOwner->mModel;
    if (mOwner->mHide) {
        mOwner->fn_801539E0();
    }
    model.mActiveSetNum = 1;
    model.mMotionSets[0].mWeight = 1.0f;
    model.SetMotion(0, 0x1EA, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
    if (BattleTask::instance_ != 0) {
        BattleTask::instance_->fn_8010653C(mOwner, &mOwner->mModel);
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
                GameScene* scene = GameTask::instance_->mScene;
                mOwner->mAIData.mPointMove.mNow =
                    scene->FindMovePoint(owner->mPosition, owner->GetColliMask(), owner->mAIData.mUnkB4,
                                owner->mAIData.mPointMove.mMovePointType, -1.0f, 1);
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

}  // namespace chr
