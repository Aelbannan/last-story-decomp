#include "Em303KrakenFootMp.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "BattleTask.h"
#include "GameTask.h"
#include "GimmickCommon.h"
#include "PlayerManager.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"
#include "atn/MatrixUtil.h"
#include "atn/StringUtil.h"
#include "db/Database.h"
#include "db/Skill.h"
#include "gs/NpcSetPoint.h"

inline void Em303KrakenFootMp::ResetAction() {
    mUnk14DC = 0;
    mActionTimer = 0;
    mHitId = BattleTask::instance_->GetHitId();
}

inline void Em303KrakenFootMp::ChangeActionMode(int mode) {
    ResetAction();
    mActionMode = mode;
    SetControlMode(3);
}

inline void Em303KrakenFootMp::StartMotion(int motionNo, float frame, int loop, int force) {
    mModel.mActiveSetNum = 1;
    mModel.mMotionSets[0].mWeight = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, motionNo, frame, loop, force, 0.1f, 1);
}

inline void Em303KrakenFootMp::StartAppearAction() {
    ChangeActionMode(7);
    SetVisible(1);
    mDeathStarted = false;
    mColliCapsule.SetFlags(1);
    PlayModelEfp();
    if (mBasePoint != 0) {
        mPosition = mBasePoint->mPosition;
        mRotation.y = mBasePoint->mRotationY;
    }
    StartMotion(45, 1.0f, 0, 1);
}

inline void Em303KrakenFootMp::StartSwing() {
    ChangeActionMode(8);
    StartMotion(322, 0.0f, 0, 1);
    atn::Vector3 diff(mTarget->mPosition.x - mPosition.x, 0.0f, mTarget->mPosition.z - mPosition.z);
    float angle = atn::GetRotationFromDirection(diff).y;
    if (mModel.GetMotionFrame(0) < 10.0f) {
        return;
    }
    mRotation.y = angle;
}

inline void Em303KrakenFootMp::StartPound() {
    ChangeActionMode(9);
    StartMotion(333, 0.0f, 0, 1);
    atn::Vector3 diff(mTarget->mPosition.x - mPosition.x, 0.0f, mTarget->mPosition.z - mPosition.z);
    float angle = atn::GetRotationFromDirection(diff).y;
    if (mModel.GetMotionFrame(0) < 10.0f) {
        return;
    }
    mRotation.y = angle;
}

inline void Em303KrakenFootMp::StartWait(int time) {
    ChangeActionMode(10);
    mUnk1500 = time;
}

inline void Em303KrakenFootMp::Move() {
    float power = 0.0f;
    float speed = 1.0f;
    atn::Vector3 rotation = mRotation;
    if (mCtrlMode == 7) {
        mPointMove.Update();
        atn::Vector3 move = mPointMove.mMoveVector;
        power = move.GetLength();
        if (power > 0.0001f) {
            rotation = atn::GetRotationFromDirection(move.GetNormalize());
        }
    } else if (mCtrlMode == 6) {
        UpdateProgramControl();
        return;
    }
    fn_8013CB68(power, rotation, speed * mMoveSpeed, 0);
}

Em303KrakenFootMp::Em303KrakenFootMp(atn::Task* parent, const gs::NpcSetPoint* point)
    : SpecialEnemyBase(parent, point), mUnk14DC(0), mActionTimer(0), mActionState(0), mYOffset(20.0f), mKraken(0),
      mTarget(0), mSwingSkill(0), mPoundSkill(0), mUnk1500(0), mBasePoint(0), mDeathStarted(false), mDeathType(1),
      mDebugDisp(0) {
    mStatus.mImmuneCondition |= 0x40;
    mStatus.mImmuneCondition |= 0x1000000;
    mStatus.mBaseParam.mFlags |= 0x200;
    char path[0x100];
    const char* name = strstr(point->mUserData, "db_name=");
    if (name != 0) {
        sprintf(path, "/database/chara/special/%s\0", name + 8);
    } else {
        sprintf(path, "/database/chara/special/db_em303_00_00.csv\0");
    }
    mParamFile.LoadRequest(path);
    mBd006Efp.LoadRequest("/effect/ef_bd006.efp");
}

