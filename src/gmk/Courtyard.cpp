#include "gmk/Courtyard.h"
#include "Config.h"
#include "MemoryTag.h"
#include "atn/Csv.h"
#include "atn/StringUtil.h"

#include <stdlib.h>
#include <string.h>

extern "C" int fn_802180A8(const char* name);       // motion number of a motion name
extern "C" void fn_80092F1C(atn::ModelBase* model, const char* name, const char* arg2, float distance);  // add a LOD

namespace gmk {

Courtyard* Courtyard::SetTask(atn::Task* parent, int id, int no) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) Courtyard(parent, id, no);
    }
    return 0;
}

Courtyard::~Courtyard() {}

bool Courtyard::Query() {
    if (CheckCommonState() == 0) {
        mState = 1;
        fn_803EDB18(&mModel);
        return true;
    }
    return false;
}

// Inlined twice; the name is descriptive.
inline void Courtyard::SetColliMatrix() {
    atn::ColliObject* colli = &mColli;
    colli->SetMatrix(mModel.mUnk008.mMtx);
    colli = &mColli2;
    colli->SetMatrix(mModel.mUnk008.mMtx);
}

void Courtyard::Slot8() {
    Slot9();
    if (GetCurrentModel() != 0) {
        Update(*GetCurrentModel(), 1);
    }
    SetColliMatrix();

    ScriptParam param(1);
    if (mUnk58 == 1) {
        param.mState = 4;
    }
    ScriptTrigger(&param);
}

void Courtyard::LoopExecute() {
    if (mState == 0) {
        Slot8();
    }
    if (mState == 2) {
        ScriptParam param(3);
        ScriptTrigger(&param);
    }
    if (GetCurrentModel() != 0) {
        Update(*GetCurrentModel(), 1);
    }
    SetColliMatrix();

    switch (mState) {
    case 1:
        if (mModel.GetMotion(1) != 0) {
            if (GetCurrentModel() != 0) {
                fn_803ED5D0(GetCurrentModel());
            }
        }
        break;
    case 3:
        if (GetCurrentModel() != 0) {
            fn_803ED5D0(GetCurrentModel());
        }
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            ScriptParam param(4);
            ScriptTrigger(&param);
        }
        break;
    case 5:
        if (GetCurrentModel() != 0) {
            fn_803ED5D0(GetCurrentModel());
        }
        if (mModel.GetMotionFrame(0) <= 0.0f) {
            ScriptParam param(1);
            ScriptTrigger(&param);
        }
        break;
    }
}

void Courtyard::Draw() {
    if (Config::instance_->mUnk018 != 0) {
        if (GetCurrentModel() != 0) {
            fn_803ED774(GetCurrentModel());
        }
    }
}

bool Courtyard::Slot5() {
    if (mModel.IsLoading()) {
        return true;
    }
    if (mColli.IsLoading() || mColli2.IsLoading()) {
        return true;
    }
    return false;
}

void Courtyard::Slot6() {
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
            }
            if (strcmp(token, "COLLI_OBJECT") == 0) {
                strncpy(name, csv.GetNextCell(), sizeof(name));
                if (atoi(csv.GetNextCell()) == 0) {
                    mColli.LoadRequest(name);
                } else {
                    mColli2.LoadRequest(name);
                }
            }
        }
    } while (csv.NextLine());
}

int Courtyard::ScriptTrigger(ScriptParam* param) {
    if (param == 0) {
        return 0;
    }
    mState = param->mState;
    switch (mState) {
    case 1:
        if (mModel.GetMotion(1) != 0) {
            mModel.SetMotion(0, 1, 1.0f, 1, 0, 0.1f, 1);
            mModel.mMotionSets[0].mSpeed = 1.0f;
        } else {
            mModel.SetMotion(0, 0, 1.0f, 0, 1, 0.1f, 1);
            mModel.mMotionSets[0].mSpeed = 0.0f;
        }
        mColli.SetFlags(1);
        mColli2.ClearFlags(1);
        if (GetCurrentModel() != 0) {
            Update(*GetCurrentModel(), 1);
        }
        if (GetCurrentModel() != 0) {
            fn_803ED5D0(GetCurrentModel());
        }
        break;
    case 2:
    case 3:
        mModel.SetMotion(0, 0, 1.0f, 0, 1, 0.1f, 1);
        mModel.mMotionSets[0].mSpeed = 1.0f;
        mColli.SetFlags(1);
        mColli2.ClearFlags(1);
        break;
    case 4:
        mModel.SetMotion(0, 0, 1.0f, 0, 1, 0.1f, 1);
        mModel.mMotionSets[0].mFrame = mModel.GetMotionEndFrame(0);
        mColli.ClearFlags(1);
        mColli2.SetFlags(1);
        if (GetCurrentModel() != 0) {
            Update(*GetCurrentModel(), 1);
        }
        if (GetCurrentModel() != 0) {
            fn_803ED5D0(GetCurrentModel());
        }
        break;
    case 5:
        mModel.SetMotion(0, 0, 1.0f, 0, 1, 0.1f, 1);
        mModel.mMotionSets[0].mFrame = mModel.GetMotionEndFrame(0);
        mModel.mMotionSets[0].mSpeed = -1.0f;
        mColli.SetFlags(1);
        mColli2.ClearFlags(1);
        break;
    }
    return mState;
}

void Courtyard::Slot26(int state) {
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
        mStateCommand->mUnk58 = 1;
    }
}

atn::Model* Courtyard::GetCurrentModel() {
    return &mModel;
}

}  // namespace gmk
