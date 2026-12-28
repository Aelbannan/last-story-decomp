#include "Em202_01_BSpider.h"

#include <float.h>
#include <math.h>
#include <stdlib.h>

#include "BattleTask.h"
#include "Em202SpiderBase.h"
#include "FriendManager.h"
#include "GameTask.h"
#include "GimmickCommon.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "atn/Color.h"
#include "atn/EffectManager.h"
#include "atn/Material.h"
#include "atn/MatrixUtil.h"
#include "atn/SE.h"
#include "db/Skill.h"

static const float PI = 3.1415927f;

// The points that the spider moves between, which of them it has used, and their positions. The names are descriptive.
static const int POINT_IDS[6] = {178, 122, 127, 109, 125, 112};
static int sPointUsed[6];
static atn::Vector3 sPointPositions[6];

// Sounds of the needle attack: charge and shot. The third one is not used here. The name is descriptive.
static const char* const NEEDLE_SE[3] = {"SE_EM202_008", "SE_EM202_002", "SE_DG001_014"};

inline void Em202_01_BSpider::ResetAction() {
    mActionTimer = 0;
    mHitId = BattleTask::instance_->GetHitId();
}

inline void Em202_01_BSpider::StopEffects() {
    mNeedleChargeSound.Stop(15, 0);
    atn::EffectManager::instance_->GroupClear(this, 200, 0);
}

inline void Em202_01_BSpider::StartWait() {
    ResetAction();
    mActionMode = 0;
    SetControlMode(3);
    StopEffects();
}

inline void Em202_01_BSpider::StartStun() {
    ResetAction();
    mActionMode = 14;
    SetControlMode(3);
    mModel.mActiveSetNum = 1;
    mModel.mMotionSets[0].mWeight = 1.0f;
    mModel.SetMotionSpeed(0, 0.0f);
    mModel.SetMotion(0, 2, 0.0f, 1, 1, 0.1f, 1);
    atn::eff::nbEffGroup(this, 200);
    atn::EffectManager::instance_->PlayEfp(mSc00301bEfp, &mModel, 1.0f);
    BattleTask::Order()->PopupCondition(GetCapsuleCenter(), 0x80);
}

inline float Em202_01_BSpider::GetDistance(const CharaTask* target) const {
    atn::Vector3 position(target->mPosition);
    return (position - mPosition).GetLength();
}


Em202_01_BSpider::Em202_01_BSpider(atn::Task* parent, int charaId)
    : EnemyTask(parent, charaId), mTarget(0), mActionTimer(0), mUnk14B8(0), mPointIndex(0), mUnk14C0(0),
      mAttackCount(0), mAfterTurnAction(0), mTurnProgress(0), mTurnStartRotation(0.0f), mTurnEndRotation(0.0f),
      mUnk14EC(0), mBodyColor(1.0f, 1.0f, 1.0f, 1.0f) {
    for (int i = 0; i < 6; i++) {
        sPointPositions[i] = GameTask::instance_->GetScene()->FindMovePoint(POINT_IDS[i])->mPosition;
    }
    mMoveSpeed = 0.5f;
    mCtrlMode = 3;
    for (int i = 0; i < 6; i++) {
        sPointUsed[i] = 0;
    }
    mSk002bEff.LoadRequest("/effect/ef_sk002b.eff");
    mUc001Efp.LoadRequest("/effect/ef_uc001.efp");
    mSk002dEfp.LoadRequest("/effect/ef_sk002d.efp");
    mUc007Efp.LoadRequest("/effect/ef_uc007.efp");
    mSc00301bEfp.LoadRequest("/effect/ef_sc003_01b.efp");
}

Em202_01_BSpider::~Em202_01_BSpider() {}

bool Em202_01_BSpider::Query() {
    if (!IsLoading() && (mGimmick == 0 || mGimmick->IsQueriedTask()) && !mSk002bEff.IsLoading() &&
        !mUc001Efp.IsLoading() && !mSk002dEfp.IsLoading() && !mUc007Efp.IsLoading() && !mSc00301bEfp.IsLoading()) {
        mStatus.mImmuneCondition |= 0x40;
        mStatus.mImmuneCondition |= 0x80;
        mStatus.mImmuneCondition |= 0x100;
        mStatus.mImmuneCondition |= 0x10000;
        mStatus.mImmuneCondition |= 0x8;
        mStatus.mImmuneCondition |= 0x10;
        mStatus.mImmuneCondition |= 0x200;
        mStatus.mImmuneCondition |= 0x4000;
        mStatus.mImmuneCondition |= 0x8000;
        mStatus.mImmuneCondition |= 0x800000;
        mStatus.mImmuneCondition |= 0x1000000;
        mStatus.mImmuneCondition |= 0x2000000;
        mMotionSpeeds *= 4.0f;
        mAttackCount = 2;
        if (mGimmick != 0) {
            mGimmick->SetTaskPause(0);
            mGimmick->FreezeTask();
        }
        return true;
    }
    return false;
}

