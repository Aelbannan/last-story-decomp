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

inline void EnemySeaLizerd::FinishAction() {
    mActionMode = 0;
    fn_8015495C(0, 1, 1, 1);
    fn_8016EB48(0, 0, 0);
}

EnemySeaLizerd::EnemySeaLizerd(atn::Task* parent, const gs::NpcSetPoint* point)
    : EnemyTask(parent, point->mCharaId), mThrowTimer(0), mThrowWaitTime(120), mThrowTarget(0), mDamageCount(0),
      mSwimDamageCount(2), mActionWaitTimer(0), mThrown(0), mThrowSkillId(0), mJumpEnd(0.0f, 0.0f, 0.0f), mAppearSkillId(0) {
    Event::String path("/database/chara/special/db_em_sea_lizerd.csv");
    const char* name = strstr(point->mUserData, "db_name=");
    if (name != 0) {
        path = name + 8;
        path = "/database/chara/special/" + path;
    }
    mParamFile.LoadRequest(path.c_str());
    mModel.LoadMotion(319, "em000_apa00a_00.motion");
    mModel.LoadMotion(320, "em000_apa00b_00.motion");
    mModel.LoadMotion(322, "em000_skd03_01.motion");
    mUseMotionCallback = 1;
}

bool EnemySeaLizerd::Query() {
    if (mParamFile.IsLoading()) {
        return false;
    }
    if (EnemyTask::Query()) {
        ReadParameter();
        mThrowTimer = mThrowWaitTime / 2;
        mUnk14A8_01 = 1;
        mUnk54C |= 0x400;
        mStatus.mImmuneCondition |= 0x4;
        return true;
    }
    return false;
}

void EnemySeaLizerd::ReadParameter() {
    unsigned int size = mParamFile.GetSize();
    atn::Csv csv(mParamFile.GetBuffer(), size);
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

inline void EnemySeaLizerd::ControlAppear() {
    mGuard = 0;
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        FinishAction();
        mInertia = 0.0f;
        mVelocity.Set(0.0f, 0.0f, 0.0f);
        mPushVelocity.Set(0.0f, 0.0f, 0.0f);
        StartOneMotion(320, 0, 0, -1.0f, -1.0f);
        const db::Skill* skill = db::GetSkill(mAppearSkillId);
        atn::Vector3 position = mPosition;
        position.y += 5.0f;
        BattleTask* battle = BattleTask::instance_;
        battle->Explode(this, skill, battle->GetHitId(), position, mRotation, 0.0f, 0, 30, -1, -1, 1.0f);
    }
}

void EnemySeaLizerd::LoopExecute() {
    if (mRemote) {
        fn_800E2FE0();
        return;
    }
    switch (mActionMode) {
    case 6:
        ControlAppear();
        Update();
        fn_8014C540();
        break;
    case 7:
        UpdateThrow();
        Update();
        fn_8014C540();
        break;
    default:
        if (IsUnkD() && mCtrlMode == 2 && mAIData.mBattleMode == 1 && mAIData.mTarget != 0) {
            if (mActionWaitTimer > 0) {
                mActionWaitTimer--;
            } else {
                mThrowTimer++;
                if (mThrowTimer >= mThrowWaitTime) {
                    StartThrow();
                } else if (mDamageCount >= mSwimDamageCount && mInWater) {
                    StartJumpBehind();
                }
            }
        }
        if (mActionMode < 6) {
            if (mCtrlMode == 6 && mCtrlModeSub == 59) {
                mDamageCount = mSwimDamageCount;
                mActionWaitTimer = 60;
            }
            fn_800E2FE0();
        } else {
            Update();
        }
        break;
    }
}

void EnemySeaLizerd::StartThrow() {
    const atn::Matrix3x4* head = mModel.GetNodeMatrix("head");
    atn::Vector3 start = head->GetTranslation();
    atn::Vector3 end = mAIData.mTarget->mPosition;
    end.y += 11.0f;
    atn::ColliEntry entry;
    if (gColliList->FindSegmentHit(&entry, start, end, 0x80000006, 0, 0)) {
        mThrowTimer -= 30;
    } else {
        mActionMode = 7;
        mThrown = 0;
        mModel.SetMotion(0, 322, 0.0f, 0, 1, 0.2f, 1);
        mModel.mActiveSetNum = 1;
        mModel.mMotionSets[0].mWeight = 1.0f;
        mModel.SetMotionSpeed(0, 1.0f);
        mThrowTarget = mAIData.mTarget;
        mThrowTimer = 0;
    }
}

