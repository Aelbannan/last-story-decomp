#include "gmk/RoomLight.h"
#include "MapManager.h"
#include "MemoryTag.h"
#include "atn/MathConstant.h"
#include "atn/Csv.h"
#include "atn/MindowsFolder.h"
#include "atn/RenderManager.h"
#include "atn/Scene.h"
#include "atn/StringUtil.h"

#include <math.h>
#include <string.h>

namespace gmk {

static void fn_8041FED8(MapArea* area, void* data) {
    RoomLight::LightParam* param = static_cast<RoomLight::LightParam*>(data);
    area->mScene.SetUnk074(&param->mLight);
    area->mScene.mCloudTargets = param->mUnk50;
}

RoomLight::RoomLight(atn::Task* parent, int id, int no)
    : GimmickCommon(parent, id, no),
      mUnkF4(0.0f),
      mUnkF8(0),
      mMaxSize(0.0f, 0.0f),
      mDefSize(0.0f, 0.0f) {
    mState = 0;
    mUnkFC.mLight.mCenter = atn::Vector2(0.0f, 0.0f);
    mUnkFC.mLight.mSize = atn::Vector2(0.0f, 0.0f);
    mUnkFC.mLight.mBlendMode = 0;
    mUnkFC.mUnk50 = -1;
}

RoomLight* RoomLight::SetTask(atn::Task* parent, int id, int no) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) RoomLight(parent, id, no);
    }
    return 0;
}

RoomLight::~RoomLight() {
    atn::RenderManager::instance_->GetMainScene()->SetUnk074(0);
}

bool RoomLight::Query() {
    if (CheckCommonState() != 0) {
        mState = 1;
        return false;
    }
    return true;
}

void RoomLight::Slot8() {
    atn::RenderManager::instance_->GetMainScene()->SetUnk074(&mUnkFC.mLight);
    atn::RenderManager::instance_->GetMainScene()->mCloudTargets = mUnkFC.mUnk50;
    MapManager::instance_->ForEachArea(fn_8041FED8, &mUnkFC);
    if (mLocData == 0) {
        mUnkF8 = 0;
    } else {
        mUnkF8 = (int)mUnkF4;
    }
    ScriptParam param(mLocData + 1);
    ScriptTrigger(&param);
}

void RoomLight::LoopExecute() {
    if (mState == 0) {
        Slot8();
    }
    float rate = 0.0f;
    atn::Vector2 size(0.0f, 0.0f);
    if (mState == 1) {
        if (mUnkF8 > 0) {
            mUnkF8--;
        }
        if (mUnkF4 > 0.0f) {
            rate = (float)mUnkF8 / mUnkF4;
        } else {
            rate = 0.0f;
        }
        size = mDefSize;
    } else if (mState == 2) {
        if ((float)mUnkF8 < mUnkF4) {
            mUnkF8++;
        }
        if (mUnkF4 > 0.0f) {
            rate = (float)mUnkF8 / mUnkF4;
        } else {
            rate = 1.0f;
        }
        size = mDefSize;
    }
    mUnkFC.mLight.mCenter.x = mPosition.x;
    mUnkFC.mLight.mCenter.y = mPosition.z;
    mUnkFC.mLight.mSize = atn::Lerp(size, mMaxSize, rate);
    mUnkFC.mLight.fn_800C18BC();
}

void RoomLight::Draw() {}

bool RoomLight::Slot5() {
    return mUnkFC.mLight.fn_800C1990();
}

