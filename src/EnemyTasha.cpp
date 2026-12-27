#include "EnemyTasha.h"

#include <float.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "BattleTask.h"
#include "GimmickCommon.h"
#include "PlayerManager.h"
#include "Random.h"
#include "SkillEffectManager.h"
#include "atn/ColliBase.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"
#include "atn/MatrixUtil.h"
#include "atn/RenderConfig.h"
#include "atn/StringUtil.h"
#include "chr/ControlDamage.h"
#include "db/Skill.h"
#include "gs/NpcSetPoint.h"

struct SkillOption;

// Functions without a declaration in the shared headers; the names are unknown.
extern "C" {
int fn_8003EA3C(DamageResult* result, const db::Skill* skill, CharaTask* attacker, CharaTask* target,
                unsigned int flags, const SkillOption* option, int, int);
// Returns the damage of a skill.
int fn_8003F538(const db::Skill* skill, const CharaStatus* attacker, const CharaStatus* target, unsigned int flags,
                const SkillOption* option);
extern const SkillOption lbl_807C6B90;  // default options
}

static inline float LerpAngle(float to, float from, float rate) {
    float difference = to - from;
    if (difference > (float)M_PI) {
        return rate * (difference - 2 * (float)M_PI) + from;
    } else if (difference < -(float)M_PI) {
        return rate * (2 * (float)M_PI + difference) + from;
    }
    return rate * difference + from;
}

// Direction of a character with this rotation.
static inline atn::Vector3 GetFront(const atn::Vector3& rotation) {
    atn::Vector3 front(0.0f, 0.0f, 1.0f);
    front.fn_80011410(atn::RotMatrix('y', rotation.y));
    return front;
}

static inline bool IsZero(const atn::Vector3& v) {
    return v.x == 0.0f && v.y == 0.0f && v.z == 0.0f;
}

EnemyTasha::EnemyTasha(atn::Task* parent, const gs::NpcSetPoint* point)
    : SpecialEnemyBase(parent, point),
      mPhase(0),
      mUnk14DC(0),
      mUnk14E0(3),
      mUnk14E4(1),
      mUnk14E8(300.0f),
      mUnk14F0(0.0f),
      mUnk14F4(0.0f),
      mUnk14F8(0.0f),
      mAttackDistance(60.0f),
      mWaitFrame(40),
      mAttackChanceFrame(20),
      mChaseCancelFrame(200),
      mUnk1524(40.0f),
      mUnk1528(50.0f),
      mUnk152C(60.0f),
      mUnk1530(120.0f),
      mUnk1540(80),
      mUnk1544(false),
      mUnk1545(false),
      mUnk1548(60.0f),
      mUnk154C(0),
      mUnk1550(0),
      mUnk1554(0),
      mUnk1558(20.0f),
      mUnk155C(0),
      mUnk1560(0),
      mUnk1564(0),
      mUnk1568(0),
      mUnk156C(0),
      mUnk1570(0),
      mUnk1574(0),
      mUnk1584(0),
      mUnk162C(-1),
      mUnk1630(-1),
      mDebugDisp(0),
      mDebugLog(0),
      mBackstepDisRate(1.2f),
      mAttackTest(-1) {
    mUnk12A5_40 = 1;
    char name[0x100];
    char path[0x100];
    if (fn_805A3D6C(name, point->mUserData)) {
        sprintf(path, "/database/chara/special/%s\0", name);
    } else {
        sprintf(path, "/database/chara/special/db_enemy_tasha.csv\0");
    }
    mUnk14B4.VFunc01(path);
    mUnk1634.LoadRequest("/effect/ef_bs007a.efp");
    mUnk1640.LoadRequest("/effect/ef_sp007d.efp");
    mUnk164C.LoadRequest("/effect/ef_cm006.efp");
    mUnk1658.LoadRequest("/effect/ef_ev027.efp");
}

bool EnemyTasha::Query() {
    if (IsLoading()) {
        return false;
    }
    if (mUnk1438 != 0 && !mUnk1438->IsQueriedTask()) {
        return false;
    }
    if (mUnk14B4.IsLoading()) {
        return false;
    }
    if (mUnk1640.IsLoading() || mUnk1634.IsLoading() || mUnk164C.IsLoading() || mUnk1658.IsLoading()) {
        return false;
    }
    mStatus.mUnk18 |= 0x100;
    mStatus.mUnk18 |= 0x10000;
    mStatus.mUnk18 |= 1;
    mStatus.mUnk18 |= 0x1000000;
    unsigned int size = mUnk14B4.GetSize();
    fn_80355DD8((const char*)mUnk14B4.GetBuffer(), size);
    if (mUnk1438 != 0) {
        mUnk1438->SetTaskPause(0);
        mUnk1438->FreezeTask();
    }
    vfunc61();
    return true;
}

