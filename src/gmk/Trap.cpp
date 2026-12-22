#include "gmk/Trap.h"
#include "Config.h"
#include "GameUI.h"
#include "MemoryTag.h"
#include "PlayerManager.h"
#include "atn/Csv.h"
#include "atn/StringUtil.h"

extern "C" int fn_802180A8(const char* name);       // motion number of a motion name
extern "C" void fn_80092F1C(atn::ModelBase* model, const char* name, const char* arg2, float distance);  // add a LOD
extern "C" int fn_8012476C(ConfigKeyInput* input, int action);
extern "C" void fn_8016A814(CharaTask* chara, float damageRate);
extern "C" void fn_8016EB48(CharaTask* chara, int arg1, int arg2, int arg3);

namespace gmk {

Trap* Trap::SetTask(atn::Task* parent, const gs::GimmickPoint* point) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) Trap(parent, point);
    }
    return 0;
}

Trap::~Trap() {}

bool Trap::Query() {
    return !CheckCommonState();
}

bool Trap::Slot5() {
    return mModel.IsLoading() != 0;
}

void Trap::Slot6() {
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
                fn_80092F1C(&mModel, name, 0, distance);
            } else if (strcmp(token, "MOTION") == 0) {
                strcpy(name, csv.GetNextCell());
                int motionNo = fn_802180A8(csv.GetNextCell());
                mModel.LoadMotion(motionNo, name);
            } else if (strcmp(token, "PARENT_NODE") == 0) {
                strcpy(mParentNode, csv.GetNextCell());
            }
        }
    } while (csv.NextLine());
}

void Trap::Slot8() {
    mPosition = mPoint->mPosition;
    mRotation.Set(0.0f, mPoint->mRotationY, 0.0f);
    mDamageRate = 0.01f * mPoint->mFloatParams[0];
    if (GetCurrentModel() != 0) {
        Update(*GetCurrentModel(), 1);
    }
    mState = 1;
}

void Trap::LoopExecute() {
    if (mState == 0) {
        Slot8();
    }
    if (mState == 0 || mState == 1 || mState == 6) {
        return;
    }
    if (mPlayer != 0) {
        const atn::Matrix3x4* mtx = mPlayer->mModel.GetNodeMatrix(mParentNode);
        if (mtx != 0) {
            mPosition = mtx->GetTranslation();
        }
    }
    if (GetCurrentModel() != 0) {
        Update(*GetCurrentModel(), 1);
    }
    switch (mState) {
    case 2:
        if (GetCurrentModel() != 0) {
            fn_803ED5D0(GetCurrentModel());
        }
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            ScriptParam param(3);
            ScriptTrigger(&param);
        }
        break;
    case 3:
        GameUI::instance_->mUnk728 = 1;
        if (GetCurrentModel() != 0) {
            fn_803ED5D0(GetCurrentModel());
        }
        if (fn_8012476C(&Config::instance_->mUnk48C, 0x22) != 0) {
            mTimer--;
        }
        if (mPlayer != 0 && (mPlayer->mStatus.mUnk0C & 0x20) == 0x20) {
            ScriptParam param(5);
            ScriptTrigger(&param);
        } else if (mTimer < 0) {
            ScriptParam param(4);
            ScriptTrigger(&param);
        }
        break;
    case 4:
    case 5:
        if (GetCurrentModel() != 0) {
            fn_803ED5D0(GetCurrentModel());
        }
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            ScriptParam param(6);
            ScriptTrigger(&param);
        }
        break;
    }
}

void Trap::Draw() {
    if (mState == 0 || mState == 1 || mState == 6) {
        return;
    }
    if (GetCurrentModel() != 0) {
        fn_803ED774(GetCurrentModel());
    }
}

int Trap::ScriptTrigger(ScriptParam* param) {
    if (param == 0) {
        return 0;
    }
    switch (param->mState) {
    case 2:
        mPlayer = PlayerManager::instance_->GetHead();
        if (mPlayer != 0) {
            fn_8016A814(mPlayer, mDamageRate);
        }
        mModel.SetMotion(0, 0, 0.0f, 0, 0, 0.1f, 1);
        mModel.mMotionSets[0].mSpeed = 1.0f;
        break;
    case 3:
        mTimer = 30;
        mModel.SetMotion(0, 1, 0.0f, 1, 0, 0.1f, 1);
        mModel.mMotionSets[0].mSpeed = 1.0f;
        break;
    case 4:
        if (mPlayer != 0) {
            fn_8016EB48(mPlayer, 0, 0, 0);
        }
        mModel.SetMotion(0, 2, 0.0f, 0, 0, 0.1f, 1);
        mModel.mMotionSets[0].mSpeed = 1.0f;
        break;
    case 5:
        mModel.SetMotion(0, 2, 0.0f, 0, 0, 0.1f, 1);
        mModel.mMotionSets[0].mSpeed = 1.0f;
        break;
    case 6:
        mPlayer = 0;
        break;
    }
    mState = param->mState;
    return mState;
}

atn::Model* Trap::GetCurrentModel() {
    return &mModel;
}

}  // namespace gmk
