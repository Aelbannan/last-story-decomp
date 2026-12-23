#include "EnemySeaLizerd.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "BattleTask.h"
#include "Config.h"
#include "Event/CommonData.h"
#include "atn/ColliBase.h"
#include "atn/Csv.h"
#include "atn/MatrixUtil.h"
#include "db/Database.h"
#include "db/Skill.h"
#include "gs/NpcSetPoint.h"

// Functions without a declaration in the shared headers; the names are unknown.
extern "C" {
Event::String fn_8006AF38(const char* a, const Event::String& b);  // operator+
void fn_8010A308(BattleTask* battle, const atn::Vector3* start, const atn::Vector3* end, float a);
}

inline void EnemySeaLizerd::FinishAction() {
    mActionMode = 0;
    fn_8015495C(0, 1, 1, 1);
    fn_8016EB48(0, 0, 0);
}

EnemySeaLizerd::EnemySeaLizerd(atn::Task* parent, const gs::NpcSetPoint* point)
    : EnemyTask(parent, point->mCharaId), mUnk14B8(0), mThrowWaitTime(120), mUnk14C0(0), mUnk14C4(0),
      mSwimDamageCount(2), mUnk14CC(0), mUnk14D0(0), mThrowSkillId(0), mUnk14D8(0.0f, 0.0f, 0.0f), mAppearSkillId(0) {
    Event::String path("/database/chara/special/db_em_sea_lizerd.csv");
    const char* name = strstr(point->mUserData, "db_name=");
    if (name != 0) {
        path = name + 8;
        path = fn_8006AF38("/database/chara/special/", path);
    }
    mUnk14B0.VFunc01(path.c_str());
    mModel.LoadMotion(319, "em000_apa00a_00.motion");
    mModel.LoadMotion(320, "em000_apa00b_00.motion");
    mModel.LoadMotion(322, "em000_skd03_01.motion");
    mUnk12AA_10 = 1;
}

bool EnemySeaLizerd::Query() {
    if (mUnk14B0.IsLoading()) {
        return false;
    }
    if (EnemyTask::Query()) {
        fn_80354910();
        mUnk14B8 = mThrowWaitTime / 2;
        mUnk14A8_01 = 1;
        mUnk54C |= 0x400;
        mStatus.mUnk18 |= 0x4;
        return true;
    }
    return false;
}

void EnemySeaLizerd::fn_80354910() {
    unsigned int size = mUnk14B0.GetSize();
    atn::Csv csv(mUnk14B0.GetBuffer(), size);
    do {
        const char* cell = csv.GetNextCell();
        if (cell[0] != '\0' && cell[0] != ';') {
            if (strcmp(cell, "ThrowWaitTime") == 0) {
                mThrowWaitTime = atoi(csv.GetNextCell());
            } else if (strcmp(cell, "SwimDamageCount") == 0) {
                mSwimDamageCount = atoi(csv.GetNextCell());
            } else if (strcmp(cell, "ThrowSkillId") == 0) {
                mThrowSkillId = atoi(csv.GetNextCell());
            } else if (strcmp(cell, "AppearSkillId") == 0) {
                mAppearSkillId = atoi(csv.GetNextCell());
            }
        }
    } while (csv.NextLine());
}

void EnemySeaLizerd::LoopExecute() {
    if (mUnk12A7_04) {
        fn_800E2FE0();
        return;
    }
    switch (mActionMode) {
    case 6:
        mUnk12A7_20 = 0;
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            FinishAction();
            mUnk570 = 0.0f;
            mUnk574.Set(0.0f, 0.0f, 0.0f);
            mUnk6B8.Set(0.0f, 0.0f, 0.0f);
            fn_80161570(320, 0, 0, -1.0f, -1.0f);
            const db::Skill* skill = db::GetSkill(mAppearSkillId);
            atn::Vector3 position = mPosition;
            position.y += 5.0f;
            BattleTask* battle = BattleTask::instance_;
            battle->Explode(this, skill, battle->GetHitId(), position, mRotation, 0.0f, 0, 30, -1, -1, 1.0f);
        }
        fn_80145334();
        fn_8014C540();
        break;
    case 7:
        fn_80354EE4();
        fn_80145334();
        fn_8014C540();
        break;
    default:
        if (IsUnkD() && mCtrlMode == 2 && mAIData.mUnkC0 == 1 && mAIData.mTarget != 0) {
            if (mUnk14CC > 0) {
                mUnk14CC--;
            } else {
                mUnk14B8++;
                if (mUnk14B8 >= mThrowWaitTime) {
                    fn_80354DA4();
                } else if (mUnk14C4 >= mSwimDamageCount && mUnk12A7_08) {
                    fn_80355390();
                }
            }
        }
        if (mActionMode < 6) {
            if (mCtrlMode == 6 && mUnk560 == 59) {
                mUnk14C4 = mSwimDamageCount;
                mUnk14CC = 60;
            }
            fn_800E2FE0();
        } else {
            fn_80145334();
        }
        break;
    }
}

