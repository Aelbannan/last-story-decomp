#include "Em202SpiderBase.h"

#include <float.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "BattleTask.h"
#include "Config.h"
#include "GameTask.h"
#include "GimmickCommon.h"
#include "Event/CommonData.h"
#include "atn/ColliBase.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"
#include "atn/Material.h"
#include "atn/MatrixUtil.h"
#include "atn/MindowsFolder.h"
#include "atn/SE.h"
#include "atn/StringUtil.h"
#include "db/Skill.h"
#include "gs/NpcSetPoint.h"

static const float PI = 3.1415927f;

const atn::Color gGuardOffColor(0.7f, 0.2f, 0.2f, 1.0f);

inline int Em202SpiderBase::GetNeedleWaitFrame() const {
    return mNeedle != 0 ? mNeedle->mEffect.mInterval : 90;
}

inline int Em202SpiderBase::GetTackleWaitFrame() const {
    return mTackle != 0 ? mTackle->mEffect.mInterval : 60;
}

inline float Em202SpiderBase::GetTackleDistance() const {
    float distance = 30.0f;
    if (mTackle != 0) {
        distance = mTackle->mEffect.mRange;
    }
    return distance;
}

inline void Em202SpiderBase::ResetAction() {
    mActionTimer = 0;
    mActionState = 0;
    mNeedleTimer = GetNeedleWaitFrame();
    mHitId = BattleTask::instance_->GetHitId();
    mNeedleChargeSound.Stop(15, 0);
    atn::EffectManager::instance_->GroupClear(this, 200, 0);
}

inline void Em202SpiderBase::StartWait() {
    ResetAction();
    mActionMode = 6;
    SetControlMode(3);
}

inline void Em202SpiderBase::StartApproach() {
    ResetAction();
    mActionMode = 10;
    mModel.ClearMotion(0, 0.0f);
    mModel.mActiveSetNum = 1;
    mModel.mMotionSets[0].mWeight = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 20, 0.0f, 1, 0, 0.1f, 1);
    mLastActionTarget = mTarget;
}

inline void Em202SpiderBase::StartKeepDistance() {
    ResetAction();
    mActionMode = 11;
    mModel.ClearMotion(0, 0.0f);
    mModel.mActiveSetNum = 1;
    mModel.mMotionSets[0].mWeight = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 20, 0.0f, 1, 0, 0.1f, 1);
    mTimer = GetTackleWaitFrame();
    mLastActionTarget = mTarget;
}

inline void Em202SpiderBase::StartStun() {
    ResetAction();
    mActionMode = 15;
    SetControlMode(3);
    mModel.mActiveSetNum = 1;
    mModel.mMotionSets[0].mWeight = 1.0f;
    mModel.SetMotionSpeed(0, 0.0f);
    mModel.SetMotion(0, 2, 0.0f, 1, 1, 0.1f, 1);
    atn::eff::nbEffGroup(this, 200);
    atn::EffectManager::instance_->PlayEfp(mSc00301bEfp, &mModel, 1.0f);
    BattleTask::Order()->PopupCondition(GetCapsuleCenter(), 0x80);
}

inline void Em202SpiderBase::StartJump(const atn::Vector3& position, const atn::Vector3& offset) {
    ResetAction();
    mActionMode = 13;
    mModel.ClearMotion(0, 0.0f);
    mModel.mActiveSetNum = 1;
    mModel.mMotionSets[0].mWeight = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 104, 0.0f, 0, 0, 0.1f, 1);
    atn::Vector3 target = position + offset;
    mAppearJumpTime = mModel.GetMotionEndFrame(0);
    mAppearSpeed = (target - mPosition) / mAppearJumpTime;
    float gravity = -98.1f / (Config::instance_->mFrameRate * Config::instance_->mFrameRate);
    mAppearSpeed.y -= 0.5f * (mAppearJumpTime * gravity);
    mTimer = 0;
    mColliCapsule.ClearFlags(1);
}

inline void Em202SpiderBase::UpdateJump() {
    mTimer++;
    if (mTimer >= mAppearJumpTime) {
        StartWait();
        mColliCapsule.SetFlags(1);
    } else {
        atn::Vector3 prevPosition(mPosition);  // not used
        mPosition += mAppearSpeed;
        mAppearSpeed.y += -98.1f / (Config::instance_->mFrameRate * Config::instance_->mFrameRate);
    }
}

