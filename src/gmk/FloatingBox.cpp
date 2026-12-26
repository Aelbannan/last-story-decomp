#include "gmk/FloatingBox.h"

#include <math.h>
#include <string.h>

#include "Config.h"
#include "GimmickManager.h"
#include "MemoryTag.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "atn/ColliUtil.h"
#include "atn/Csv.h"
#include "atn/MindowsFolder.h"
#include "atn/StringUtil.h"
#include "db/MapTable.h"

namespace gmk {

FloatingBox* FloatingBox::SetTask(atn::Task* parent, int id, int no) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) FloatingBox(parent, id, no);
    }
    return 0;
}

FloatingBox::FloatingBox(atn::Task* parent, int id, int no)
    : GimmickCommon(parent, id, no),
      mModel(8, 0x20),
      mUnk848(1.0f),
      mUnk84C(0.0f),
      mUnk850(0.0f),
      mUnk878(0.0f) {
    mState = 0;
    mUnk854.clear();
}

FloatingBox::~FloatingBox() {}

bool FloatingBox::Query() {
    if (CheckCommonState() == 0) {
        atn::AABB box;
        box.mMin = mModel.fn_8000DD04()->GetMin();
        box.mMax = mModel.fn_8000DD04()->GetMax();
        atn::Vector3 halfSize;
        float dx = box.mMax.x - box.mMin.x;
        if (dx < 0.0f) {
            dx = -dx;
        }
        halfSize.x = dx / 2.0f;
        float dy = box.mMax.y - box.mMin.y;
        if (dy < 0.0f) {
            dy = -dy;
        }
        halfSize.y = dy / 2.0f;
        float dz = box.mMax.z - box.mMin.z;
        if (dz < 0.0f) {
            dz = -dz;
        }
        halfSize.z = dz / 2.0f;

        fn_803EDB18(&mModel);
        mColli.SetOwner(this);
        mColli.fn_800575BC(mPosition, mRotation, halfSize);
        return true;
    }
    return false;
}

void FloatingBox::Slot8() {
    Slot9();
    if (GetCurrentModel() != 0) {
        Update(*GetCurrentModel(), 1);
    }
    mColli.SetFlags(1);
    mModel.SetMotion(0, 0, 0.0f, 0, 1, 0.1f, 1);
    mModel.SetMotionSpeed(0, 0.0f);
    mModel.SetMotionFrame(0, 0.0f);
    mUnk83C = mPosition;
    ScriptParam param(1);
    ScriptTrigger(&param);
}

void FloatingBox::LoopExecute() {
    if (mState == 0) {
        Slot8();
    }
    if (PlayerManager::instance_ == 0) {
        return;
    }

    atn::AABB box;
    box.mMin = mModel.fn_8000DD04()->GetMin();
    box.mMax = mModel.fn_8000DD04()->GetMax();
    atn::Vector3 halfSize;
    float dx = box.mMax.x - box.mMin.x;
    if (dx < 0.0f) {
        dx = -dx;
    }
    halfSize.x = 1.1f * (dx / 2.0f);
    float dy = box.mMax.y - box.mMin.y;
    if (dy < 0.0f) {
        dy = -dy;
    }
    halfSize.y = dy / 2.0f;
    float dz = box.mMax.z - box.mMin.z;
    if (dz < 0.0f) {
        dz = -dz;
    }
    halfSize.z = 1.1f * (dz / 2.0f);

    if (mUnk84C > 0.0f) {
        mUnk84C -= 0.01f;
    }
    mUnk850 -= atn::math::DegreeToRadian(10.0f);

    for (PlayerTask* player = PlayerManager::GetInstance()->GetHead(); player != 0; player = player->GetNext()) {
        bool hit = false;
        atn::Vector3 diff = mPosition - player->GetPosition();
        if (diff.GetSquareLength() < 1.5f * (halfSize.z * halfSize.z)) {
            atn::Sphere sphere = player->fn_80176548(player->GetPosition());
            sphere.mCenter.y -= 5.0f;
            if (atn::fn_80051CD8(sphere, mColli.GetBound())) {
                hit = true;
            }
        }
        bool found = false;
        for (PlayerTask** it = mUnk854.begin(); it != mUnk854.end(); it++) {
            if (*it == player) {
                found = true;
                if (!hit) {
                    mUnk854.erase(it);
                }
                break;
            }
        }
        if (hit) {
            if (!found) {
                mUnk84C = mUnk848;
                mUnk854.push_back(player);
            }
            if (player->GetUnk570() > 0.5f) {
                mUnk84C = mUnk848;
            }
        }
    }

    if (mUnk84C <= 0.0f) {
        mUnk850 = 0.0f;
    }
    mPosition = mUnk83C;
    mPosition.y += mUnk84C * atn::math::fn_803D6E7C(mUnk850);
    mColli.fn_800575BC(mPosition, mRotation, halfSize);

    if (GetCurrentModel() != 0) {
        fn_803ED5D0(GetCurrentModel());
    }
    if (GetCurrentModel() != 0) {
        Update(*GetCurrentModel(), 1);
    }

    if (mUnk878) {
        for (GimmickCommon* gimmick = GimmickManager::instance_->GetHead(); gimmick != 0;
             gimmick = gimmick->GetNext()) {
        }
    }
}