void Em303KrakenFootMp::SetKraken(Em302KrakenMp* kraken) {
    mKraken = kraken;
}

bool Em303KrakenFootMp::Query() {
    if (IsLoading()) {
        return false;
    }
    if (mGimmick != 0 && !mGimmick->IsQueriedTask()) {
        return false;
    }
    if (mParamFile.IsLoading()) {
        return false;
    }
    if (mBd006Efp.IsLoading()) {
        return false;
    }
    atn::MindowsFolder* folder = mMindows.CreateFolder("Em303KrakenFootMp");
    folder->AddBool("DebugDisp", &mDebugDisp, 0, 0);
    if (mGimmick != 0) {
        mGimmick->SetTaskPause(0);
        mGimmick->FreezeTask();
    }
    mStatus.mImmuneCondition |= 0x1C0;
    mStatus.mImmuneCondition |= 0x10000;
    mStatus.mImmuneCondition |= 0xC21D;
    mStatus.mImmuneCondition |= 0x3800000;
    unsigned int size = mParamFile.GetSize();
    ReadParameter(mParamFile.GetBuffer(), size);
    mStatus.mBaseParam.mFlags |= 2;
    mUnk54C |= 0x200;
    mStatus.mBaseParam.mFlags |= 0x28;
    mPointMove.mMovePointType = 1;
    ChangeActionMode(0);
    return true;
}

void Em303KrakenFootMp::ReadParameter(const char* str, unsigned int len) {
    atn::Csv csv(str, len);
    do {
        const char* cell = csv.GetNextCell();
        if (strcmp(cell, "SwingSkillId") == 0) {
            mSwingSkill = db::GetSkill(::atoi(csv.GetNextCell()));
        } else if (strcmp(cell, "PoundSkillId") == 0) {
            mPoundSkill = db::GetSkill(::atoi(csv.GetNextCell()));
        } else if (strcmp(cell, "YOffset") == 0) {
            mYOffset = atn::atof(csv.GetNextCell());
        } else if (strcmp(cell, "BasePoint") == 0) {
            mBasePoint = GameTask::instance_->FindPoint(atn::atoi(csv.GetNextCell()));
        }
    } while (csv.NextLine());
}

void Em303KrakenFootMp::LoopExecute() {
    if (IsUnkD()) {
        mDeathStarted = false;
    }
    if (!mRemote) {
        if (IsUnkD() && mActionMode != 0 && !CanFight()) {
            SetActionMode(0);
        }
        UpdateActionMode();
    } else {
        if (IsUnkI() && mActionMode != 2) {
            SetDead();
        }
        if (mActionMode == 2) {
            ControlDead();
        }
    }
    UpdateStatus();
    Update();
    MoveCollision();
}

void Em303KrakenFootMp::MoveCollision() {
    atn::Vector3 position = mPosition;
    const atn::Matrix3x4* reference = mModel.GetNodeMatrix("reference");
    if (reference != 0) {
        position = reference->GetTranslation();
    }
    mColliSphere.mRadius = mCollisionRadius;
    mColliSphere.mCenter = position + mColliOffset;
    mColliSphere.mCenter.y += mColliSphere.mRadius;
    atn::Vector3 start = mColliSphere.mCenter;
    atn::Vector3 end = start;
    end.y += mCollisionHeight - 2.0f * mColliSphere.mRadius;
    mColliCapsule.Set(start, end, mColliSphere.mRadius);
}

void Em303KrakenFootMp::Draw() {
    if (mActionMode != 12) {
        DrawRegister();
    }
}

void Em303KrakenFootMp::StartIdle() {
    ChangeActionMode(0);
}

void Em303KrakenFootMp::SetActionMode(int mode) {
    if (mAIData.mTarget == 0) {
        return;
    }
    switch (mode) {
    case 7:
        StartAppearAction();
        break;
    case 8:
        StartSwing();
        break;
    case 9:
        StartPound();
        break;
    case 2:
        StartDeath(2);
        break;
    default:
        ChangeActionMode(0);
        break;
    }
}

