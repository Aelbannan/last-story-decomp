#include "Em201ZanGurg.h"

#include <float.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "BattleTask.h"
#include "Event/CommonData.h"
#include "GameTask.h"
#include "GameVoice.h"
#include "GimmickCommon.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "atn/Color.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"
#include "atn/MatrixUtil.h"
#include "db/Skill.h"
#include "gs/NpcSetPoint.h"

// Functions without a declaration in the shared headers; the names are unknown.
extern "C" {
// Sets three colors of a material.
// Looks at a node of a model.
}

inline void Em201ZanGurg::StartMotion(int motionNo, int loop) {
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, motionNo, 0.0f, loop, 0, 0.1f, 1);
}

inline void Em201ZanGurg::StartAttack() {
    mActionMode = 8;
    SetControlMode(6);
    mUnk560 = 4;
    mUnk590 = BattleTask::instance_->GetHitId();
    StartMotion(321, 0);
}

inline void Em201ZanGurg::StartChant() {
    mActionMode = 9;
    SetControlMode(6);
    mUnk560 = 0x1D;
    mUnk590 = BattleTask::instance_->GetHitId();
    StartMotion(325, 1);
    mUnkFB8 = 0.0f;
    atn::eff::nbEffGroup(this, 0);
    atn::EffectManager::instance_->PlayEfp(mUnk16F8, &mModel, 1.0f);
}

inline void Em201ZanGurg::StartDamage(const atn::Vector3& direction) {
    mActionMode = 11;
    SetControlMode(6);
    mRotation.y = atn::fn_80011034(direction).y;
    StartMotion(53, 0);
}

inline void Em201ZanGurg::StartGuard(const CharaTask* attacker) {
    mUnk590 = BattleTask::instance_->GetHitId();
    mActionMode = 12;
    SetControlMode(6);
    mUnk560 = 10;
    mRotation.y = atn::fn_80011034(attacker->mPosition - mPosition).y;
    StartMotion(466, 0);
    if (GameVoice::instance_ != 0) {
        GameVoice::instance_->fn_803EA77C(this, 0, 0, 1.0f, 10.0f);
    }
}

// Default action: moves or waits, then starts the next attack.
inline void Em201ZanGurg::SelectAction() {
    fn_80264024();
    if (mUnk14B8 != 0) {
        atn::Vector3 target = mUnk14B8->GetPosition();
        atn::Vector3 direction = target - mPosition;
        float distance = direction.fn_8000D3A4();
        atn::Vector3 rotation = atn::fn_80011034(direction.GetNormalize());
        float angle = atn::NormalizeDegree(atn::RadToDeg(rotation.y - mRotation.y));  // not used
        if (mUnk14C4 == 0 && mUnk16E8 != 0) {
            if (distance < 30.0f) {
                StartAttack();
            } else {
                StartChant();
            }
            mUnk16DC = mUnk16E0;
        }
    }
}

Em201ZanGurg::Em201ZanGurg(atn::Task* parent, const gs::NpcSetPoint* point)
    : EnemyTask(parent, point->mCharaId),
      mUnk14B8(0),
      mUnk14BC(0),
      mUnk14C0(0),
      mUnk14C4(0),
      mUnk14C8(0),
      mUnk16CC(0),
      mUnk16D0(0),
      mUnk16D4(1500),
      mUnk16D8(1502),
      mDebugDisp(0) {
    Event::String path("database/chara/special/");
    Event::String name("db_ch3006_02_00.csv");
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
    mUnk14B0.VFunc01(fileName.c_str());
    mUnk12A5_40 = 1;
    mStatus.mUnkE8.mUnk9C |= 0x10;
    mUnk16DC = 0;
    mUnk16E4 = 10;
    mUnk16F8.LoadRequest("/effect/ef_sk026a.efp");
}

Em201ZanGurg::~Em201ZanGurg() {}

