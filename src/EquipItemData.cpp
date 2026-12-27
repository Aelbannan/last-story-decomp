#include "EquipItemData.h"

#include <string.h>

#include "atn/Crc.h"
#include "atn/File.h"
#include "atn/MatrixUtil.h"
#include "atn/StringUtil.h"
#include "db/MapTable.h"

EquipItemData::EquipItemData(atn::CsvTab* csv)
    : mModel(0x505, 32), mParent(0), mNodeNo(-1), mUnk3DC_80(1), mCopyMotion(0), mScale(1.0f, 1.0f, 1.0f) {
    const char* name = csv->GetNextCell();
    if (atn::FileGetExtension(name) == "chr") {
        mFile.VFunc01(name);
        mState = STATE_FILE;
    } else {
        mModel.LoadRequest(name, 0);
        mNodeNo = atn::crc32(csv->GetNextCell());
        if (strcmp(csv->GetNextCell(), "") != 0) {
            mScale.x = atn::atof(csv->GetCell());
            mScale.y = atn::atof(csv->GetNextCell());
            mScale.z = atn::atof(csv->GetNextCell());
        }
        if (strcmp(csv->GetNextCell(), "") != 0) {
            mUnk3DC_80 = atn::atoi(csv->GetCell()) != 0;
        }
        mState = STATE_MODEL;
    }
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
            atn::ModelNodeVariation variation;
            variation.fn_80089EE4(csv);
            mModel.fn_80093F58(variation);
        }
    } while (csv.NextLine());
}

void EquipItemData::fn_80363960(const atn::Model* parent) {
    mParent = parent;
    mNodeNo = parent->fn_800928B0(mNodeNo, 0);
}

static inline const atn::Matrix3x4* GetNodeMatrix(const atn::ModelBase& model, int nodeNo) {
    return nodeNo < 0 ? 0 : &model.mUnk008.mNodeMtx[nodeNo];
}

void EquipItemData::applyMatrix() {
    if (mNodeNo < 0) {
        return;
    }
    atn::Matrix3x4 matrix = *GetNodeMatrix(*mParent, mNodeNo);
    atn::Matrix3x4 scaleMatrix = atn::ScaleMatrix(mScale);
    matrix = matrix * scaleMatrix;
    mModel.fn_80316E38(matrix);
    if (mCopyMotion) {
        mModel.fn_80097D9C(mParent);
        atn::MotionBuffer* buffers = &mModel.mMotionBuffers[0];
        buffers[mModel.GetNodeNoByName("head", 0)].mUnk00 = 0;
        mModel.fn_8000D430(0);
    }
}

void EquipItemData::refresh() {
    if (mNodeNo >= 0) {
        mModel.DrawRegister();
    }
}
