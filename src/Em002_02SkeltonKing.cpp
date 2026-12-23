#include "Em002_02SkeltonKing.h"

#include "EnemyManager.h"
#include "GameTask.h"
#include "MemoryTag.h"
#include "atn/MatrixUtil.h"
#include "chr/ControlStickByQuark.h"
#include "db/Database.h"
#include "gs/NpcSetPoint.h"

// Rotation around x and y that points along a direction.
static inline atn::Vector3 GetRotation(const atn::Vector3& direction) {
    atn::Vector3 rotation(direction);
    atn::DirectionToRotation(rotation);
    return rotation;
}

// Lets go of the enemy that was going to be thrown.
static inline void ReleaseSkelton(CharaTask*& skelton) {
    if (skelton != 0) {
        skelton->SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlThrownBreakSkelton(skelton));
        skelton = 0;
    }
}

Em002_02SkeltonKing::Em002_02SkeltonKing(atn::Task* parent, const gs::NpcSetPoint* point)
    : EnemyTask(parent, point->mCharaId), mUnk14FC(0), mUnk1500(0), mUnk1504(0) {
    mUnk54C |= 0x2000000;
}

bool Em002_02SkeltonKing::Query() {
    if (EnemyTask::Query()) {
        mStatus.mUnk18 |= 0x100;
        mStatus.mUnk18 |= 0x10000;
        mStatus.mUnk18 |= 0x10;
        mStatus.mUnk18 |= 0x40;
        const atn::Matrix3x4* node = mModel.GetNodeMatrix("neck");
        atn::Vector3 position = node != 0 ? node->GetTranslation() : lbl_807C7030;
        mUnk14B0.Set(position, 5.0f);
        mUnk14B0.ClearFlags(1);
        mUnk14B0.SetFlags(2);
        mUnk14B0.SetOwner(this);
        mUnk54C |= 0x1000000;
        return true;
    }
    return false;
}

void Em002_02SkeltonKing::LoopExecute() {
    mUnk14B0.ClearFlags(1);
    if ((mStatus.mUnk0C & 0x20) != 0x20) {
        mUnk14B0.SetFlags(1);
    }
    switch (mActionMode) {
    case 6:
        fn_80249394();
        Update();
        fn_8014C540();
        break;
    case 7:
        fn_80249588();
        Update();
        fn_8014C540();
        break;
    default: {
        bool update = true;
        if (mAIData.mUnkC0 == 1 && mCtrlMode == 2 && mAIData.mTarget != 0) {
            atn::Vector3 toTarget = mAIData.mTarget->mPosition - mPosition;
            if (toTarget.GetSquareLength() > 400.0f) {
                mUnk14FC = fn_80249224();
                if (mUnk14FC != 0) {
                    atn::Vector3 toSkelton = mUnk14FC->mPosition - mPosition;
                    float length = toSkelton.GetSquareLength();
                    if (length < toTarget.GetSquareLength()) {
                        mActionMode = 6;
                        fn_80170A20(mUnk14FC, -1.0f, 0);
                        mUnk1504 = 0;
                        mUnk1500 = 0;
                        Update();
                        fn_8014C540();
                        update = false;
                    }
                }
            }
        }
        if (update) {
            ReleaseSkelton(mUnk14FC);
            fn_800E2FE0();
        }
        break;
    }
    }
}

CharaTask* Em002_02SkeltonKing::fn_80249224() {
    float nearestLength = 1.0e16f;
    CharaTask* nearest = 0;
    for (EnemyTask* enemy = EnemyManager::instance_->GetHead(); enemy != 0; enemy = enemy->GetNext()) {
        if (enemy->IsUnkD() && enemy != this && (enemy->mStatus.mUnk0C & 0x40) != 0x40 && mUnk1500 != enemy &&
            enemy->mCtrlMode == 2) {
            atn::Vector3 diff = enemy->mPosition - mPosition;
            float length = diff.GetSquareLength();
            if (nearest == 0 || length < nearestLength) {
                nearest = enemy;
                nearestLength = length;
            }
        }
    }
    return nearest;
}