bool Em201ZanGurg::Query() {
    if (!IsLoading() && (mUnk1438 == 0 || mUnk1438->IsQueriedTask()) && !mUnk16F8.IsLoading() &&
        !mUnk14B0.IsLoading()) {
        fn_80262E6C(mUnk14B0.GetBuffer(), mUnk14B0.GetSize());
        mStatus.mUnk18 |= 0x1C0;
        mStatus.mUnk18 |= 0x10000;
        mStatus.mUnk18 |= 0xC21D;
        mStatus.mUnk18 |= 0x3800000;
        mUnk56C = 0.1f;
        mUnk12A4_01 = 0;
        mModel.fn_80094958("em201_arm_l", atn::Color(0.49803925f, 0.49803925f, 0.49803925f, 0.0f),
                    atn::Color(1.0f, 1.0f, 1.0f, 0.0f), atn::Color(1.0f, 1.0f, 1.0f, 0.0f));
        if (mUnk16CC == 1) {
            mUnk16E0 = 60;
        } else {
            mUnk16E0 = 150;
        }
        if (mUnk1438 != 0) {
            mUnk1438->SetTaskPause(0);
            mUnk1438->FreezeTask();
        }
        return true;
    }
    return false;
}

void Em201ZanGurg::fn_80262E6C(const char* data, unsigned int size) {
    atn::Csv csv(data, size);
    do {
        const char* cell = csv.GetNextCell();
        if (strcmp(cell, "AIType") == 0) {
            mUnk16CC = atoi(csv.GetNextCell());
        } else if (strcmp(cell, "AttackSkillId") == 0) {
            mUnk16D4 = atoi(csv.GetNextCell());
        } else if (strcmp(cell, "MagicSkillId") == 0) {
            mUnk16D8 = atoi(csv.GetNextCell());
        }
    } while (csv.NextLine());
}

void Em201ZanGurg::LoopExecute() {
    mUnk14B8 = PlayerManager::instance_->GetHead();
    mSightControl.fn_80129978(&mUnk14B8->mModel, "neck", lbl_807C7030, 0.3f);
    mUnk14C0++;
    if (mAIData.mUnkC0 == 0 || mUnk14B8 == 0) {
        SetControlMode(3);
        mUnk16E8 = 0;
        mUnk16DC = mUnk16E0;
    } else if (mUnk14B8 != 0) {
        switch (mActionMode) {
        case 7:
            fn_802640FC();
            break;
        case 8:
            fn_8026442C();
            break;
        case 2:
            if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                mColliCapsule.ClearFlags(1);
                mUnk12A4_02 = 1;
                mUnk12A6_80 = 1;
                fn_801765D8();
                fn_800EE360();
            }
            break;
        case 9:
            fn_8026474C();
            break;
        case 10:
            fn_802648CC();
            break;
        case 11:
            if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                mActionMode = 0;
                SetControlMode(3);
                mUnk16E8 = 0;
            }
            break;
        case 12:
            fn_80264C88();
            break;
        default:
            SelectAction();
            break;
        }
    }
    mUnk5B0 = 8.0f;
    fn_8014C540();
    Update();
}

void Em201ZanGurg::Draw() {
    DrawRegister();
}

void Em201ZanGurg::Damaged(AttackInfo& info, int a) {
    info.mUnk10 *= 0.0f;
    if (mUnk16CC == 1) {
        mStatus.mUnkE8.mUnk08 -= rand() % 50 + 300;
    } else {
        if (info.mAttacker != 0) {
            if (info.mUnk44 == 0) {
                info.mAttacker->StartGuarded(1);
                StartGuard(info.mAttacker);
            }
        } else {
            info.mUnk8C = 1;
        }
        info.mUnk64.mKind = 1;
        info.mUnk90 = 1;
        info.mUnk84 = 1;
        info.mUnk88 = info.mSkill->mUnkC4;
        info.mUnk64.mAmount = 0;
        info.mUnk94 |= 0x8008;
        DamageInfo damage;
        damage.mUnk00 = info.mUnk34;
        damage.mUnk04 = info.mUnk38;
        mDamageInfos.push_back(damage);
        return;
    }
    fn_80151448(info);
    DamagedSub(info);
    mUnk16DC -= 20;
    if (mUnk16CC == 1) {
        mStatus.mUnkE8.mUnk08 = 5000.0f;
    }
}

