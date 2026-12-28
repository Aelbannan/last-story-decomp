#include "gmk/Leaf.h"
#include "CharaTask.h"
#include "Config.h"
#include "EnemyManager.h"
#include "EnemyTask.h"
#include "FriendManager.h"
#include "MemoryTag.h"
#include "NpcManager.h"
#include "NpcTask.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "atn/Csv.h"
#include "atn/MatrixUtil.h"
#include "atn/MindowsFolder.h"
#include "atn/ModelInstance.h"
#include "atn/StringUtil.h"
#include "atn/Vector2.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

namespace gmk {

Leaf* Leaf::SetTask(atn::Task* parent, int id, int no) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) Leaf(parent, id, no);
    }
    return 0;
}

Leaf::~Leaf() {
    for (unsigned int i = 0; i < mPieces.size(); i++) {
        if (mPieces[i].mInstance != 0) {
            delete mPieces[i].mInstance;
        }
    }
}

bool Leaf::Query() {
    if (CheckCommonState() == 0) {
        for (int i = 0; i < mNumLeaf; i++) {
            if (mPieces[i].mInstance->mEntry->fn_8009FFCC()) {
                return false;
            }
        }
        fn_80400D08();
        return true;
    }
    return false;
}

inline void Leaf::UpdateInstance(int index) {
    mPieces[index].mInstance->fn_8009EB20();
    atn::Matrix3x4 rotation = atn::EulerMatrix(mPieces[index].mUnk10);
    atn::Matrix3x4 scale = atn::ScaleMatrix(atn::Vector3(2.0f, 2.0f, 2.0f));
    atn::Matrix3x4 world = rotation * scale;
    world.SetTranslation(mPosition.x + mPieces[index].mUnk04.x, mPosition.y + mPieces[index].mUnk04.y,
                         mPosition.z + mPieces[index].mUnk04.z);
    mPieces[index].mInstance->fn_8009EE30(world);
}

void Leaf::LoopExecute() {
    switch (mUnkF4) {
    case 0:
        fn_80400D08();
        break;
    case 1: {
        typedef void (Leaf::*TypeFunc)();
        static const TypeFunc sTypeFuncs[3] = {
            &Leaf::fn_8040161C,
            &Leaf::fn_80402764,
            &Leaf::fn_80401BF0,
        };
        if (0 <= mType && mType < 3) {
            (this->*sTypeFuncs[mType])();
        }
        float vel = mUnk10C - 0.03f;
        mUnk10C = vel < mWindVel ? mWindVel : vel;
        break;
    }
    default:
        break;
    }

    for (int i = 0; i < mNumLeaf; i++) {
        static int sUnk8087DF58 = 1;
        if (sUnk8087DF58) {
            UpdateInstance(i);
        }
    }
}

void Leaf::Draw() {
    for (int i = 0; i < mNumLeaf; i++) {
        if (Config::instance_->mUnk018) {
            atn::ModelInstance* inst = mPieces[i].mInstance;
            if (mVisible) {
                inst->mScene = 0;
                inst->fn_8009E6EC(1);
            }
        }
    }
}

