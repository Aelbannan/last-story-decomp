#include "gmk/SwingObject.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

#include "Config.h"
#include "GameTask.h"
#include "MemoryTag.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"
#include "atn/LocatorFile.h"
#include "atn/MatrixUtil.h"
#include "atn/Mindows.h"
#include "atn/MindowsFolder.h"
#include "atn/RenderManager.h"
#include "atn/Crc.h"
#include "atn/StringUtil.h"
#include "boost/bind.hpp"

extern const atn::Vector3 lbl_807C7030;  // (0, 0, 0)

namespace gmk {

// Path of the file of a gimmick. Inlined in 0x803FFD10, the name is descriptive.
const char* GetFileName(int id) {
    static char buffer[256];
    sprintf(buffer, "/database/gimmick/gm%03d_%03d.gmk\0", id / 1000, id % 1000);
    return buffer;
}

// Constants of these helpers come before those of the constructor, so they are normal functions in front of it. Update
// is only inlined by the compiler if it is made of two parts.
// Both are inlined in 0x803FEF78, the names are descriptive.
void RotateAxis(atn::Matrix3x4& matrix, int axis, float angle) {
    switch (axis) {
    case 0:
        matrix.RotateX(angle);
        break;
    case 1:
        matrix.fn_80149624(angle);
        break;
    case 2:
        matrix.fn_80144ED4(angle);
        break;
    case 3:
        matrix.RotateX(-angle);
        break;
    case 4:
        matrix.fn_80149624(-angle);
        break;
    case 5:
        matrix.fn_80144ED4(-angle);
        break;
    }
}

atn::Matrix3x4 MakeAxisRotation(int axis, float angle) {
    switch (axis) {
    case 0:
        return atn::RotMatrix('x', angle);
    case 1:
        return atn::RotMatrix('y', angle);
    case 2:
        return atn::RotMatrix('z', angle);
    case 3:
        return atn::RotMatrix('x', -angle);
    case 4:
        return atn::RotMatrix('y', -angle);
    case 5:
        return atn::RotMatrix('z', -angle);
    }
    return atn::Matrix3x4::fn_80551E54();
}

// The two parts of Update, the names are descriptive.
void SwingObject::Work::UpdateAngles(const Swing& swing) {
    float range = swing.mDegreeMax - swing.mDegreeMin;
    float degree = range / mUnk0C * (swing.mWindPower + mUnk10);
    if (swing.mWindPower + mUnk10 > mUnk0C) {
        degree = range;
    }
    mUnk18 = atn::math::DegreeToRadian((swing.mDegreeMin + degree) / (100.0f / swing.mMiddleBottom)) *
             sinf(mTime + swing.mNodeTimeLag);
    mUnk1C = atn::math::DegreeToRadian((swing.mDegreeMin + degree) * sinf(mTime));
    mUnk20 = swing.mTwistPower * atn::math::DegreeToRadian((swing.mDegreeMin + degree) * sinf(mTime + mUnk14));
    mUnk30 = (swing.mWindPower + mUnk10) * atn::math::DegreeToRadian(swing.mDegreeMax / 20.0f);
    if (mUnk30 >= atn::math::DegreeToRadian(90.0f)) {
        mUnk30 = mUnk0C * atn::math::DegreeToRadian(2.0f);
    }
}

void SwingObject::Work::UpdateWind(const Swing& swing) {
    if (swing.mWindPower > 0.0f) {
        mUnk10 = 0.5f * swing.mWindPower + swing.mWindPowerRand * (1.0f - cosf(mTime / (6.0f - 0.03f * swing.mWindPower)));
    } else {
        mUnk10 = 0.0f;
    }
    mTime += swing.mTimeSpeed + (swing.mWindPower + mUnk10) / (300.0f - 2.0f * swing.mWindPower);
}

void SwingObject::Work::Update(const Swing& swing) {
    UpdateAngles(swing);
    UpdateWind(swing);
}

// Number of an axis like "X" or "-Z", see SwingObject::Work::mAxis1. Inlined in 0x803FDFC0, the name is descriptive.
inline int GetAxis(const char* name) {
    int axis = 0;
    if (name[0] == '-') {
        axis = 3;
        name++;
    }
    if (name[0] != 'X') {
        axis = name[0] == 'Y' ? axis + 1 : axis + 2;
    }
    return axis;
}

// Reads the file of the gimmick except for the model.
void fn_803FDFC0(const char* buffer, unsigned int size, SwingObject::Swing* swings, SwingObject::Work* work,
                 atn::EfpFile* effect) {
    atn::CsvTab csv(buffer, size);
    int swingNum = 0;
    do {
        const char* token = csv.GetNextCell();
        if (token[0] == ';') {
            continue;
        }
        if (strcmp(token, "NODE") == 0) {
            work->mNodes[0] = atn::crc32(csv.GetNextCell());
            work->mNodes[1] = atn::crc32(csv.GetNextCell());
            work->mNodes[2] = atn::crc32(csv.GetNextCell());
        } else if (strcmp(token, "PARAM") == 0) {
            if (swingNum < 2) {
                swings[swingNum].mWindPower = atn::atof(csv.GetNextCell());
                swings[swingNum].mWindVec = atn::atof(csv.GetNextCell());
                swings[swingNum].mDegreeMin = atn::atof(csv.GetNextCell());
                swings[swingNum].mDegreeMax = atn::atof(csv.GetNextCell());
                swings[swingNum].mMiddleBottom = atn::atof(csv.GetNextCell());
                swings[swingNum].mNodeTimeLag = atn::atof(csv.GetNextCell());
                swings[swingNum].mTimeSpeed = atn::atof(csv.GetNextCell());
                swings[swingNum].mTwistPower = atn::atof(csv.GetNextCell());
                swings[swingNum].mWindPowerRand = atn::atof(csv.GetNextCell());
                swingNum++;
            }
        } else if (strcmp(token, "AXIS") == 0) {
            work->mAxis1 = GetAxis(csv.GetNextCell());
            work->mAxis2 = GetAxis(csv.GetNextCell());
        } else if (strcmp(token, "EFP") == 0) {
            effect->LoadRequest(csv.GetNextCell());
        }
    } while (csv.NextLine());
    if (swingNum < 2) {
        for (int i = swingNum; i < 2; i++) {
            swings[i] = swings[i - 1];
        }
    }
}

inline SwingObject::SwingObject(atn::Task* parent, int id, int no)
    : GimmickCommon(parent, id, no), mModel(1), mUnk394(false) {
    mState = 0;
}

SwingObject* SwingObject::SetTask(atn::Task* parent, int id, int no) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) SwingObject(parent, id, no);
    }
    return 0;
}