void Em002_02SkeltonKing::fn_80249394() {
    if (mCtrlMode == 7 && mUnk14FC != 0 && mUnk14FC->IsUnkD() && mUnk1504 < 300) {
        atn::Vector3 diff = mUnk14FC->mPosition - mPosition;
        if (diff.GetSquareLength() < 1225.0f) {
            mActionMode = 7;
            mModel.SetMotion(0, 108, 0.0f, 0, 0, 0.1f, 1);
            mModel.mUnk34C = 1;
            mModel.mMotionSets[0].mUnk20 = 1.0f;
            mModel.SetMotionSpeed(0, 1.0f);
        } else {
            mUnk1504++;
            ControlAction();
        }
    } else {
        if (mUnk1504 >= 300) {
            mUnk1500 = mUnk14FC;
        }
        mActionMode = 0;
        fn_8016EB48(0, 0, 0);
        ReleaseSkelton(mUnk14FC);
    }
}

void Em002_02SkeltonKing::fn_80249588() {
    if (mModel.mMotionSets[0].mMotionNo == 108) {
        if (mUnk14FC == 0) {
            mActionMode = 0;
            fn_8016EB48(0, 0, 0);
            ReleaseSkelton(mUnk14FC);
        } else if (mUnk14FC->mCtrlMode != 6 || mUnk14FC->mUnk560 != 0x71) {
            if (mModel.GetMotionFrame(0) >= 15.0f) {
                if (mUnk14FC->IsUnkD()) {
                    mUnk14FC->SetProgramControl(new (MEMORY_TAG_3, "", "", 0) chr::ControlCaughtSkelton(mUnk14FC, this));
                } else {
                    mUnk14FC = 0;
                    mActionMode = 0;
                    fn_8016EB48(0, 0, 0);
                }
            }
        }
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            mModel.SetMotion(0, 111, 0.0f, 0, 0, 0.1f, 1);
        }
    } else if (mModel.mMotionSets[0].mMotionNo == 111) {
        if (mAIData.mTarget != 0) {
            atn::Vector3 direction = mAIData.mTarget->mPosition - mPosition;
            direction.y = 0.0f;
            mRotation = GetRotation(direction);
        }
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            mModel.SetMotion(0, 112, 0.0f, 0, 0, 0.1f, 1);
        }
    } else if (mModel.mMotionSets[0].mMotionNo == 112) {
        if (mModel.GetMotionFrame(0) >= 10.0f && mUnk14FC != 0) {
            atn::Vector3 target =
                mAIData.mTarget != 0 ? mAIData.mTarget->mPosition : mPosition + fn_8014052C() * 10.0f;
            target.y += 4.0f;
            if (mUnk14FC != 0) {
                mUnk14FC->SetProgramControl(new (MEMORY_TAG_3, "", "", 0) chr::ControlThrownSkelton(
                    mUnk14FC, target, db::GetSkill(1695)));
                mUnk14FC = 0;
                if (GameTask::instance_->GetLocalFlag(230) == 0) {
                    GameTask::instance_->SetLocalFlag(230, 1);
                }
            }
        }
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            mActionMode = 0;
            fn_8016EB48(0, 0, 0);
        }
    } else {
        mActionMode = 0;
        fn_8016EB48(0, 0, 0);
        ReleaseSkelton(mUnk14FC);
    }
}

void Em002_02SkeltonKing::Damaged(AttackInfo& info, int a) {
    atn::Vector3 knockBack = info.mUnk10;
    info.mUnk10 *= 0.0f;
    fn_80151448(info);
    DamagedSub(info);
    if ((mStatus.mUnk0C & 0x20) == 0x20) {
        if (mCtrlMode != 6 || mUnk560 != 0x17) {
            fn_8015E7A0(knockBack, -1, 0);
        }
        SetDead();
        ReleaseSkelton(mUnk14FC);
    }
}

void Em002_02SkeltonKing::UpdateCollision() {
    mUnk614.mRadius = mUnk5B0;
    mUnk614.mCenter = mPosition + mUnk5A4;
    mUnk614.mCenter.y += mUnk614.mRadius;
    const atn::Matrix3x4* leftLeg = mModel.GetNodeMatrix("leftleg");
    const atn::Matrix3x4* rightLeg = mModel.GetNodeMatrix("rightleg");
    atn::Vector3 start;
    atn::Vector3 end;
    start = (leftLeg->GetTranslation() + rightLeg->GetTranslation()) * 0.5f;
    const atn::Matrix3x4* neck = mModel.GetNodeMatrix("neck");
    end = neck->GetTranslation();
    end.y -= 10.0f;
    mColliCapsule.Set(start, end, mUnk614.mRadius);
    mColliCapsule.ClearFlags(0x80000000);
    atn::Vector3 position = neck != 0 ? neck->GetTranslation() : end;
    mUnk14B0.Set(position, 4.8f);
}

Em002_02SkeltonKing::~Em002_02SkeltonKing() {}
