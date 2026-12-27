#include "gmk/Bat.h"
#include "Config.h"
#include "GameTask.h"
#include "MemoryTag.h"
#include "PlayerManager.h"
#include "Random.h"
#include "atn/Csv.h"
#include "atn/MatrixUtil.h"
#include "atn/Vector2.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

extern const atn::Matrix3x4 lbl_807C7060;  // identity

namespace gmk {

Bat* Bat::SetTask(atn::Task* parent, const gs::GimmickPoint* point) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) Bat(parent, point);
    }
    return 0;
}

Bat::~Bat() {}

bool Bat::Query() {
    if (!IsLoading()) {
        fn_80403308();
        return true;
    }
    return false;
}

void Bat::LoopExecute() {
    int i;
    for (i = 0; i < mUnkF4; i++) {
        (this->*mUnits[i].mFunc)(i);
    }
    if (mUnkF8 == 1) {
        if (mUnk100 > 0) {
            if (--mUnk100 > 0) {
                return;
            }
        }
        atn::Vector3 playerPos = PlayerManager::instance_->GetHead()->GetPosition();
        int nearest = -1;
        for (i = 0; i < mUnkF4; i++) {
            if (mUnits[i].mUnk0C == 1) {
                if (nearest == -1) {
                    nearest = i;
                } else {
                    atn::Vector3 posA;
                    atn::Vector3 posB;
                    posA = mPosition + mUnits[nearest].mUnk3E0;
                    posB = mPosition + mUnits[i].mUnk3E0;
                    if ((playerPos - posA).GetSquareLength() > (playerPos - posB).GetSquareLength()) {
                        nearest = i;
                    }
                }
            }
        }
        if (nearest != -1) {
            mUnits[nearest].mUnk3F8 = mUnits[nearest].mUnk3E0;
            mUnits[nearest].mUnk428 = 0.0f;
            mUnits[nearest].mUnk0C = 2;
            mUnits[nearest].mFunc = &Bat::fn_80403BFC;
            mUnits[nearest].mModel.SetMotion(0, 1, 1.0f, 1, 0, 0.1f, 1);
        }
    }
    if (GameTask::instance_->GetLocalFlag(0) == 1 && mUnkF8 == 0) {
        ScriptTrigger(0);
    }
    for (int j = 0; j < mUnkF4; j++) {
        mUnits[j].mModel.fn_80092A4C();
        if (mUnits[j].mUnk0C != 1) {
            atn::Matrix3x4 matrix;
            matrix = lbl_807C7060;
            matrix.fn_801495E8(atn::EulerMatrix(mRotation + mUnits[j].mUnk3EC));
            matrix.SetTranslation(mPosition + mUnits[j].mUnk3E0);
            mUnits[j].mModel.fn_80316E38(matrix);
            mUnits[j].mModel.UpdateMotion(1);
            mUnits[j].mModel.fn_8000D430(0);
        }
    }
}

void Bat::Draw() {
    for (int i = 0; i < mUnkF4; i++) {
        Unit& unit = mUnits[i];
        if (unit.mUnk0C != 4 && Config::instance_->mUnk018 != 0) {
            fn_803ED774(&unit.mModel);
        }
    }
}

inline void Bat::UpdateModel(int index) {
    atn::Matrix3x4 matrix;
    matrix = lbl_807C7060;
    matrix.fn_801495E8(atn::EulerMatrix(mRotation + mUnits[index].mUnk3EC));
    matrix.SetTranslation(mPosition + mUnits[index].mUnk3E0);
    mUnits[index].mModel.fn_80316E38(matrix);
    mUnits[index].mModel.UpdateMotion(1);
    mUnits[index].mModel.fn_8000D430(0);
}