SwingObject* SwingObject::SetTask(atn::Task* parent, const gs::GimmickPoint* point) {
    if (parent != 0) {
        SwingObject* object = new (MEMORY_TAG_12, "", "", 0) SwingObject(parent, point->mGimmickId, point->mNo);
        if (object != 0) {
            object->mPosition = point->mPosition;
            object->mRotation = atn::Vector3(0.0f, point->mRotationY, 0.0f);
            object->mScale = atn::Vector3(1.0f, 1.0f, 1.0f);
        }
    }
    return 0;
}

SwingObject::~SwingObject() {}

bool SwingObject::Query() {
    if (CheckCommonState() == 0 && !mModel.IsLoading() && !mEffect.IsLoading()) {
        mNodeMatrices[0] = mModel.GetNodeMtx(mWork.mNodes[0]);
        mNodeMatrices[1] = mModel.GetNodeMtx(mWork.mNodes[1]);
        mNodeMatrices[2] = mModel.GetNodeMtx(mWork.mNodes[2]);
        if (mNodeMatrices[0] != 0 && mNodeMatrices[1] != 0 && mNodeMatrices[2] != 0) {
            mModel.SetNodeCallback(boost::bind(&SwingObject::fn_803FEF78, this, _1, _2));
            mModel.fn_800920B8(mWork.mNodes[0]);
            mModel.fn_800920B8(mWork.mNodes[1]);
            mModel.fn_800920B8(mWork.mNodes[2]);
        }
        if ((mUnk58 & 2) != 2) {
            atn::eff::nbEffGroup(this, 1);
            atn::EffectManager::instance_->SetUnkB8(1);
            atn::EffectManager::instance_->PlayEfp(mEffect, &mModel, 1.0f);
            atn::EffectManager::instance_->SetUnkB8(0);
        }
        mState = 1;
        mSwing = &mSwings[0];
        fn_803EDB18(&mModel);
        fn_803ECBD4(mModel, 1);
        return true;
    }
    return false;
}

