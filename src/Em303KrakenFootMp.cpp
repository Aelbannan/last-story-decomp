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

static inline atn::Vector3 GetRotation(const atn::Vector3& direction) {
    atn::Vector3 rotation(direction);
    atn::DirectionToRotation(rotation);
    return rotation;
}

inline void Em303KrakenFootMp::ResetAction() {
    mUnk14DC = 0;
    mUnk14E0 = 0;
    mUnk590 = BattleTask::instance_->GetHitId();
}

inline void Em303KrakenFootMp::ChangeActionMode(int mode) {
    ResetAction();
    mActionMode = mode;
    SetControlMode(3);
}

inline void Em303KrakenFootMp::StartMotion(int motionNo, float frame, int loop, int force) {
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, motionNo, frame, loop, force, 0.1f, 1);
}

inline void Em303KrakenFootMp::StartAppearAction() {
    ChangeActionMode(7);
    fn_8016E4C4(1);
    mUnk1508 = false;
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
    atn::Vector3 diff(mUnk14F4->mPosition.x - mPosition.x, 0.0f, mUnk14F4->mPosition.z - mPosition.z);
    float angle = GetRotation(diff).y;
    if (mModel.GetMotionFrame(0) < 10.0f) {
        return;
    }
    mRotation.y = angle;
}

inline void Em303KrakenFootMp::StartPound() {
    ChangeActionMode(9);
    StartMotion(333, 0.0f, 0, 1);
    atn::Vector3 diff(mUnk14F4->mPosition.x - mPosition.x, 0.0f, mUnk14F4->mPosition.z - mPosition.z);
    float angle = GetRotation(diff).y;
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
        mPointMove.fn_80126214();
        atn::Vector3 move = mPointMove.mUnk58;
        power = move.fn_8000D3A4();
        if (power > 0.0001f) {
            rotation = GetRotation(move.GetNormalize());
        }
    } else if (mCtrlMode == 6) {
        fn_8013A258();
        return;
    }
    fn_8013CB68(power, rotation, speed * mMoveSpeed, 0);
}

Em303KrakenFootMp::Em303KrakenFootMp(atn::Task* parent, const gs::NpcSetPoint* point)
    : SpecialEnemyBase(parent, point), mUnk14DC(0), mUnk14E0(0), mUnk14E4(0), mYOffset(20.0f), mUnk14F0(0),
      mUnk14F4(0), mSwingSkill(0), mPoundSkill(0), mUnk1500(0), mBasePoint(0), mUnk1508(false), mUnk150C(1),
      mDebugDisp(0) {
    mStatus.mUnk18 |= 0x40;
    mStatus.mUnk18 |= 0x1000000;
    mStatus.mUnkE8.mUnk9C |= 0x200;
    char path[0x100];
    const char* name = strstr(point->mUserData, "db_name=");
    if (name != 0) {
        sprintf(path, "/database/chara/special/%s\0", name + 8);
    } else {
        sprintf(path, "/database/chara/special/db_em303_00_00.csv\0");
    }
    mUnk14D4.VFunc01(path);
    mUnk1510.LoadRequest("/effect/ef_bd006.efp");
}

void Em303KrakenFootMp::fn_802E5B30(Em302KrakenMp* kraken) {
    mUnk14F0 = kraken;
}

bool Em303KrakenFootMp::Query() {
    if (IsLoading()) {
        return false;
    }
    if (mUnk1438 != 0 && !mUnk1438->IsQueriedTask()) {
        return false;
    }
    if (mUnk14D4.IsLoading()) {
        return false;
    }
    if (mUnk1510.IsLoading()) {
        return false;
    }
    atn::MindowsFolder* folder = mUnk151C.CreateFolder("Em303KrakenFootMp");
    folder->AddBool("DebugDisp", &mDebugDisp, 0, 0);
    if (mUnk1438 != 0) {
        mUnk1438->SetTaskPause(0);
        mUnk1438->FreezeTask();
    }
    mStatus.mUnk18 |= 0x1C0;
    mStatus.mUnk18 |= 0x10000;
    mStatus.mUnk18 |= 0xC21D;
    mStatus.mUnk18 |= 0x3800000;
    unsigned int size = mUnk14D4.GetSize();
    fn_802E5CD0((const char*)mUnk14D4.GetBuffer(), size);
    mStatus.mUnkE8.mUnk9C |= 2;
    mUnk54C |= 0x200;
    mStatus.mUnkE8.mUnk9C |= 0x28;
    mPointMove.mUnkA0 = 1;
    ChangeActionMode(0);
    return true;
}