void Bat::fn_80403308() {
    mUnkF8 = 0;
    mUnk100 = mUnkFC;
    for (int i = 0; i < mUnkF4; i++) {
        mUnits[i].mFunc = &Bat::fn_80403BF8;
        mUnits[i].mModel.SetUnk34C(1);
        mUnits[i].mModel.SetUnk20(0, 1.0f);
        mUnits[i].mModel.SetMotionSpeed(0, 1.2f);
        mUnits[i].mModel.SetMotion(0, 0, 1.0f, 1, 0, 0.1f, 1);
        mUnits[i].mModel.SetMotionFrame(0, mUnits[i].mModel.GetMotionEndFrame(0));
        mUnits[i].mUnk3E0.Set(40.0f * RANDOM_RATE() - 20.0f, 0.0f, 40.0f * RANDOM_RATE() - 20.0f);
        mUnits[i].mUnk3EC.Set(0.0f, 0.0f, 0.0f);
        mUnits[i].mUnk0C = 1;
        mUnits[i].mModel.fn_80092A4C();
        UpdateModel(i);
    }
}

void Bat::Slot6() {
    atn::CsvTab csv(mFile.GetBuffer(), mFile.GetSize());
    char modelName[256];
    char motionName0[256];
    char motionName1[256];
    int i;

    do {
        char* token = csv.GetNextCell();
        if (token[0] != ';') {
            if (strcmp(token, "MODEL") == 0) {
                char* cell = csv.GetNextCell();
                memcpy(modelName, cell, strlen(cell) + 1);
            }
            if (strcmp(token, "MOTION") == 0) {
                char* cell = csv.GetNextCell();
                memcpy(motionName0, cell, strlen(cell) + 1);
                cell = csv.GetNextCell();
                memcpy(motionName1, cell, strlen(cell) + 1);
            }
            if (strcmp(token, "NUM") == 0) {
                mUnkF4 = atoi(csv.GetNextCell());
            }
        }
    } while (csv.NextLine());

    mUnits.Create(mUnkF4);
    for (i = 0; i < mUnkF4; i++) {
        mUnits[i].mModel.LoadRequest(modelName, 0);
        mUnits[i].mModel.LoadMotion(0, motionName0);
        mUnits[i].mModel.LoadMotion(1, motionName1);
    }
}

Bat::Unit::Unit() : mModel(8, 32) {}

int Bat::ScriptTrigger(ScriptParam* param) {
    for (int i = 0; i < mUnkF4; i++) {
        fn_80404290(i);
    }
    mUnkF8 = 1;
    return 0;
}

void Bat::fn_80403BF4(int index) {}

void Bat::fn_80403BF8(int index) {}

inline void Bat::StartNext(int index) {
    mUnits[index].mUnk3F8 = mUnits[index].mUnk3E0;
    mUnits[index].mUnk410 = mUnits[index].mUnk404 - mUnits[index].mUnk410;
    mUnits[index].mUnk410.x *= 0.6f + 0.8f * RANDOM_RATE();
    mUnits[index].mUnk410.z *= 0.6f + 0.8f * RANDOM_RATE();
    mUnits[index].mUnk410.fn_800F7FF0();
    mUnits[index].mUnk410 *= 80.0f;
    mUnits[index].mUnk410.y += 50.0f;
    mUnits[index].mUnk404 = mUnits[index].mUnk410 * 2.0f;
    mUnits[index].mUnk404.y += 30.0f;
    mUnits[index].mUnk428 = 0.0f;
    mUnits[index].mUnk0C = 3;
    mUnits[index].mFunc = &Bat::fn_80404064;
    mUnits[index].mUnk424 = 2.5f / mUnits[index].mUnk404.fn_8000D3A4();
    mUnits[index].mModel.SetMotion(0, 1, 1.0f, 1, 0, 0.1f, 1);
}

void Bat::fn_80403BFC(int index) {
    mUnits[index].mUnk424 = 2.5f / mUnits[index].mUnk404.fn_8000D3A4();
    atn::Vector3 p0 = mUnits[index].mUnk3F8;
    atn::Vector3 p1 = mUnits[index].mUnk3F8 + mUnits[index].mUnk410;
    atn::Vector3 p2 = mUnits[index].mUnk3F8 + mUnits[index].mUnk404;
    mUnits[index].mUnk428 += mUnits[index].mUnk424;
    float t = mUnits[index].mUnk428;
    mUnits[index].mUnk3E0 = ((1.0f - t) * (1.0f - t)) * p0 + (2.0f * t * (1.0f - t)) * p1 + (t * t) * p2;
    if (t >= 1.0f) {
        StartNext(index);
    }
}