Em202SpiderBase::Em202SpiderBase(atn::Task* parent, const gs::NpcSetPoint* point)
    : EnemyTask(parent, point->mCharaId), mActionTimer(0), mUnk14B4(0), mNeedleChargeTime(60), mNeedleChargeTime2(15),
      mNeedleDist(70.0f), mNeedleTheta(180.0f), mAttackDist(30.0f), mGuardTheta(PI), mTurnProgress(0),
      mTurnStartRotation(0.0f), mTurnEndRotation(0.0f), mDamagedCount(0), mEnableActions(0), mTarget(0),
      mLastActionTarget(0), mActionState(0), mTimer(90), mNeedleTimer(90), mAppearJumpTime(0), mUnk15A0(1.0f),
      mBodyColor(1.0f, 1.0f, 1.0f, 1.0f), mDebugDisp(0) {
    Event::String path("database/chara/special/");
    Event::String name("db_em202_base_00.csv");
    atn::Csv csv(point->mUserData, strlen(point->mUserData));
    do {
        const char* cell = csv.GetNextCell();
        if (cell == 0 || strcmp(cell, "") == 0) {
            break;
        }
        if (strncmp(cell, "db_name=", 8) == 0) {
            name = cell + 8;
        }
    } while (csv.NextLine());
    Event::String fileName(path + name);
    mParamFile.LoadRequest(fileName.c_str());
    mMoveSpeed = 0.5f;
    mTackle = db::GetSkill(1016);
    mNeedle = db::GetSkill(1015);
    mUc001Efp.LoadRequest("/effect/ef_uc001.efp");
    mSk002dEfp.LoadRequest("/effect/ef_sk002d.efp");
    mUc007Efp.LoadRequest("/effect/ef_uc007.efp");
    mSc00301bEfp.LoadRequest("/effect/ef_sc003_01b.efp");
}

Em202SpiderBase::~Em202SpiderBase() {}

bool Em202SpiderBase::Query() {
    if (!IsLoading() && (mGimmick == 0 || mGimmick->IsQueriedTask()) && !mUc001Efp.IsLoading() &&
        !mSk002dEfp.IsLoading() && !mUc007Efp.IsLoading() && !mParamFile.IsLoading()) {
        if (mParamFile.GetBuffer() != 0 && GameTask::instance_ != 0 && GameTask::instance_->mScene != 0) {
            atn::Csv csv(mParamFile.GetBuffer(), mParamFile.GetSize());
            do {
                const char* cell = csv.GetNextCell();
                if (strcmp(cell, "NormalAttack") == 0) {
                    if (strcmp(csv.GetNextCell(), "on") == 0) {
                        mEnableActions |= 2;
                    }
                } else if (strcmp(cell, "Needle") == 0) {
                    if (strcmp(csv.GetNextCell(), "on") == 0) {
                        mEnableActions |= 4;
                    }
                } else if (strcmp(cell, "Move") == 0) {
                    if (strcmp(csv.GetNextCell(), "on") == 0) {
                        mEnableActions |= 1;
                    }
                } else if (strcmp(cell, "BasePoints") == 0) {
                    int id;
                    do {
                        id = atn::atoi(csv.GetNextCell());
                        const gs::WarpPoint* basePoint = GameTask::instance_->FindPoint(id);
                        if (basePoint != 0) {
                            mBasePoints.push_back(basePoint);
                        }
                    } while (id != 0);
                } else if (strcmp(cell, "NeedleChargeTime") == 0) {
                    mNeedleChargeTime = atoi(csv.GetNextCell());
                } else if (strcmp(cell, "NeedleChargeTime2") == 0) {
                    mNeedleChargeTime2 = atoi(csv.GetNextCell());
                } else if (strcmp(cell, "AttackDist") == 0) {
                    mAttackDist = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "NeedleDist") == 0) {
                    mNeedleDist = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "EscapeCount") == 0) {
                    mEscapeCount = atoi(csv.GetNextCell());
                } else if (strcmp(cell, "EscapeSpeed") == 0) {
                    mEscapeSpeed = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "GuardTheta") == 0) {
                    mGuardTheta = PI / 180.0f * atn::atof(csv.GetNextCell());
                    // The angle is in radians here, so this never applies.
                    if (fabsf(mGuardTheta - 180.0f) < FLT_EPSILON) {
                        mGuardTheta = 179.0f;
                    }
                } else if (strcmp(cell, "NeedleTheta") == 0) {
                    mNeedleTheta = PI / 180.0f * atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "TackleID") == 0) {
                    mTackle = db::GetSkill(atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "NeedleID") == 0) {
                    mNeedle = db::GetSkill(atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "NeedleChargeSE") == 0) {
                    sprintf(mNeedleChargeSE, "%s", csv.GetNextCell());
                } else if (strcmp(cell, "MoveSE") == 0) {
                    sprintf(mMoveSE, "%s", csv.GetNextCell());
                }
            } while (csv.NextLine());
        }
        mStatus.mImmuneCondition |= 0x1C0;
        mStatus.mImmuneCondition |= 0x10000;
        mStatus.mImmuneCondition |= 0x4218;
        mStatus.mImmuneCondition |= 0x3800000;
        mMindows.CreateFolder("em308_ParmCrab")->AddBool("DebugDisp", &mDebugDisp, 0, 0);
        if (mGimmick != 0) {
            mGimmick->SetTaskPause(0);
            mGimmick->FreezeTask();
        }
        return true;
    }
    return false;
}

