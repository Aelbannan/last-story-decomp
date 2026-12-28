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
    mOwner->mCtrlModeSub = CharaTask::CTRL_SUB_DIVE;
    mOwner->mStatus.mImmuneCondition |= CharaStatus::COND_PSYCHO;
    mDirection = direction;
    atn::Model& model = mOwner->mModel;
    if (mOwner->mHide) {
        mOwner->EndHide();
    }
    mOwner->mGuard = 0;
    model.SetActiveSetNum(1);
    model.SetMotionWeight(0, 1.0f);
    model.SetMotion(0, 0x61, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
    mUnk14 = mOwner->mRotation;
    if (mOwner->mType == CharaTask::TYPE_PLAYER && mOwner->mInertia < 1.2f) {
        mOwner->mInertia = 1.2f;
    }
    if (GameVoice::instance_ != 0 && rand() % 2 == 0) {
        GameVoice::instance_->PlayBattleVoice(mOwner, db::VoiceTable::VOICE_ATTACK_1, 0, 1.0f, 10.0f);
    }
}

int ControlDive::Execute() {
    int result = 0;
    atn::Model& model = *mOwner->GetModel();
    float speed = BattleTask::instance_->CalcMoveSpeed(mOwner, 1.5f);
    model.SetMotionSpeed(0, speed / 1.5f);
    if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0) - 5.0f) {
        if (mOwner->mPrevCtrlMode == CharaTask::CONTROL_MODE_AI) {
            // compared with +0x20 of a MovePoint in 0x803C1560; the name is descriptive
            int group = mOwner->mAIData.mAreaID;
            GameScene* scene = GameTask::Order()->GetCurrentScene();
            mOwner->mAIData.mPointMove.mNow =
                scene->FindMovePoint(mOwner->GetPosition(), mOwner->GetColliMask(), group,
                                     mOwner->mAIData.mPointMove.GetMovePointType(), -1.0f, 1);
        }
        result = 1;
        mOwner->mStatus.mImmuneCondition &= ~CharaStatus::COND_PSYCHO;
    }
    mOwner->MoveWithTurn(1.0f, atn::GetRotationFromDirection(mDirection), speed, 0);
    return result;
}

void ControlDive::Cancel() { mOwner->mStatus.mImmuneCondition &= ~CharaStatus::COND_PSYCHO; }

ControlSwatTurn::ControlSwatTurn(CharaTask* owner, const atn::Vector3& goal, int hidePointNo)
    : ControlBase(owner), mHidePointNo(hidePointNo) {
    mOwner->mCtrlModeSub = CharaTask::CTRL_SUB_SWAT_TURN;
    mTargetPosition = goal;
    mTime = 0;
    if (mOwner->mHide) {
        mOwner->EndHide();
    }
}

int ControlSwatTurn::Execute() {
    int result = 0;
    atn::Vector3 diff = mTargetPosition - mOwner->GetPosition();
    atn::Vector3 rotation = atn::GetRotationFromDirection(diff);
    float dist = diff.GetLength();
    float speed = 1.0f;
    if (dist > 16.0f) {
        speed *= 1.5f;
    } else if (dist < 8.0f) {
        speed *= 0.7f;
    }
    GameScene::HideWall wall;
    if (dist < 5.0f && GameTask::instance_->FindHideWall(&wall, mOwner, 0, mHidePointNo)) {
        mOwner->StartHide(wall, 0);
        result = 1;
    } else if (++mTime > 60) {
        result = 1;
    }
    mOwner->MoveWithTurn(1.0f, rotation, speed, 0);
    return result;
}