void Bat::fn_80404064(int index) {
    mUnits[index].mUnk424 = 2.5f / mUnits[index].mUnk404.fn_8000D3A4();
    atn::Vector3 p0 = mUnits[index].mUnk3F8;
    atn::Vector3 p1 = mUnits[index].mUnk3F8 + mUnits[index].mUnk410;
    atn::Vector3 p2 = mUnits[index].mUnk3F8 + mUnits[index].mUnk404;
    mUnits[index].mUnk428 += mUnits[index].mUnk424;
    float t = mUnits[index].mUnk428;
    mUnits[index].mUnk3E0 = ((1.0f - t) * (1.0f - t)) * p0 + (2.0f * t * (1.0f - t)) * p1 + (t * t) * p2;
    if (t >= 1.0f) {
        mUnits[index].mUnk0C = 4;
        mUnits[index].mFunc = &Bat::fn_80403BF4;
    }
}

void Bat::fn_80404290(int index) {
    mUnits[index].mUnk3F8 = mUnits[index].mUnk3E0;
    mUnits[index].mUnk420 = atn::math::DegreeToRadian(20.0f * RANDOM_RATE() - 10.0f);
    mUnits[index].mUnk41C = 10.0f * RANDOM_RATE();

    PlayerTask* player = PlayerManager::instance_->GetHead();
    atn::Vector3 pos;
    pos = player->GetPosition();
    float height = 25.0f + player->GetPosition().y;
    mUnits[index].mUnk410 = pos - (mPosition + mUnits[index].mUnk3E0);
    mUnits[index].mUnk410 *= 0.4f;
    mUnits[index].mUnk410.y = pos.y - mPosition.y;
    mUnits[index].mUnk410.x += 3.0f * mUnits[index].mUnk420;
    mUnits[index].mUnk410.y += height / 2.5f + mUnits[index].mUnk41C;
    mUnits[index].mUnk410.z += 3.0f * mUnits[index].mUnk420;

    atn::Vector2 dir(atn::math::fn_803D6E7C(mRotation.y), atn::math::fn_801C1060(mRotation.y));
    float len = mUnits[index].mUnk410.fn_8000D3A4();
    mUnits[index].mUnk410.x = 0.5f * mUnits[index].mUnk410.x + 0.5f * (dir.x * len);
    mUnits[index].mUnk410.z = 0.5f * mUnits[index].mUnk410.z + 0.5f * (dir.y * len);

    pos = player->GetPosition();
    pos.y += height + mUnits[index].mUnk41C;
    mUnits[index].mUnk404 = pos - (mPosition + mUnits[index].mUnk3F8);

    mUnits[index].mUnk404.x =
        mUnits[index].mUnk404.x * atn::math::fn_801C1060(mUnits[index].mUnk420) -
        mUnits[index].mUnk404.z * atn::math::fn_803D6E7C(mUnits[index].mUnk420);
    mUnits[index].mUnk404.z =
        mUnits[index].mUnk404.z * atn::math::fn_801C1060(mUnits[index].mUnk420) +
        mUnits[index].mUnk404.x * atn::math::fn_803D6E7C(mUnits[index].mUnk420);

    dir.Set(mUnits[index].mUnk404.x, mUnits[index].mUnk404.z);
    if (dir.x * dir.x + dir.y * dir.y < 0.1f) {
        mUnits[index].mUnk404.x *= 10.0f;
        mUnits[index].mUnk404.z *= 10.0f;
    }

    float inv = 1.0f / dir.GetLength();
    dir.x *= inv;
    dir.y *= inv;
    mUnits[index].mUnk404.x += 10.0f * dir.x;
    mUnits[index].mUnk404.z += 10.0f * dir.y;

    atn::Vector2 forward(atn::math::fn_803D6E7C(mRotation.y), atn::math::fn_801C1060(mRotation.y));
    if (dir.Dot(forward) < 0.0f) {
        mUnits[index].mUnk404.x *= -1.0f;
        mUnits[index].mUnk404.z *= -1.0f;
    }
}

}  // namespace gmk
