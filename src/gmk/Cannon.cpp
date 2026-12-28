#include "gmk/Cannon.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "MemoryTag.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"
#include "atn/MindowsFolder.h"
#include "atn/SE.h"
#include "db/MapTable.h"

namespace gmk {

Cannon* Cannon::SetTask(atn::Task* parent, int id, int no) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) Cannon(parent, id, no);
    }
    return 0;
}

Cannon::Cannon(atn::Task* parent, int id, int no)
    : GimmickCommon(parent, id, no),
      mModel(8, 0x20),
      mModelCrush(8, 0x20),
      mShootWait(-1),
      mShootWaitRand(0),
      mShootTimer(0),
      mUnk918(30),
      mUnk91C(0.5f),
      mUnk920(100.0f),
      mWindDirection(0.3f, 0.0f, 0.0f) {
    mState = 0;
}

Cannon::~Cannon() {}

bool Cannon::Query() {
    if (CheckCommonState() == 0) {
        ApplyLightMap(&mModel);
        ApplyLightMap(&mModelCrush);
        return true;
    }
    return false;
}

void Cannon::LoopExecute() {
    Update(mModel, 1);
    Update(mModelCrush, 1);
    if (mState == 0) {
        atn::EffectManager::instance_->GroupClear(this, 1, 1);
        Start();
    } else if (mState == 2) {
        atn::EffectManager::instance_->GroupClear(this, 1, 1);
        ScriptParam param(3);
        if (mId % 1000 != 0) {
            param.mState = 4;
        }
        ScriptTrigger(&param);
        Update(mModel, 1);
        Update(mModelCrush, 1);
    }
    switch (mState) {
    case 3:
        if (GetCurrentModel() != 0) {
            UpdateMotion(GetCurrentModel());
        }
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            ScriptParam param(4);
            ScriptTrigger(&param);
        }
        break;
    case 4:
        if (mShootTimer > 0) {
            mShootTimer--;
            if (mShootTimer <= 0) {
                ScriptParam param(5);
                ScriptTrigger(&param);
            }
        }
        break;
    case 5:
        if (GetCurrentModel() != 0) {
            UpdateMotion(GetCurrentModel());
        }
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            ScriptParam param(4);
            ScriptTrigger(&param);
        }
        break;
    case 6: {
        ScriptParam param(7);
        ScriptTrigger(&param);
        break;
    }
    }
}

void Cannon::Draw() {
    if (GetCurrentModel() != 0) {
        DrawModel(GetCurrentModel());
    }
}

bool Cannon::IsLoadingResource() {
    bool isLoading = false;
    if (mModel.IsLoading() || mModelCrush.IsLoading()) {
        isLoading = true;
    }
    if (mEfpShoot.IsLoading() || mEfpCrush.IsLoading()) {
        isLoading = true;
    }
    return isLoading;
}

void Cannon::ParseFile() {
    atn::CsvTab csv(mFile.GetBuffer(), mFile.GetSize());
    do {
        const char* token = csv.GetNextCell();
        if (token[0] == ';') {
            continue;
        }
        char name[256];
        if (strcmp(token, "MODEL") == 0) {
            if (mLocData != 0) {
                csv.GetNextCell();
            }
            mModel.LoadRequest(csv.GetNextCell(), 0);
        } else if (strcmp(token, "MODEL_CRUSH") == 0) {
            mModelCrush.LoadRequest(csv.GetNextCell(), 0);
        } else if (strcmp(token, "MOTION") == 0) {
            strcpy(name, csv.GetNextCell());
            mModel.LoadMotion(db::GetMotionIdFromMotionName(csv.GetNextCell()), name);
        } else if (strcmp(token, "EFP_SHOOT") == 0) {
            if (mLocData != 0) {
                csv.GetNextCell();
            }
            mEfpShoot.LoadRequest(csv.GetNextCell());
        } else if (strcmp(token, "EFP_CRUSH") == 0) {
            mEfpCrush.LoadRequest(csv.GetNextCell());
        } else if (strcmp(token, "PARAM") == 0) {
            mShootWait = atoi(csv.GetNextCell());
            mShootWaitRand = atoi(csv.GetNextCell());
        } else if (strcmp(token, "SE_PARAM") == 0) {
            mSeStart = csv.GetNextCell();
            mSeShoot = csv.GetNextCell();
            mSeCrush = csv.GetNextCell();
        }
    } while (csv.NextLine());
}