void SwingObject::LoopExecute() {
    if (mId != 10042 &&
        (atn::RenderManager::instance_->mCamera.GetPosition() - mPosition).GetSquareLength() > 300.0f * 300.0f) {
        mModel.SetLodNo(MAX(0, mModel.GetLodNum() - 1));
        if (!mUnk394) {
            fn_803ECBD4(mModel, 1);
            mUnk394 = true;
        }
        return;
    }
    fn_803FFC50();
    mWork.Update(*mSwing);
    if (mNodeMatrices[0] == 0 || mNodeMatrices[1] == 0 || mNodeMatrices[2] == 0) {
        return;
    }
    fn_803ECBD4(mModel, 0);
    if (mModel.mUnk20F_40) {
        mModel.fn_800902C0(0, 0);
        mUnk394 = true;
    }
}

// Inlined three times in 0x803FEF78, where the caller takes the address of the rows of the second matrix. The name is
// descriptive.
inline atn::Matrix3x4 MultiplyMatrix(const Mtx a, const Mtx b) {
    atn::Matrix3x4 result;
    PSMTXConcat(a, b, result.m);
    return result;
}

void SwingObject::fn_803FEF78(atn::Matrix3x4* matrix, const atn::NodeChunk& node) {
    if (node.mNameCrc == mWork.mNodes[0]) {
        if (mSwing->mWindVec > 0.0f) {
            RotateAxis(*matrix, mWork.mAxis1, -mWork.mUnk30);
        } else if (mSwing->mWindVec < 0.0f) {
            RotateAxis(*matrix, mWork.mAxis1, mWork.mUnk30);
        }
        *matrix = MultiplyMatrix(matrix->m, MakeAxisRotation(mWork.mAxis1, -mWork.mUnk18).m);
    } else {
        *matrix = MultiplyMatrix(matrix->m, MakeAxisRotation(mWork.mAxis1, -mWork.mUnk1C).m);
        *matrix = MultiplyMatrix(matrix->m, MakeAxisRotation(mWork.mAxis2, -mWork.mUnk20).m);
    }
}

void SwingObject::Draw() {
    if (Config::instance_->mUnk018 != 0) {
        fn_803ED610(&mModel);
    }
}

void SwingObject::Slot6() {
    atn::CsvTab csv(mFile.GetBuffer(), mFile.GetSize());
    do {
        const char* token = csv.GetNextCell();
        if (token[0] == ';') {
            continue;
        }
        if (strcmp(token, "MODEL") == 0) {
            mModel.LoadRequest(csv.GetNextCell(), 0);
        }
    } while (csv.NextLine());
}

void SwingObject::Slot7() {
    fn_803FDFC0(mFile.GetBuffer(), mFile.GetSize(), mSwings, &mWork, &mEffect);
}

void SwingObject::Slot25(atn::MindowsFolder* folder) {
    char name[32];
    MakeNameKey(name);
    atn::MindowsFolder* child = mFolder.CreateFolder(folder, name);
    child->AddInt("state", &mState, 0, 9999, 1, 0, 0);
    child->AddVector3("pos", &mPosition, -9999.0f, 9999.0f, 0.25f, 0, 0);
    child->AddBool("isShow", &mVisible, 0, 0);
    for (int i = 0; i < 2; i++) {
        Swing& swing = mSwings[i];
        char paramName[256];
        sprintf(paramName, "Param%d\0", i + 1);
        atn::MindowsFolder* param = child->AddFolder(paramName);
        param->AddFloat("wind_power", &swing.mWindPower, 0.0f, 100.0f, 1.0f, 0, 0);
        param->AddFloat("wind_vec", &swing.mWindVec, -1.0f, 1.0f, 1.0f, 0, 0);
        param->AddFloat("degree_min", &swing.mDegreeMin, 0.0f, 90.0f, 1.0f, 0, 0);
        param->AddFloat("degree_max", &swing.mDegreeMax, 0.0f, 90.0f, 1.0f, 0, 0);
        param->AddFloat("middle/bottom (%)", &swing.mMiddleBottom, 0.0f, 100.0f, 1.0f, 0, 0);
        param->AddFloat("node_time_lag", &swing.mNodeTimeLag, 0.0f, 99.0f, 1.0f, 0, 0);
        param->AddFloat("time_speed", &swing.mTimeSpeed, 0.0f, 99.0f, 1.0f, 0, 0);
        param->AddFloat("twist_power", &swing.mTwistPower, 0.0f, 99.0f, 0.1f, 0, 0);
        param->AddFloat("wind_power_rand", &swing.mWindPowerRand, 0.0f, 100.0f, 1.0f, 0, 0);
    }
    child->AddInt("axis1", &mWork.mAxis1, 0, 5, 1, 0, 0);
    child->AddInt("axis2", &mWork.mAxis2, 0, 5, 1, 0, 0);
}