void EnemyTasha::fn_80355DD8(const char* buffer, unsigned int size) {
    atn::Csv csv(buffer, size);
    do {
        const char* cell = csv.GetNextCell();
        if (strcmp(cell, "NormalAttack") == 0) {
            mUnk155C = db::GetSkill(atoi(csv.GetNextCell()));
        } else if (strcmp(cell, "CrossAttack") == 0) {
            mUnk1560 = db::GetSkill(atoi(csv.GetNextCell()));
        } else if (strcmp(cell, "JumpAttack") == 0) {
            mUnk1564 = db::GetSkill(atoi(csv.GetNextCell()));
        } else if (strcmp(cell, "CounterAttack") == 0) {
            mUnk1568 = db::GetSkill(atoi(csv.GetNextCell()));
        } else if (strcmp(cell, "SwordDanceAttackBegin") == 0) {
            mUnk156C = db::GetSkill(atoi(csv.GetNextCell()));
        } else if (strcmp(cell, "SwordDanceAttackMiddle") == 0) {
            mUnk1570 = db::GetSkill(atoi(csv.GetNextCell()));
        } else if (strcmp(cell, "SwordDanceAttackFinish") == 0) {
            mUnk1574 = db::GetSkill(atoi(csv.GetNextCell()));
        } else if (strcmp(cell, "EventDamageSkillID") == 0) {
            mUnk1584 = db::GetSkill(atoi(csv.GetNextCell()));
        } else if (strcmp(cell, "StanceSkill") == 0) {
            mUnk1578[0] = db::GetSkill(atoi(csv.GetNextCell()));
            mUnk1578[1] = db::GetSkill(atoi(csv.GetNextCell()));
            mUnk1578[2] = db::GetSkill(atoi(csv.GetNextCell()));
        } else if (strcmp(cell, "WaitFrame") == 0) {
            mWaitFrame = atoi(csv.GetNextCell());
        } else if (strcmp(cell, "CounterWaitFrame") == 0) {
            mUnk1540 = atoi(csv.GetNextCell());
        } else if (strcmp(cell, "AttackDistance") == 0) {
            mAttackDistance = atn::atof(csv.GetNextCell());
        } else if (strcmp(cell, "JumpAttackDistance") == 0) {
            mUnk1524 = atn::atof(csv.GetNextCell());
        } else if (strcmp(cell, "WarpRadius") == 0) {
            mUnk1528 = atn::atof(csv.GetNextCell());
        } else if (strcmp(cell, "WarpAngleMin") == 0) {
            mUnk152C = atn::atof(csv.GetNextCell());
        } else if (strcmp(cell, "WarpAngleMax") == 0) {
            mUnk1530 = atn::atof(csv.GetNextCell());
        } else if (strcmp(cell, "AttackChanceFrame") == 0) {
            mAttackChanceFrame = atn::atoi(csv.GetNextCell());
        } else if (strcmp(cell, "ChaseCancelFrame") == 0) {
            mChaseCancelFrame = atn::atoi(csv.GetNextCell());
        } else if (strcmp(cell, "Event") == 0) {
            Unk158C event;
            event.mUnk00.mUnk04 = atoi(csv.GetNextCell());
            event.mUnk08.mUnk04 = atoi(csv.GetNextCell());
            event.mUnk00.mUnk00 = 0;
            event.mUnk08.mUnk00 = 0;
            event.mUnk10 = atn::atof(csv.GetNextCell());
            mUnk1588.push_back(event);
        } else if (strcmp(cell, "ProvokeNotifyFlag") == 0) {
            fn_805A4984(mUnk1664, csv);
        } else if (strcmp(cell, "FullGuardActNotifyFlag") == 0) {
            fn_805A4984(mUnk166C, csv);
        } else if (strcmp(cell, "FullGuardHitNotifyFlag") == 0) {
            fn_805A4984(mUnk1674, csv);
        } else if (strcmp(cell, "FullGuardBreakNotifyFlag") == 0) {
            fn_805A4984(mUnk167C, csv);
        } else if (strcmp(cell, "HasteActNotifyFlag") == 0) {
            fn_805A4984(mUnk1684, csv);
        } else if (strcmp(cell, "HasteHitNotifyFlag") == 0) {
            fn_805A4984(mUnk168C, csv);
        } else if (strcmp(cell, "HasteBreakNotifyFlag") == 0) {
            fn_805A4984(mUnk1694, csv);
        } else if (strcmp(cell, "HasteStateNotifyFlag") == 0) {
            fn_805A4984(mUnk169C, csv);
        } else if (strcmp(cell, "PowerHitActNotifyFlag") == 0) {
            fn_805A4984(mUnk16A4, csv);
        } else if (strcmp(cell, "PowerHitHitNotifyFlag") == 0) {
            fn_805A4984(mUnk16AC, csv);
        }
    } while (csv.NextLine());
}

inline void EnemyTasha::StartEvent() {
    for (unsigned int i = 0; i < mUnk1588.size(); i++) {
        const Unk158C& event = mUnk1588[i];
        if (fn_805A49E8(event.mUnk00) == 0) {
            fn_805A4A20(event.mUnk00, 1);
            mUnk162C = i;
            break;
        }
    }
}

