#include "Em002Skelton.h"

#include <string.h>

#include "ApplySkill.h"
#include "GimmickCommon.h"
#include "atn/EffectManager.h"
#include "db/CharaParam.h"
#include "db/Skill.h"

extern "C" {
void fn_800EB49C(CharaTask* chara);  // calls SetDead
}

Em002Skelton::Em002Skelton(atn::Task* parent, int charaId)
    : EnemyTask(parent, charaId), mUnk14B0(0), mUnk14B4(0), mUnk14D0(0) {
    mUnk14B8.LoadRequest("/effect/ef_uc001.efp");
    mUnk14C4.LoadRequest("/effect/ef_cm009.efp");
}

Em002Skelton::~Em002Skelton() {}

bool Em002Skelton::Query() {
    bool result = true;
    if (IsLoading()) {
        result = false;
    }
    if (mUnk1438 != 0 && !mUnk1438->IsQueriedTask()) {
        result = false;
    }
    if (result) {
        mUnk14B0 = mParam->mUnk98;
        if (mUnk1438 != 0) {
            mUnk1438->SetTaskPause(0);
            mUnk1438->FreezeTask();
        }
        mUnk14A8_01 = 1;
    }
    return result;
}

void Em002Skelton::vfunc56(AttackInfo& info) {
    if (info.mAttacker != 0 && strcmp(info.mAttacker->GetCharaIdName(), "ch3004_01") == 0) {
        atn::eff::nbEffGroup(0, 0);
        atn::EffectManager::instance_->PlayEfp(mUnk14C4, &mModel, 1.0f);
        SetDead();
        mUnk12A4_02 = 1;
        mColliCapsule.ClearFlags(1);
        mUnk12A6_80 = 1;
        mUnk14B0 = mParam->mUnk98;
        fn_801765D8();
        return;
    }
    if (mCtrlMode != 2) {
        fn_8015495C(0, 1, 1, 1);
    }
    if (IsUnkI()) {
        if (mCtrlMode != 6 || mUnk560 != 0x3B) {
            fn_8015E7A0(info.mUnk28 * 5.0f, 46, 0);
        }
        fn_800EB49C(this);
    }
    if (IsUnkD() && (mStatus.mUnk0C & 0x40) != 0x40 && mAIData.mPick.mState >= 2) {
        if (info.mAttacker != 0 && info.mAttacker->mUnk12A4_10) {
            mAIData.mPick.fn_8011CD84(this, 1);
        } else if (mAIData.mPick.mWarpPointId >= 0 && mAIData.mPick.mState >= 2) {
            if (info.mUnk44 == 1) {
                mAIData.mPick.fn_8011CD84(this, 4);
            } else {
                mAIData.mPick.fn_8011CD84(this, 1);
            }
        }
    }
}

void Em002Skelton::vfunc58() {
    if (!fn_8015EB2C()) {
        ControlAction();
        if (mUnk560 == 0x3B) {
            mUnk14B0 = 0;
        }
        return;
    }
    if (mUnk14B0 > 0) {
        mModel.SetMotionSpeed(0, 0.0f);
        mModel.SetMotionFrame(0, mModel.GetMotionEndFrame(0));
        if (mUnk14B4 < 0) {
            DamageResult result;
            fn_8003EA3C(&result, db::GetSkill(10002), this, this, 0, &lbl_807C6B90, 0, 0);
            mUnk14B0--;
        }
        mUnk14B4--;
    } else {
        mUnk12A4_02 = 1;
        mColliCapsule.ClearFlags(1);
        if (mUnk1434 > 0) {
            mUnk12A4_02 = 1;
            fn_800EAECC();
        } else {
            mUnk12A6_80 = 1;
            mUnk14B0 = mParam->mUnk98;
            fn_801765D8();
            fn_800EE360();
        }
        mColliCapsule.ClearFlags(1);
    }
}

void Em002Skelton::SetDead() {
    CharaTask::SetDead();
    if (mType == 2) {
        mUnk1434 = 30;
    }
    mNextAction.mUnk00 = 0;
}