ControlCoverSlip::ControlCoverSlip(CharaTask* owner) : ControlBase(owner) {
    mOwner->mCtrlModeSub = CharaTask::CTRL_SUB_COVER_SLIP;
    atn::Model& model = mOwner->mModel;
    int side = mOwner->FindHideSide();
    mDirection = mOwner->mHideDirection;
    if (side == 1) {
        mDirection = -mDirection;
    }
    mTime = 0;
    if (mOwner->mHide) {
        mOwner->EndHide();
    }
    model.SetActiveSetNum(1);
    model.SetMotionWeight(0, 1.0f);
    model.SetMotion(0, 0x61, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
}

int ControlCoverSlip::Execute() {
    atn::Model& model = mOwner->mModel;
    int result = 0;
    if (++mTime < 7) {
        atn::Vector3 prevRot = mOwner->mRotation;
        mOwner->mRotation = atn::GetRotationFromDirection(mDirection);
        mOwner->MoveWithTurn(1.0f, mOwner->mRotation, 1.5f, 0);
        mOwner->mRotation = prevRot;
        return 0;
    }
    if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0) - 5.0f) {
        if (mOwner->mPrevCtrlMode == CharaTask::CONTROL_MODE_AI) {
            mOwner->mAIData.mPointMove.mNow = GameTask::Order()->GetCurrentScene()->FindMovePoint(
                mOwner->GetPosition(), mOwner->GetColliMask(), mOwner->mAIData.mAreaID,
                mOwner->mAIData.mPointMove.mMovePointType, -1.0f, 1);
        }
        result = 1;
    }
    mOwner->MoveWithTurn(1.0f, mOwner->mRotation, 1.5f, 0);
    return result;
}

ControlStool::ControlStool(CharaTask* owner) : ControlBase(owner) {
    mOwner->mCtrlModeSub = CharaTask::CTRL_SUB_STOOL;
    CharaTask* chara = mOwner;
    mTimer = 0x1E;
    atn::Model& model = chara->mModel;
    chara->mModel.SetActiveSetNum(1);
    model.SetMotionWeight(0, 1.0f);
    model.SetMotion(0, mOwner->mBaseMotions[4], 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
}

int ControlStool::Execute() { return --mTimer <= 0; }

ControlSwapPos::ControlSwapPos(CharaTask* owner, const atn::Vector3& position)
    : ControlBase(owner), mDirection(position), mTurnState(0) {
    mOwner->mCtrlModeSub = CharaTask::CTRL_SUB_SWAP_POS;
    CharaTask* chara = mOwner;
    atn::Model& model = chara->mModel;
    chara->mModel.SetActiveSetNum(1);
    model.SetMotionWeight(0, 1.0f);
    model.SetMotion(0, 0x62, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
    if (GameVoice::instance_ != 0) {
        GameVoice::instance_->PlayBattleVoice(mOwner, db::VoiceTable::VOICE_STEP_1, 0, 1.0f, 10.0f);
    }
}

int ControlSwapPos::Execute() {
    atn::Model& model = mOwner->mModel;
    float rate = 1.0f;
    atn::Vector3 rotation = atn::GetRotationFromDirection(mDirection);
    if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0) - 5.0f) {
        CharaTask* owner = mOwner;
        if (owner->mPrevCtrlMode == CharaTask::CONTROL_MODE_AI) {
            mOwner->mAIData.mPointMove.mNow = GameTask::Order()->GetCurrentScene()->FindMovePoint(
                owner->mPosition, owner->GetColliMask(), owner->mAIData.mAreaID,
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
        } else if (mTurnState == 0) {
            if (mOwner->mType != CharaTask::TYPE_PLAYER ||
                Config::instance_->mKeyInput.On(CharaPadData::ACTION_GUARD)) {
                mTurnState = 1;
            } else {
                mTurnState = 2;
            }
        } else if (mTurnState == 1) {
            rot = rotation;
        }
        mOwner->SetPosition(pos);
        mOwner->SetRotation(rot);
        mOwner->SetVelocity(vel);
        mOwner->MoveWithTurn(rate, rotation, rate * mOwner->mMoveSpeed, 1);
        if (mTurnState == 1) {
            rot = savedRot;
            rot.y = atn::NormalizeAngle(rot.y + (float)M_PI / (model.GetMotionEndFrame(0) - 19.0f));
            mOwner->mRotation = rot;
        }
        return 0;
    }
    mOwner->ControlActionSub(rate, rotation, rate, 0);
    return 1;
}

ControlBackStep::ControlBackStep(CharaTask* owner, const atn::Vector3& goal, int adjustGoal)
    : ControlBase(owner), mGoalPosition(goal), mTimer(15.0f) {
    mOwner->mCtrlModeSub = CharaTask::CTRL_SUB_DIVE;
    atn::Model& model = mOwner->mModel;
    if (mOwner->mHide) {
        mOwner->EndHide();
    }
    model.SetActiveSetNum(1);
    model.SetMotionWeight(0, 1.0f);
    model.SetMotion(0, 0x1EA, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 0.5f);
    mStartPosition = mOwner->mPosition;
    if (adjustGoal != 0) {
        AdjustGoalPosition(mOwner, mStartPosition, mGoalPosition);
    }
    atn::Vector3 diff = mGoalPosition - mStartPosition;
    diff = -diff;
    diff.y = 0.0f;
    if (diff.GetSquareLength() > 0.00001f) {
        mOwner->mRotation = atn::GetRotationFromDirection(diff);
    }
    if (GameVoice::instance_ != 0) {
        GameVoice::instance_->PlayBattleVoice(mOwner, db::VoiceTable::VOICE_STEP_1, 0, 1.0f, 10.0f);
    }
}

int ControlBackStep::Execute() {
    atn::Model& model = mOwner->mModel;
    int result = 0;
    mTimer -= atn::RenderConfig::Order()->GetFrameStep();
    float t = 0.0f > mTimer / 20.0f ? 0.0f : mTimer / 20.0f;
    mOwner->mPosition = atn::Lerp(mGoalPosition, mStartPosition, t);
    if (mTimer <= 0.0f) {
        model.SetMotionSpeed(0, 1.0f);
    }
    if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
        if (mOwner->mPrevCtrlMode == CharaTask::CONTROL_MODE_AI) {
            mOwner->mAIData.mPointMove.mNow = GameTask::Order()->GetCurrentScene()->FindMovePoint(
                mOwner->GetPosition(), mOwner->GetColliMask(), mOwner->mAIData.mAreaID,
                mOwner->mAIData.mPointMove.mMovePointType, -1.0f, 1);
        }
        result = 1;
    }
    return result;
}