void Em303KrakenFootMp::fn_802E5CD0(const char* str, unsigned int len) {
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
        mUnk1508 = false;
    }
    if (!mUnk12A7_04) {
        if (IsUnkD() && mActionMode != 0 && !vfunc60()) {
            SetActionMode(0);
        }
        vfunc63();
    } else {
        if (IsUnkI() && mActionMode != 2) {
            SetDead();
        }
        if (mActionMode == 2) {
            vfunc57();
        }
    }
    fn_8014C540();
    Update();
    MoveCollision();
}

void Em303KrakenFootMp::MoveCollision() {
    atn::Vector3 position = mPosition;
    const atn::Matrix3x4* reference = mModel.GetNodeMatrix("reference");
    if (reference != 0) {
        position = reference->GetTranslation();
    }
    mUnk614.mRadius = mUnk5B0;
    mUnk614.mCenter = position + mUnk5A4;
    mUnk614.mCenter.y += mUnk614.mRadius;
    atn::Vector3 start = mUnk614.mCenter;
    atn::Vector3 end = start;
    end.y += mUnk5B4 - 2.0f * mUnk614.mRadius;
    mColliCapsule.Set(start, end, mUnk614.mRadius);
}

void Em303KrakenFootMp::Draw() {
    if (mActionMode != 12) {
        DrawRegister();
    }
}

void Em303KrakenFootMp::vfunc61() {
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
        fn_802E8084(2);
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
    if (mUnk14E0 >= mUnk1500) {
        ChangeActionMode(0);
    }
}

// Walks to the target or back to the base point and selects the next attack.
inline void Em303KrakenFootMp::UpdateNormal() {
    if (mCtrlMode != 6) {
        if (mCtrlMode == 7) {
            if (mUnk14E4 == 1 && mUnk14F4 != mPointMove.mTarget) {
                SetControlMode(3);
            }
        } else {
            switch (mUnk14E4) {
            case 1:
                fn_80170A20(mUnk14F4, -1.0f, 0);
                break;
            case 3:
                if (mBasePoint != 0) {
                    fn_8017039C(mBasePoint->mId, 0);
                }
                break;
            }
        }
    }
    Move();
    fn_802E7740();
}

void Em303KrakenFootMp::vfunc63() {
    mUnk14F4 = mAIData.mTarget;
    if (mUnk14F4 == 0) {
        mUnk14F4 = PlayerManager::instance_->GetHead();
        mAIData.mTarget = mUnk14F4;
    }
    mUnk14E0++;
    if (mAIData.mUnkC0 == 0 || mUnk14F4 == 0) {
        switch (mActionMode) {
        case 2:
            vfunc57();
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
                mUnk14E4 = 0;
            }
            break;
        case 8:
            if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                if (mUnk14E4 == 0) {
                    StartWait(10);
                } else {
                    ChangeActionMode(0);
                }
            } else if (mModel.GetMotionFrame(0) >= 19.0f && mModel.GetMotionFrame(0) <= 23.0f) {
                BattleTask::GetInstance()->Attack(this, mSwingSkill, mUnk590, 0.0f, 30, -1);
            }
            break;
        case 9:
            if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                ChangeActionMode(0);
            } else if (mModel.GetMotionFrame(0) >= 24.0f && mModel.GetMotionFrame(0) <= 28.0f) {
                BattleTask::GetInstance()->Attack(this, mPoundSkill, mUnk590, 0.0f, 30, -1);
            }
            break;
        case 10:
            UpdateWait();
            break;
        case 2:
            vfunc57();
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

void Em303KrakenFootMp::vfunc64() {}