void EnemyTasha::LoopExecute() {
    if (mAIData.mUnkC0 == 0) {
        mUnk54C |= 0x2000;
    } else {
        mUnk54C &= ~0x2000;
    }
    if (mAIData.mUnkC0 == 0) {
        PlayerTask* player = PlayerManager::instance_ != 0 ? PlayerManager::instance_->GetHead() : 0;
        if (player != 0 && player->mCtrlMode == 5) {
            fn_805A4A20(mUnk1664, 0);
            fn_805A4A20(mUnk166C, 0);
            fn_805A4A20(mUnk1674, 0);
            fn_805A4A20(mUnk167C, 0);
            fn_805A4A20(mUnk1684, 0);
            fn_805A4A20(mUnk168C, 0);
            fn_805A4A20(mUnk1694, 0);
            fn_805A4A20(mUnk169C, 0);
            fn_805A4A20(mUnk16A4, 0);
            fn_805A4A20(mUnk16AC, 0);
            mPhase = 0;
            mUnk14E0 = 3;
            mUnk1630 = -1;
        }
    }
    if (IsUnkD() && mActionMode != 6 && mAIData.mUnkC0 == 0) {
        SetActionMode(6);
    }
    if (mUnk162C >= 0) {
        const Unk158C& event = mUnk1588[mUnk162C];
        if (fn_805A49E8(event.mUnk00) != 1) {
            if (fn_805A49E8(event.mUnk08) == 1) {
                mUnk1630 = mUnk162C;
                mPhase++;
                mStatus.mHP -= 0.01f * mStatus.mUnkE8.mUnk84;
            } else {
                mStatus.mHP += 0.05f * mStatus.mUnkE8.mUnk84;
                if (mUnk1584 != 0) {
                    atn::Vector3 position = mAIData.mTarget->mPosition + GetFront(mAIData.mTarget->mRotation);
                    BattleTask* battle = BattleTask::instance_;
                    battle->Explode(this, mUnk1584, battle->GetHitId(), position, mRotation, 0.0f, 0, 30, -1, -1, 1.0f);
                }
            }
            mUnk162C = -1;
            SetActionMode(6);
            mUnk14E0 = 3;
            mUnk14E8 = 0.0f;
        }
    }
    if (mUnk14DC != mCtrlMode) {
        mUnk14DC = mCtrlMode;
        if (mCtrlMode == 6 && mPrevCtrlMode == 2) {
            if (mUnk14D8 == 14) {
                atn::EffectManager::instance_->GroupClear(this, 5, 1);
            }
            if (mModel.mMotionSets[0].mMotionNo == 70) {
                mUnk1545 = true;
            }
        }
    }
    if (mUnk1545 && mControl.get() == 0) {
        fn_8015ECC4();
        mRotation.y = atn::NormalizeAngle(mRotation.y + atn::math::DegreeToRadian(49.5f));
        mUnk1545 = false;
    }
    fn_80357330();
    if (IsHaste() && IsAttackedBy(mAIData.mTarget)) {
        ClearEffect(mActionMode);
        SetActionMode(17);
    }
    vfunc63();
    fn_8014C540();
    if ((mFlags & 1) != 1 && !mUnk12A4_02) {
        Update();
    }
    if (fn_8035AB78()) {
        StartEvent();
    }
    if (mUnk14E0 == 2) {
        fn_805A4A20(mUnk169C, 1);
    } else {
        fn_805A4A20(mUnk169C, 0);
    }
    if (mUnk1550 > 0) {
        mUnk1550--;
    }
}

int EnemyTasha::vfunc65(AttackInfo& info) {
    if (mActionMode == 14) {
        return 0;
    }
    CharaTask* attacker = info.mAttacker;
    atn::Vector3 direction = attacker->mPosition - mPosition;
    direction = atn::fn_80011034(direction.GetNormalize());
    // Not used; the constant of RadToDeg is in the pool at this place.
    float angle = atn::RadToDeg(atn::NormalizeAngle(mRotation.y - direction.y));
    if (mAIData.mTarget == 0) {
        mAIData.mTarget = info.mAttacker;
    }
    switch (mUnk14E0) {
    case 1:
        if ((info.mSkill->mCondition.mUnk00 & 0x80000) == 0x80000) {
            mUnk14E0 = 3;
            mUnk14E8 = 300.0f;
            SkillEffectManager::GetInstance()->fn_8059C2AC(this, mUnk1578[1]);
            if (fn_805A49E8(mUnk167C) == 0) {
                fn_805A4A20(mUnk167C, 1);
            }
        } else {
            info.mUnk48 = 1;
            if (fn_805A49E8(mUnk1674) == 0) {
                fn_805A4A20(mUnk1674, 1);
            }
        }
        break;
    case 2: {
        const db::Skill* skill = info.mSkill;
        if (skill != 0 && skill->mId >= 503 && skill->mId <= 505) {
            return 0;
        }
        if ((info.mSkill->mCondition.mUnk00 & 8u) == 8 || (info.mSkill->mCondition.mUnk00 & 0x200u) == 0x200 ||
            (info.mSkill->mCondition.mUnk00 & 0x800000) == 0x800000) {
            mUnk14E0 = 3;
            mUnk14E8 = 300.0f;
            SkillEffectManager::GetInstance()->fn_8059C2AC(this, mUnk1578[2]);
            if (fn_805A49E8(mUnk1694) == 0) {
                fn_805A4A20(mUnk1694, 1);
            }
        } else {
            ClearEffect(mActionMode);
            SetActionMode(17);
            return 0;
        }
        break;
    }
    }
    if ((IsSkillAction() && !(mActionMode == 13 && mAction.mState == 1) && info.mAttacker->mUnk560 != 10 && mActionMode != 14) ||
        mUnk1545) {
        info.mUnk10 *= 0.0f;
    }
    if (mActionMode == 16) {
        info.mUnk10 *= 0.0f;
    }
    return 1;
}