void Em202SpiderBase::LoopExecute() {
    mAIData.mPrevTarget = mAIData.mTarget;
    if (mActionMode == 9) {
        mUnk1454 = 0;
    } else {
        mUnk1454 = 1;
        mTarget = mAIData.mTarget;
    }
    mAIData.mTarget = mTarget;
    mActionTimer++;
    if (mAIData.mBattleMode == 0 || mTarget == 0) {
        SetControlMode(3);
        if (mActionMode == 2) {
            ControlDead();
        } else {
            UpdateMove();
        }
    } else {
        switch (mActionMode) {
            case 7: {
                if (fn_80158BB4()) {
                    mActionMode = 6;
                    if (mCtrlMode == 6 && mCtrlModeSub == 4) {
                        SetControlMode(3);
                    }
                }
                float frame = mModel.GetMotionFrame(0);
                if (frame >= 17.0f && frame <= 22.0f) {
                    CalcBaseMatrix();
                    int hitId = mHitId;
                    BattleTask::instance_->Attack(0, 0, this, db::GetSkill(1011), hitId, 0.0f, 30, -1);
                }
                break;
            }
            case 8:
                UpdateNeedle();
                break;
            case 2:
                ControlDead();
                break;
            case 9:
                UpdateTurn();
                break;
            case 10:
                UpdateApproach();
                break;
            case 11:
                UpdateKeepDistance();
                break;
            case 12:
                UpdateEscape();
                break;
            case 13:
                if (mActionState == 0) {
                    UpdateJump();
                }
                break;
            case 14:
                if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                    StartWait();
                }
                break;
            case 15:
                if (mActionTimer >= 450) {
                    StartWait();
                }
                break;
            default:
                if (mCtrlMode < 6 || mCtrlMode > 7) {
                    mCtrlMode = 3;
                    MoveToChara(mTarget, -1.0f, 0);
                }
                UpdateMove();
                SelectAction();
                break;
        }
    }
    fn_8014C540();
    Update();
    atn::Vector3 start(mPosition);
    start.y -= 2.0f;
    if (mActionMode == 8) {
        atn::Vector3 offset = GetFront() * 10.0f;
        start += offset;
        mColliSphere.mRadius = mCollisionRadius;
        mColliSphere.mCenter = start;
        mColliSphere.mCenter.y += mColliSphere.mRadius;
    }
    atn::Vector3 end;
    end = start;
    end.y = mPosition.y + mCollisionRadius;
    mColliCapsule.Set(start, end, mCollisionRadius);
}

void Em202SpiderBase::Draw() {
    atn::Color color(1.0f, 1.0f, 1.0f, 1.0f);
    if (mStatus.fn_80267B30()) {
        color = gGuardOffColor;
    }
    mBodyColor = Lerp(mBodyColor, color, 0.15f);
    mModel.FindMaterial("em202_body")->SetMatColor(atn::ToGXColor(mBodyColor));
    mModel.FindMaterial("em202_tail")->SetMatColor(atn::ToGXColor(mBodyColor));
    DrawRegister();
}

