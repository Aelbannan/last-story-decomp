#include "gmk/Lemon.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "CharaTask.h"
#include "Config.h"
#include "MemoryTag.h"
#include "Random.h"
#include "atn/MathConstant.h"
#include "atn/ColliBase.h"
#include "atn/Csv.h"
#include "atn/MatrixUtil.h"
#include "atn/StringUtil.h"

namespace gmk {

namespace {

// Descriptive name; inlined in the constructor, which both SetTask functions inline (0x8041524C).
inline const char* GetModelName(int id) {
    static char sUnk807C88A0[64];
    sprintf(sUnk807C88A0, "gm%03d_%03d.building", id / 1000, id % 1000);
    return sUnk807C88A0;
}

}  // namespace

Lemon* Lemon::SetTask(atn::Task* parent, int id, int no) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) Lemon(parent, id, no);
    }
    return 0;
}

Lemon::Lemon(atn::Task* parent, int id, int no)
    : GimmickCommon(parent, id, no),
      mModel(atn::ModelInstanceEntry::fn_8009F788(GetModelName(id))),
      mUnk17C(0.0f, 0.0f, 0.0f),
      mUnk188(3.0f),
      mUnk18C(0.3f),
      mUnk190(0.8f),
      mUnk194(0),
      mUnk198(-1) {
    mState = 0;
    mModel.mEntry->mModel.mBoundScale = 2.0f;
}

Lemon* Lemon::SetTask(atn::Task* parent, const gs::GimmickPoint* point) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) Lemon(parent, point->mGimmickId, point->mNo);
    }
    return 0;
}

Lemon::~Lemon() {}

bool Lemon::Query() {
    return CheckCommonState() == 0;
}

void Lemon::LoopExecute() {
    if (mState == 0) {
        Slot8();
    }
    mPosition.y += 0.5f;
    atn::Matrix3x4 matrix;
    matrix = lbl_807C7060;
    atn::Matrix3x4 rotation = atn::EulerMatrix(mRotation);
    matrix.PreMultiply(atn::ScaleMatrix(mScale));
    matrix.PreMultiply(rotation);
    matrix.PreMultiply(atn::EulerMatrix(mRotOffset));
    matrix.SetTranslation(mPosition.x, mPosition.y, mPosition.z);
    mModel.SetMatrix(matrix);
    mPosition.y -= 0.5f;
    if (mState == 2) {
        fn_80415F6C();
    }
}

void Lemon::Draw() {
    if (mState == 1) {
        return;
    }
    mModel.mScene = 0;
    mModel.fn_8009E6EC(1);
}

bool Lemon::Slot5() {
    bool isLoading = false;
    if (mModel.mEntry->fn_8009FFCC() != 0) {
        isLoading = true;
    }
    return isLoading;
}

void Lemon::Slot6() {
    atn::CsvTab csv(mFile.GetBuffer(), mFile.GetSize());
    do {
        const char* token = csv.GetNextCell();
        if (token[0] == ';') {
            continue;
        }
        if (strcmp(token, "PARAM") == 0) {
            mUnk188 = atn::atof(csv.GetNextCell());
            mUnk18C = atn::atof(csv.GetNextCell());
            mUnk190 = atn::atof(csv.GetNextCell());
            mUnk194 = atoi(csv.GetNextCell());
        }
    } while (csv.NextLine());
}

void Lemon::Slot8() {
    mState = 2;
    atn::Matrix3x4 matrix;
    matrix = lbl_807C7060;
    atn::Matrix3x4 rotation = atn::EulerMatrix(mRotation);
    matrix.PreMultiply(atn::ScaleMatrix(mScale));
    matrix.PreMultiply(rotation);
    matrix.PreMultiply(atn::EulerMatrix(mRotOffset));
    matrix.SetTranslation(mPosition.x, mPosition.y, mPosition.z);
    mModel.SetMatrix(matrix);
}

