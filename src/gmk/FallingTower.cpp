#include "gmk/FallingTower.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "MemoryTag.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"
#include "atn/MathUtil.h"
#include "atn/MatrixUtil.h"
#include "atn/StringUtil.h"
#include "db/MapTable.h"

namespace gmk {

FallingTower* FallingTower::SetTask(atn::Task* parent, int id, int no) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) FallingTower(parent, id, no);
    }
    return 0;
}

FallingTower::FallingTower(atn::Task* parent, int id, int no)
    : GimmickCommon(parent, id, no),
      mModel(8, 0x20),
      mUnk558(0),
      mUnk55C(0),
      mUnk560(0),
      mUnk564(0),
      mUnk588(1.0f),
      mUnk5CC(0.0f),
      mUnk5D0(0.0f),
      mUnk5D4(0.0f),
      mUnk5D8(mUnk594[0]),
      mUnk5DC(mUnk594[0]) {
    mState = 0;
}

FallingTower::~FallingTower() {}

bool FallingTower::Query() {
    if (CheckCommonState() == 0) {
        ApplyLightMap(&mModel);
        return true;
    }
    return false;
}

void FallingTower::LoopExecute() {
    if (mState == 0) {
        Slot8();
    } else if (mState == 2) {
        ScriptParam param(3);
        ScriptTrigger(&param);
    }
    if (GetCurrentModel() != 0) {
        Update(*GetCurrentModel(), 1);
    }

    switch (mState) {
    case 3:
        if (GetCurrentModel() != 0) {
            UpdateMotion(GetCurrentModel());
        }
        if (mUnk558 >= mUnk560) {
            ScriptParam param(4);
            ScriptTrigger(&param);
        }
        mUnk558++;
        break;
    case 4:
        if (GetCurrentModel() != 0) {
            UpdateMotion(GetCurrentModel());
        }
        if (mUnk55C >= mUnk564) {
            ScriptParam param(5);
            ScriptTrigger(&param);
        }
        mUnk55C++;
        break;
    }

    fn_8041044C();
}

void FallingTower::Draw() {
    if (GetCurrentModel() != 0) {
        DrawModel(GetCurrentModel());
    }
}

bool FallingTower::Slot5() {
    bool isLoading = false;
    if (mModel.IsLoading() || mColli.IsLoading() || mUnk54C.IsLoading()) {
        isLoading = true;
    }
    return isLoading;
}

void FallingTower::Slot6() {
    atn::CsvTab csv(mFile.GetBuffer(), mFile.GetSize());

    do {
        char* token = csv.GetNextCell();
        if (token[0] == ';') {
            continue;
        }
        if (strcmp(token, "MODEL") == 0) {
            mModel.LoadRequest(csv.GetNextCell(), 0);
            ReadModelAttributes(&mModel, &csv);
        } else if (strcmp(token, "MOTION") == 0) {
            char name[256];
            strcpy(name, csv.GetNextCell());
            int motionNo = db::GetMotionIdFromMotionName(csv.GetNextCell());
            mModel.LoadMotion(motionNo, name);
        } else if (strcmp(token, "COLLI_OBJECT") == 0) {
            mColli.LoadRequest(csv.GetNextCell());
        } else if (strcmp(token, "EFP") == 0) {
            mUnk54C.LoadRequest(csv.GetNextCell());
        } else if (strcmp(token, "SPLASH") == 0) {
            mUnk560 = atoi(csv.GetNextCell());
            mUnk564 = atoi(csv.GetNextCell());
        } else if (strcmp(token, "MATALPHA") == 0) {
            mUnk568 = csv.GetNextCell();
            mUnk588 = atn::atof(csv.GetNextCell());
        } else if (strcmp(token, "WAVE") == 0) {
            int idx0 = atn::atoi(csv.GetNextCell());
            int idx1 = atn::atoi(csv.GetNextCell());
            if (idx1 >= 0 && idx1 < 2) {
                mUnk594[idx0][idx1].mUnk00 = atn::atof(csv.GetNextCell());
                mUnk594[idx0][idx1].mUnk04 = atn::atof(csv.GetNextCell());
                mUnk594[idx0][idx1].mUnk08 = atn::math::DegreeToRadian(atn::atof(csv.GetNextCell()));
            }
        } else if (strcmp(token, "WAVEBLEND") == 0) {
            int idx = atn::atoi(csv.GetNextCell());
            mUnk58C[idx] = atn::atof(csv.GetNextCell());
        }
    } while (csv.NextLine());
}