void Em202_01_BSpider::LoopExecute() {
    mAIData.mPrevTarget = mAIData.mTarget;
    if (mActionMode >= 10 && mActionMode <= 12) {
        mUnk1454 = 0;
    } else {
        mUnk1454 = 1;
        mTarget = mAIData.mTarget;
    }
    mAIData.mTarget = mTarget;
    mActionTimer++;
    if (mAIData.mBattleMode == 0 || mAIData.mTarget == 0) {
        SetControlMode(3);
        if (mActionMode == 2) {
            ControlDead();
        } else {
            UpdateMove();
        }
    } else {
        switch (mActionMode) {
            case 6:
                if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                    StartWait();
                } else if (mModel.GetMotionFrame(0) >= 17.0f && mModel.GetMotionFrame(0) <= 22.0f) {
                    CalcBaseMatrix();
                    int hitId = mHitId;
                    const db::Skill* skill = db::GetSkill(1011);
                    BattleTask::instance_->Attack(0, 0, this, skill, hitId, 0.0f, 30, -1);
                }
                break;
            case 8:
                if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                    StartWait();
                } else if (mModel.GetMotionFrame(0) >= 12.0f && mModel.GetMotionFrame(0) <= 17.0f) {
                    int hitId = mHitId;
                    const db::Skill* skill = db::GetSkill(1013);
                    BattleTask::instance_->Attack(0, 0, this, skill, hitId, 0.0f, 30, -1);
                }
                break;
            case 10:
                UpdateNeedle();
                break;
            case 12:
                if (mPointMove.mIsStopped != 0) {
                    mMoveSpeed = 0.5f;
                    StartNeedle(mTarget);
                } else {
                    UpdateMove();
                }
                break;
            case 2:
                ControlDead();
                break;
            case 11:
                UpdateTurn();
                break;
            case 13:
                if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                    StartWait();
                }
                break;
            case 14:
                if (mActionTimer >= 450) {
                    StartWait();
                }
                break;
            default:
                if (mCtrlMode != 6 && mTarget != 0) {
                    float distance = GetDistance(mTarget);
                    if (mAttackCount >= 2) {
                        mAttackCount = 0;
                        StartMoveToPoint();
                    } else if (distance < 31.0f) {
                        switch (rand() % 8 + 1) {
                            case 6:
                            case 7:
                                StartAction6(mTarget);
                                break;
                            case 8:
                                StartAction8(mTarget);
                                break;
                        }
                    }
                }
                if (mActionMode == 0) {
                    if (mCtrlMode != 6) {
                        if (mCtrlMode == 7) {
                            if (mTarget != mPointMove.mTarget) {
                                if (StartTurn(mTarget, 0)) {
                                    break;
                                }
                                SetControlMode(3);
                            }
                        } else {
                            if (StartTurn(mTarget, 0)) {
                                break;
                            }
                            mCtrlMode = 3;
                            MoveToChara(mTarget, -1.0f, 0);
                        }
                    }
                    UpdateMove();
                }
                break;
        }
    }
    fn_8014C540();
    Update();
}

void Em202_01_BSpider::Draw() {
    atn::Color color(1.0f, 1.0f, 1.0f, 1.0f);
    if (mStatus.fn_80267B30()) {
        color = gGuardOffColor;
    }
    mBodyColor = Lerp(mBodyColor, color, 0.15f);
    mModel.FindMaterial("em202_body")->SetMatColor(atn::ToGXColor(mBodyColor));
    mModel.FindMaterial("em202_tail")->SetMatColor(atn::ToGXColor(mBodyColor));
    DrawRegister();
}