void Leaf::fn_80400D08() {
    atn::Matrix3x4 mtx;
    mtx.SetIdentity();
    mtx.Rotate(mRotation);
    mWindDir.fn_80011410(mtx);

    int i;
    for (i = 0; i < mNumLeaf; i++) {
        float angle = atn::math::DegreeToRadian((float)(rand() % 361));
        mPieces[i].mUnk04 = atn::Vector3(
            atn::math::fn_801C1060(angle) * (mSize * ((float)(rand() % 1001) / 1000.0f)),
            (float)(rand() % (int)mSize) - mSize / 2.0f,
            atn::math::fn_803D6E7C(angle) * (mSize * ((float)(rand() % 1001) / 1000.0f)));
        mPieces[i].mUnk10 = atn::Vector3(0.0f, 0.0f, 0.0f);
        mPieces[i].mUnk1C = 0.0f;
        mPieces[i].mUnk20 = 0.0f;
        mPieces[i].mUnk24 = 0.0f;
    }

    if (mType != 2) {
        for (i = 0; i < mNumLeaf; i++) {
            float angle = atn::math::DegreeToRadian((float)(rand() % 361));
            mPieces[i].mUnk04.x =
                atn::math::fn_801C1060(angle) * (mSize * ((float)(rand() % 1001) / 1000.0f)) +
                mWindDir.x * (mFlowLength * ((float)(rand() % 1001) / 1000.0f));
            mPieces[i].mUnk04.y = mWindDir.y * (mFlowLength * ((float)(rand() % 1001) / 1000.0f));
            mPieces[i].mUnk04.z =
                atn::math::fn_803D6E7C(angle) * (mSize * ((float)(rand() % 1001) / 1000.0f)) +
                mWindDir.z * (mFlowLength * ((float)(rand() % 1001) / 1000.0f));
        }
    }

    mUnkF4 = 1;
}

void Leaf::Slot6() {
    atn::CsvTab csv(mFile.GetBuffer(), mFile.GetSize());
    char modelName[256];
    memset(modelName, 0, sizeof(modelName));
    int i;

    do {
        char* token = csv.GetNextCell();
        if (token[0] == ';') {
            continue;
        }
        if (strcmp(token, "MODEL_INSTANCE") == 0) {
            char* name = csv.GetNextCell();
            memcpy(modelName, name, strlen(name) + 1);
        } else if (strcmp(token, "PARAM") == 0) {
            mType = atoi(csv.GetNextCell());
            mNumLeaf = atoi(csv.GetNextCell());
            mWindVel = mUnk10C = atn::atof(csv.GetNextCell());
            if (mType == 1) {
                mWindVel = mUnk10C = 2.0f;
            }
            mFlowLength = atn::atof(csv.GetNextCell());
            mSize = atn::atof(csv.GetNextCell());
            mSize = mSize > 0.1f ? mSize : 0.1f;
        }
    } while (csv.NextLine());

    mPieces.Create(mNumLeaf);
    for (i = 0; i < mNumLeaf; i++) {
        mPieces[i].mInstance =
            new (MEMORY_TAG_12, "", "", 0) atn::ModelInstance(atn::ModelInstanceEntry::fn_8009F788(modelName));
    }
}

Leaf::Piece::Piece() : mInstance(0) {}

void Leaf::fn_8040161C() {
    static unsigned int sUnk8087DF5C = 1;
    if (sUnk8087DF5C != 1) {
        return;
    }

    for (int i = 0; i < mNumLeaf; i++) {
        float speed = 10.0f * (mUnk10C / 30.0f) * (0.8f * ((float)(rand() % 1001) / 1000.0f)) + mUnk120;
        mPieces[i].mUnk04 += mWindDir * speed;

        atn::Vector3 diff = mPosition - (mPosition + mPieces[i].mUnk04);
        if (diff.GetSquareLength() > mFlowLength * mFlowLength) {
            float angle = atn::math::DegreeToRadian((float)(rand() % 361));
            mPieces[i].mUnk04.x = atn::math::fn_801C1060(angle) * (mSize * ((float)(rand() % 1001) / 1000.0f));
            mPieces[i].mUnk04.y = mSize * ((float)(rand() % 1001) / 1000.0f);
            mPieces[i].mUnk04.z = atn::math::fn_803D6E7C(angle) * (mSize * ((float)(rand() % 1001) / 1000.0f));
        }

        if (mType == 1 || mPieces[i].mUnk04.y > 0.0f) {
            mPieces[i].mUnk04.y += -0.1f * (float)(rand() % 10);
        }
        if (mType != 1) {
            mPieces[i].mUnk04.y += speed * (0.5f * ((float)(rand() % 1001) / 1000.0f));
        }

        mPieces[i].mUnk10.x += 0.1f * (float)(rand() % 20) + mUnk10C;
        mPieces[i].mUnk10.y += 0.1f * (float)(rand() % 20) + mUnk10C;
        mPieces[i].mUnk10.z += 0.1f * (float)(rand() % 20) + mUnk10C;
    }

    if (rand() % 100 == 0) {
        mUnk10C += 0.1f;
    }

    if (mUnk128 > 0) {
        mUnk128--;
        if (mUnk120 < mUnk124) {
            mUnk120 += mUnk124 / 30.0f;
        }
    } else if (mUnk120 > 0.0f) {
        mUnk120 *= 0.95f;
        if (mUnk120 < 0.01f) {
            mUnk120 = 0.0f;
        }
    }
}