void RoomLight::Slot6() {
    atn::CsvTab csv(mFile.GetBuffer(), mFile.GetSize());
    do {
        char* token = csv.GetNextCell();
        if (token[0] != ';') {
            if (strcmp(token, "TEXTURE") == 0) {
                mUnkFC.mLight.fn_800C1814(csv.GetNextCell());
                if (strcmp(csv.GetNextCell(), "WRAP_RELEAT") == 0) {
                    atn::Texture& tex = mUnkFC.mLight.mTextures[0];
                    tex.mWrapS = 1;
                    tex.mWrapT = 1;
                }
            } else if (strcmp(token, "PARAM") == 0) {
                mUnkF4 = atn::atof(csv.GetNextCell());
            } else if (strcmp(token, "SIZE") == 0) {
                mMaxSize.x = atn::atof(csv.GetNextCell());
                mMaxSize.y = atn::atof(csv.GetNextCell());
            } else if (strcmp(token, "DEF_SIZE") == 0) {
                mDefSize.x = atn::atof(csv.GetNextCell());
                mDefSize.y = atn::atof(csv.GetNextCell());
            } else if (strcmp(token, "MUL") == 0) {
                mUnkFC.mLight.mBlendMode = 0;
            } else if (strcmp(token, "MUL2") == 0) {
                mUnkFC.mLight.mBlendMode = 1;
            } else if (strcmp(token, "MUL4") == 0) {
                mUnkFC.mLight.mBlendMode = 2;
            } else if (strcmp(token, "ADD") == 0) {
                mUnkFC.mLight.mBlendMode = 3;
            } else if (strcmp(token, "ADDBIAS") == 0) {
                mUnkFC.mLight.mBlendMode = 4;
            } else if (strcmp(token, "SUB") == 0) {
                mUnkFC.mLight.mBlendMode = 5;
            } else if (strcmp(token, "SUBBIAS") == 0) {
                mUnkFC.mLight.mBlendMode = 6;
            } else if (strcmp(token, "DIRECTION") == 0) {
                float x = atn::atof(csv.GetNextCell());
                float y = atn::atof(csv.GetNextCell());
                float z = atn::atof(csv.GetNextCell());
                if (atn::Vector3(x, y, z).GetSquareLength() > 0.0001f) {
                    mUnkFC.mLight.mDirection = atn::Vector3(x, y, z).GetNormalize();
                } else {
                    mUnkFC.mLight.mDirection = atn::constant::VEC3_ZERO;
                }
            } else if (strcmp(token, "ROT") == 0) {
                mUnkFC.mLight.mAngle = atn::atof(csv.GetNextCell());
                mUnkFC.mLight.mAngleSpeed = atn::atof(csv.GetNextCell());
            } else if (strcmp(token, "SPEED") == 0) {
                float x = atn::atof(csv.GetNextCell());
                float y = atn::atof(csv.GetNextCell());
                mUnkFC.mLight.mSpeed = atn::Vector2(x, y);
            } else if (strcmp(token, "BACKGROUND") == 0) {
                mUnkFC.mUnk50 = 2;
            }
        }
    } while (csv.NextLine());
}

int RoomLight::ScriptTrigger(ScriptParam* param) {
    if (param == 0) {
        return 0;
    }
    Slot26(param->mState);
    return mState;
}

void RoomLight::Slot25(atn::MindowsFolder* parent) {
    char name[32];
    MakeNameKey(name);
    atn::MindowsFolder* folder = mFolder.CreateFolder(parent, name);
    folder->AddInt("state", &mState, 0, 99, 1, 0, 0);
    folder->AddVector3("pos", &mPosition, -9999.0f, 9999.0f, 0.25f, 0, 0);
    folder->AddVector3Radian("rot", &mRotation, -(float)M_PI, (float)M_PI, (float)M_PI / 60.0f, 0, 0);
    folder->AddVector3("scl", &mScale, -9999.0f, 9999.0f, 0.25f, 0, 0);
    folder->AddBool("isShow", &mVisible, 0, 0);
    folder->AddInt("locData", &mLocData, 0, 99, 1, 0, 0);
    mMotionCommand.fn_803F11F8(folder);
    // The original gives both entries the same member.
    folder->AddVector2("MinSize", &mMaxSize, -9999.0f, 9999.0f, 0.25f, 0, 0);
    folder->AddVector2("MaxSize", &mMaxSize, -9999.0f, 9999.0f, 0.25f, 0, 0);
}

}  // namespace gmk