void Em202SpiderBase::Damaged(AttackInfo& info, int a) {
    if (!mStatus.fn_80267B30() && mActionMode != 14) {
        if (mActionMode == 8) {
            info.mForce = atn::constant::VEC3_ZERO;
        }
        if (info.mSkill->mType != 1 && !(fabsf(mGuardTheta) < FLT_EPSILON)) {
            bool guard = false;
            float dot = (info.mHitPosition - mPosition).Dot(GetFront());
            if (mActionMode == 8) {
                if (dot < -(float)cos(mGuardTheta / 2.0f)) {
                    guard = true;
                }
            } else if (dot > (float)cos(mGuardTheta / 2.0f)) {
                guard = true;
            }
            if (guard) {
                info.mForce = atn::constant::VEC3_ZERO;
                info.mIsGuarded = 1;
            }
        }
        if (info.mIsGuarded == 0 && mActionMode == 8 && mActionState == 1) {
            atn::EffectManager::instance_->GroupClear(this, 0, 0);
            mNeedleChargeSound.Stop(0, 0);
        }
    }
    if (mActionMode == 15) {
        info.mForce *= 0.0f;
    }
    float squareLength = info.mForce.GetSquareLength();
    if (!(fabsf(squareLength) < FLT_EPSILON) && squareLength >= 25.0f) {
        info.mForce.Normalize();
        info.mForce *= 4.9f;
    }
    ApplyDamage(info);
    DamagedSub(info);
}

void Em202SpiderBase::DamagedSub(AttackInfo& info) {
    mDamagedCount++;
    if (mCtrlMode == 6 && (mCtrlModeSub == 0x16 || mCtrlModeSub == 0x17)) {
        mActionMode = 6;
        ResetAction();
        mNeedleChargeSound.Stop(15, 0);
        atn::EffectManager::instance_->GroupClear(this, 200, 0);
    }
    if ((mStatus.mCondition & 0x20) == 0x20) {
        StartDeath();
    } else if (info.mSkill != 0 && info.mSkill->mId == 6033) {
        StartStun();
    }
}

void Em202SpiderBase::StartAppear(const atn::Vector3& position, const atn::Vector3& offset) {
    StartJump(position, offset);
}

void Em202SpiderBase::StartGuarded(int a) {
    ResetAction();
    mActionMode = 14;
    SetControlMode(6);
    mCtrlModeSub = 0x16;
    mModel.mActiveSetNum = 1;
    mModel.mMotionSets[0].mWeight = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 477, 0.0f, 0, 0, 0.05f, 1);
}

void Em202SpiderBase::UpdateMove() {
    float distance = 0.0f;
    float rate = 1.0f;
    atn::Vector3 rotation;
    if (mCtrlMode == 7) {
        mPointMove.Update();
        atn::Vector3 move(mPointMove.mMoveVector);
        distance = move.GetLength();
        if (distance > 0.0001f) {
            rotation = atn::GetRotationFromDirection(move.GetNormalize());
        }
        move = mTarget->GetPosition() - mPosition;
        move.y = 0.0f;
        move.Normalize();
        atn::DirectionToRotation(move);
        mRotation.y = move.y;
        if (mActionMode == 12) {
            rate *= mEscapeSpeed;
        }
        fn_801426A4(distance, rotation, mMoveSpeed * rate);
    } else if (mCtrlMode == 6) {
        fn_8013A258();
    } else {
        rotation = mRotation;
        fn_8013CB68(distance, rotation, mMoveSpeed * rate, 0);
    }
}

void Em202SpiderBase::SelectAction() {
    mNeedleTimer--;
    if (mDamagedCount >= mEscapeCount && !mBasePoints.empty()) {
        StartEscape(mTarget);
    }
    if (mTarget != mLastActionTarget) {
        SetControlMode(3);
        mNeedleTimer = GetNeedleWaitFrame();
        if (StartTurn(mTarget, 6)) {
            return;
        }
    }
    atn::Vector3 difference = mTarget->mPosition - mPosition;
    float distance = difference.GetLengthXZ();
    if (mNeedleTimer < 0) {
        SetControlMode(3);
        if (distance <= mNeedleDist) {
            if (!StartTurn(mTarget, 8)) {
                StartNeedle(mTarget);
            }
        } else {
            mNeedleTimer = GetNeedleWaitFrame();
        }
    } else {
        atn::Vector3 move(0.0f, -3.0f, 0.0f);
        if (gColliList->FindSphereHitPosition(0, mPosition, move, 3.0f, 0x80000000, 0, 0)) {
            if (distance < GetTackleDistance()) {
                SetControlMode(3);
                if (!StartTurn(mTarget, 11)) {
                    StartKeepDistance();
                }
            } else if (distance < mAttackDist) {
                SetControlMode(3);
                if (!StartTurn(mTarget, 10)) {
                    StartApproach();
                }
            }
        }
    }
}