void EnemyTasha::DamagedSub(AttackInfo& info) {
    if (IsUnkI()) {
        if (mPhase < 2) {
            int next = mUnk1630 + 1;
            if (next < (int)mUnk1588.size()) {
                float hp = mStatus.mUnkE8.mUnk84 * (mUnk1588[next].mUnk10 - 0.01f);
                if (mStatus.mHP < hp) {
                    mStatus.mHP = hp;
                }
            }
            mStatus.ClearCondition(0x20);
        } else {
            SetActionMode(2);
            fn_8015E7A0(info.mUnk28 * 6.0f, -1, 0);
        }
    } else if (!IsZero(info.mUnk10) || mUnk1544) {
        mUnk1550 = 60;
        switch (mUnk14E0) {
        case 3:
        case 0:
            mUnk1554++;
            if (mUnk1554 >= 3) {
                mUnk1554 = 0;
                SetActionMode(16);
                SetControlMode(2);
            } else {
                SetActionMode(6);
            }
            break;
        case 1:
            mUnk1554++;
            if (mUnk1554 >= 1 && info.mUnk44 == 0) {
                info.mAttacker->StartGuarded(1);
                mUnk1554 = 0;
                mUnk1544 = true;
            }
            SetActionMode(mUnk1544 ? 15 : 6);
            mUnk1544 = false;
            break;
        default:
            mUnk1554 = 0;
            SetActionMode(6);
            break;
        }
        if (mCtrlMode == 6 && mUnk560 == 0x17) {
            fn_8015E4B0(mUnk6B8 * 0.5f, -1);
        }
    }
    int next = mUnk1630 + 1;
    if (next < (int)mUnk1588.size()) {
        float hp = mStatus.mUnkE8.mUnk84 * (mUnk1588[next].mUnk10 - 0.01f);
        if (mStatus.mHP < hp) {
            mStatus.mHP = hp;
        }
    }
}

void EnemyTasha::fn_80357330() {
    mAIData.mTarget = PlayerManager::instance_->GetHead();
    mUnk14EC = mAIData.mTarget;
}

void EnemyTasha::vfunc61() {
    SetControlMode(2);
    SetActionMode(6);
}

bool EnemyTasha::fn_8035738C(float rate, float limit) {
    if (mAIData.mTarget != 0) {
        atn::Vector3 direction = mAIData.mTarget->mPosition - mPosition;
        if (!(fabsf(direction.GetSquareLength()) < FLT_EPSILON)) {
            direction.fn_800F7FF0();
        }
        atn::Vector3 rotation = atn::fn_80011034(direction);
        float angle = LerpAngle(rotation.y, mRotation.y, rate);
        float step = atn::NormalizeAngle(angle - mRotation.y);
        mRotation.y = angle;
        atn::NormalizeAngle(mRotation.y);
        if (fabsf(atn::RadToDeg(step)) >= limit) {
            return true;
        }
    }
    return false;
}

void EnemyTasha::fn_803576F8(float radius) {
    atn::Vector3 direction(0.0f, 0.0f, 0.0f);
    atn::Vector3 target = mAIData.mTarget->mPosition;
    atn::Vector3 difference = target - mPosition;
    int count = 0;
    for (;;) {
        if (count++ == 10) {
            mUnk1534 = mPosition + GetFront(mRotation);
            return;
        }
        float sign = rand() % 2 == 0 ? 1.0f : -1.0f;
        float angle = sign * atn::math::DegreeToRadian((mUnk1530 - mUnk152C) * RANDOM_RATE() + mUnk152C);
        if (!(fabsf(difference.GetSquareLength()) < FLT_EPSILON)) {
            direction = difference.GetNormalize();
        }
        direction.fn_80011410(atn::RotMatrix('y', angle));
        mUnk1534 = target + radius * direction;
        if (!IsWall(target, mUnk1534)) {
            return;
        }
    }
}

void EnemyTasha::SetActionMode(int mode) {
    mAction.Clear();
    mUnk14D8 = mode;
    fn_802657FC(mode);
    switch (mActionMode) {
    case 6:
        mAction.mUnk10_40 = 1;
        break;
    case 7:
        SetUnk12A7_20(1);
        fn_8035ACB8(455, 1, 0.0f);
        break;
    case 8:
        SetUnk12A7_20(0);
        fn_80357330();
        mAIData.mPointMove.fn_80128930(mUnk14EC, mPosition, 0);
        mAIData.mPointMove.mUnk28 = 30.0f;
        mAIData.mPointMove.fn_801255C8();
        mAction.mUnk10_40 = 1;
        break;
    case 9:
        SetUnk12A7_20(0);
        fn_8035738C(1.0f, 0.0f);
        fn_8035ACB8(342, 0, 1.0f);
        break;
    case 10:
        SetUnk12A7_20(0);
        fn_8035738C(1.0f, 0.0f);
        fn_8035ACB8(319, 0, 1.0f);
        break;
    case 11:
        SetUnk12A7_20(0);
        fn_8035738C(1.0f, 0.0f);
        fn_8035ACB8(320, 0, 0.8f);
        break;
    case 12:
        SetUnk12A7_20(0);
        fn_8035738C(1.0f, 0.0f);
        mUnk598 = 0;
        fn_8035ACB8(343, 0, 1.0f);
        break;
    case 14: {
        mUnk14E0 = mUnk14E4;
        mUnk14E8 = 600.0f;
        mUnk14E4 = (mUnk14E4 + 1) % 3;
        SkillEffectManager::GetInstance()->fn_8059C2AC(this, mUnk1578[0]);
        SkillEffectManager::GetInstance()->fn_8059C2AC(this, mUnk1578[1]);
        SkillEffectManager::GetInstance()->fn_8059C2AC(this, mUnk1578[2]);
        DamageResult result;
        fn_8003EA3C(&result, mUnk1578[mUnk14E0], this, this, 0, &lbl_807C6B90, 0, 0);
        if (mUnk14E0 == 0) {
            if (fn_805A49E8(mUnk16A4) == 0) {
                fn_805A4A20(mUnk16A4, 1);
            }
        } else if (mUnk14E0 == 1) {
            if (fn_805A49E8(mUnk166C) == 0) {
                fn_805A4A20(mUnk166C, 1);
            }
        } else if (mUnk14E0 == 2) {
            if (fn_805A49E8(mUnk1684) == 0) {
                fn_805A4A20(mUnk1684, 1);
            }
        }
        SetUnk12A7_20(0);
        fn_8035ACB8(371, 0, 1.0f);
        break;
    }
    case 15:
        SetControlMode(2);
        SetUnk12A7_20(0);
        fn_8035738C(1.0f, 0.0f);
        mUnk590 = BattleTask::GetInstance()->GetHitId();
        fn_8035ACB8(466, 0, 1.0f);
        break;
    case 13:
        SetUnk12A7_20(0);
        fn_8035738C(0.3f, 0.0f);
        mUnk598 = 0;
        fn_8035ACB8(348, 0, 1.0f);
        break;
    case 16:
        if (mUnk1550 > 0) {
            mUnk1558 = 20.0f * mBackstepDisRate;
        } else {
            mUnk1558 = 20.0f;
        }
        fn_8035738C(1.0f, 0.0f);
        fn_8035ACB8(490, 0, 0.6f);
        fn_803576F8(30.0f);
        mRotation.y = atn::fn_80011034(mUnk1534 - mPosition).y;
        break;
    case 17:
        if (fn_805A49E8(mUnk168C) == 0) {
            fn_805A4A20(mUnk168C, 1);
        }
        mModel.ClearMotion(0, 0.0f);
        fn_8035ACB8(490, 0, 1.0f);
        fn_8035ACF0(mActionMode);
        fn_803576F8(mUnk1528);
        break;
    case 18:
        SetUnk12A7_20(0);
        fn_8035738C(1.0f, 0.0f);
        fn_8035ACB8(330, 0, 1.0f);
        mModel.SetMotionFrame(0, 10.0f);
        break;
    case 2:
        SetDead();
        break;
    }
}

