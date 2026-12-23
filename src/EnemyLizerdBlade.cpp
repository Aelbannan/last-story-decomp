#include "EnemyLizerdBlade.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "BattleTask.h"
#include "Event/CommonData.h"
#include "atn/ColliBase.h"
#include "atn/Csv.h"
#include "atn/MatrixUtil.h"
#include "atn/RenderConfig.h"
#include "db/Database.h"
#include "gs/NpcSetPoint.h"

// Functions without a declaration in the shared headers; the names are unknown.
extern "C" {
Event::String fn_8006AF38(const char* a, const Event::String& b);  // operator+
bool fn_8011D21C(const signed char* order);
}

static inline atn::Vector3 GetRotation(const atn::Vector3& direction) {
    atn::Vector3 rotation(direction);
    atn::DirectionToRotation(rotation);
    return rotation;
}

inline void EnemyLizerdBlade::FinishAction() {
    mActionMode = 0;
    fn_8015495C(0, 1, 1, 1);
    fn_8016EB48(0, 0, 0);
}

EnemyLizerdBlade::EnemyLizerdBlade(atn::Task* parent, const gs::NpcSetPoint* point)
    : EnemyTask(parent, point->mCharaId), mUnk14B8(0), mUnk14BC(0), mPressWaitTime(120), mPressSkillId(205),
      mUnk14C8(0), mTackleWaitTime(120), mTackleSkillId(0), mUnk14D8(0) {
    mUnk1420 = 45.0f;
    Event::String path("/database/chara/special/db_em_lizerd_blade.csv");
    const char* name = strstr(point->mUserData, "db_name=");
    if (name != 0) {
        path = name + 8;
        path = fn_8006AF38("/database/chara/special/", path);
    }
    mUnk14B0.VFunc01(path.c_str());
    mModel.LoadMotion(319, "na000_skd02_00.motion");
    mModel.LoadMotion(322, "na000_skd02a_01.motion");
    mModel.LoadMotion(323, "na000_skd02b_01.motion");
    mModel.LoadMotion(324, "na000_skd02c_01.motion");
    mUnk12AB_10 = 1;
}

bool EnemyLizerdBlade::Query() {
    if (mUnk14B0.IsLoading()) {
        return false;
    }
    if (EnemyTask::Query()) {
        fn_803338D8();
        mUnk14A8_01 = 1;
        mUnk54C |= 0x8000000;
        return true;
    }
    return false;
}

void EnemyLizerdBlade::fn_803338D8() {
    unsigned int size = mUnk14B0.GetSize();
    atn::Csv csv(mUnk14B0.GetBuffer(), size);
    do {
        const char* cell = csv.GetNextCell();
        if (cell[0] != '\0' && cell[0] != ';') {
            if (strcmp(cell, "PressWaitTime") == 0) {
                mPressWaitTime = atoi(csv.GetNextCell());
            } else if (strcmp(cell, "PressSkillId") == 0) {
                mPressSkillId = atoi(csv.GetNextCell());
            } else if (strcmp(cell, "TackleWaitTime") == 0) {
                mTackleWaitTime = atoi(csv.GetNextCell());
            } else if (strcmp(cell, "TackleSkillId") == 0) {
                mTackleSkillId = atoi(csv.GetNextCell());
            }
        }
    } while (csv.NextLine());
}

void EnemyLizerdBlade::LoopExecute() {
    switch (mActionMode) {
    case 6:
        fn_80334460();
        fn_80145334();
        fn_8014C540();
        break;
    case 7:
        fn_80333D68();
        fn_80145334();
        fn_8014C540();
        break;
    default:
        if (IsUnkD() && mCtrlMode == 2) {
            bool active = false;
            if (mAIData.mUnkC0 != 0 && fn_8011D21C(&mAIData.mUnk11C) && mAIData.mTarget != 0 &&
                mAIData.mTarget->mAIData.mUnkC0 != 0) {
                active = true;
            }
            if (active) {
                mUnk14BC++;
                mUnk14C8++;
                if (mPressSkillId > 0 && mUnk14BC >= mPressWaitTime) {
                    fn_803342EC();
                } else if (mTackleSkillId > 0 && mUnk14C8 >= mTackleWaitTime) {
                    fn_80333C40();
                }
            }
        }
        if (mActionMode < 6) {
            fn_800E2FE0();
        } else {
            fn_80145334();
            fn_8014C540();
        }
        break;
    }
}

void EnemyLizerdBlade::fn_80333C40() {
    atn::Vector3 start = mPosition;
    atn::Vector3 end = mAIData.mTarget->mPosition;
    start.y += 8.0f;
    end.y += 8.0f;
    atn::ColliEntry entry;
    if (fn_8004ED34(lbl_8087EE98, &entry, &start, &end, fn_80179D44() | 0x80000000, 0, 0)) {
        mUnk14C8 -= 30;
    } else {
        mActionMode = 7;
        mUnk14B8 = 0;
        mModel.SetMotion(0, 322, 0.0f, 0, 0, 0.1f, 1);
        mModel.mUnk34C = 1;
        mModel.mMotionSets[0].mUnk20 = 1.0f;
        mModel.SetMotionSpeed(0, 1.0f);
        mUnk14D8 = mAIData.mTarget;
        mUnk14C8 = 0;
    }
}