void Em201ZanGurg::DamagedSub(AttackInfo& info) {
    if (info.mUnk64.mAmount != 0 && mUnk16CC == 1) {
        StartDamage(-info.mUnk28);
        fn_8016DA4C();
    }
    if (IsUnkI()) {
        ClearConditionEffect();
        fn_80178A6C();
        fn_8015495C(0, 1, 1, 1);
        fn_8016DA4C();
        mActionMode = 2;
        StartMotion(46, 0);
        fn_800EB7A0();
    }
}

void Em201ZanGurg::fn_80263CF0() {
    float speed = 0.0f;
    atn::Vector3 rotation = mRotation;
    atn::Vector3 target = mUnk14B8->mPosition;
    atn::Vector3 direction = target - mPosition;
    float distance = direction.fn_8000D3A4();  // not used
    if (mCtrlMode == 7) {
        mPointMove.fn_80126214();
        atn::Vector3 move = mPointMove.mUnk58;
        speed = move.fn_8000D3A4();
        if (speed > 0.0001f) {
            rotation = atn::fn_80011034(move.GetNormalize());
        }
    } else if (mCtrlMode == 6) {
        if (mUnk560 == 4) {
            mUnk580 = 0.0f;
            mUnk584 = 0.0f;
        } else {
            fn_8013A258();
            return;
        }
    }
    fn_8013CB68(speed, rotation, mMoveSpeed, 1);
}

void Em201ZanGurg::fn_80264024() {
    if (mCtrlMode < 6 || mCtrlMode > 7) {
        if (mCtrlMode == 3) {
            mModel.mUnk34C = 1;
            mModel.mMotionSets[0].mUnk20 = 1.0f;
            mModel.SetMotionSpeed(0, 1.0f);
            if (mUnk16CC == 0) {
                mModel.SetMotion(0, 335, 0.0f, 1, 0, 0.1f, 1);
            } else {
                mModel.SetMotion(0, 3, 0.0f, 1, 0, 0.1f, 1);
            }
            mUnk16DC--;
            if (mUnk16DC <= 0) {
                mUnk16E8 = 1;
            }
            return;
        }
        SetControlMode(3);
    }
    fn_80263CF0();
}

void Em201ZanGurg::fn_802640FC() {
    if (mUnk16DC < 0) {
        atn::Vector3 target = mUnk14B8->GetPosition();
        atn::Vector3 direction = target - mPosition;
        float distance = direction.fn_8000D3A4();
        atn::Vector3 rotation = atn::fn_80011034(direction.GetNormalize());
        float angle = atn::NormalizeDegree(atn::RadToDeg(rotation.y - mRotation.y));  // not used
        if (rand() % (100 / mUnk16E4) == 0 || distance > 30.0f) {
            mActionMode = 0;
            SetControlMode(3);
            mUnk16E8 = 1;
        } else {
            mUnk16DC = mUnk16E0;
        }
    } else {
        mUnk16DC--;
    }
}

void Em201ZanGurg::fn_8026442C() {
    if (fn_80158BB4()) {
        mActionMode = 0;
        SetControlMode(3);
        mUnk16E8 = 0;
    }
    if (mModel.GetMotionFrame(0) >= 15.0f && mModel.GetMotionFrame(0) <= 18.0f) {
        const db::Skill* skill = db::GetSkill(mUnk16D4);
        fn_80144710();
        int hitId = mUnk590;
        BattleTask::instance_->Attack(0, 0, this, skill, hitId, 0.0f, 30, -1);
    }
    if (mModel.GetMotionFrame(0) >= 1.0f && mModel.GetMotionFrame(0) <= 14.0f) {
        atn::Vector3 rotation = mUnk14B8->mPosition - mPosition;
        rotation.fn_800F7FF0();
        atn::DirectionToRotation(rotation);
        mRotation.y = atn::NormalizeAngle(mRotation.y + (rotation.y - mRotation.y) * 0.1f);
    }
}