void Em202_01_BSpider::Damaged(AttackInfo& info, int a) {
    if (mActionMode >= 9 && mActionMode <= 10) {
        info.mForce = atn::constant::VEC3_ZERO;
    }
    if (!mStatus.fn_80267B30() && mActionMode != 13 && info.mSkill->mType != 1) {
        bool guard = false;
        float dot = (info.mHitPosition - mPosition).Dot(GetFront());
        // The angle is in degrees here, but cos takes radians.
        if (mActionMode >= 9 && mActionMode <= 10) {
            if (dot < -(float)cos(90.0)) {
                guard = true;
            }
        } else if (dot > (float)cos(90.0)) {
            guard = true;
        }
        if (guard) {
            info.mForce = atn::constant::VEC3_ZERO;
            info.mIsGuarded = 1;
        }
    }
    if (mActionMode == 14) {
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

void Em202_01_BSpider::DamagedSub(AttackInfo& info) {
    if (mCtrlMode == 6 && (mCtrlModeSub == 0x16 || mCtrlModeSub == 0x17)) {
        mActionMode = 0;
        ResetAction();
        StopEffects();
    }
    if ((mStatus.mCondition & 0x20) == 0x20) {
        StartDeath();
    } else if (info.mSkill != 0 && info.mSkill->mId == 6033) {
        StartStun();
    }
}

void Em202_01_BSpider::UpdateMove() {
    float distance = 0.0f;
    float rate = 1.0f;
    atn::Vector3 rotation(mRotation);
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
        fn_801426A4(distance, rotation, mMoveSpeed * rate);
    } else if (mCtrlMode == 6) {
        fn_8013A258();
    } else {
        fn_8013CB68(distance, rotation, mMoveSpeed * rate, 0);
    }
}

void Em202_01_BSpider::StartGuarded(int a) {
    ResetAction();
    mActionMode = 13;
    SetControlMode(6);
    mCtrlModeSub = 0x16;
    mModel.mActiveSetNum = 1;
    mModel.mMotionSets[0].mWeight = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 477, 0.0f, 0, 0, 0.05f, 1);
}

void Em202_01_BSpider::UpdateNeedle() {
    switch (mNeedleState) {
        case 0:
            if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                mNeedleState = 1;
                atn::eff::nbEffGroup(this, 0);
                atn::EffectManager::instance_->PlayEfp(mSk002dEfp, &mModel, 1.0f);
                mNeedleChargeSound = atn::SE::Play(NEEDLE_SE[0], mPosition, 1.0f, 0, -1);
                mModel.mActiveSetNum = 1;
                mModel.mMotionSets[0].mWeight = 1.0f;
                mModel.SetMotionSpeed(0, 1.0f);
                mModel.SetMotion(0, 323, 0.0f, 1, 0, 0.1f, 1);
            }
            break;
        case 1:
            mNeedleChargeFrame++;
            if (mNeedleChargeFrame >= 60) {
                mNeedleState = 2;
                mNeedleChargeFrame = 0;
                atn::EffectManager::instance_->GroupClear(this, 0, 1);
                mNeedleChargeSound.Stop(0, 0);
                atn::SE::Play(NEEDLE_SE[1], mPosition, 1.0f, 0, -1);
                mModel.mActiveSetNum = 1;
                mModel.mMotionSets[0].mWeight = 1.0f;
                mModel.SetMotionSpeed(0, 1.0f);
                mModel.SetMotion(0, 324, 0.0f, 0, 0, 0.1f, 1);
            }
            break;
        case 2:
            if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                StartWait();
                sPointUsed[mPointIndex] = 0;
            } else if (12.5f < mModel.GetMotionFrame(0) && mModel.GetMotionFrame(0) < 13.5f) {
                mNeedleChargeFrame++;
                if (mNeedleChargeFrame < 15) {
                    mModel.SetMotionFrame(0, 12.0f);
                }
            } else if (mModel.GetMotionFrame(0) >= 7.0f && mModel.GetMotionFrame(0) <= 9.0f) {
                atn::Vector3 position = GetModel()->GetNodeMatrix("hips")->GetTranslation();
                atn::Vector3 direction = GetFront();
                BattleTask::Order()->Throw(this, db::GetSkill(1010), position, direction, 0, 0, 0, 0.0f, 1.0f);
            }
            break;
    }
}

// Middle of the player and the friends that are alive. Always inlined: the registers show the
// call, the order of the constants the place of the definition. The name is descriptive.
void Em202_01_BSpider::GetPartyCenter(atn::Vector3& position) {
    int count = 1;
    position = atn::constant::VEC3_ZERO;
    position = PlayerManager::instance_->GetCharaTop()->mPosition;
    for (PlayerTask* chara = FriendManager::instance_->GetFriendTop(); chara != 0; chara = chara->GetNext()) {
        if (!chara->IsUnkI()) {
            count++;
            position += chara->mPosition;
        }
    }
    float scale = 1.0f / count;
    position *= scale;
}