inline void Em303KrakenFootMp::UpdateWait() {
    if (mCtrlMode != 6) {
        SetControlMode(3);
    }
    Move();
    if (mActionTimer >= mUnk1500) {
        ChangeActionMode(0);
    }
}

// Walks to the target or back to the base point and selects the next attack.
inline void Em303KrakenFootMp::UpdateNormal() {
    if (mCtrlMode != 6) {
        if (mCtrlMode == 7) {
            if (mActionState == 1 && mTarget != mPointMove.mTarget) {
                SetControlMode(3);
            }
        } else {
            switch (mActionState) {
            case 1:
                MoveToChara(mTarget, -1.0f, 0);
                break;
            case 3:
                if (mBasePoint != 0) {
                    MoveToWarpPoint(mBasePoint->mId, 0);
                }
                break;
            }
        }
    }
    Move();
    SelectAction();
}

void Em303KrakenFootMp::UpdateActionMode() {
    mTarget = mAIData.mTarget;
    if (mTarget == 0) {
        mTarget = PlayerManager::instance_->GetCharaTop();
        mAIData.mTarget = mTarget;
    }
    mActionTimer++;
    if (mAIData.mBattleMode == 0 || mTarget == 0) {
        switch (mActionMode) {
        case 2:
            ControlDead();
            break;
        case 12:
            mPosition.y = -10000.0f;
            break;
        default:
            SetControlMode(3);
            break;
        }
    } else {
        switch (mActionMode) {
        case 7:
            if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                ChangeActionMode(0);
                mActionState = 0;
            }
            break;
        case 8:
            if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                if (mActionState == 0) {
                    StartWait(10);
                } else {
                    ChangeActionMode(0);
                }
            } else if (mModel.GetMotionFrame(0) >= 19.0f && mModel.GetMotionFrame(0) <= 23.0f) {
                BattleTask::Order()->Attack(this, mSwingSkill, mHitId, 0.0f, 30, -1);
            }
            break;
        case 9:
            if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                ChangeActionMode(0);
            } else if (mModel.GetMotionFrame(0) >= 24.0f && mModel.GetMotionFrame(0) <= 28.0f) {
                BattleTask::Order()->Attack(this, mPoundSkill, mHitId, 0.0f, 30, -1);
            }
            break;
        case 10:
            UpdateWait();
            break;
        case 2:
            ControlDead();
            break;
        case 12:
            mPosition.y = -10000.0f;
            break;
        default:
            UpdateNormal();
            break;
        }
    }
    mPosition.y = mYOffset;
}

void Em303KrakenFootMp::UpdateAction() {}

void Em303KrakenFootMp::Damaged(AttackInfo& info, int a) {
    if (mActionMode == 7) {
        return;
    }
    if (info.mKind == 1) {
        return;
    }
    ApplyDamage(info);
    if (!mRemote) {
        DamagedSub(info);
    } else {
        vfunc68(info);
    }
}

void Em303KrakenFootMp::DamagedSub(AttackInfo& info) {
    bool physical = false;
    if (info.mSkill->mType == 0) {
        physical = true;
    }
    if (IsUnkI()) {
        if (!mDeathStarted) {
            if (physical) {
                StartDeath(1);
            } else {
                StartDeath(2);
            }
        }
    } else {
        ChangeActionMode(11);
        StartMotion(51, 0.0f, 0, 1);
    }
}

void Em303KrakenFootMp::UpdateDamageSphere() {
    mDamageSpheres.clear();
    DamageSphere sphere;
    sphere.mRadius = mCollisionRadius;
    sphere.mPosition = mPosition + mColliOffset;
    if (mStatus.mBaseParam.CheckParamFlag(0x40)) {
        sphere.mPosition.y -= sphere.mRadius;
    } else {
        sphere.mPosition.y += sphere.mRadius;
    }
    mDamageSpheres.push_back(sphere);
}