inline int EnemyTasha::SelectAttack() const {
    int count = 2;
    int attack = mAttackTest;
    if (mPhase >= 1) {
        count = 4;
    }
    if (attack == -1) {
        attack = rand() % count;
    }
    return attack;
}

void EnemyTasha::vfunc63() {
    mAction.mTimer++;
    if (mAIData.mTarget != 0 && mAIData.mTarget->IsUnkI() && mActionMode >= 6 && mActionMode <= 8 && mCtrlMode != 6) {
        SetActionMode(6);
        fn_80161880(321, &mAIData.mTarget->mModel.mUnk008.mMtx, 0);
        mModel.SetMotionSpeed(0, 1.2f);
    }
    if (mAIData.mUnkC0 != 0) {
        mUnk14E8 -= atn::RenderConfig::instance_->GetFrameStep();
        if (mUnk14E8 <= 0.0f && mCtrlMode == 2 && mActionMode >= 6 && mActionMode <= 8) {
            SetActionMode(14);
        }
    }
    atn::Vector3 difference;
    if (mAIData.mTarget != 0) {
        difference = mAIData.mTarget->mPosition - mPosition;
    }
    switch (mActionMode) {
    case 6:
        if (vfunc60() && mCtrlMode == 2) {
            SetActionMode(8);
        }
        vfunc64();
        break;
    case 7:
        if (mAction.mUnk10_80) {
            SetActionMode(8);
        }
        vfunc64();
        break;
    case 8:
        if (mAIData.mTarget != mUnk14EC) {
            SetActionMode(8);
        } else if (mControl.get() == 0) {
            if (mAction.mUnk10_80) {
                if (difference.GetSquareLength() < mAttackDistance * mAttackDistance) {
                    switch (SelectAttack()) {
                    case 0:
                        SetActionMode(9);
                        break;
                    case 1:
                        SetActionMode(10);
                        break;
                    default:
                        SetActionMode(12);
                        break;
                    }
                } else {
                    SetActionMode(8);
                }
            } else if (rand() % 10 == 0 || mAttackTest == 2) {
                if (difference.GetSquareLength() < mUnk1524 * mUnk1524 &&
                    difference.GetSquareLength() > (mUnk1524 - 10.0f) * (mUnk1524 - 10.0f)) {
                    if (!IsWall(mPosition, mAIData.mTarget->mPosition)) {
                        mAIData.mPointMove.fn_80127D8C(0, 0, 0);
                        SetActionMode(11);
                    }
                }
            } else if (mAction.mTimer > mChaseCancelFrame) {
                mAIData.mPointMove.fn_80127D8C(0, 0, 0);
                SetActionMode(7);
            }
        }
        vfunc64();
        break;
    case 9:
    case 10:
    case 11:
    case 13:
        if (mAction.mUnk10_80) {
            ClearEffect(mActionMode);
            SetActionMode(7);
        }
        vfunc64();
        break;
    case 12:
        if (mAction.mUnk10_80) {
            if (mUnk598 != 0) {
                SetActionMode(13);
            } else {
                SetActionMode(7);
            }
        }
        vfunc64();
        break;
    case 14:
        fn_8035738C(0.2f, 0.0f);
        if (mAction.mUnk10_80) {
            if (rand() % 3 == 0) {
                SetActionMode(8);
            } else {
                SetActionMode(7);
            }
        }
        vfunc64();
        break;
    case 15:
        if (mAction.mUnk10_80) {
            SetActionMode(7);
        }
        vfunc64();
        break;
    case 16:
        if (mAction.mUnk10_80) {
            if (difference.GetSquareLength() < mUnk1524 * mUnk1524 &&
                !IsWall(mPosition, mAIData.mTarget->mPosition)) {
                SetActionMode(11);
            } else {
                SetActionMode(6);
            }
        }
        vfunc64();
        break;
    case 17:
        if (mAction.mUnk10_80) {
            ClearEffect(mActionMode);
            if (mUnk14E0 == 2 && fn_8035A9F4()) {
                SetActionMode(18);
            } else {
                SetActionMode(6);
            }
        }
        vfunc64();
        break;
    case 18:
        if (mAction.mUnk10_80) {
            SetActionMode(7);
        }
        vfunc64();
        break;
    case 2:
        if (mAction.mUnk10_80) {
            SetActionMode(6);
        }
        vfunc64();
        break;
    default:
        SetActionMode(6);
        break;
    }
}