void Em202SpiderBase::UpdateNeedle() {
    switch (mActionState) {
        case 0:
            if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                mActionState = 1;
                atn::eff::nbEffGroup(this, 0);
                atn::EffectManager::instance_->PlayEfp(mSk002dEfp, &mModel, 1.0f);
                mNeedleChargeSound = atn::SE::Play(mNeedleChargeSE, mPosition, 1.0f, 0, -1);
                mModel.mActiveSetNum = 1;
                mModel.mMotionSets[0].mWeight = 1.0f;
                mModel.SetMotionSpeed(0, 1.0f);
                mModel.SetMotion(0, 323, 0.0f, 1, 0, 0.1f, 1);
            }
            break;
        case 1:
            mNeedleChargeFrame++;
            if (mNeedleChargeFrame >= mNeedleChargeTime) {
                mActionState = 2;
                mNeedleChargeFrame = 0;
                SetControlMode(6);
                mCtrlModeSub = 4;
                atn::EffectManager::instance_->GroupClear(this, 0, 1);
                mNeedleChargeSound.Stop(15, 0);
                mModel.mActiveSetNum = 1;
                mModel.mMotionSets[0].mWeight = 1.0f;
                mModel.SetMotionSpeed(0, 1.0f);
                mModel.SetMotion(0, 324, 0.0f, 0, 0, 0.1f, 1);
            }
            break;
        case 2: {
            float frame = mModel.GetMotionFrame(0);
            if (12.5f < frame && frame < 13.5f) {
                mNeedleChargeFrame++;
                if (mNeedleChargeFrame < mNeedleChargeTime2) {
                    mModel.SetMotionFrame(0, 12.0f);
                }
            } else if (fn_80158BB4()) {
                StartWait();
            } else {
                frame = mModel.GetMotionFrame(0);
                if (frame >= 7.0f && frame < 8.0f) {
                    atn::Vector3 rotation = atn::GetRotationFromDirection(mTarget->GetDamageSphere(0)->mPosition - mPosition);
                    if (rotation.y - mRotation.y >= mNeedleTheta / 2.0f) {
                        rotation.y = mNeedleTheta / 2.0f;
                    } else if (rotation.y - mRotation.y <= -mNeedleTheta / 2.0f) {
                        rotation.y = -mNeedleTheta / 2.0f;
                    }
                    atn::Matrix3x4 matrix = atn::EulerMatrix(rotation);
                    atn::Vector3 position = GetModel()->GetNodeMatrix("hips")->GetTranslation();
                    atn::Vector3 direction(0.0f, 0.0f, 3.0f);
                    direction.Transform(matrix);
                    if (mNeedle != 0) {
                        BattleTask::instance_->Throw(this, mNeedle, position, direction, 0, 0, 0, 0.0f, 1.0f);
                    }
                }
            }
            break;
        }
    }
}

void Em202SpiderBase::UpdateTurn() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        switch (mAfterTurnAction) {
            case 6:
                StartWait();
                break;
            case 7:
                StartTackle(mTurnTarget);
                break;
            case 8:
                StartTackle(mTurnTarget);
                break;
            case 10:
                if (!StartTurn(mTurnTarget, 10)) {
                    StartApproach();
                }
                break;
            case 11:
                if (!StartTurn(mTarget, 11)) {
                    StartKeepDistance();
                }
                break;
            case 12:
                StartEscape(mTarget);
                break;
        }
    } else if (5.0f <= mModel.GetMotionFrame(0) && mModel.GetMotionFrame(0) <= 16.0f) {
        mTurnProgress += 2;
        mRotation.y =
            atn::NormalizeAngle(mTurnStartRotation + mTurnProgress * atn::NormalizeAngle(mTurnEndRotation - mTurnStartRotation) / 12.0f);
    }
}