void Em303KrakenFootMp::Damaged(AttackInfo& info, int a) {
    if (mActionMode == 7) {
        return;
    }
    if (info.mUnk44 == 1) {
        return;
    }
    fn_80151448(info);
    if (!mUnk12A7_04) {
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
        if (!mUnk1508) {
            if (physical) {
                fn_802E8084(1);
            } else {
                fn_802E8084(2);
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
    sphere.mRadius = mUnk5B0;
    sphere.mPosition = mPosition + mUnk5A4;
    if (mStatus.mUnkE8.fn_801404E0(0x40)) {
        sphere.mPosition.y -= sphere.mRadius;
    } else {
        sphere.mPosition.y += sphere.mRadius;
    }
    mDamageSpheres.push_back(sphere);
}

void Em303KrakenFootMp::fn_802E7740() {
    switch (mUnk14E4) {
    case 0:
        if (mUnk14E0 > 30) {
            atn::Vector3 diff = mUnk14F4->mPosition - mPosition;
            diff.y = 0.0f;
            if (diff.fn_8000D3A4() < 30.0f) {
                StartSwing();
            } else {
                mUnk14E4 = 1;
                if (rand() % 2 == 0) {
                    mUnk14E8 = 8;
                } else {
                    mUnk14E8 = 9;
                }
            }
        }
        break;
    case 1:
        if (mUnk14F4 != 0) {
            float distance = (mUnk14F4->mPosition - mPosition).fn_8000D3A4();
            switch (mUnk14E8) {
            case 8:
                if (distance < 60.0f) {
                    StartSwing();
                    mUnk14E4 = 2;
                }
                break;
            case 9:
                if (distance < 60.0f) {
                    StartPound();
                    mUnk14E4 = 2;
                }
                break;
            }
        }
        break;
    case 2:
        mUnk14E4 = 3;
        break;
    case 3:
        if (mBasePoint != 0) {
            atn::Vector3 diff = mBasePoint->mPosition - mPosition;
            diff.y = 0.0f;
            if (diff.fn_8000D3A4() < 5.0f) {
                StartWait(5);
                mUnk14E4 = 0;
            }
        } else {
            StartWait(5);
            mUnk14E4 = 0;
        }
        break;
    }
}

void Em303KrakenFootMp::fn_802E8084(int type) {
    mUnk150C = type;
    mUnk1508 = true;
    ResetAction();
    ClearConditionEffect();
    fn_80178A6C();
    fn_8015495C(0, 1, 1, 1);
    fn_8016DA4C();
    mActionMode = 2;
    SetControlMode(6);
    mUnk560 = 23;
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    switch (type) {
    case 1:
        mModel.SetMotion(0, 47, 0.0f, 0, 0, 0.1f, 1);
        atn::eff::nbEffGroup(0, 0);
        atn::EffectManager::instance_->PlayEfp(mUnk1510, &mModel, 1.0f);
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

void Em303KrakenFootMp::vfunc57() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        mUnk12A4_02 = 1;
        mColliCapsule.ClearFlags(1);
        if (mUnk1434 > 0) {
            mUnk1434--;
        } else {
            mUnk12A6_80 = 1;
            fn_801765D8();
        }
    } else {
        mUnk1434 = 30;
    }
}

void Em303KrakenFootMp::ControlMotion() {
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotion(0, 20, 0.0f, 1, 0, 0.1f, 1);
    mModel.SetMotionSpeed(0, 1.0f);
}

void Em303KrakenFootMp::StartAppear(const atn::Vector3& a, const atn::Vector3& b) {
    StartAppearAction();
}

void Em303KrakenFootMp::GetSyncState(SyncState* state) {
    KrakenFootSyncState* foot = static_cast<KrakenFootSyncState*>(state);
    foot->mActionMode = mActionMode;
    foot->mActionState = mAction.mState;
    foot->mUnk08 = mUnk150C;
}

void Em303KrakenFootMp::SetSyncState(const SyncState* state) {
    const KrakenFootSyncState* foot = static_cast<const KrakenFootSyncState*>(state);
    mUnk150C = foot->mUnk08;
    if (foot->mActionMode == 2 && !mUnk1508) {
        SetDead();
        fn_802E8084(mUnk150C);
    } else {
        mActionMode = foot->mActionMode;
        mAction.mState = foot->mActionState;
    }
}