void Em202_01_BSpider::UpdateTurn() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        switch (mAfterTurnAction) {
            case 0:
                mActionMode = 0;
                break;
            case 6:
                StartAction6(mTurnTarget);
                break;
            case 7:
            case 8:
                StartAction8(mTurnTarget);
                break;
            case 10:
                StartNeedle(mTurnTarget);
                break;
        }
    } else if (5.0f <= mModel.GetMotionFrame(0) && mModel.GetMotionFrame(0) <= 16.0f) {
        mTurnProgress += 2;
        float angle = atn::NormalizeAngle(mTurnEndRotation - mTurnStartRotation);
        mRotation.y = atn::NormalizeAngle(mTurnStartRotation + mTurnProgress * angle / 12.0f);
    }
}

void Em202_01_BSpider::ControlDead() {
    if (mModel.mMotionSets[0].mMotionNo != 46) {
        StartDeath();
    }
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

void Em202_01_BSpider::StartAction6(CharaTask* target) {
    if (!StartTurn(target, 6)) {
        ResetAction();
        mActionMode = 6;
        SetControlMode(6);
        mCtrlModeSub = 4;
        mAttackCount++;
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

void Em202_01_BSpider::StartAction8(CharaTask* target) {
    if (!StartTurn(target, 8)) {
        ResetAction();
        mActionMode = 8;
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
        mModel.SetMotion(0, 325, 0.0f, 0, 0, 0.1f, 1);
    }
}

void Em202_01_BSpider::StartNeedle(CharaTask* target) {
    if (!StartTurn(target, 10)) {
        ResetAction();
        mActionMode = 10;
        SetControlMode(6);
        mCtrlModeSub = 4;
        // Middle of the player and the friends that are alive.
        atn::Vector3 position;
        PlayerTask* player = PlayerManager::instance_->GetCharaTop();
        if (player->mAttractHate) {
            position = player->mPosition;
        } else {
            GetPartyCenter(position);
        }
        mRotation = atn::GetRotationFromDirection((position - mPosition).GetNormalize());
        mRotation.x = 0.0f;
        mRotation.z = 0.0f;
        mNeedleChargeFrame = 0;
        mNeedleState = 0;
        mModel.ClearMotion(0, 0.0f);
        mModel.mActiveSetNum = 1;
        mModel.mMotionSets[0].mWeight = 1.0f;
        mModel.SetMotionSpeed(0, 1.0f);
        mModel.SetMotion(0, 322, 0.0f, 0, 0, 0.1f, 1);
    }
}

void Em202_01_BSpider::StartMoveToPoint() {
    // Looks for the farthest point.
    float maxDistance = 0.0f;
    int index = 0;
    for (int i = 0; i < 6; i++) {
        atn::Vector3 difference = sPointPositions[i] - mPosition;
        if (maxDistance < difference.GetSquareLength()) {
            maxDistance = difference.GetSquareLength();
            index = i;
        }
    }
    int first = index;
    while (sPointUsed[index] != 0) {
        index++;
        if (index >= 6) {
            index = 0;
        }
        if (index == first) {
            break;
        }
    }
    sPointUsed[index] = 1;
    mPointIndex = index;
    MoveToMovePoint(POINT_IDS[index], 2);
    mActionMode = 12;
    mNeedleChargeFrame = 0;
    mMoveSpeed = 1.0f;
    mModel.ClearMotion(0, 0.0f);
    mModel.mActiveSetNum = 1;
    mModel.mMotionSets[0].mWeight = 1.0f;
    mModel.SetMotionSpeed(0, 2.0f);
    mModel.SetMotion(0, 20, 0.0f, 0, 0, 0.1f, 1);
}

int Em202_01_BSpider::StartTurn(CharaTask* target, int mode) {
    if (mActionMode == 11) {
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
    mActionMode = 11;
    mModel.ClearMotion(0, 0.0f);
    mModel.mActiveSetNum = 1;
    mModel.mMotionSets[0].mWeight = 1.0f;
    mModel.SetMotionSpeed(0, 2.0f);
    mModel.SetMotion(0, 333, 0.0f, 0, 0, 0.1f, 1);
    return 1;
}

void Em202_01_BSpider::StartDeath() {
    if (mActionMode == 10 && mNeedleState == 1) {
        atn::EffectManager::instance_->GroupClear(this, 0, 0);
    }
    StopEffects();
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
    AddDefeatExp();
}
