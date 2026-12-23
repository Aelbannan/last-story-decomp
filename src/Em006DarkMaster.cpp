#include "Em006DarkMaster.h"

#include <float.h>
#include <math.h>
#include <stdio.h>

#include "AIManager.h"
#include "BattleTask.h"
#include "Em312DarkServant.h"
#include "EnemyManager.h"
#include "GameTask.h"
#include "GimmickCommon.h"
#include "atn/Csv.h"
#include "atn/MatrixUtil.h"
#include "atn/SE.h"
#include "db/CharaParam.h"
#include "db/Database.h"
#include "gs/NpcSetPoint.h"

// A method of the scene; its class has no declaration yet.
extern "C" atn::Vector3 fn_803C11A4(const GameTask::Unk10D8* scene, int no);

// Rotation around x and y that points along a direction.
static inline atn::Vector3 GetRotation(const atn::Vector3& direction) {
    atn::Vector3 rotation(direction);
    atn::DirectionToRotation(rotation);
    return rotation;
}

Em006DarkMaster::Em006DarkMaster(atn::Task* parent, const gs::NpcSetPoint* point)
    : SpecialEnemyBase(parent, point), mUnk14D4(0) {
    mUnk54C |= 0x2000000;
    char name[0x100];
    char path[0x100];
    // Both texts end with two zeros in the pool, here and in the same constructor of the other special enemies.
    if (fn_805A3D6C(name, point->mUserData)) {
        sprintf(path, "/database/chara/special/%s\0", name);
    } else {
        sprintf(path, "/database/chara/special/db_em006_00_00.csv\0");
    }
    mUnk14B4.VFunc01(path);
}

Em006DarkMaster::~Em006DarkMaster() {}

bool Em006DarkMaster::Query() {
    if (fn_8013655C()) {
        return false;
    }
    if (mUnk1438 != 0 && !mUnk1438->IsQueriedTask()) {
        return false;
    }
    if (mUnk14B4.IsLoading()) {
        return false;
    }
    unsigned int size = mUnk14B4.GetSize();
    fn_80254808((const char*)mUnk14B4.GetBuffer(), size);
    if (mUnk1438 != 0) {
        mUnk1438->SetTaskPause(0);
        mUnk1438->FreezeTask();
    }
    mUnk14A8_04 = 0;
    mUnk14D8.clear();
    for (EnemyTask* enemy = EnemyManager::instance_->GetHead(); enemy != 0; enemy = enemy->GetNext()) {
        if (enemy->mUnk146C == 42) {
            Em312DarkServant* servant = static_cast<Em312DarkServant*>(enemy);
            mUnk14D8.push_back(servant);
        }
    }
    vfunc61();
    return true;
}

void Em006DarkMaster::fn_80254808(const char* str, unsigned int len) {
    atn::Csv csv(str, len);
    do {
        csv.GetNextCell();
    } while (csv.NextLine());
}

void Em006DarkMaster::LoopExecute() {
    if (!mUnk12A7_04 || !IsUnkD()) {
        vfunc63();
        fn_802549C8();
    }
    fn_8014C540();
    if ((mFlags & 1) != 1 && !mUnk12A4_02) {
        fn_80145334();
    }
}

void Em006DarkMaster::fn_802549C8() {
    if (IsUnkD()) {
        mUnk14D4 = 0;
        if (EnemyManager::instance_ != 0) {
            for (int i = 0; i < mUnk14D8.size(); i++) {
                Em312DarkServant* servant = mUnk14D8[i];
                if (servant->mUnk14D4 == this && servant->IsUnkD() && !servant->fn_8030E490()) {
                    mUnk14D4++;
                }
            }
            if (mActionMode != 9 && mUnk14D4 <= 0) {
                SetActionMode(9);
            }
        }
    }
}

void Em006DarkMaster::Draw() {
    fn_80149A30();
}

bool Em006DarkMaster::vfunc65(AttackInfo& info) {
    if (mActionMode == 9 && info.mAttacker != 0 && db::GetPlayerTypeFromCharaId(info.mAttacker->mCharaId) == 0) {
        return true;
    }
    if (info.mSkill != 0) {
        if ((info.mSkill->mUnk90 & 4u) == 4 ||
            (info.mAttacker != 0 && info.mAttacker->mStatus.fn_80133EE8(25) != 0)) {
            mStatus.fn_8012DF7C(0, 4, info.mSkill);
        }
    }
    info.mUnk10 = lbl_807C7030;
    info.mUnk48 = 0;
    info.mUnk90 = 0;
    info.mUnk64.mUnk04 = 0;
    info.mUnk8C = 0;
    info.mUnk84 = 2;
    DamagedSub(info);
    return false;
}

void Em006DarkMaster::DamagedSub(AttackInfo& info) {
    if ((mStatus.mUnk0C & 0x20) == 0x20) {
        SetActionMode(2);
    } else if (mActionMode != 9 ||
               (info.mAttacker != 0 && db::GetPlayerTypeFromCharaId(info.mAttacker->mCharaId) == 0)) {
        if (mActionMode == 9) {
            for (int i = 0; i < mUnk14D8.size(); i++) {
                Em312DarkServant* servant = mUnk14D8[i];
                if (servant->mUnk14D4 == this && servant->IsUnkD() && servant->fn_8030E490()) {
                    servant->fn_8030E530();
                }
            }
            mStatus.fn_8012F440(4, 0, 1, 0, 0, 0, 1);
        }
        if ((mStatus.mUnk0C & 4) == 4) {
            for (int i = 0; i < mUnk14D8.size(); i++) {
                Em312DarkServant* servant = mUnk14D8[i];
                if (servant->mUnk14D4 == this && servant->IsUnkD()) {
                    servant->fn_8030E4AC();
                }
            }
        }
        SetActionMode(8);
    } else if (BattleTask::instance_ != 0) {
        BattleTask::instance_->fn_8010653C(this, &mModel);
    }
}