void ControlBackStep::Cancel() {
    if (BattleTask::instance_ != 0) {
        BattleTask::instance_->StopWarpEfp(mOwner);
    }
    mOwner->mPosition = mGoalPosition;
}

ControlWarp::ControlWarp(CharaTask* owner, const atn::Vector3& position, const atn::Vector3& rotation)
    : ControlBase(owner), mGoalPosition(position), mGoalRotation(rotation), mStep(0) {
    mOwner->mCtrlModeSub = CharaTask::CTRL_SUB_DIVE;
    atn::Model& model = mOwner->mModel;
    if (mOwner->mHide) {
        mOwner->EndHide();
    }
    model.SetActiveSetNum(1);
    model.SetMotionWeight(0, 1.0f);
    model.SetMotion(0, 0x1EA, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
    if (BattleTask::instance_ != 0) {
        BattleTask::instance_->PlayWarpEfp(mOwner, &mOwner->mModel);
    }
}

int ControlWarp::Execute() {
    atn::Model& model = mOwner->mModel;
    int result = 0;
    switch (mStep) {
    case 0:
        if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
            model.SetMotionFrame(0, 0.0f);
            mStep = 1;
            mOwner->mPosition = mGoalPosition;
            mOwner->mRotation = mGoalRotation;
        }
        break;
    case 1:
        if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
            CharaTask* owner = mOwner;
            if (owner->mPrevCtrlMode == CharaTask::CONTROL_MODE_AI) {
                GameScene* scene = GameTask::instance_->mScene;
                mOwner->mAIData.mPointMove.mNow =
                    scene->FindMovePoint(owner->mPosition, owner->GetColliMask(), owner->mAIData.mAreaID,
                                owner->mAIData.mPointMove.mMovePointType, -1.0f, 1);
            }
            if (BattleTask::instance_ != 0) {
                BattleTask::instance_->StopWarpEfp(mOwner);
            }
            result = 1;
        }
        break;
    }
    return result;
}

void ControlWarp::Cancel() {
    if (BattleTask::instance_ != 0) {
        BattleTask::instance_->StopWarpEfp(mOwner);
    }
}

}  // namespace chr