void SwingObject::fn_803FFC50() {
    if ((mUnk58 & 1) == 1 && GameTask::instance_ != 0) {
        if (!GameTask::instance_->fn_80376224()) {
            mState = 1;
        } else {
            mState = 2;
        }
    }
    Swing* swing = 0;
    if (mState == 2 && mSwing == &mSwings[0]) {
        swing = &mSwings[1];
    } else if (mState == 1 && mSwing == &mSwings[1]) {
        swing = &mSwings[0];
    }
    if (swing != 0 && mSwing != swing) {
        mSwing = swing;
    }
}

SwingObjectInstance::SwingObjectInstance(int id, int no, const atn::Locator* locator, int flags)
    : mInstance(atn::ModelInstanceEntry::fn_8009F788(GetFileName(id))),
      mUnk90(0),
      mLocator(locator),
      mUnk9C(0),
      mUnkA0(0),
      mUnkA4(0),
      mFlags(flags) {
    mFile.VFunc01(GetFileName(id));
}

int SwingObjectInstance::fn_803FFF40() {
    switch (mUnk90) {
    case 0:
        if (mInstance.mEntry->fn_8009FFCC() || mFile.IsLoading()) {
            return 0;
        }
        fn_803FDFC0(mFile.GetBuffer(), mFile.GetSize(), mSwings, &mWork, &mEffect);
        mFile.Release();
        mUnk90 = 1;
        // fall through
    case 1:
        if (mEffect.IsLoading()) {
            return 0;
        }
        mUnk90 = 2;
        mInstance.fn_8009EE30(mInstance.mMtx);
        if ((mFlags & 1) != 1 || (mFlags & 2) != 2) {
            int nodeNum = mInstance.mEntry->mModel.fn_8000DD04()->mNodeCount;
            mMatrices.reset(new (MEMORY_TAG_6, "", "", 0) atn::Matrix3x4[nodeNum]);
            mUnk9C = mMatrices.get() + mInstance.mEntry->mModel.fn_800928B0(mWork.mNodes[0], 0);
            mUnkA0 = mMatrices.get() + mInstance.mEntry->mModel.fn_800928B0(mWork.mNodes[1], 0);
            mUnkA4 = mMatrices.get() + mInstance.mEntry->mModel.fn_800928B0(mWork.mNodes[2], 0);
            mInstance.mUnk80 = mMatrices.get();
        }
        if ((mFlags & 2) != 2) {
            atn::eff::nbEffGroup(this, 1);
            atn::EffectManager::instance_->SetUnkB8(1);
            atn::EffectManager::instance_->PlayEfp(mEffect, &mInstance, lbl_807C7030, lbl_807C7030, 1.0f,
                                                   atn::Color(1.0f, 1.0f, 1.0f, 1.0f));
            atn::EffectManager::instance_->SetUnkB8(0);
        }
        mSwing = &mSwings[0];
        mWork.Update(*mSwing);
        mInstance.fn_8009EB20();
        CalcMatrices();
        break;
    }
    return 1;
}

void SwingObjectInstance::fn_804003E0() {
    const atn::Locator* locator = mLocator;
    if ((atn::RenderManager::instance_->mCamera.GetPosition() - locator->mPosition).GetSquareLength() >
        300.0f * 300.0f) {
        return;
    }
    mWork.Update(*mSwing);
    if (mUnk9C == 0 || mUnkA0 == 0 || mUnkA4 == 0) {
        return;
    }
    mInstance.fn_8009EB20();
    CalcMatrices();
}

void SwingObjectInstance::fn_804006E0() {
    if (Config::instance_->mUnk018 != 0) {
        mInstance.fn_8009E6EC(0);
    }
}

int SwingObject::ScriptTrigger(ScriptParam* param) {
    if (param != 0) {
        mState = param->mState;
    }
    return 0;
}

void SwingObject::Slot13(atn::Scene* scene) {
    mModel.SetScene(scene);
}

}  // namespace gmk
