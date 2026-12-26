#include "gmk/FlyObjManager.h"

#include <math.h>
#include <string.h>
#include <wchar.h>

#include "Config.h"
#include "Inventory.h"
#include "MemoryTag.h"
#include "PopupTask.h"
#include "Random.h"
#include "atn/Csv.h"
#include "atn/MatrixUtil.h"
#include "atn/StringUtil.h"
#include "db/MapTable.h"

extern const atn::Matrix3x4 lbl_807C7060;  // identity

namespace gmk {

FlyObjManager::Unit::Unit()
    : mUnk50(3.0f),
      mModel(8, 32),
      mUnk424(0.0f, 0.0f, 0.0f),
      mUnk430(0.0f, 0.0f, 0.0f),
      mUnk43C(0.0f, 0.0f, 1.0f) {
    mColli.SetAttribute(0x18);
    Reset(mUnk424, mUnk43C);
}

FlyObjManager::Unit::~Unit() {}

void FlyObjManager::Unit::fn_80427870() {
    if (mUnk448 <= 1) {
        return;
    }
    if (mUnk448 == 2) {
        mUnk424 += mUnk43C;
        mUnk430 = atn::fn_80011034(mUnk43C);
    } else if (mUnk448 == 3) {
        mUnk44C--;
        if (mUnk44C < 0) {
            return;
        }
        mUnk424 += atn::Vector3(0.0f, -2.0f, 0.0f);
        mUnk430 = atn::Vector3(0.0f, 0.0f, 0.0f);
        mUnk430.x = M_PI / 2;
    }

    mModel.fn_80092A4C();
    atn::Matrix3x4 matrix;
    matrix = lbl_807C7060;
    matrix.fn_801495E8(atn::EulerMatrix(mUnk430));
    matrix.SetTranslation(mUnk424.x, mUnk424.y, mUnk424.z);
    mModel.fn_80316E38(matrix);
    mModel.fn_8000D430(0);
    mModel.UpdateMotion(1);
    atn::Sphere shape;
    atn::Vector3 center = GetPosition();
    shape.mCenter = center;
    shape.mRadius = mUnk50;
    mColli.SetShape(shape);
}

void FlyObjManager::Unit::Start() {
    mUnk448 = 2;
    mModel.SetUnk34C(1);
    mModel.SetUnk20(0, 1.0f);
    mModel.SetMotion(0, 0, 1.0f, 1, 1, 0.1f, 1);
    mModel.SetMotionSpeed(0, 1.0f);
    float endFrame = mModel.GetMotionEndFrame(0);
    mModel.SetMotionFrame(0, GetRandom(0.0f, endFrame - 1.0f));
}

FlyObjManager* FlyObjManager::SetTask(atn::Task* parent, const gs::GimmickPoint* point) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) FlyObjManager(parent, point);
    }
    return 0;
}

FlyObjManager::FlyObjManager(atn::Task* parent, const gs::GimmickPoint* point)
    : GimmickCommon(parent, point->mGimmickId, point->mNo),
      mUnk600(3.0f),
      mPoint(point),
      mUnk618(0),
      mUnk61C(0) {
    mUnk5FC = point->mIntParams[0];
    mUnits.Create(mUnk5FC);
    mUnk604 = mPoint->mFloatParams[0];
    mPosition = mPoint->mPosition;
    atn::Matrix3x4 mtx = atn::RotMatrixY(mPoint->mRotationY);
    mUnk608 = mtx * atn::Vector3(0.0f, 0.0f, 1.0f);
    mUnk608.y = mPoint->mFloatParams[2];
    mUnk608.fn_800F7FF0();
    mUnk608 *= mPoint->mFloatParams[1];
}

FlyObjManager::~FlyObjManager() {}

bool FlyObjManager::Query() {
    if (mUnk618 == 0) {
        if (CheckCommonState() == 0) {
            for (unsigned int i = 0; i < mUnk5FC; i++) {
                mUnits[i].mUnk00 = this;
                mUnits[i].mModel.LoadRequest(mModelName, 0);
                for (int j = 0; j < 2; j++) {
                    mUnits[i].mModel.LoadMotion(db::GetMotionIdFromMotionName(mUnk3F4[j]), mUnk1F4[j]);
                }
            }
            mUnk618 = 1;
        }
    } else if (mUnk618 == 1) {
        for (unsigned int i = 0; i < mUnk5FC; i++) {
            if (mUnits[i].IsLoading()) {
                return false;
            }
        }
        mUnk618 = 2;
    } else if (mUnk618 == 2) {
        for (unsigned int i = 0; i < mUnk5FC; i++) {
            mUnits[i].mUnk50 = mUnk600;
        }
        mUnk61C = 1;
        return true;
    }
    return false;
}