void EnemySeaLizerd::fn_80354DA4() {
    const atn::Matrix3x4* head = mModel.GetNodeMatrix("head");
    atn::Vector3 start = head->GetTranslation();
    atn::Vector3 end = mAIData.mTarget->mPosition;
    end.y += 11.0f;
    atn::ColliEntry entry;
    if (fn_8004ED34(lbl_8087EE98, &entry, &start, &end, 0x80000006, 0, 0)) {
        mUnk14B8 -= 30;
    } else {
        mActionMode = 7;
        mUnk14D0 = 0;
        mModel.SetMotion(0, 322, 0.0f, 0, 1, 0.2f, 1);
        mModel.mUnk34C = 1;
        mModel.mMotionSets[0].mUnk20 = 1.0f;
        mModel.SetMotionSpeed(0, 1.0f);
        mUnk14C0 = mAIData.mTarget;
        mUnk14B8 = 0;
    }
}

void EnemySeaLizerd::fn_80354EE4() {
    mUnk12A7_20 = 0;
    if (mUnk14D0 == 0) {
        atn::Vector3 direction = mUnk14C0->mPosition - mPosition;
        direction.y = 0.0f;
        atn::DirectionToRotation(direction);
        float angle = atn::NormalizeAngle(direction.y - mRotation.y);
        angle *= 0.3f;
        mRotation.y = atn::NormalizeAngle(mRotation.y + angle);
        if (mModel.GetMotionFrame(0) >= 21.0f) {
            mUnk14D0 = 1;
            const db::Skill* skill = db::GetSkill(mThrowSkillId);
            const atn::Matrix3x4* head = mModel.GetNodeMatrix("head");
            atn::Vector3 position = head->GetTranslation();
            direction = mUnk14C0->mPosition - position;
            direction.y += 8.0f;
            // Speed upwards that makes the object fall onto the target.
            float distance = sqrt(direction.x * direction.x + direction.z * direction.z);
            float time = distance / skill->mUnk4C;
            float height = direction.y;
            direction.y = 0.0f;
            int fps = Config::instance_->mUnk030;
            float speed = -0.5f * time * (-98.1f / (fps * fps)) + height / time;
            direction.fn_800F7FF0();
            direction *= skill->mUnk4C;
            direction.y = speed;
            direction *= 1.0f / skill->mUnk4C;
            BattleTask::instance_->Throw(this, skill, position, direction, 0, 0, 0, 0.0f, 1.0f);
        }
    }
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        FinishAction();
    }
}

void EnemySeaLizerd::fn_80355390() {
    mActionMode = 6;
    mUnk14D0 = 0;
    mModel.SetMotion(0, 319, 0.0f, 0, 1, 0.2f, 1);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotionFrame(0, 6.0f);
    mUnk14C4 = 0;
    mUnk14E4 = mPosition;
    mUnk14D8 = mAIData.mTarget->mPosition + mAIData.mTarget->fn_8014052C();
    atn::Vector3 start = mUnk14D8;
    start.y += 5.0f;
    atn::Vector3 end = mUnk14D8;
    end.y -= 20.0f;
    atn::ColliEntry entry;
    atn::ColliList* list = lbl_8087EE98;
    if (fn_8004ED34(list, &entry, &start, &end, fn_80179D44() | 0x80000000, 0, 0)) {
        mUnk14D8 = entry.mUnk04;
    }
    atn::Vector3 direction = mUnk14D8 - mPosition;
    direction.y = 0.0f;
    atn::DirectionToRotation(direction);
    mRotation = direction;
    start = mPosition;
    end = mPosition;
    start.y += 30.0f;
    fn_8010A308(BattleTask::instance_, &start, &end, 5.0f);
}

void EnemySeaLizerd::vfunc8() {
    if (mActionMode == 6) {
        float rate = mModel.GetMotionFrame(0) / mModel.GetMotionEndFrame(0);
        atn::Vector3& translation = mModel.mMotionBuffers[mUnk524].mTranslation;
        mPosition = translation + atn::Lerp(mUnk14E4, mUnk14D8, rate);
        translation.Set(0.0f, 0.0f, 0.0f);
    }
}

void EnemySeaLizerd::Damaged(AttackInfo& info, int a) {
    if (mActionMode != 6) {
        fn_80151448(info);
        DamagedSub(info);
    }
}

void EnemySeaLizerd::DamagedSub(AttackInfo& info) {
    EnemyTask::DamagedSub(info);
    if (mUnk12A7_04) {
        return;
    }
    if (mUnk12A7_08) {
        mUnk14C4++;
    }
    if (mActionMode >= 6 && mCtrlMode != 2) {
        mActionMode = 0;
    }
}

bool EnemySeaLizerd::IsEnableKyoro() const {
    if (mActionMode >= 6) {
        return false;
    }
    return EnemyTask::IsEnableKyoro();
}

bool EnemySeaLizerd::vfunc55() {
    if (mActionMode == 7 && mModel.GetMotionFrame(0) > 5.0f && mModel.GetMotionFrame(0) < 21.0f) {
        return true;
    }
    return EnemyTask::vfunc55();
}

EnemySeaLizerd::~EnemySeaLizerd() {}