void Leaf::fn_80401BF0() {
    if (PlayerManager::instance_ != 0) {
        fn_80401E50(PlayerManager::instance_->GetCharaTop());
    }
    if (FriendManager::instance_ != 0) {
        for (PlayerTask* p = FriendManager::instance_->GetFriendTop(); p != 0; p = p->GetNext()) {
            if (p->IsUnkD()) {
                fn_80401E50(p);
            }
        }
    }
    if (EnemyManager::instance_ != 0) {
        for (EnemyTask* p = EnemyManager::instance_->GetCharaTop(); p != 0; p = p->GetNext()) {
            if (p->IsUnkD()) {
                fn_80401E50(p);
            }
        }
    }
    if (NpcManager::instance_ != 0) {
        for (NpcTask* p = NpcManager::instance_->GetCharaTop(); p != 0; p = p->GetNext()) {
            if (p->IsUnkD()) {
                fn_80401E50(p);
            }
        }
    }
    fn_804023E0();
}

void Leaf::fn_80401E50(CharaTask* chara) {
    bool isAttack = (chara->mCtrlMode == 6 && chara->mUnk560 >= 4 && chara->mUnk560 < 12);
    isAttack &= (chara->mActionMode == 1);
    isAttack &= chara->fn_80158CA4();

    for (int i = 0; i < mNumLeaf; i++) {
        atn::Vector2 diff((mPosition.x + mPieces[i].mUnk04.x) - chara->mPosition.x,
                          (mPosition.z + mPieces[i].mUnk04.z) - chara->mPosition.z);
        float lenSq = diff.x * diff.x + diff.y * diff.y;
        if (lenSq < 9.0f) {
            float dist = (float)sqrt(lenSq);
            mPieces[i].mUnk1C = (mPosition.x + mPieces[i].mUnk04.x) - chara->mPosition.x;
            mPieces[i].mUnk20 = (mPosition.z + mPieces[i].mUnk04.z) - chara->mPosition.z;
            Piece& piece = mPieces[i];
            float inv = 1.0f / (float)sqrt(piece.mUnk1C * piece.mUnk1C + piece.mUnk20 * piece.mUnk20);
            piece.mUnk1C *= inv;
            piece.mUnk20 *= inv;
            mPieces[i].mUnk24 = (1.0f - dist / 3.0f) * (1.9f * ((float)(rand() % 1001) / 1000.0f));
        } else if (isAttack) {
            diff.x = (mPosition.x + mPieces[i].mUnk04.x) -
                     (chara->mPosition.x +
                      chara->fn_8014052C().x * (10.0f + 5.0f * ((float)(rand() % 1001) / 1000.0f) - 2.5f));
            diff.y = (mPosition.z + mPieces[i].mUnk04.z) -
                     (chara->mPosition.z +
                      chara->fn_8014052C().z * (10.0f + 5.0f * ((float)(rand() % 1001) / 1000.0f) - 2.5f));
            float lenSq2 = diff.x * diff.x + diff.y * diff.y;
            if (lenSq2 < 225.0f) {
                float dist = (float)sqrt(lenSq2);
                mPieces[i].mUnk1C = (mPosition.x + mPieces[i].mUnk04.x) - chara->mPosition.x;
                mPieces[i].mUnk20 = (mPosition.z + mPieces[i].mUnk04.z) - chara->mPosition.z;
                float inv = 1.0f / (float)sqrt(mPieces[i].mUnk1C * mPieces[i].mUnk1C +
                                               mPieces[i].mUnk20 * mPieces[i].mUnk20);
                mPieces[i].mUnk1C = (inv * mPieces[i].mUnk1C) * (2.5f * ((float)(rand() % 1001) / 1000.0f) - 1.0f);
                mPieces[i].mUnk20 = (inv * mPieces[i].mUnk20) * (2.5f * ((float)(rand() % 1001) / 1000.0f) - 1.0f);
                mPieces[i].mUnk24 = (1.0f - dist / 15.0f) * (2.5f * ((float)(rand() % 1001) / 1000.0f));
            }
        }
    }
}