void EnemyTasha::vfunc64() {
    float speed = 0.0f;
    float speedRate = 1.0f;
    atn::Vector3 rotation = mRotation;
    if (mCtrlMode == 2) {
        switch (mActionMode) {
        case 7:
            if (mAction.mTimer % 15 >= 10) {
                if (fn_8035738C(0.4f, 3.0f)) {
                    mModel.SetMotionSpeed(0, 2.0f);
                } else {
                    mModel.SetMotionSpeed(0, 0.0f);
                }
            }
            if (mAction.mTimer > mWaitFrame) {
                mAction.mUnk10_80 = 1;
            }
            break;
        case 8: {
            if (mUnk14E0 == 2) {
                speedRate = 1.5f;
            }
            mAIData.mPointMove.fn_80126214();
            if (mAIData.mPointMove.mUnk2C != 0) {
                mAction.mUnk10_80 = 1;
            }
            atn::Vector3 direction = mAIData.mPointMove.mUnk58;
            speed = direction.GetSquareLength();
            if (speed > 0.0001f) {
                rotation = atn::fn_80011034(direction.GetNormalize());
            } else {
                rotation = mRotation;
            }
            break;
        }
        case 9:
            if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                mAction.mUnk10_80 = 1;
            }
            if (mModel.GetMotionFrame(0) >= 9.0f && mModel.GetMotionFrame(0) <= 10.0f) {
                fn_80144710();
                if (BattleTask::instance_->Attack(0, 0, this, mUnk155C, mUnk590, 0.0f, 30, -1) > 0 && mUnk14E0 == 0 &&
                    fn_805A49E8(mUnk16AC) == 0) {
                    fn_805A4A20(mUnk16AC, 1);
                }
            }
            break;
        case 10: {
            int count = 0;
            if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                mAction.mUnk10_80 = 1;
            }
            if (mModel.GetMotionFrame(0) >= 9.0f && mModel.GetMotionFrame(0) <= 10.0f) {
                count += BattleTask::instance_->Attack(0, 0, this, mUnk1560, mUnk590, 0.0f, 3, -1);
            }
            if (mModel.GetMotionFrame(0) >= 14.0f && mModel.GetMotionFrame(0) <= 15.0f) {
                count += BattleTask::instance_->Attack(0, 0, this, mUnk155C, mUnk590, 0.0f, 30, -1);
            }
            if (count > 0 && mUnk14E0 == 0 && fn_805A49E8(mUnk16AC) == 0) {
                fn_805A4A20(mUnk16AC, 1);
            }
            break;
        }
        case 11:
            if (mModel.GetMotionFrame(0) < 30.0f) {
                atn::Vector3 move(0.0f, 0.0f, 1.0f);
                move.fn_80011410(atn::EulerMatrix(mRotation));
                mPosition += move;
            }
            if (mModel.GetMotionFrame(0) >= 26.0f && mModel.GetMotionFrame(0) <= 27.0f) {
                fn_8035ACF0(mActionMode);
            }
            if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                mAction.mUnk10_80 = 1;
            }
            if (mAction.mState == 0 && mModel.GetMotionFrame(0) >= 22.0f) {
                mAction.mState++;
                BattleTask::instance_->Explode(this, mUnk1564, mUnk590, mPosition, mRotation, 0.0f, 0, 30, -1, -1, 1.0f);
            }
            break;
        case 12:
            switch (mAction.mState) {
            case 0:
                if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0) - 10.0f) {
                    mAction.mState++;
                    mModel.mUnk34C = 1;
                    mModel.mMotionSets[0].mUnk20 = 1.0f;
                    mModel.SetMotionSpeed(0, 1.0f);
                    mModel.SetMotion(0, 342, 0.0f, 0, 0, 0.1f, 1);
                } else if (mAction.mState == 0 && mModel.GetMotionFrame(0) >= 9.0f && mModel.GetMotionFrame(0) <= 10.0f) {
                    mUnk598 += BattleTask::instance_->Attack(0, 0, this, mUnk156C, mUnk590, 0.0f, 5, -1);
                }
                break;
            case 1:
                if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0) - 5.0f) {
                    mAction.mState++;
                    mModel.mUnk34C = 1;
                    mModel.mMotionSets[0].mUnk20 = 1.0f;
                    mModel.SetMotionSpeed(0, 1.0f);
                    mModel.SetMotion(0, 346, 0.0f, 0, 0, 0.1f, 1);
                } else if (mAction.mState == 1 && mModel.GetMotionFrame(0) >= 9.0f && mModel.GetMotionFrame(0) <= 10.0f) {
                    mUnk598 += BattleTask::instance_->Attack(0, 0, this, mUnk156C, mUnk590, 0.0f, 5, -1);
                }
                break;
            case 2:
                if ((mUnk598 != 0 && mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0) - 5.0f) ||
                    mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                    mAction.mUnk10_80 = 1;
                } else if (mAction.mState == 2 && mModel.GetMotionFrame(0) >= 15.0f && mModel.GetMotionFrame(0) <= 16.0f) {
                    mUnk598 += BattleTask::instance_->Attack(0, 0, this, mUnk1570, mUnk590, 0.0f, 5, -1);
                }
                break;
            }
            break;
        case 13:
            if (mAction.mState == 0) {
                if (mUnk598 == 0 && mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0) - 6.0f) {
                    float frame = mModel.GetMotionFrame(0);
                    mUnk154C = mAttackChanceFrame / 2;
                    mModel.SetMotionSpeed(0, 6.0f / (6.0f + mUnk154C));
                    float over = frame - (mModel.GetMotionEndFrame(0) - 6.0f);
                    if (over * (6.0f + mUnk154C) / 6.0f >= 6.0f) {
                        mAction.mState = 1;
                    }
                }
                if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                    mAction.mState = 1;
                    if (mUnk598 != 0) {
                        fn_805A4A20(mUnk1664, 1);
                        mUnk154C = mAttackChanceFrame;
                        mModel.mUnk34C = 1;
                        mModel.mMotionSets[0].mUnk20 = 1.0f;
                        mModel.SetMotionSpeed(0, 1.0f);
                        mModel.SetMotion(0, 325, 0.0f, 0, 0, 0.1f, 1);
                    }
                } else {
                    atn::Vector3 move(0.0f, 0.0f, 40.0f / mModel.GetMotionEndFrame(0));
                    move.fn_80011410(atn::EulerMatrix(mRotation));
                    mPosition += move;
                }
                if (mModel.GetMotionFrame(0) >= 24.0f && mModel.GetMotionFrame(0) <= 25.0f) {
                    mUnk598 += BattleTask::instance_->Attack(0, 0, this, mUnk1574, mUnk590, 0.0f, 30, -1);
                }
            }
            if (mAction.mState == 1) {
                mUnk154C--;
                if (mUnk154C <= 0) {
                    mAction.mUnk10_80 = 1;
                    mUnk154C = 0;
                }
                if (mModel.mMotionSets[0].mMotionNo == 325 && mModel.GetMotionFrame(0) >= 24.0f &&
                    mModel.GetMotionFrame(0) <= 25.0f) {
                    mModel.SetMotionSpeed(0, 0.6f);
                }
            }
            break;
        case 14:
            if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                mModel.mUnk34C = 1;
                mModel.mMotionSets[0].mUnk20 = 1.0f;
                mModel.SetMotionSpeed(0, 1.0f);
                mModel.SetMotion(0, 372, 0.0f, 1, 0, 0.1f, 1);
            }
            if (mAction.mTimer > mUnk1540) {
                mAction.mUnk10_80 = 1;
            }
            if (mAction.mTimer == mUnk1540 - 20) {
                ClearEffect(mActionMode);
            }
            break;
        case 15:
            if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                mAction.mUnk10_80 = 1;
            }
            if (mModel.GetMotionFrame(0) >= 25.0f && mModel.GetMotionFrame(0) <= 27.0f) {
                BattleTask::instance_->Attack(0, 0, this, mUnk1568, mUnk590, 0.0f, 30, -1);
            }
            if (mModel.GetMotionFrame(0) >= 10.0f && mModel.GetMotionFrame(0) < 24.0f) {
                speed = 1.0f;
            }
            break;
        case 16:
            if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                mAction.mUnk10_80 = 1;
            } else if (mModel.GetMotionFrame(0) < mModel.GetMotionEndFrame(0) - 5.0f) {
                atn::Vector3 move(0.0f, 0.0f, -mUnk1558 / mModel.GetMotionEndFrame(0));
                move.fn_80011410(atn::EulerMatrix(mRotation));
                mPosition += move;
            }
            break;
        case 17: {
            float frame = mModel.GetMotionFrame(0);
            fn_8035738C(1.0f, 0.0f);
            if (mAction.mState == 0) {
                if (frame > mModel.GetMotionEndFrame(0)) {
                    mPosition = mUnk1534;
                    mModel.ClearMotion(0, 0.0f);
                    mModel.mUnk34C = 1;
                    mModel.mMotionSets[0].mUnk20 = 1.0f;
                    mModel.SetMotionSpeed(0, 2.0f);
                    mModel.SetMotion(0, 490, 0.0f, 0, 0, 0.1f, 1);
                    mAction.mState++;
                } else {
                    atn::Vector3 move(0.0f, 0.0f, -30.0f / mModel.GetMotionEndFrame(0));
                    move.fn_80011410(atn::EulerMatrix(mRotation));
                    mPosition += move;
                }
            } else if (frame > mModel.GetMotionEndFrame(0)) {
                mAction.mUnk10_80 = 1;
            }
            break;
        }
        case 18:
            if (mAction.mState == 0) {
                if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                    mAction.mState++;
                    mModel.mUnk34C = 1;
                    mModel.mMotionSets[0].mUnk20 = 1.0f;
                    mModel.SetMotionSpeed(0, 2.0f);
                    mModel.SetMotion(0, 331, 0.0f, 0, 0, 0.1f, 1);
                } else if (mModel.GetMotionFrame(0) >= 22.0f) {
                    mPosition = mUnk1500;
                } else if (mModel.GetMotionFrame(0) >= 20.0f) {
                    mPosition = atn::Lerp(mUnk150C, mUnk1500, (mModel.GetMotionFrame(0) - 20.0f) / 2.0f);
                } else {
                    mPosition = mUnk150C;
                }
                if (mModel.GetMotionFrame(0) >= 21.0f && mModel.GetMotionFrame(0) <= 25.0f) {
                    BattleTask::instance_->Attack(0, 0, this, mUnk155C, mUnk590, 0.0f, 30, -1);
                }
            } else if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                mAction.mUnk10_80 = 1;
            }
            break;
        }
    } else {
        fn_805A4258();
        return;
    }
    fn_8013CB68(speed, rotation, mMoveSpeed * speedRate, 0);
}

