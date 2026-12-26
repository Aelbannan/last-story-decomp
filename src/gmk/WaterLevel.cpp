#include "gmk/WaterLevel.h"
#include "Config.h"
#include "MemoryTag.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"
#include "atn/Frustum.h"
#include "atn/MatrixUtil.h"
#include "atn/MindowsFolder.h"
#include "atn/RenderManager.h"
#include "atn/Scene.h"
#include "atn/StringUtil.h"
#include "db/MapTable.h"

#include <float.h>
#include <math.h>
#include <string.h>

namespace gmk {

WaterLevel* WaterLevel::SetTask(atn::Task* parent, int id, int no) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) WaterLevel(parent, id, no);
    }
    return 0;
}

WaterLevel::~WaterLevel() {}

bool WaterLevel::Query() {
    if (CheckCommonState() == 0) {
        fn_803EDB18(&mModel);
        mColli.SetOwner(this);
        mColli.SetAttributeId(26);
        return true;
    }
    return false;
}

void WaterLevel::Slot8() {
    Slot9();
    if (GetCurrentModel() != 0) {
        Update(*GetCurrentModel(), 1);
    }
    mUnk4C4 = mPosition;
    ScriptParam param(1);
    ScriptTrigger(&param);
}

void WaterLevel::LoopExecute() {
    if (mState == 0) {
        Slot8();
    }
    if (GetCurrentModel() != 0) {
        fn_803ED5D0(GetCurrentModel());
    }
    if (GetCurrentModel() != 0) {
        Update(*GetCurrentModel(), 1);
    }

    UpdateColli();

    if (mUnk878 != 0 && mUnk87C != -1) {
        atn::Scene* scene = atn::RenderManager::GetInstance()->fn_800C122C(mModel.fn_80094F98());
        if (scene != 0) {
            atn::Plane2 plane;
            plane.mNormal = mUnk880;
            plane.mDistance = mUnk88C;
            const atn::Matrix3x4* nodeMtx = mModel.GetNodeMatrix(mUnk87C);
            atn::Matrix3x4 invTrans = atn::GetInverse(*nodeMtx);
            invTrans.fn_80551E98();
            if (!(atn::fn_80011220(plane.mNormal.GetSquareLength()) < FLT_EPSILON)) {
                plane.mNormal.fn_800F7FF0();
            }
            plane.mNormal.fn_80011410(invTrans);
            if (!(atn::fn_80011220(plane.mNormal.GetSquareLength()) < FLT_EPSILON)) {
                plane.mNormal.fn_800F7FF0();
            }
            atn::Vector3 trans = nodeMtx->GetTranslation();
            plane.mDistance = -plane.mNormal.fn_801A03E8(trans);
            scene->mReflect = 0;
            scene->fn_800C2C20(plane);
        }
    }
}

void WaterLevel::Draw() {
    if (Config::instance_->mUnk018 != 0) {
        if (GetCurrentModel() != 0) {
            fn_803ED774(GetCurrentModel());
        }
    }
}

bool WaterLevel::Slot5() {
    if (mModel.IsLoading()) {
        return true;
    }
    return mUnk86C.IsLoading() != 0;
}

void WaterLevel::Slot6() {
    atn::CsvTab csv(mFile.GetBuffer(), mFile.GetSize());
    char* token;
    char name[256];
    do {
        token = csv.GetNextCell();
        if (token[0] != ';') {
            if (strcmp(token, "MODEL") == 0) {
                mModel.LoadRequest(csv.GetNextCell(), 0);
                fn_803EC7A0(&mModel, &csv);
            } else if (strcmp(token, "MODEL_LOD") == 0) {
                strcpy(name, csv.GetNextCell());
                mModel.fn_80092F1C(name, 0, atn::atof(csv.GetNextCell()));
            } else if (strcmp(token, "EFP") == 0) {
                mUnk86C.LoadRequest(csv.GetNextCell());
            } else if (strcmp(token, "MOTION") == 0) {
                strcpy(name, csv.GetNextCell());
                mModel.LoadMotion(db::GetMotionIdFromMotionName(csv.GetNextCell()), name);
            }
        }
    } while (csv.NextLine());
}

void WaterLevel::Slot7() {
    atn::CsvTab csv(mFile.GetBuffer(), mFile.GetSize());
    char* token;
    do {
        token = csv.GetNextCell();
        if (token[0] != ';') {
            if (strcmp(token, "COLLI_BOX") == 0) {
                mUnk848 = atn::atof(csv.GetNextCell());
                mUnk84C = atn::atof(csv.GetNextCell());
                mUnk850 = atn::atof(csv.GetNextCell());
                mUnk854 = atn::atof(csv.GetNextCell());
                mUnk858 = atn::atof(csv.GetNextCell());
                mUnk85C = atn::atof(csv.GetNextCell());
                mUnk860.x = atn::atof(csv.GetNextCell());
                mUnk860.y = atn::atof(csv.GetNextCell());
                mUnk860.z = atn::atof(csv.GetNextCell());
            } else if (strcmp(token, "REFLECT_PLANE") == 0) {
                mUnk878 = 1;
                mUnk880.x = atn::atof(csv.GetNextCell());
                mUnk880.y = atn::atof(csv.GetNextCell());
                mUnk880.z = atn::atof(csv.GetNextCell());
                mUnk88C = atn::atof(csv.GetNextCell());
                mUnk87C = mModel.GetNodeNoByName(csv.GetNextCell(), 0);
            }
        }
    } while (csv.NextLine());
}

int WaterLevel::ScriptTrigger(ScriptParam* param) {
    if (param == 0) {
        return 0;
    }
    mState = param->mState;
    if (mState < 0 || mState > 3) {
        mState = 0;
    }
    if (mState == 2) {
        mModel.SetUnk34C(1);
        mModel.SetUnk20(0, 1.0f);
        mModel.SetMotionSpeed(0, 1.0f);
        mModel.SetMotion(0, 0, 0.0f, 0, 0, 0.1f, 1);
        atn::EffectManager::instance_->PlayEfp(mUnk86C, &mModel, 1.0f);
    }
    return mState;
}

void WaterLevel::Slot26(int state) {
    ScriptParam param(state);
    ScriptTrigger(&param);
}

void WaterLevel::Slot25(atn::MindowsFolder* parent) {
    char name[32];
    MakeNameKey(name);
    atn::MindowsFolder* folder = mFolder.CreateFolder(parent, name);
    folder->AddInt("state", &mState, 0, 99, 1, 0, 0);
    folder->AddVector3("pos", &mPosition, -9999.0f, 9999.0f, 0.25f, 0, 0);
    folder->AddVector3Radian("rot", &mRotation, -(float)M_PI, (float)M_PI, (float)M_PI / 60.0f, 0, 0);
    folder->AddVector3("scl", &mScale, -9999.0f, 9999.0f, 0.25f, 0, 0);
    folder->AddBool("isShow", &mVisible, 0, 0);
    folder->AddInt("locData", &mUnk58, 0, 99, 1, 0, 0);
    mMotionCommand.fn_803F11F8(folder);
}

atn::Model* WaterLevel::GetCurrentModel() {
    return &mModel;
}

}  // namespace gmk
