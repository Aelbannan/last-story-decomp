#include "gmk/DoorSeal.h"
#include "Config.h"
#include "MemoryTag.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"
#include "db/MapTable.h"

#include <string.h>

namespace gmk {

DoorSeal* DoorSeal::SetTask(atn::Task* parent, int id, int no) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) DoorSeal(parent, id, no);
    }
    return 0;
}

DoorSeal::~DoorSeal() {}

bool DoorSeal::Query() {
    if (CheckCommonState() == 0) {
        mState = 1;
        mModel.mAttributes &= ~atn::ModelBase::ATTRIBUTE_COVERAGE_RECEIVER;
        mModel.mAttributes &= ~atn::ModelBase::ATTRIBUTE_SHADOW_RECEIVER;
        mModel.mAttributes |= 0x100000;
        mModelAfter.mAttributes &= ~atn::ModelBase::ATTRIBUTE_COVERAGE_RECEIVER;
        mModelAfter.mAttributes &= ~atn::ModelBase::ATTRIBUTE_SHADOW_RECEIVER;
        mModelAfter.mAttributes |= 0x100000;
        ApplyLightMap(&mModel);
        ApplyLightMap(&mModelAfter);
        return true;
    }
    return false;
}

void DoorSeal::Start() {
    ClearCommands();
    if (GetCurrentModel() != 0) {
        Update(*GetCurrentModel(), 1);
    }
    mColli.SetMatrix(mModel.mPose.mMtx);

    ScriptParam param(1);
    if (mLocData == 1) {
        param.mState = 4;
    }
    ScriptTrigger(&param);
}

void DoorSeal::LoopExecute() {
    if (mState == 0) {
        Start();
    }
    if (mState == 2) {
        ScriptParam param(3);
        ScriptTrigger(&param);
    }
    if (GetCurrentModel() != 0) {
        Update(*GetCurrentModel(), 1);
    }
    mColli.SetMatrix(mModel.mPose.mMtx);

    switch (mState) {
    case 3:
        if (GetCurrentModel() != 0) {
            UpdateMotion(GetCurrentModel());
        }
        if (mModelAfter.GetMotionFrame(0) >= mModelAfter.GetMotionEndFrame(0)) {
            ScriptParam param(4);
            ScriptTrigger(&param);
        }
        break;
    case 5:
        if (GetCurrentModel() != 0) {
            UpdateMotion(GetCurrentModel());
        }
        if (mModelAfter.GetMotionFrame(0) <= 0.0f) {
            ScriptParam param(1);
            ScriptTrigger(&param);
        }
        break;
    }
}

void DoorSeal::Draw() {
    if (Config::instance_->mDrawMap != 0) {
        if (GetCurrentModel() != 0) {
            DrawModel(GetCurrentModel());
        }
    }
}

bool DoorSeal::IsLoadingResource() {
    if (mModel.IsLoading() || mModelAfter.IsLoading()) {
        return true;
    }
    if (mColli.IsLoading()) {
        return true;
    }
    return mEfp.IsLoading() != 0;
}

void DoorSeal::ParseFile() {
    atn::CsvTab csv(mFile.GetBuffer(), mFile.GetSize());
    do {
        char* token = csv.GetNextCell();
        if (token[0] == ';') {
            continue;
        }
        if (strcmp(token, "MODEL_BEFORE") == 0) {
            mModel.LoadRequest(csv.GetNextCell(), 0);
            ReadModelAttributes(&mModel, &csv);
        } else if (strcmp(token, "MODEL_AFTER") == 0) {
            mModelAfter.LoadRequest(csv.GetNextCell(), 0);
            ReadModelAttributes(&mModelAfter, &csv);
        } else if (strcmp(token, "MOTION") == 0) {
            char name[256];
            strcpy(name, csv.GetNextCell());
            int motionNo = db::GetMotionIdFromMotionName(csv.GetNextCell());
            mModelAfter.LoadMotion(motionNo, name);
        } else if (strcmp(token, "COLLI_OBJECT") == 0) {
            mColli.LoadRequest(csv.GetNextCell());
        } else if (strcmp(token, "EFP") == 0) {
            mEfp.LoadRequest(csv.GetNextCell());
        }
    } while (csv.NextLine());
}

int DoorSeal::ScriptTrigger(ScriptParam* param) {
    if (param == 0) {
        return 0;
    }
    mState = param->mState;
    switch (mState) {
    case 1:
        mModelAfter.SetMotion(0, 0, 1.0f, 0, 1, 0.1f, 1);
        Update(mModel, 1);
        Update(mModelAfter, 1);
        mColli.SetFlags(1);
        atn::EffectManager::instance_->GroupClear(this, 0, 1);
        atn::eff::nbEffGroup(this, 0);
        atn::EffectManager::instance_->PlayEfp(mEfp, &mModel, 1.0f);
        break;
    case 2:
    case 3:
        mModelAfter.SetMotion(0, 0, 1.0f, 0, 1, 0.1f, 1);
        mModelAfter.SetMotionSpeed(0, 1.0f);
        mColli.SetFlags(1);
        atn::EffectManager::instance_->GroupClear(this, 0, 1);
        break;
    case 4:
        mModelAfter.SetMotion(0, 0, 1.0f, 0, 1, 0.1f, 1);
        mModelAfter.SetMotionFrame(0, mModelAfter.GetMotionEndFrame(0));
        mColli.ClearFlags(1);
        atn::EffectManager::instance_->GroupClear(this, 0, 1);
        if (GetCurrentModel() != 0) {
            Update(*GetCurrentModel(), 1);
        }
        if (GetCurrentModel() != 0) {
            UpdateMotion(GetCurrentModel());
        }
        break;
    case 5:
        mModelAfter.SetMotion(0, 0, 1.0f, 0, 1, 0.1f, 1);
        mModelAfter.SetMotionFrame(0, mModelAfter.GetMotionEndFrame(0));
        mModelAfter.SetMotionSpeed(0, -1.0f);
        mColli.SetFlags(1);
        atn::EffectManager::instance_->GroupClear(this, 0, 1);
        break;
    }
    return mState;
}

void DoorSeal::SetGimmickState(int state) {
    switch (state) {
    case 1:
    case 5:
        state = 1;
        break;
    case 2:
    case 3:
    case 4:
        state = 4;
        break;
    }

    ScriptParam param(state);
    ScriptTrigger(&param);
    if (mStateCommand != 0) {
        mStateCommand->mForceFrame = 1;
    }
}

atn::Model* DoorSeal::GetCurrentModel() {
    if (mState == 1) {
        return &mModel;
    }
    return &mModelAfter;
}

} // namespace gmk