bool EnemyTasha::fn_8035A9F4() {
    atn::Vector3 direction = mAIData.mTarget->mPosition - mPosition;
    direction.y = 0.0f;
    float distance = direction.fn_8000D3A4();
    if (distance > 12.0f) {
        direction.fn_800F7FF0();
        atn::ColliEntry entry;
        atn::Vector3 start = mPosition;
        start.y += 5.0f;
        atn::Vector3 end = start;
        end += direction * (distance - 12.0f);
        if (lbl_8087EE98->fn_8004ED34(&entry, start, end, 0x80000000, 0, 0) == 0) {
            mUnk150C = mPosition;
            mUnk1500 = end;
            mUnk1500.y = mPosition.y;
            return true;
        }
    }
    return false;
}

bool EnemyTasha::fn_8035AB78() {
    if (mUnk162C >= 0) {
        return false;
    }
    if (mAIData.mTarget == 0) {
        return false;
    }
    if (mAIData.mTarget->mCtrlMode != 6 || !mAIData.mTarget->IsAttackingFrame()) {
        return false;
    }
    if (mAIData.mTarget->mSkill == 0) {
        return false;
    }
    float rate = mStatus.mHP / mStatus.mUnkE8.mUnk84;
    for (int i = mUnk1588.size() - 1; i >= 0; i--) {
        const Unk158C& event = mUnk1588[i];
        if (fn_805A49E8(event.mUnk00) == 0 && rate <= event.mUnk10) {
            return true;
        }
    }
    return false;
}