void FallingTower::Slot8() {
    Slot9();
    if (GetCurrentModel() != 0) {
        Update(*GetCurrentModel(), 1);
    }
    mColli.SetMatrix(mModel.mUnk008.mMtx);
    ScriptParam param(1);
    ScriptTrigger(&param);
}

// Blends from one wave to the other. The name is descriptive.
void FallingTower::ChangeWave(int from, int to) {
    mUnk5D4 = mUnk58C[from] / 30.0f;
    mUnk5D8 = mUnk594[to];
    mUnk5DC = mUnk594[from];
    mUnk5D0 = mUnk5CC;
}

inline float FallingTower::Unk594::Calc(float time) const {
    float angle = atn::NormalizeAngle(mUnk04 * time + mUnk08);
    return mUnk00 * sinf(angle);
}

void FallingTower::fn_8041044C() {
    int nodes[2];
    nodes[0] = mModel.GetNodeNoByName("joint1", 0);
    nodes[1] = mModel.GetNodeNoByName("joint2", 0);

    float heights[2];
    for (int i = 0; i < 2; i++) {
        float a = mUnk5D8->Calc(mUnk5CC);
        float b = mUnk5DC->Calc(mUnk5CC);
        float rate = atn::Clamp((mUnk5CC - mUnk5D0) / mUnk5D4, 0.0f, 1.0f);
        heights[i] = atn::Lerp(b, a, rate);
    }

    for (int i = 0; i < 2; i++) {
        if (nodes[i] > -1) {
            atn::Matrix3x4& mtx = mModel.mUnk008.mNodeMtx[nodes[i]];
            mtx = atn::TransMatrix(atn::Vector3(0.0f, heights[i], 0.0f));
            mtx.PreMultiply(mModel.mUnk008.mMtx);
        }
    }

    mUnk5CC += 1.0f / 30.0f;
}

int FallingTower::ScriptTrigger(ScriptParam* param) {
    if (param == 0) {
        return 0;
    }

    switch (param->mState) {
    case 1:
        mUnk558 = 0;
        mUnk55C = 0;
        mUnk5CC = 0.0f;
        mUnk5D4 = 1.0f;
        mUnk5D0 = 0.0f;
        mUnk5D8 = mUnk594[0];
        mUnk5DC = mUnk594[0];
        mModel.SetMotion(0, 0, 1.0f, 0, 1, 0.1f, 1);
        if (GetCurrentModel() != 0) {
            Update(*GetCurrentModel(), 1);
        }
        mColli.SetMatrix(mModel.mUnk008.mMtx);
        if (GetCurrentModel() != 0) {
            UpdateMotion(GetCurrentModel());
        }
        mColli.ClearFlags(1);
        break;
    case 3:
        mModel.SetMotion(0, 0, 0.0f, 0, 1, 0.1f, 1);
        atn::EffectManager::instance_->PlayEfp(mUnk54C, &mModel, 1.0f);
        mColli.ClearFlags(1);
        break;
    case 4:
        ChangeWave(0, 1);
        mColli.SetFlags(1);
        break;
    case 5:
        ChangeWave(1, 0);
        mModel.SetMotionFrame(0, mModel.GetMotionEndFrame(0));
        if (GetCurrentModel() != 0) {
            Update(*GetCurrentModel(), 1);
        }
        if (GetCurrentModel() != 0) {
            UpdateMotion(GetCurrentModel());
        }
        mColli.SetFlags(1);
        break;
    }

    mState = param->mState;
    return mState;
}

void FallingTower::Slot26(int state) {
    ScriptParam param;
    switch (state) {
    case 0:
    case 1:
        param.mState = 1;
        ScriptTrigger(&param);
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        param.mState = 5;
        ScriptTrigger(&param);
        break;
    }

    if (mStateCommand != 0) {
        mStateCommand->mUnk58 = 1;
    }
}

atn::Model* FallingTower::GetCurrentModel() {
    return &mModel;
}

}  // namespace gmk
