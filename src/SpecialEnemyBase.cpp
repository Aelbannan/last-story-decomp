#include "SpecialEnemyBase.h"

#include <stdlib.h>

#include "GameTask.h"
#include "atn/MindowsFolder.h"
#include "gs/NpcSetPoint.h"

SpecialEnemyBase::SpecialEnemyBase(atn::Task* parent, const gs::NpcSetPoint* point)
    : EnemyTask(parent, point->mCharaId), mSetPoint(point) {
    mActionState = 0;
    mActionTimer = 0;
    mUnk14C4 = 0;
    mUnk14C8 = 0;
    mUnk14CC_80 = 0;
    mUnk14CC_40 = 0;
    mUnk14CC_20 = 0;
    mUnk14CC_10 = 0;
    mUnk14CC_08 = 1;
    mUnk14D0 = 0;
    mStatus.mUnk18 |= 0x1;
    mStatus.mUnk18 |= 0x10;
    mStatus.mUnk18 |= 0x40;
    mStatus.mUnk18 |= 0x80;
    mStatus.mUnk18 |= 0x100;
    mStatus.mUnk18 |= 0x4000;
    mStatus.mUnk18 |= 0x10000;
    mStatus.mUnk18 |= 0x2000000;
}

SpecialEnemyBase::~SpecialEnemyBase() {}

void SpecialEnemyBase::fn_805A4984(EventFlag& flag, atn::CsvBase<char, ',', '\r', '"'>& csv) {
    flag.mUnk00 = csv.GetNextCell()[0] == 'G';
    flag.mUnk04 = atoi(csv.GetNextCell());
}

int SpecialEnemyBase::fn_805A49E8(const EventFlag& flag) {
    if (GameTask::instance_ != 0) {
        if (flag.mUnk00 == 0) {
            return GameTask::instance_->GetLocalFlag(flag.mUnk04);
        }
        if (flag.mUnk00 == 1) {
            return GameTask::instance_->GetGlobalFlag(flag.mUnk04);
        }
    }
    return -1;
}

void SpecialEnemyBase::fn_805A4A20(const EventFlag& flag, int value) {
    if (GameTask::instance_ != 0) {
        if (flag.mUnk00 == 0) {
            GameTask::instance_->SetLocalFlag(flag.mUnk04, value);
        } else if (flag.mUnk00 == 1) {
            GameTask::instance_->SetGlobalFlag(flag.mUnk04, value, 0);
        }
    }
}

void SpecialEnemyBase::fn_805A4F20(int motionNo, float speed, float frame, int loop, int force) {
    mModel.SetMotionSpeed(0, speed);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotion(0, motionNo, frame, loop, force, 0.1f, 1);
}

void SpecialEnemyBase::GetSyncState(SyncState* state) {
    state->mActionMode = mActionMode;
    state->mActionState = mActionState;
}

void SpecialEnemyBase::SetSyncState(const SyncState* state) {
    mActionMode = state->mActionMode;
    mActionState = state->mActionState;
}

void SpecialEnemyBase::fn_805A5224(atn::MindowsFolder* folder) {
    folder->AddVector3("position", &mPosition, -9999.0f, 9999.0f, 1.0f, 0, 0);
    folder->AddVector3Radian("rotation", &mRotation, -360.0f, 360.0f, 10.0f, 0, 0);
    folder->AddVector3("scale", &mScale, -9999.0f, 9999.0f, 0.25f, 0, 0);
    folder->AddFloat("moveSpeed", &mMoveSpeed, 0.0f, 9999.0f, 0.05f, 0, 0);
}
