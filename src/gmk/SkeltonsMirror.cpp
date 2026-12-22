#include "gmk/SkeltonsMirror.h"
#include "MemoryTag.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"
#include "atn/StringUtil.h"

#include <string.h>

extern "C" void fn_80092F1C(atn::ModelBase* model, const char* name, const char* arg2, float distance);  // add a LOD

namespace gmk {

SkeltonsMirror* SkeltonsMirror::SetTask(atn::Task* parent, const gs::GimmickPoint* point) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) SkeltonsMirror(parent, point);
    }
    return 0;
}

SkeltonsMirror::~SkeltonsMirror() {}

bool SkeltonsMirror::Slot5() {
    if (mModel.IsLoading() || mColli.IsLoading() || mEfp.IsLoading()) {
        return true;
    }
    return false;
}

void SkeltonsMirror::Slot6() {
    char name[256];
    atn::CsvTab csv(mFile.GetBuffer(), mFile.GetSize());

    do {
        char* token = csv.GetNextCell();
        if (token[0] != ';') {
            if (strcmp(token, "MODEL") == 0) {
                mModel.LoadRequest(csv.GetNextCell(), 0);
            } else if (strcmp(token, "MODEL_LOD") == 0) {
                strcpy(name, csv.GetNextCell());
                float distance = atn::atof(csv.GetNextCell());
                fn_80092F1C(&mModel, name, 0, distance);
            } else if (strcmp(token, "COLLI_OBJECT") == 0) {
                mColli.LoadRequest(csv.GetNextCell());
            } else if (strcmp(token, "EFP") == 0) {
                mEfp.LoadRequest(csv.GetNextCell());
            }
        }
    } while (csv.NextLine());
}

void SkeltonsMirror::Slot7() {
    atn::CsvTab csv(mFile.GetBuffer(), mFile.GetSize());

    do {
        csv.GetNextCell();
    } while (csv.NextLine());
}

bool SkeltonsMirror::Query() {
    return !CheckCommonState();
}

void SkeltonsMirror::Slot8() {
    mPosition = mPoint->mPosition;
    mRotation.Set(0.0f, mPoint->mRotationY, 0.0f);
    if (GetCurrentModel() != 0) {
        Update(*GetCurrentModel(), 1);
    }
    mState = 1;
    atn::ColliObject* colli = &mColli;
    colli->SetMatrix(mModel.mUnk008.mMtx);
    mColli.ClearFlags(1);
}

void SkeltonsMirror::LoopExecute() {
    if (mState == 0) {
        Slot8();
    }
    if ((unsigned int)mState > 2) {
        if (GetCurrentModel() != 0) {
            Update(*GetCurrentModel(), 1);
        }
    }
}

void SkeltonsMirror::Draw() {
    if ((unsigned int)mState > 2) {
        mModel.DrawRegister();
    }
}

int SkeltonsMirror::ScriptTrigger(ScriptParam* param) {
    if (param == 0) {
        return 0;
    }
    switch (param->mState) {
    case 1:
        atn::EffectManager::instance_->GroupClear(this, 1, 0);
        mColli.ClearFlags(1);
        break;
    case 2:
        mColli.ClearFlags(1);
        atn::EffectManager::instance_->GroupClear(this, 1, 0);
        break;
    case 3:
        fn_80232B7C(this, 1);
        mColli.SetFlags(1);
        break;
    case 4:
        fn_80232B7C(this, 1);
        atn::EffectManager::instance_->PlayEfp(mEfp, &mModel, 1.0f);
        break;
    }
    mState = param->mState;
    return mState;
}

bool SkeltonsMirror::Slot22() {
    bool result = false;
    switch (mState) {
    case 2:
    case 3:
    case 4:
        if (mPoint->mUnk7C != 0) {
            result = true;
        }
        break;
    }
    return result;
}

atn::Model* SkeltonsMirror::GetCurrentModel() {
    return &mModel;
}

}  // namespace gmk