void FlyObjManager::LoopExecute() {
    if (mPoint->mUnk7C != 0 && mUnk61C == 3) {
        for (unsigned int i = 0; i < mUnk5FC; i++) {
            mUnits[i].fn_80427870();
        }
    }
}

void FlyObjManager::Draw() {
    if (mPoint->mUnk7C != 0 && mUnk61C == 3) {
        for (unsigned int i = 0; i < mUnk5FC; i++) {
            Unit& unit = mUnits[i];
            if (unit.mUnk448 <= 1) {
                continue;
            }
            if (unit.mUnk448 == 3 && unit.mUnk44C < 0) {
                continue;
            }
            if (Config::instance_->mUnk018 != 0) {
                unit.mModel.DrawRegister();
            }
        }
    }
}

void FlyObjManager::Slot6() {
    atn::CsvTab csv(mFile.GetBuffer(), mFile.GetSize());
    int motionCount = 0;
    do {
        char* token = csv.GetNextCell();
        if (token[0] != ';') {
            if (strcmp(token, "MODEL") == 0) {
                strcpy(mModelName, csv.GetNextCell());
            } else if (strcmp(token, "MOTION") == 0) {
                strcpy(mUnk1F4[motionCount], csv.GetNextCell());
                strcpy(mUnk3F4[motionCount], csv.GetNextCell());
                motionCount++;
            } else if (strcmp(token, "COLLI_RADIUS") == 0) {
                mUnk600 = atn::atof(csv.GetNextCell());
            }
        }
    } while (csv.NextLine());
}

int FlyObjManager::ScriptTrigger(ScriptParam* param) {
    if (param == 0) {
        return 0;
    }
    switch (param->mState) {
    case 0:
    case 1:
        for (unsigned int i = 0; i < mUnk5FC; i++) {
            mUnits[i].Reset(mPosition, mUnk608);
        }
        break;
    case 2:
        for (unsigned int i = 0; i < mUnk5FC; i++) {
            atn::Vector3 pos(GetRandom(-1.0f, 1.0f), GetRandom(-1.0f, 1.0f), GetRandom(-1.0f, 1.0f));
            pos.fn_800F7FF0();
            pos *= GetRandom(0.0f, mUnk604);
            pos += mPosition;
            mUnits[i].Reset(pos, mUnk608);
            mUnits[i].Start();
        }
        param->mState = 3;
        break;
    }
    mUnk61C = param->mState;
    return mUnk61C;
}

int FlyObjManager::Slot15(GimmickDamageParam* param) {
    if (param == 0) {
        return 0;
    }
    float minDist = 10000000000000000.0f;
    int nearest = -1;
    for (int i = 0; i < mUnk5FC; i++) {
        atn::Vector3 diff = param->mUnk10 - mUnits[i].mUnk424;
        if (diff.GetSquareLength() < minDist) {
            minDist = diff.GetSquareLength();
            nearest = i;
        }
    }
    if (nearest >= 0 && nearest < mUnk5FC) {
        Unit& unit = mUnits[nearest];
        unit.mUnk448 = 3;
        unit.mModel.SetUnk34C(1);
        unit.mModel.SetUnk20(0, 1.0f);
        unit.mModel.SetMotion(0, 1, 0.0f, 1, 1, 0.1f, 1);
        unit.mModel.SetMotionSpeed(0, 1.0f);
        unit.mUnk44C = 60;
        Inventory::instance_->fn_80449A18(0, 1, 0, 0, 1.0f);
        int bonus;
        int exp;
        exp = 0;
        bonus = 0;
        Inventory::fn_804491F4(exp, bonus, 1, 0, 0, 1.0f);
        if (lbl_8087F8A8 != 0) {
            wchar_t text[32];
            swprintf(text, 32, L"%d", exp);
            lbl_8087F8A8->fn_8054D798(2, text, unit.mUnk424, 0, 0, 1, false, 0, 0, 1, -1, -1);
        }
    }
    return 0;
}

}  // namespace gmk