void EnemySeaLizerd::UpdateThrow() {
    mGuard = 0;
    if (mThrown == 0) {
        atn::Vector3 direction = mThrowTarget->mPosition - mPosition;
        direction.y = 0.0f;
        atn::DirectionToRotation(direction);
        float angle = atn::NormalizeAngle(direction.y - mRotation.y);
        angle *= 0.3f;
        mRotation.y = atn::NormalizeAngle(mRotation.y + angle);
        if (mModel.GetMotionFrame(0) >= 21.0f) {
            mThrown = 1;
            const db::Skill* skill = db::GetSkill(mThrowSkillId);
            const atn::Matrix3x4* head = mModel.GetNodeMatrix("head");
            atn::Vector3 position = head->GetTranslation();
            direction = mThrowTarget->GetPosition() - position;
            direction.y += 8.0f;
            // Speed upwards that makes the object fall onto the target.
            float squareLength = direction.x * direction.x + direction.z * direction.z;
            float distance = sqrt(squareLength);
            float time = distance / skill->mEffect.mBulletSpeed;
            float gravity = -98.1f / (Config::instance_->mFrameRate * Config::instance_->mFrameRate);
            float speed = direction.y / time + -0.5f * time * gravity;
            direction.y = 0.0f;
            direction.Normalize();
            direction *= skill->mEffect.mBulletSpeed;
            direction.y = speed;
            float power = skill->mEffect.mBulletSpeed;
            float scale = 1.0f / power;
            direction *= scale;
            BattleTask::instance_->Throw(this, skill, position, direction, 0, 0, 0, 0.0f, 1.0f);
        }
    }
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        FinishAction();
    }
}

void EnemySeaLizerd::StartJumpBehind() {
    mActionMode = 6;
    mThrown = 0;
    mModel.SetMotion(0, 319, 0.0f, 0, 1, 0.2f, 1);
    mModel.mActiveSetNum = 1;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.mMotionSets[0].mWeight = 1.0f;
    mModel.SetMotionFrame(0, 6.0f);
    mDamageCount = 0;
    mJumpStart = mPosition;
    mJumpEnd = mAIData.mTarget->mPosition + mAIData.mTarget->GetFront();
    atn::Vector3 start = mJumpEnd;
    start.y += 5.0f;
    atn::Vector3 end = mJumpEnd;
    end.y -= 20.0f;
    atn::ColliEntry entry;
    atn::ColliList* list = gColliList;
    if (list->FindSegmentHit(&entry, start, end, GetColliMask() | 0x80000000, 0, 0)) {
        mJumpEnd = entry.mContact;
    }
    atn::Vector3 direction = mJumpEnd - mPosition;
    direction.y = 0.0f;
    atn::DirectionToRotation(direction);
    mRotation = direction;
    start = mPosition;
    end = mPosition;
    start.y += 30.0f;
    BattleTask::instance_->fn_8010A308(start, end, 5.0f);
}

void EnemySeaLizerd::UpdateMotionCallback() {
    if (mActionMode == 6) {
        float rate = mModel.GetMotionFrame(0) / mModel.GetMotionEndFrame(0);
        atn::Vector3& translation = mModel.GetMotionBuffers()[mReferenceNodeNo].mTranslation;
        mPosition = translation + atn::Lerp(mJumpStart, mJumpEnd, rate);
        translation.Set(0.0f, 0.0f, 0.0f);
    }
}

void EnemySeaLizerd::Damaged(AttackInfo& info, int a) {
    if (mActionMode != 6) {
        ApplyDamage(info);
        DamagedSub(info);
    }
}

void EnemySeaLizerd::DamagedSub(AttackInfo& info) {
    EnemyTask::DamagedSub(info);
    if (GetRemote()) {
        return;
    }
    if (mInWater) {
        mDamageCount++;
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

bool EnemySeaLizerd::IsAboutToAttack() {
    if (mActionMode == 7 && mModel.GetMotionFrame(0) > 5.0f && mModel.GetMotionFrame(0) < 21.0f) {
        return true;
    }
    return EnemyTask::IsAboutToAttack();
}