void FloatingBox::Draw() {
    if (Config::instance_->mUnk018 != 0) {
        if (GetCurrentModel() != 0) {
            fn_803ED774(GetCurrentModel());
        }
    }
}

bool FloatingBox::Slot5() {
    return mModel.IsLoading() != 0;
}

void FloatingBox::Slot6() {
    atn::CsvTab csv(mFile.GetBuffer(), mFile.GetSize());
    do {
        char* token = csv.GetNextCell();
        if (token[0] == ';') {
            continue;
        }
        char name[256];
        if (strcmp(token, "MODEL") == 0) {
            mModel.LoadRequest(csv.GetNextCell(), 0);
            fn_803EC7A0(&mModel, &csv);
        } else if (strcmp(token, "MODEL_LOD") == 0) {
            strcpy(name, csv.GetNextCell());
            float dist = atn::atof(csv.GetNextCell());
            mModel.fn_80092F1C(name, 0, dist);
        } else if (strcmp(token, "MOTION") == 0) {
            strcpy(name, csv.GetNextCell());
            int motionId = db::GetMotionIdFromMotionName(csv.GetNextCell());
            mModel.LoadMotion(motionId, name);
        }
    } while (csv.NextLine());
}

int FloatingBox::ScriptTrigger(ScriptParam* param) {
    if (param == 0) {
        return 0;
    }
    mState = param->mState;
    if (mState < 0 || mState > 2) {
        mState = 0;
    }
    return mState;
}

void FloatingBox::Slot26(int state) {
    ScriptParam param(state);
    ScriptTrigger(&param);
}

bool FloatingBox::Slot22() {
    return mState == 2;
}

void FloatingBox::Slot25(atn::MindowsFolder* folder) {
    static int sUnk8087F4E0 = 0;
    if (sUnk8087F4E0 != 0) {
        return;
    }
    char name[32];
    MakeNameKey(name);
    atn::MindowsFolder* child = mFolder.CreateFolder(folder, name);
    child->AddInt("state", &mState, 0, 99, 1, 0, 0);
    child->AddVector3("pos", &mPosition, -9999.0f, 9999.0f, 0.25f, 0, 0);
    child->AddVector3Radian("rot", &mRotation, -(float)M_PI, (float)M_PI, (float)M_PI / 60.0f, 0, 0);
    child->AddVector3("scl", &mScale, -9999.0f, 9999.0f, 0.25f, 0, 0);
    child->AddBool("isShow", &mVisible, 0, 0);
    child->AddInt("locData", &mUnk58, 0, 99, 1, 0, 0);
    mMotionCommand.fn_803F11F8(child);
    mUnk878 = 1.0f;
    sUnk8087F4E0 = 1;
}

atn::Model* FloatingBox::GetCurrentModel() {
    return &mModel;
}

}  // namespace gmk