void Leaf::fn_804023E0() {
    for (int i = 0; i < mNumLeaf; i++) {
        if (mPieces[i].mUnk24 > 0.1f || mPieces[i].mUnk04.y > 0.01f) {
            mPieces[i].mUnk04.x +=
                (mPieces[i].mUnk1C * mPieces[i].mUnk24) * (4.0f * ((float)(rand() % 1001) / 1000.0f) - 1.5f);
            mPieces[i].mUnk04.z +=
                (mPieces[i].mUnk20 * mPieces[i].mUnk24) * (4.0f * ((float)(rand() % 1001) / 1000.0f) - 1.5f);
            mPieces[i].mUnk04.y += mPieces[i].mUnk24;
            float v = mPieces[i].mUnk24 - 0.1f;
            mPieces[i].mUnk24 = v < 0.0f ? 0.01f : v;
            mPieces[i].mUnk10.x += mPieces[i].mUnk04.y;
            mPieces[i].mUnk10.y += mPieces[i].mUnk04.y;
            mPieces[i].mUnk10.z += mPieces[i].mUnk04.y;
        }
        if (mType == 2) {
            mPieces[i].mUnk04.y += -0.1f * (float)(rand() % 10);
        }
        if (mType != 1 && mPieces[i].mUnk04.y <= 0.0f) {
            mPieces[i].mUnk04.y = 0.0f;
        } else {
            mPieces[i].mUnk04.x += mPieces[i].mUnk1C * (0.5f * ((float)(rand() % 1001) / 1000.0f));
            mPieces[i].mUnk04.z += mPieces[i].mUnk20 * (0.5f * ((float)(rand() % 1001) / 1000.0f));
        }
    }
}

void Leaf::fn_80402764() {
    fn_8040161C();
}

void Leaf::Slot25(atn::MindowsFolder* folder) {
    char name[32];
    MakeNameKey(name);
    atn::MindowsFolder* child = mFolder.CreateFolder(folder, name);
    child->AddInt("state", (int*)&mUnkF4, 0, 99, 1, 0, 0);
    child->AddVector3("pos", &mPosition, -9999.0f, 9999.0f, 0.25f, 0, 0);
    child->AddVector3Radian("rot", &mRotation, -(float)M_PI, (float)M_PI, (float)M_PI / 60.0f, 0, 0);
    child->AddVector3("scl", &mScale, -9999.0f, 9999.0f, 0.25f, 0, 0);
    child->AddBool("isShow", &mVisible, 0, 0);
    child->AddInt("type", &mType, 0, 99, 1, 0, 0);
    child->AddInt("numleaf", &mNumLeaf, 0, mNumLeaf, 1, 0, 0);
    child->AddVector3("winddir", &mWindDir, -9999.0f, 9999.0f, 0.25f, 0, 0);
    child->AddFloat("windvel", &mWindVel, -9999.0f, 9999.0f, 0.25f, 0, 0);
    child->AddFloat("flowlength", &mFlowLength, -9999.0f, 9999.0f, 0.25f, 0, 0);
    child->AddFloat("size", &mSize, 0.1f, 9999.0f, 0.1f, 0, 0);
}

float Leaf::Slot20() const {
    return mSize;
}

}  // namespace gmk