void EnemyTasha::fn_8035ACB8(int motionNo, int loop, float speed) {
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, speed);
    mModel.SetMotion(0, motionNo, 0.0f, loop, 0, 0.1f, 1);
}

void EnemyTasha::fn_8035ACF0(int actionMode) {
    switch (actionMode) {
    case 11: {
        atn::Vector3 offset(0.0f, 0.0f, 10.0f);
        offset.fn_80011410(atn::EulerMatrix(mRotation));
        atn::eff::nbEffGroup(this, 1000);
        atn::EffectManager::instance_->PlayEfp(mUnk164C, mPosition + offset, mRotation, 1.5f);
        break;
    }
    case 14:
        atn::eff::nbEffGroup(this, 5);
        atn::EffectManager::instance_->mDirector.mUnk6C = 2;
        atn::EffectManager::instance_->PlayEfp(mUnk1640, &mModel, 1.0f);
        atn::EffectManager::instance_->mDirector.mUnk6C = 0;
        break;
    case 17:
        atn::eff::nbEffGroup(this, 0);
        atn::EffectManager::instance_->PlayEfp(mUnk1634, &mModel, 1.0f);
        break;
    }
}

void EnemyTasha::SetMindows(atn::MindowsFolder* parent) {
    atn::MindowsFolder* folder = mUnk16B4.CreateFolder("EnemyTasha");
    fn_805A5224(folder);
    folder->AddBool("DebugDisp", &mDebugDisp, 0, 0);
    folder->AddBool("DebugLog", &mDebugLog, 0, 0);
    folder->AddInt("ActionMode", &mActionMode, 0, 100000, 1, 0, 0);
    folder->AddInt("AttackTest", &mAttackTest, -1, 1000, 1, 0, 0);
    folder->AddInt("Phase", &mPhase, 0, 2, 1, 0, 0);
    folder->AddInt("WaitFrame", &mWaitFrame, 0, 500, 1, 0, 0);
    folder->AddInt("ChaseCancelFrame", &mChaseCancelFrame, 0, 500, 1, 0, 0);
    folder->AddInt("AttackChanceFrame", &mAttackChanceFrame, 0, 500, 1, 0, 0);
    folder->AddFloat("AttackDistance", &mAttackDistance, 0.0f, 500.0f, 1.0f, 0, 0);
    folder->AddFloat("BackstepDisRate", &mBackstepDisRate, 0.0f, 500.0f, 0.1f, 0, 0);
    folder->AddFloat("HP", &mStatus.mHP, 0.0f, 50000.0f, 1.0f, 0, 0);
}

int EnemyTasha::GetAttackedSpecialType(CharaTask* attacker) {
    bool enable = true;
    if (mCtrlMode == 6) {
        switch (mUnk560) {
        case 0x17:
        case 0x1B:
        case 0x1C:
        case 0x23:
        case 0x24:
        case 0x3B:
        case 0x71:
        case 0x7B:
        case 0x7C:
        case 0x7D:
        case 0x7E:
        case 0x7F:
        case 0x8E:
            enable = false;
            break;
        }
    }
    if (mUnk14E0 == 2) {
        enable = false;
    }
    if (enable) {
        int damage = fn_8003F538(db::GetSkill(200), &attacker->mStatus, &mStatus, 0x80, &lbl_807C6B90);
        if (mStatus.mHP - damage <= 0.0f) {
            return 10;
        }
    }
    return 0;
}

void EnemyTasha::StartAttackedSpecialType(int type, CharaTask* attacker) {
    atn::Vector3 direction = mPosition - attacker->mPosition;
    direction.y = 0.0f;
    direction.fn_800F7FF0();
    switch (type) {
    case 9:
    case 10:
    case 11:
    case 12:
        SetProgramControl(new (MEMORY_TAG_3, "", "", 0) chr::ControlDamageLastOne(this, direction, type));
        mActionMode = 6;
        break;
    }
}

EnemyTasha::~EnemyTasha() {}