void Em303KrakenFootMp::SelectAction() {
    switch (mActionState) {
    case 0:
        if (mActionTimer > 30) {
            atn::Vector3 diff = mTarget->mPosition - mPosition;
            diff.y = 0.0f;
            if (diff.GetLength() < 30.0f) {
                StartSwing();
            } else {
                mActionState = 1;
                if (rand() % 2 == 0) {
                    mNextAttackMode = 8;
                } else {
                    mNextAttackMode = 9;
                }
            }
        }
        break;
    case 1:
        if (mTarget != 0) {
            float distance = (mTarget->mPosition - mPosition).GetLength();
            switch (mNextAttackMode) {
            case 8:
                if (distance < 60.0f) {
                    StartSwing();
                    mActionState = 2;
                }
                break;
            case 9:
                if (distance < 60.0f) {
                    StartPound();
                    mActionState = 2;
                }
                break;
            }
        }
        break;
    case 2:
        mActionState = 3;
        break;
    case 3:
        if (mBasePoint != 0) {
            atn::Vector3 diff = mBasePoint->mPosition - mPosition;
            diff.y = 0.0f;
            if (diff.GetLength() < 5.0f) {
                StartWait(5);
                mActionState = 0;
            }
        } else {
            StartWait(5);
            mActionState = 0;
        }
        break;
    }
}

void Em303KrakenFootMp::StartDeath(int type) {
    mDeathType = type;
    mDeathStarted = true;
    ResetAction();
    ClearConditionEffect();
    ClearBufferedSkills();
    ClearAiAction(0, 1, 1, 1);
    ClearChant();
    mActionMode = 2;
    SetControlMode(6);
    mCtrlModeSub = 23;
    mModel.mActiveSetNum = 1;
    mModel.mMotionSets[0].mWeight = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    switch (type) {
    case 1:
        mModel.SetMotion(0, 47, 0.0f, 0, 0, 0.1f, 1);
        atn::eff::nbEffGroup(0, 0);
        atn::EffectManager::instance_->PlayEfp(mBd006Efp, &mModel, 1.0f);
        break;
    case 2:
        mModel.SetMotion(0, 48, 0.0f, 0, 0, 0.1f, 1);
        break;
    case 3:
        mModel.SetMotionSpeed(0, 0.5f);
        mModel.SetMotion(0, 46, 0.0f, 0, 0, 0.1f, 1);
        break;
    }
}

void Em303KrakenFootMp::ControlDead() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        mUnk12A4_02 = 1;
        mColliCapsule.ClearFlags(1);
        if (mDeadTime > 0) {
            mDeadTime--;
        } else {
            mDeadDone = 1;
            Deactivate();
        }
    } else {
        mDeadTime = 30;
    }
}

void Em303KrakenFootMp::ControlMotion() {
    mModel.mActiveSetNum = 1;
    mModel.mMotionSets[0].mWeight = 1.0f;
    mModel.SetMotion(0, 20, 0.0f, 1, 0, 0.1f, 1);
    mModel.SetMotionSpeed(0, 1.0f);
}

void Em303KrakenFootMp::StartAppear(const atn::Vector3& position, const atn::Vector3& offset) {
    StartAppearAction();
}

void Em303KrakenFootMp::GetSyncState(SyncState* state) {
    KrakenFootSyncState* foot = static_cast<KrakenFootSyncState*>(state);
    foot->mActionMode = mActionMode;
    foot->mActionState = mAction.mState;
    foot->mDeathType = mDeathType;
}

void Em303KrakenFootMp::SetSyncState(const SyncState* state) {
    const KrakenFootSyncState* foot = static_cast<const KrakenFootSyncState*>(state);
    mDeathType = foot->mDeathType;
    if (foot->mActionMode == 2 && !mDeathStarted) {
        SetDead();
        StartDeath(mDeathType);
    } else {
        mActionMode = foot->mActionMode;
        mAction.mState = foot->mActionState;
    }
}
