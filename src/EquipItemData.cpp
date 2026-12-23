#include "EquipItemData.h"

#include <string.h>

#include "atn/Crc.h"
#include "atn/MatrixUtil.h"
#include "atn/StringUtil.h"
#include "db/MapTable.h"

// Methods of atn::Model and atn::ModelBase that are not in their headers yet.
extern "C" {
void fn_80097D9C(atn::Model* model, const atn::ModelBase* source);
void fn_8000D430(atn::Model* model, const atn::Model::MotionCallback& callback);
atn::ModelNodeVariation fn_80089EE4(atn::CsvTab* csv);  // reads one from a line of the file
void fn_80093F58(atn::ModelBase* model, const atn::ModelNodeVariation* variation);
}

int EquipItemData::fn_8036354C() {
    switch (mState) {
    case STATE_FILE:
        if (mFile.IsLoading()) {
            break;
        }
        fn_803635E8();
        mState = STATE_MODEL;
        // fall through
    case STATE_MODEL:
        if (mModel.IsLoading()) {
            break;
        }
        fn_803637D4();
        mFile.Release();
        mState = STATE_READY;
        break;
    }
    return mState != STATE_READY;
}

void EquipItemData::fn_803635E8() {
    atn::CsvTab csv(mFile.GetBuffer(), mFile.GetSize());
    do {
        const char* cell = csv.GetNextCell();
        if (cell[0] == ';') {
            continue;
        }
        if (strcmp(cell, "MODEL") == 0) {
            char name[256];
            char material[256];
            strcpy(name, csv.GetNextCell());
            strcpy(material, csv.GetNextCell());
            if (strcmp(material, "") == 0) {
                mModel.LoadRequest(name, 0);
            } else {
                mModel.LoadRequest(name, material);
            }
        } else if (strcmp(cell, "COPY_MOTION") == 0) {
            mCopyMotion = 1;
            mModel.mAttributes &= ~1;
        } else if (strcmp(cell, "MOTION") == 0) {
            if ((mModel.mAttributes & 1) != 1) {
                char name[256];
                strcpy(name, csv.GetNextCell());
                mModel.LoadMotion(db::GetMotionIdFromMotionName(csv.GetNextCell()), name);
            }
        }
    } while (csv.NextLine());
}

void EquipItemData::fn_803637D4() {
    atn::CsvTab csv(mFile.GetBuffer(), mFile.GetSize());
    do {
        const char* cell = csv.GetNextCell();
        if (cell[0] == ';') {
            continue;
        }
        if (strcmp(cell, "SCALE") == 0) {
            mScale.x = atn::atof(csv.GetNextCell());
            mScale.y = atn::atof(csv.GetNextCell());
            mScale.z = atn::atof(csv.GetNextCell());
        } else if (strcmp(cell, "CONSTRAIN_NODE") == 0) {
            mNodeNo = atn::crc32(csv.GetNextCell());
        } else if (strcmp(cell, "NODE_EDIT") == 0) {
            atn::ModelNodeVariation variation = fn_80089EE4(&csv);
            fn_80093F58(&mModel, &variation);
        }
    } while (csv.NextLine());
}

void EquipItemData::fn_80363960(const atn::ModelBase* parent) {
    mParent = parent;
    mNodeNo = fn_800928B0(parent, mNodeNo, 0);
}

static inline const atn::Matrix3x4* GetNodeMatrix(const atn::ModelBase& model, int nodeNo) {
    return nodeNo < 0 ? 0 : &model.mUnk008.mNodeMtx[nodeNo];
}

static inline atn::Matrix3x4 ScaleMatrix(const atn::Vector3& scale) {
    atn::Matrix3x4 result;
    PSMTXScale(result.m, scale.x, scale.y, scale.z);
    return result;
}

static inline atn::Vector3 GetColumn(const atn::Matrix3x4& matrix, int column) {
    return atn::Vector3(matrix.m[0][column], matrix.m[1][column], matrix.m[2][column]);
}

static inline float Length(const atn::Vector3& v) {
    return PSVECMag((const Vec*)&v);
}

void EquipItemData::applyMatrix() {
    if (mNodeNo < 0) {
        return;
    }
    atn::Matrix3x4 matrix = *GetNodeMatrix(*mParent, mNodeNo);
    atn::Matrix3x4 scaleMatrix = ScaleMatrix(mScale);
    matrix = matrix * scaleMatrix;
    mModel.mUnk008.mMtx = matrix;

    atn::Vector3 scale(Length(GetColumn(matrix, 0)), Length(GetColumn(matrix, 1)), Length(GetColumn(matrix, 2)));
    mModel.mUnk054 = MAX(scale.x, MAX(scale.y, scale.z));
    if (mCopyMotion) {
        fn_80097D9C(&mModel, mParent);
        atn::MotionBuffer* buffers = &mModel.mMotionBuffers[0];
        buffers[mModel.GetNodeNoByName("head", 0)].mUnk00 = 0;
        fn_8000D430(&mModel, atn::Model::MotionCallback());
    }
}

void EquipItemData::refresh() {
    if (mNodeNo >= 0) {
        mModel.DrawRegister();
    }
}