void Em202SpiderBase::UpdateApproach() {
    atn::Vector3 rotation;
    atn::Vector3 difference = mTarget->mPosition - mPosition;
    float distance = difference.GetLengthXZ();
    rotation = atn::GetRotationFromDirection(difference);
    float tackleDistance = GetTackleDistance();
    if (mDamagedCount >= mEscapeCount && !mBasePoints.empty()) {
        StartEscape(mTarget);
    }
    if (distance < tackleDistance) {
        SetControlMode(3);
        if (!StartTurn(mTarget, 11) && !StartTurn(mTarget, 11)) {
            StartKeepDistance();
        }
    } else if (distance > mAttackDist) {
        SetControlMode(3);
        if (!StartTurn(mTarget, 8)) {
            StartNeedle(mTarget);
        }
    } else {
        if (mCtrlMode < 6 || mCtrlMode > 7) {
            mCtrlMode = 3;
            MoveToChara(mTarget, -1.0f, 0);
        }
        UpdateMove();
    }
}

void Em202SpiderBase::UpdateKeepDistance() {
    float distance;
    float rate = 1.0f;
    atn::Vector3 rotation;
    atn::Vector3 difference = mTarget->mPosition - mPosition;
    distance = difference.GetLengthXZ();
    rotation = atn::GetRotationFromDirection(difference);
    if (mDamagedCount >= mEscapeCount && !mBasePoints.empty()) {
        StartEscape(mTarget);
        return;
    }
    if (distance > mAttackDist) {
        SetControlMode(3);
        if (!StartTurn(mTarget, 8)) {
            StartNeedle(mTarget);
        }
    } else if (distance > 0.8f * mAttackDist) {
        SetControlMode(3);
        if (!StartTurn(mTarget, 10) && !StartTurn(mTarget, 10)) {
            StartApproach();
        }
    } else if (mTimer < 0) {
        SetControlMode(3);
        if (!StartTurn(mTarget, 7)) {
            StartTackle(mTarget);
        }
    } else {
        float tackleDistance = GetTackleDistance();
        if (distance >= 0.8f * tackleDistance && distance <= 1.2f * tackleDistance) {
            mActionState = 1;
        } else if (distance < 0.8f * tackleDistance) {
            mActionState = 0;
        } else if (distance > 1.2f * tackleDistance) {
            mActionState = 2;
        }
        if (mActionState == 0) {
            distance = tackleDistance * (1.0f - distance / tackleDistance);
            rotation = distance <= 0.0f ? mRotation : atn::GetRotationFromDirection(difference.GetNormalize());
            rotation.y -= PI;
        } else if (mActionState == 1) {
            distance = 0.0f;
        } else if (mActionState == 2) {
            distance *= distance / tackleDistance;
        }
        mRotation.y = atn::GetRotationFromDirection(mTarget->GetPosition() - mPosition).y;
        fn_801426A4(distance, rotation, mMoveSpeed * rate);
        mTimer--;
    }
}

void Em202SpiderBase::UpdateEscape() {
    atn::Vector3 rotation;
    atn::Vector3 difference = mEscapePosition - mPosition;
    float distance = difference.GetLengthXZ();
    rotation = atn::GetRotationFromDirection(difference);
    if (distance < 20.0f) {
        SetControlMode(3);
        mDamagedCount = 0;
        if (!StartTurn(mTarget, 8)) {
            StartNeedle(mTarget);
        }
    } else {
        if (mCtrlMode < 6 || mCtrlMode > 7) {
            mCtrlMode = 3;
            MoveToWarpPoint(mEscapePoint->mId, 0);
        }
        UpdateMove();
    }
}

void Em202SpiderBase::ControlDead() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        mUnk12A4_02 = 1;
        mColliCapsule.ClearFlags(1);
        if (mDeadTime > 0) {
            mDeadTime--;
            if (mDeadTime == 29) {
                atn::eff::nbEffGroup(0, 0);
                atn::EffectManager::instance_->PlayEfp(mUc001Efp, &mModel, 1.0f);
                StopModelEfp(1);
            }
        } else {
            mDeadDone = 1;
            Deactivate();
            fn_800EE360();
        }
    } else {
        mDeadTime = 30;
    }
}

void Em202SpiderBase::StartTackle(CharaTask* target) {
    if ((mEnableActions & 2) != 2) {
        if (!StartTurn(target, 8)) {
            StartNeedle(mTarget);
        }
    } else if (!StartTurn(target, 7)) {
        ResetAction();
        mActionMode = 7;
        SetControlMode(6);
        mCtrlModeSub = 4;
        mHitId = BattleTask::instance_->GetHitId();
        atn::Vector3 position(target->mPosition);
        mRotation = atn::GetRotationFromDirection((position - mPosition).GetNormalize());
        mRotation.x = 0.0f;
        mRotation.z = 0.0f;
        mModel.ClearMotion(0, 0.0f);
        mModel.mActiveSetNum = 1;
        mModel.mMotionSets[0].mWeight = 1.0f;
        mModel.SetMotionSpeed(0, 1.0f);
        mModel.SetMotion(0, 319, 0.0f, 0, 0, 0.1f, 1);
    }
}

