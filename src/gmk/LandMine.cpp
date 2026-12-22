#include "gmk/LandMine.h"
#include "BattleTask.h"
#include "Config.h"
#include "MemoryTag.h"
#include "PlayerManager.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"
#include "atn/SoundHandle.h"

#include <string.h>

extern "C" char* fn_8005B9CC(atn::CsvTab* csv);     // next cell
extern "C" int fn_8005BBF8(atn::CsvTab* csv);       // next line
extern "C" float fn_800DC288(const char* str);      // string to float
extern "C" void fn_80232B7C(const atn::Task* key, int group);  // sets the effect group of the next Play calls
extern "C" const db::Skill* fn_80219E6C(int id);
extern "C" atn::SoundHandle fn_800C344C(const char* name, float volume, const atn::Vector3* position, int arg3,
                                        int arg4);

namespace gmk {

LandMine* LandMine::SetTask(atn::Task* parent, const gs::GimmickPoint* point) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) LandMine(parent, point);
    }
    return 0;
}

LandMine::~LandMine() {}

bool LandMine::Slot5() {
    if (mModel.IsLoading()) {
        return true;
    }
    if (mEfp.IsLoading() || mWaitEfp.IsLoading()) {
        return true;
    }
    return false;
}

void LandMine::Slot6() {
    atn::CsvTab csv(mFile.GetBuffer(), mFile.GetSize());

    do {
        char* token = fn_8005B9CC(&csv);
        if (token[0] != ';') {
            if (strcmp(token, "EFP") == 0) {
                mEfp.LoadRequest(fn_8005B9CC(&csv));
            } else if (strcmp(token, "EFP_WAIT") == 0) {
                mWaitEfp.LoadRequest(fn_8005B9CC(&csv));
            } else if (strcmp(token, "MODEL") == 0) {
                mModel.LoadRequest(fn_8005B9CC(&csv), 0);
                fn_803EC7A0(&mModel, &csv);
                mHasModel = 1;
            } else if (strcmp(token, "COLLI_RADIUS") == 0) {
                mColliRadius = fn_800DC288(fn_8005B9CC(&csv));
            }
        }
    } while (fn_8005BBF8(&csv));
}

bool LandMine::Query() {
    if (CheckCommonState() == 0) {
        mState = 1;
        return true;
    }
    return false;
}

void LandMine::Slot8() {
    mPosition = mPoint->mPosition;
    mRotation.Set(0.0f, mPoint->mRotationY, 0.0f);
    mTriggerRadius = mPoint->mFloatParams[0];
    mSkillId = mPoint->mIntParams[1];
    atn::ColliShape shape;
    shape.mCenter = mPosition;
    shape.mRadius = mColliRadius;
    mColli.SetShape(shape);
    mColli.SetFlags(8);
    mColli.SetOwner(this);
}

void LandMine::LoopExecute() {
    if (mState == 1) {
        mColli.ClearFlags(1);
        return;
    }
    switch (mState) {
    case 2:
        mColli.SetFlags(1);
        for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
            if (player->mCtrlMode == 6 && player->mUnk560 == 14) {
                continue;
            }
            atn::Vector3 diff = player->mPosition - mPosition;
            if (diff.GetSquareLength() < mTriggerRadius * mTriggerRadius) {
                GimmickDamageParam param;
                memset(&param, 0, sizeof(param));
                param.mUnk00 = 3;
                Slot15(&param);
                break;
            }
        }
        break;
    case 3:
        mColli.ClearFlags(1);
        mTimer++;
        if (mTimer > mPoint->mIntParams[0]) {
            mTimer = 0;
            mState = 2;
        }
        break;
    }
    if (mHasModel != 0) {
        if (GetCurrentModel() != 0) {
            Update(*GetCurrentModel(), 1);
        }
    }
}

void LandMine::Draw() {
    if (mState == 2 && Config::instance_->mUnk018 != 0 && mHasModel != 0) {
        if (GetCurrentModel() != 0) {
            fn_803ED774(GetCurrentModel());
        }
    }
}

int LandMine::ScriptTrigger(ScriptParam* param) {
    if (param == 0) {
        return 0;
    }
    mState = param->mState;
    switch (mState) {
    case 1:
    case 3:
        if (mHasModel != 0 && mWaitEfp.mField00 != 0 && atn::EffectManager::instance_ != 0) {
            atn::EffectManager::instance_->GroupClear(this, 0, 1);
        }
        break;
    case 2:
        if (mHasModel != 0 && mWaitEfp.mField00 != 0 && atn::EffectManager::instance_ != 0) {
            atn::EffectManager::instance_->GroupClear(this, 0, 1);
            atn::EffectManager::instance_->mUnkB8 = 1;
            fn_80232B7C(this, 0);
            atn::EffectManager::instance_->PlayEfp(mWaitEfp, &mModel, 1.0f);
            atn::EffectManager::instance_->mUnkB8 = 0;
        }
        break;
    }
    return mState;
}

int LandMine::Slot15(GimmickDamageParam* param) {
    if (param == 0) {
        return 0;
    }
    if (mState == 2) {
        const db::Skill* skill = fn_80219E6C(mSkillId);
        if (skill != 0) {
            lbl_8087F048->Explode(0, skill, lbl_8087F048->GetHitId(), mPosition, mRotation, 6.0f, 0, 30, -1, 2,
                                  1.0f);
            fn_800C344C("SE_DG011_004_2", 1.0f, &mPosition, 0, -1);
            mTimer = 0;
            if (atn::EffectManager::instance_ != 0) {
                atn::EffectManager::instance_->GroupClear(this, 0, 1);
            }
            mState = 3;
        }
    }
    return 0;
}

bool LandMine::Slot22() {
    bool result = false;
    if (mState == 2 && mPoint->mUnk7C != 0) {
        result = true;
    }
    return result;
}

atn::Vector3 LandMine::Slot19() {
    return mColli.GetCenter();
}

atn::Model* LandMine::GetCurrentModel() {
    return &mModel;
}

}  // namespace gmk
