#include "gmk/HealPoint.h"
#include "MemoryTag.h"
#include "PlayerManager.h"
#include "SkillEffect.h"
#include "SkillEffectManager.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"
#include "atn/StringUtil.h"
#include "db/Database.h"

#include <boost/bind.hpp>
#include <stdlib.h>
#include <string.h>

namespace gmk {

HealPoint* HealPoint::SetTask(atn::Task* parent, int id, int no) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) HealPoint(parent, id, no);
    }
    return 0;
}

HealPoint* HealPoint::SetTask(atn::Task* parent, const gs::GimmickPoint* point) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) HealPoint(parent, point);
    }
    return 0;
}

HealPoint::~HealPoint() {}

bool HealPoint::Query() {
    if (CheckCommonState() == 0) {
        fn_803EDB18(&mModel);
        return true;
    }
    return false;
}

void HealPoint::Slot8() {
    Slot9();
    if (GetCurrentModel() != 0) {
        Update(*GetCurrentModel(), 1);
    }
    mColli.SetMatrix(mModel.mUnk008.mMtx);
    mColli.SetFlags(1);
    mUnk560 = 0;
    ScriptParam param(2);
    if (mUnk58 == 1) {
        param.mState = 1;
    }
    ScriptTrigger(&param);
}

void HealPoint::LoopExecute() {
    if (mState == 0) {
        Slot8();
    }
    if (mUnk560 > 0) {
        mUnk560--;
    }
    if (mState == 2 && mUnk55C == 0 && mUnk560 <= 0) {
        StartSkillEffect();
    }
    if (mState == 1 && mUnk55C != 0) {
        StopSkillEffect();
    }
    if (GetCurrentModel() != 0) {
        Update(*GetCurrentModel(), 1);
    }
    mColli.SetMatrix(mModel.mUnk008.mMtx);
}

void HealPoint::Draw() {
    if (GetCurrentModel() != 0) {
        fn_803ED774(GetCurrentModel());
    }
}

bool HealPoint::Slot5() {
    if (mModel.IsLoading()) {
        return true;
    }
    if (mColli.IsLoading()) {
        return true;
    }
    return mUnk54C.IsLoading() != 0;
}

void HealPoint::Slot6() {
    char name[256];
    atn::CsvTab csv(mFile.GetBuffer(), mFile.GetSize());

    do {
        char* token = csv.GetNextCell();
        if (token[0] != ';') {
            if (strcmp(token, "MODEL") == 0) {
                mModel.LoadRequest(csv.GetNextCell(), 0);
                fn_803EC7A0(&mModel, &csv);
            } else if (strcmp(token, "MODEL_LOD") == 0) {
                strcpy(name, csv.GetNextCell());
                float distance = atn::atof(csv.GetNextCell());
                mModel.fn_80092F1C(name, 0, distance);
            } else if (strcmp(token, "COLLI_OBJECT") == 0) {
                mColli.LoadRequest(csv.GetNextCell());
            } else if (strcmp(token, "EFP") == 0) {
                mUnk54C.LoadRequest(csv.GetNextCell());
            } else if (strcmp(token, "PARAM") == 0) {
                mSkill = db::GetSkill(atoi(csv.GetNextCell()));
            }
        }
    } while (csv.NextLine());
}

int HealPoint::ScriptTrigger(ScriptParam* param) {
    if (param == 0) {
        return 0;
    }
    switch (param->mState) {
    case 1:
        atn::EffectManager::instance_->GroupClear(this, 0, 1);
        StopSkillEffect();
        break;
    case 2:
        atn::EffectManager::instance_->SetUnkB8(1);
        atn::EffectManager::instance_->GroupClear(this, 0, 1);
        atn::eff::nbEffGroup(this, 0);
        atn::EffectManager::instance_->PlayEfp(mUnk54C, &mModel, 1.0f);
        atn::EffectManager::instance_->SetUnkB8(0);
        StartSkillEffect();
        break;
    }
    mState = param->mState;
    return mState;
}

bool HealPoint::Slot22() {
    return mState == 2 && !IsFreezeTask();
}

inline void HealPoint::StartSkillEffect() {
    if (Slot22() && mUnk55C == 0) {
        PlayerTask* player = PlayerManager::instance_ != 0 ? PlayerManager::instance_->GetCharaTop() : 0;
        if (player != 0 && mSkill != 0 && SkillEffectManager::instance_ != 0) {
            mUnk55C = SkillEffectManager::instance_->fn_8059B670(
                mSkill, player, player, mPosition, mRotation, 1.0f,
                boost::bind(&HealPoint::fn_8040FAA4, this, _1));
        }
    }
}

inline void HealPoint::StopSkillEffect() {
    mUnk560 = 0;
    if (mUnk55C != 0) {
        mUnk55C->fn_805991E4();
    }
}

void HealPoint::fn_8040FAA4(SkillEffect*) {
    mUnk55C = 0;
    mUnk560 = 5;
}

atn::Model* HealPoint::GetCurrentModel() {
    return &mModel;
}

}  // namespace gmk