void Em202SpiderBase::StartNeedle(CharaTask* target) {
    if ((mEnableActions & 4) != 4) {
        if (!StartTurn(target, 6)) {
            StartWait();
        }
    } else if (!StartTurn(target, 8)) {
        mActionMode = 8;
        SetControlMode(3);
        ResetAction();
        atn::Vector3 position(target->mPosition);
        atn::Vector3 rotation = atn::GetRotationFromDirection((position - mPosition).GetNormalize());
        mRotation.x = 0.0f;
        mRotation.y = rotation.y;
        mRotation.z = 0.0f;
        mNeedleChargeFrame = 0;
        mModel.ClearMotion(0, 0.0f);
        mModel.mActiveSetNum = 1;
        mModel.mMotionSets[0].mWeight = 1.0f;
        mModel.SetMotionSpeed(0, 1.0f);
        mModel.SetMotion(0, 322, 0.0f, 0, 0, 0.1f, 1);
    }
}

int Em202SpiderBase::StartTurn(CharaTask* target, int mode) {
    if (mActionMode == 9) {
        return 0;
    }
    mTurnStartRotation = mRotation.y;
    mTurnEndRotation = atn::GetRotationFromDirection(target->mPosition - mPosition).y;
    float angle = atn::NormalizeAngle(mTurnEndRotation - mTurnStartRotation);
    if (-PI / 8.0f < angle && angle < PI / 8.0f) {
        return 0;
    }
    mTurnProgress = 0;
    mAfterTurnAction = mode;
    mTurnTarget = target;
    ResetAction();
    mActionMode = 9;
    mModel.ClearMotion(0, 0.0f);
    mModel.mActiveSetNum = 1;
    mModel.mMotionSets[0].mWeight = 1.0f;
    mModel.SetMotionSpeed(0, 2.0f);
    mModel.SetMotion(0, 333, 0.0f, 0, 0, 0.1f, 1);
    return 1;
}

void Em202SpiderBase::StartDeath() {
    atn::EffectManager::instance_->GroupClear(this, 0, 0);
    mNeedleChargeSound.Stop(0, 0);
    atn::EffectManager::instance_->GroupClear(this, 200, 0);
    ResetAction();
    ClearConditionEffect();
    fn_80178A6C();
    fn_8015495C(0, 1, 1, 1);
    fn_8016DA4C();
    mActionMode = 2;
    mModel.ClearMotion(0, 0.0f);
    mModel.mActiveSetNum = 1;
    mModel.mMotionSets[0].mWeight = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 46, 0.0f, 0, 0, 0.1f, 1);
    mPushVelocity = atn::constant::VEC3_ZERO;
    AddDefeatExp();
}

void Em202SpiderBase::StartEscape(CharaTask* target) {
    if (StartTurn(target, 12)) {
        return;
    }
    ResetAction();
    mActionMode = 12;
    mModel.ClearMotion(0, 0.0f);
    mModel.mActiveSetNum = 1;
    mModel.mMotionSets[0].mWeight = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 20, 0.0f, 1, 0, 0.1f, 1);
    mLastActionTarget = mTarget;
    // Looks for the farthest point; those behind the spider count double.
    float maxDistance = 0.0f;
    int id = -1;
    mEscapePoint = 0;
    for (int i = 0; i < mBasePoints.size(); i++) {
        float distance = (mBasePoints[i]->mPosition - mPosition).GetLengthXZ();
        atn::Vector3 direction = mBasePoints[i]->mPosition - mPosition;
        float targetAngle = atn::GetRotationFromDirection(direction.GetNormalize()).y;
        float angle = atn::NormalizeAngle(targetAngle - mRotation.y);
        if (angle > PI / 2 || angle < -PI / 2) {
            distance *= 2.0f;
        }
        if (distance > maxDistance) {
            maxDistance = distance;
            id = mBasePoints[i]->mId;
            mEscapePosition = mBasePoints[i]->mPosition;
            mEscapePoint = mBasePoints[i];
        }
    }
    if (mEscapePoint != 0) {
        MoveToWarpPoint(id, 8);
    } else {
        StartWait();
    }
}