void Cannon::Start() {
    ClearCommands();
    Update(mModel, 1);
    Update(mModelCrush, 1);
    ScriptParam param(1);
    if (mLocData == 1) {
        param.mState = 4;
    } else if (mLocData == 2) {
        param.mState = 7;
    }
    ScriptTrigger(&param);
}

int Cannon::ScriptTrigger(ScriptParam* param) {
    if (param == 0) {
        return 0;
    }
    switch (param->mState) {
    case 1:
        mModel.SetMotion(0, 0, 1.0f, 0, 1, 0.1f, 1);
        UpdateMotion(&mModel);
        mModel.SetMotionFrame(0, 0.0f);
        break;
    case 3:
        mModel.SetMotion(0, 0, 0.0f, 0, 1, 0.1f, 1);
        atn::SE::Play(mSeStart.c_str(), mPosition, 1.0f, 0, -1);
        break;
    case 4:
        mShootTimer = mShootWait;
        if (mShootWaitRand > 0) {
            mShootTimer += rand() % mShootWaitRand - mShootWaitRand / 2;
        }
        break;
    case 5:
        if (mLocData != 0) {
            mModel.SetMotion(0, 2, 0.0f, 0, 1, 0.1f, 1);
        } else {
            mModel.SetMotion(0, 1, 0.0f, 0, 1, 0.1f, 1);
        }
        atn::EffectManager::instance_->GroupClear(this, 1, 1);
        atn::eff::nbEffGroup(this, 1);
        atn::EffectManager::instance_->PlayEfp(mEfpShoot, &mModel, 1.0f);
        atn::EffectManager::instance_->GroupSetSpeed(this, 1, &mWindDirection);
        atn::SE::Play(mSeShoot.c_str(), mPosition, 1.0f, 0, -1);
        break;
    case 6:
        atn::EffectManager::instance_->SetKind(1);
        atn::EffectManager::instance_->GroupClear(this, 1, 1);
        atn::eff::nbEffGroup(this, 1);
        atn::EffectManager::instance_->PlayEfp(mEfpCrush, &mModelCrush, 1.0f);
        atn::EffectManager::instance_->SetKind(0);
        atn::SE::Play(mSeCrush.c_str(), mPosition, 1.0f, 0, -1);
        break;
    case 7:
        if (mState != 6) {
            atn::EffectManager::instance_->SetKind(1);
            atn::EffectManager::instance_->GroupClear(this, 1, 1);
            atn::eff::nbEffGroup(this, 1);
            atn::EffectManager::instance_->PlayEfp(mEfpCrush, &mModelCrush, 1.0f);
            atn::EffectManager::instance_->SetKind(0);
        }
        break;
    }
    mState = param->mState;
    return 1;
}

void Cannon::SetGimmickState(int state) {
    ScriptParam param(4);
    switch (state) {
    case 0:
    case 1:
    case 2:
        param.mState = 1;
        break;
    case 3:
    case 4:
    case 5:
        param.mState = 4;
        break;
    case 6:
    case 7:
        param.mState = 7;
        break;
    }
    ScriptTrigger(&param);
    if (mStateCommand != 0) {
        mStateCommand->mForceFrame = 1;
    }
}

void Cannon::SetMindows(atn::MindowsFolder* folder) {
    char name[32];
    MakeNameKey(name);
    atn::MindowsFolder* child = mFolder.CreateFolder(folder, name);
    child->AddInt("state", &mState, 0, 99, 1, 0, 0);
    child->AddVector3("pos", &mPosition, -9999.0f, 9999.0f, 0.25f, 0, 0);
    child->AddVector3Radian("rot", &mRotation, -M_PI, M_PI, M_PI / 60.0f, 0, 0);
    child->AddVector3("scl", &mScale, -9999.0f, 9999.0f, 0.25f, 0, 0);
    child->AddBool("isShow", &mVisible, 0, 0);
    child->AddInt("shootWait", &mShootWait, -1, 9999, 1, 0, 0);
    child->AddInt("shootWaitRand", &mShootWaitRand, 0, 9999, 1, 0, 0);
    child->AddVector3("windDirection", &mWindDirection, -9999.0f, 9999.0f, 1.0f, 0, 0);
}

atn::Model* Cannon::GetCurrentModel() {
    if (mState < 6) {
        return &mModel;
    }
    return &mModelCrush;
}

}  // namespace gmk