void Em006DarkMaster::vfunc61() {
    SetControlMode(2);
    SetActionMode(6);
}

void Em006DarkMaster::SetActionMode(int mode) {
    if (mUnk12A7_04) {
        return;
    }
    int prevMode = mActionMode;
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
    mActionMode = mode;
    switch (mode) {
    case 6:
        mUnk14CC_40 = 1;
        break;
    case 7:
        fn_805A4F20(102, 1.0f, 0.0f, 1, 1);
        mUnk14CC_40 = 0;
        break;
    case 8: {
        fn_805A4F20(490, 1.0f, 0.0f, 0, 1);
        if (BattleTask::instance_ != 0) {
            BattleTask::instance_->fn_8010653C(this, &mModel);
        }
        const GameTask::Unk10D8* scene = GameTask::instance_ != 0 ? GameTask::instance_->mUnk10D8 : 0;
        int no = AIManager::Instance()->fn_80018D5C(mPosition, mAIData.mUnkB4, (float)M_PI + mRotation.y, 240.0f, 100.0f,
                                                    200.0f, 0, -1, 0, fn_80179D44(), 1);
        if (no <= 0) {
            no = AIManager::Instance()->fn_80018D5C(mPosition, mAIData.mUnkB4, (float)M_PI + mRotation.y, 240.0f, 30.0f,
                                                    200.0f, 0, -1, 0, fn_80179D44(), 1);
        }
        if (no <= 0) {
            no = AIManager::Instance()->fn_80018D5C(mPosition, mAIData.mUnkB4, (float)M_PI + mRotation.y, 360.0f, 30.0f,
                                                    100.0f, 0, -1, 0, fn_80179D44(), 1);
        }
        if (no > 0) {
            mUnk14FC = fn_803C11A4(scene, no);
        } else {
            mUnk14FC = mPosition;
        }
        mUnk14CC_40 = 0;
        break;
    }
    case 9:
        fn_805A4F20(481, 1.0f, 0.0f, 0, 1);
        mUnk14CC_40 = 0;
        break;
    case 2:
        if ((mStatus.mUnk0C & 0x20) == 0x20 && prevMode != 2) {
            SetDead();
        }
        mUnk14CC_40 = 0;
        break;
    }
}

void Em006DarkMaster::vfunc63() {
    mActionTimer++;
    if (IsUnkD() && mActionMode != 6 && !vfunc60()) {
        SetActionMode(6);
    }
    switch (mActionMode) {
    case 6:
        if (mCtrlMode == 2 && vfunc60()) {
            SetActionMode(7);
        }
        vfunc64();
        break;
    case 7:
        vfunc64();
        break;
    case 8:
        if (mUnk14CC_80) {
            SetActionMode(6);
        }
        vfunc64();
        break;
    case 9:
        if (mUnk14CC_80) {
            SetActionMode(6);
        }
        vfunc64();
        break;
    case 2:
        fn_805A40BC();
        break;
    default:
        SetActionMode(6);
        break;
    }
}

void Em006DarkMaster::vfunc64() {
    float power = 0.0f;
    float speed = 1.0f;
    atn::Vector3 direction = mRotation;
    if (mCtrlMode == 2) {
        switch (mActionMode) {
        case 6:
            mUnk14CC_80 = 1;
            break;
        case 7:
            mUnk14CC_80 = 1;
            break;
        case 8: {
            float frame = mModel.GetMotionFrame(0);
            if (mActionState == 0) {
                if (frame > mModel.GetMotionEndFrame(0)) {
                    atn::SE::Play("SE_SP014_001", mPosition, 1.0f, 0, -1);
                    mPosition = mUnk14FC;
                    if (mAIData.mTarget != 0) {
                        atn::Vector3 toTarget = mAIData.mTarget->mPosition - mPosition;
                        if (!((float)__fabs(toTarget.GetSquareLength()) < FLT_EPSILON)) {
                            PSVECNormalize((const Vec*)&toTarget, (Vec*)&toTarget);
                        }
                        mRotation = GetRotation(toTarget);
                    }
                    mModel.SetMotion(0, 490, 0.0f, 0, 0, 0.1f, 1);
                    if (BattleTask::instance_ != 0) {
                        BattleTask::instance_->fn_8010653C(this, &mModel);
                    }
                    mActionState++;
                    return;
                }
            } else if (frame > mModel.GetMotionEndFrame(0)) {
                mUnk14CC_80 = 1;
            }
            break;
        }
        case 9: {
            float frame = mModel.GetMotionFrame(0);
            if (mActionState == 0 && frame >= mModel.GetMotionEndFrame(0)) {
                mActionState++;
                mModel.SetMotion(0, 482, 0.0f, 1, 0, 0.1f, 1);
            }
            break;
        }
        }
    } else {
        fn_805A4258();
        return;
    }
    fn_8013CB68(power, direction, mMoveSpeed * speed, 0);
}