int Lemon::ScriptTrigger(ScriptParam* param) {
    if (param == 0) {
        return 0;
    }
    switch (param->mState) {
    case 0:
        Slot8();
        break;
    case 1:
    case 2:
    case 4:
        mState = param->mState;
        break;
    case 3:
        mState = 2;
        mUnk17C = param->mUnk10->GetVelocity();
        mUnk17C.y = 2.0f;
        mUnk17C *= 1.0f + 0.2f * RANDOM_RATE() - 0.1f;
        break;
    }
    return mState;
}

void Lemon::fn_80415F6C() {
    if (mState != 2) {
        return;
    }
    int isHit = 0;
    atn::ColliSegment segment;
    segment.mStart = mPosition;
    segment.mEnd = mPosition + atn::Vector3(0.0f, mUnk188, 0.0f);
    mUnk17C.y += -98.1f / (Config::instance_->mFrameRate * Config::instance_->mFrameRate);
    atn::ColliEntry entry;
    atn::Sphere sphere;
    sphere.mCenter = mPosition;
    sphere.mCenter.y += mUnk188;
    sphere.mRadius = mUnk188;
    isHit = fn_80416268(&entry, sphere.mCenter, mUnk17C, sphere.mRadius);
    if (isHit != 0) {
        atn::Vector3 newPos = entry.mPosition - atn::Vector3(0.0f, mUnk188, 0.0f);
        atn::Vector3 normal = newPos - (mPosition + mUnk17C);
        if (normal.GetSquareLength() > 0.0f) {
            normal.Normalize();
        }
        atn::Vector3 vn = normal.Dot(mUnk17C) * normal;
        atn::Vector3 vt = mUnk17C - vn;
        mUnk17C = (-vn) * mUnk18C + vt * mUnk190;
        mPosition = newPos;
    } else {
        mPosition += mUnk17C;
    }
}

int Lemon::fn_80416268(atn::ColliEntry* result, const atn::Vector3& start, const atn::Vector3& move, float radius) {
    atn::Sphere sphere;
    atn::Vector3 velocity = move;
    int isHit = 0;
    int hitCount = 0;
    atn::ColliEntry* entries = lbl_8087EE98->GetEntries();
    atn::ColliTransform* transform = 0;
    unsigned int state = 0;
    sphere.mCenter = start;
    sphere.mRadius = radius;
    atn::Vector3 up(0.0f, 1.0f, 0.0f);

    if (velocity.GetSquareLength() > 0.25f * (radius * radius)) {
        atn::ColliEntry entry;
        atn::Vector3 end = velocity + start;
        if (lbl_8087EE98->FindSegmentHit(&entry, start, end, 0xE, 0, 0) != 0) {
            velocity = entry.mContact - start;
            velocity += (entry.mContactNormal * radius) * 0.5f;
        }
    }

    while (hitCount <= 1) {
        atn::Vector3 last;
        last = sphere.mCenter;
        sphere.mCenter += velocity;
        int count = lbl_8087EE98->fn_8004CCA0(entries, 0x100, &sphere, 0xE, 0, 0);
        if (count == 0) {
            break;
        }
        float nearest = 1e16f;
        int index = -1;
        for (int i = 0; i < count; i++) {
            float distance = last.GetSquareDistance(entries[i].mContact);
            if (nearest > distance) {
                nearest = distance;
                index = i;
            }
        }
        if (index < 0) {
            break;
        }
        hitCount++;
        isHit = 1;
        velocity = sphere.mCenter - entries[index].mPosition;
        atn::Vector3 offset = entries[index].mContactNormal * 0.001f;
        sphere.mCenter = entries[index].mPosition + offset;
        float dot = velocity.Dot(entries[index].mContactNormal);
        atn::Vector3 proj = entries[index].mContactNormal * dot;
        velocity -= proj;
    }

    if (result != 0) {
        result->mPosition = sphere.mCenter;
        result->mContact = sphere.mCenter;
        result->mTransform = transform;
        result->mFlags = state;
    }
    return isHit;
}

void Lemon::Slot25(atn::MindowsFolder* folder) {}

bool Lemon::Slot22() {
    return mState == 2;
}

}  // namespace gmk