void Em201ZanGurg::fn_8026474C() {
    mSkill = db::GetSkill(mUnk16D8);
    mUnkFBC = mSkill->mUnkC0;
    if (mUnkFB8 < mSkill->mUnkC0) {
        mUnkFB8 += 1.0f;
        if (mModel.GetMotionFrame(0) >= 20.0f) {
            mModel.SetMotionSpeed(0, 0.1f);
        }
        if (mUnkFB8 == mSkill->mUnkC0) {
            mActionMode = 10;
            mUnk560 = 0x1E;
            float frame = mModel.GetMotionFrame(0);
            mModel.SetMotion(0, 326, 0.0f, 0, 0, 0.1f, 1);
            mModel.SetMotionFrame(0, frame);
            mModel.SetMotionSpeed(0, 0.5f);
            mUnk16EC = mUnk14B8->mPosition;
            atn::EffectManager::instance_->GroupClear(this, 0, 1);
            if (GameVoice::instance_ != 0) {
                GameVoice::instance_->fn_803EA77C(this, 25, 0, 1.0f, 10.0f);
            }
        }
    }
}

void Em201ZanGurg::fn_802648CC() {
    mSkill = db::GetSkill(mUnk16D8);
    if (mModel.GetMotionFrame(0) >= 30.0f && mModel.GetMotionFrame(0) <= 37.0f) {
        mModel.SetMotionSpeed(0, 1.0f);
        atn::Vector3 rotation = mUnk16EC - mPosition;
        rotation.fn_800F7FF0();
        atn::DirectionToRotation(rotation);
        mRotation.y = atn::NormalizeAngle(mRotation.y + (rotation.y - mRotation.y) * 0.3f);
    }
    if (mUnkFB8 > 0.0f && mModel.GetMotionFrame(0) >= 32.0f) {
        atn::Vector3 position = mModel.GetNodeMatrix("rightwepoint")->GetTranslation();
        atn::Vector3 direction = mUnk16EC - position;
        direction.fn_800F7FF0();
        BattleTask::instance_->Throw(this, mSkill, position, direction, 0, 0, 0, 0.0f, 1.0f);
        mUnkFB8 = 0.0f;
    }
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        mActionMode = 0;
        SetControlMode(3);
        mUnk16E8 = 0;
        mUnkFB8 = 0.0f;
    }
}

void Em201ZanGurg::fn_80264C88() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        mActionMode = 0;
        SetControlMode(3);
    } else if (mModel.GetMotionFrame(0) >= 19.0f && mModel.GetMotionFrame(0) <= 21.0f) {
        const db::Skill* skill = db::GetSkill(mUnk16D4);
        fn_80144710();
        mUnk59F = 1;
        BattleTask::instance_->Attack(0, 0, this, skill, mUnk590, 0.0f, 30, -1);
        mUnk59F = 0;
    } else if (fabsf(mModel.GetMotionFrame(0) - 10.0f) < FLT_EPSILON) {
        mUnk16D0++;
        if (mUnk16D0 > 2) {
            GameTask::instance_->SetLocalFlag(102, 1);
        }
    }
}

// Removed by the linker. Reconstructed from the texts "em305", "DebugDisp", "WaitTime" and "AttackFrequicy" at
// 0x8074444C, behind those of all other functions, and from Em302Kraken::fn_802DDBB0; the name and body are not proven.
void Em201ZanGurg::InitMindows() {
    atn::MindowsFolder* folder = mUnk1704.CreateFolder("em305");
    folder->AddBool("DebugDisp", &mDebugDisp, 0, 0);
    folder->AddInt("WaitTime", &mUnk16E0, 0, 1000, 1, 0, 0);
    folder->AddInt("AttackFrequicy", &mUnk16E4, 1, 100, 1, 0, 0);
}