void EnemyLizerdBlade::fn_80333D68() {
    if (mCtrlMode != 2) {
        mActionMode = 0;
        return;
    }
    mUnk12A7_20 = 0;
    if (mUnk14B8 == 0) {
        atn::Vector3 direction = mUnk14D8->mPosition - mPosition;
        direction.y = 0.0f;
        atn::DirectionToRotation(direction);
        float angle = atn::NormalizeAngle(direction.y - mRotation.y);
        angle *= 0.3f;
        mRotation.y = atn::NormalizeAngle(mRotation.y + angle);
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            mModel.SetMotion(0, 323, 0.0f, 1, 0, 0.1f, 1);
            mModel.SetMotionSpeed(0, 1.5f);
            mUnk14D4 = 0.0f;
            mUnk14B8++;
            mUnk590 = BattleTask::instance_->GetHitId();
            mAIData.mUnk2B0 = 0;
        }
    } else if (mUnk14B8 == 1) {
        mUnk14D4 += atn::RenderConfig::instance_->GetFrameStep();
        atn::Vector3 moved = mPosition;
        fn_8013CB68(1.0f, mRotation, 1.8f, 1);
        atn::Vector3 position = mPosition + fn_8014052C() * 14.0f;
        BattleTask* battle = BattleTask::instance_;
        battle->Explode(this, db::GetSkill(mTackleSkillId), mUnk590, position, mRotation, 0.0f, 0, 30, -1, -1, 1.0f);
        moved -= mPosition;
        moved.y = 0.0f;
        if (mUnk570 > 1.0f && moved.GetSquareLength() < 0.2f) {
            mAIData.mUnk2B0++;
        } else {
            mAIData.mUnk2B0 = 0;
        }
        if (mUnk14D4 > 60.0f || mAIData.mUnk2B0 > 2) {
            mAIData.mUnk2B0 = 0;
            mModel.SetMotion(0, 324, 0.0f, 0, 0, 0.1f, 1);
            mModel.SetMotionSpeed(0, 1.0f);
            mUnk14B8++;
        }
    } else {
        fn_8013CB68(0.0f, mRotation, 1.0f, 1);
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            FinishAction();
        }
    }
}

void EnemyLizerdBlade::fn_803342EC() {
    atn::Vector3 start = mPosition;
    atn::Vector3 end = mAIData.mTarget->mPosition;
    start.y += 10.0f;
    end.y += 10.0f;
    if ((start - end).GetSquareLength() > 900.0f) {
        mUnk14BC -= 30;
        return;
    }
    atn::ColliEntry entry;
    if (fn_8004ED34(lbl_8087EE98, &entry, &start, &end, fn_80179D44() | 0x80000000, 0, 0)) {
        mUnk14BC -= 30;
    } else {
        mActionMode = 6;
        mUnk14B8 = 0;
        mModel.SetMotion(0, 319, 0.0f, 0, 0, 0.1f, 1);
        mModel.mUnk34C = 1;
        mModel.mMotionSets[0].mUnk20 = 1.0f;
        mModel.SetMotionSpeed(0, 1.0f);
        mUnk14D8 = mAIData.mTarget;
        mUnk14BC = 0;
    }
}

void EnemyLizerdBlade::fn_80334460() {
    if (mCtrlMode != 2) {
        mActionMode = 0;
        return;
    }
    mUnk12A7_20 = 0;
    if (mUnk14B8 == 0) {
        if (mModel.GetMotionFrame(0) < 25.0f) {
            atn::Vector3 direction = mUnk14D8->mPosition - mPosition;
            direction.y = 0.0f;
            if (direction.GetSquareLength() > 0.0001f) {
                direction.fn_800F7FF0();
            }
            float angle = atn::NormalizeAngle(GetRotation(direction).y - mRotation.y);
            angle *= 0.3f;
            mRotation.y = atn::NormalizeAngle(mRotation.y + angle);
            mUnk14DC = mPosition;
            mUnk14E8 = mUnk14D8->mPosition - direction * 3.0f;
            atn::Vector3 start = mUnk14E8;
            atn::Vector3 end = mUnk14E8;
            start.y += 5.0f;
            end.y -= 5.0f;
            unsigned int mask = fn_80179D44() | 0x80000000;
            atn::ColliEntry entry;
            if (fn_8004ED34(lbl_8087EE98, &entry, &start, &end, mask, 0, 0)) {
                mUnk14E8.y = entry.mUnk04.y;
            }
        } else {
            float rate = (mModel.GetMotionFrame(0) - 25.0f) / 25.0f;
            rate = 1.0f < rate ? 1.0f : rate;
            mPosition = atn::Lerp(mUnk14DC, mUnk14E8, rate);
            if (mModel.GetMotionFrame(0) >= 51.0f) {
                mUnk14B8++;
                BattleTask* battle = BattleTask::instance_;
                int hitId = battle->GetHitId();
                battle->Explode(this, db::GetSkill(mPressSkillId), hitId, mPosition, mRotation, 0.0f, 0, 30, -1, -1, 1.0f);
            }
        }
    }
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        FinishAction();
    }
}

void EnemyLizerdBlade::ControlMotion() {
    if (mActionMode == 7) {
        return;
    }
    EnemyTask::ControlMotion();
}

void EnemyLizerdBlade::Damaged(AttackInfo& info, int a) {
    info.mUnk10 *= 0.0f;
    fn_80151448(info);
    DamagedSub(info);
}

void EnemyLizerdBlade::DamagedSub(AttackInfo& info) {
    EnemyTask::DamagedSub(info);
    if (mActionMode >= 6 && mCtrlMode != 2) {
        mActionMode = 0;
    }
}

bool EnemyLizerdBlade::IsEnableKyoro() const {
    if (mActionMode >= 6) {
        return false;
    }
    return EnemyTask::IsEnableKyoro();
}

EnemyLizerdBlade::~EnemyLizerdBlade() {}
