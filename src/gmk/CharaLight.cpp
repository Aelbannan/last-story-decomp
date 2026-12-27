#include "gmk/CharaLight.h"
#include "EnemyManager.h"
#include "MapManager.h"
#include "MemoryTag.h"
#include "NpcManager.h"
#include "PlayerManager.h"
#include "atn/Csv.h"
#include "atn/MatrixUtil.h"
#include "atn/MindowsFolder.h"
#include "atn/RenderManager.h"
#include "atn/Scene.h"
#include "atn/StringUtil.h"

#include <boost/lambda/lambda.hpp>
#include <math.h>
#include <stdio.h>
#include <string.h>

extern const atn::Vector2 lbl_807C7028;  // (0, 0)

namespace gmk {

static void fn_804225E0(MapArea* area, void* data) {
    area->mScene.SetUnk074(static_cast<Unk800C16C0*>(data));
    area->mScene.mUnk0C8 = -1;
}

CharaLight* CharaLight::SetTask(atn::Task* parent, const gs::GimmickPoint* point) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) CharaLight(parent, point);
    }
    return 0;
}

CharaLight::CharaLight(atn::Task* parent, const gs::GimmickPoint* point)
    : GimmickCommon(parent, point->mGimmickId, point->mNo),
      mPoint(point),
      mUnk148(0),
      mUnk14C(0),
      mUnk150(0.0f),
      mUnk190(0.0f, 0.0f),
      mSize(0.0f, 0.0f) {
    mState = 0;
    mLight.mUnk04 = atn::Vector2(0.0f, 0.0f);
    mLight.mUnk0C = atn::Vector2(0.0f, 0.0f);
    mLight.mUnk24 = atn::Vector3(0.0f, -1.0f, 0.0f);
    mLight.mUnk00 = 0;
}

CharaLight::~CharaLight() {
    atn::RenderManager::instance_->fn_800C16B4()->SetUnk074(0);
    if (MapManager::instance_ != 0) {
        MapManager::instance_->fn_80491528(fn_804225E0, 0);
    }
}

bool CharaLight::Query() {
    if (CheckCommonState() != 0) {
        mState = 0;
        return false;
    }
    return true;
}

void CharaLight::Slot8() {
    atn::RenderManager::instance_->fn_800C16B4()->SetUnk074(&mLight);
    atn::Scene* scene = atn::RenderManager::instance_->fn_800C16B4();
    scene->mUnk0C8 = -1;
    MapManager::instance_->fn_80491528(fn_804225E0, &mLight);
    switch (mPoint->mIntParams[0]) {
    case 0:
        mUnk148 = PlayerManager::instance_->GetHead();
        break;
    case 1:
        mUnk148 = NpcManager::instance_->FindByField58(mPoint->mIntParams[1]);
        break;
    case 2:
        mUnk148 = EnemyManager::instance_->FindByField58(mPoint->mIntParams[1]);
        break;
    case 3:
        int id = mPoint->mIntParams[1];
        mUnk148 = PlayerManager::instance_->FindByField58(id);
        break;
    }
    mPosition = mPoint->mPosition;
    mRotation = atn::Vector3(0.0f, mPoint->mRotationY, 0.0f);
    mLight.mUnk04.x = mPosition.x;
    mLight.mUnk04.y = mPosition.z;
    ScriptParam param(1);
    ScriptTrigger(&param);
}

void CharaLight::LoopExecute() {
    if (mState == 0) {
        Slot8();
    }
    MapManager::instance_->fn_80491528(fn_804225E0, &mLight);
    mUnk150 += atn::math::DegreeToRadian(5.0f);
    mUnk150 = atn::NormalizeAngle(mUnk150);
    if (mState == 1) {
        mLight.mUnk0C = lbl_807C7028;
    } else if (mState >= 2) {
        int index = mState - 2;
        if (0 <= index && index < 5) {
            if ((float)mUnk14C < mUnk154[index].mUnk00) {
                mUnk14C++;
            }
            float rate;
            if (mUnk154[index].mUnk00 > 0.0f) {
                rate = (float)mUnk14C / mUnk154[index].mUnk00;
            } else {
                rate = 1.0f;
            }
            mLight.mUnk0C = atn::Lerp(mUnk190, mSize, rate);
            mLight.mUnk0C.x = MAX(1.0f, mLight.mUnk0C.x + 10.0f * atn::math::fn_803D6E7C(mUnk150));
            mLight.mUnk0C.y = MAX(1.0f, mLight.mUnk0C.y + 10.0f * atn::math::fn_803D6E7C(mUnk150));
        }
    }
    if (mUnk148 != 0) {
        mLight.mUnk04.x = mUnk148->mPosition.x;
        mLight.mUnk04.y = mUnk148->mPosition.z;
        mLight.mUnk24 = atn::Vector3(0.0f, 0.0f, 0.0f);
    } else {
        mLight.mUnk04.x = mPosition.x;
        mLight.mUnk04.y = mPosition.z;
        mLight.mUnk24 = atn::Vector3(0.0f, 0.0f, 0.0f);
    }
}

void CharaLight::Draw() {}

bool CharaLight::Slot5() {
    return mLight.fn_800C1990();
}

void CharaLight::Slot6() {
    atn::CsvTab csv(mFile.GetBuffer(), mFile.GetSize());
    do {
        char* token = csv.GetNextCell();
        if (token[0] != ';') {
            if (strcmp(token, "TEXTURE") == 0) {
                mLight.fn_800C1814(csv.GetNextCell());
            } else if (strcmp(token, "PARAM") == 0) {
                int index = atn::atoi(csv.GetNextCell()) - 2;
                if (0 <= index && index < 5) {
                    mUnk154[index].mUnk00 = atn::atof(csv.GetNextCell());
                    mUnk154[index].mSize.x = atn::atof(csv.GetNextCell());
                    mUnk154[index].mSize.y = atn::atof(csv.GetNextCell());
                }
            }
        }
    } while (csv.NextLine());
}

int CharaLight::ScriptTrigger(ScriptParam* param) {
    if (param == 0) {
        return 0;
    }
    if (mState == param->mState) {
        return 0;
    }
    Slot26(param->mState);
    return mState;
}

void CharaLight::Slot26(int state) {
    mUnk14C = 0;
    mUnk190 = mLight.mUnk0C;
    if (state >= 2) {
        mSize = mUnk154[state - 2].mSize;
    }
    mState = state;
}

bool CharaLight::Slot22() {
    return mState >= 2 && mPoint->mUnk7C != 0;
}

void CharaLight::Slot25(atn::MindowsFolder* parent) {
    char name[32];
    MakeNameKey(name);
    atn::MindowsFolder* folder = mFolder.CreateFolder(parent, name);
    folder->AddInt("state", &mState, 0, 99, 1, 0, 0);
    atn::MindowsFolder* current = folder->AddFolder("CurrentParam");
    current->AddFloat("SizeX", &mSize.x, 0.0f, 10000.0f, 1.0f, 0, 0);
    current->AddFloat("SizeZ", &mSize.y, 0.0f, 10000.0f, 1.0f, 0, 0);
    for (int i = 0; i < 5; i++) {
        sprintf(name, "StateParam:%d", i + 2);
        atn::MindowsFolder* stateFolder = folder->AddFolder(name);
        stateFolder->AddFloat("SizeX", &mUnk154[i].mSize.x, 0.0f, 10000.0f, 1.0f, 0, 0);
        stateFolder->AddFloat("SizeZ", &mUnk154[i].mSize.y, 0.0f, 10000.0f, 1.0f, 0, 0);
    }
}

}  // namespace gmk
