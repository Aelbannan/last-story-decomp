#include "gmk/Fireworks.h"
#include "Config.h"
#include "MapManager.h"
#include "MemoryTag.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"
#include "atn/RenderManager.h"
#include "atn/SE.h"
#include "atn/Scene.h"
#include "atn/StringUtil.h"

#include <stdlib.h>
#include <string.h>

static float sUnk8087DF90 = 0.1f;

namespace gmk {

static void fn_8041CD24(MapArea* area, void* data) {
    area->mScene.SetUnk074((atn::CoverageMap*)data);
    area->mScene.mCloudTargets = -1;
}

Fireworks* Fireworks::SetTask(atn::Task* parent, int id, int no) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) Fireworks(parent, id, no);
    }
    return 0;
}

Fireworks::Fireworks(atn::Task* parent, int id, int no)
    : GimmickCommon(parent, id, no),
      mUnk1FC(0.0f),
      mUnk200(0.0f),
      mUnk204(0.0f),
      mUnk208(0.0f),
      mUnk20C(0.0f),
      mUnk210(0.0f),
      mUnk214(60),
      mUnk218(0),
      mUnk21C(-1),
      mUnk220(0),
      mUnk224(300),
      mUnk228(0),
      mUnk22C(0),
      mLight("common/fireworks.texture") {
    mState = 0;
    mLight.mCenter = atn::Vector2(0.0f, 0.0f);
    mLight.mSize = atn::Vector2(0.0f, 0.0f);
    mLight.mBlendMode = 1;
}

Fireworks::~Fireworks() {
    atn::RenderManager::instance_->GetMainScene()->SetUnk074(0);
    if (MapManager::instance_ != 0) {
        MapManager::instance_->ForEachArea(fn_8041CD24, 0);
    }
}

bool Fireworks::Query() {
    if (mLight.fn_800C1990() || CheckCommonState() != 0) {
        mState = 1;
        return false;
    }
    return true;
}

void Fireworks::Slot8() {
    atn::RenderManager::instance_->GetMainScene()->SetUnk074(&mLight);
    atn::Scene* scene = atn::RenderManager::instance_->GetMainScene();
    scene->mCloudTargets = -1;
    MapManager::instance_->ForEachArea(fn_8041CD24, &mLight);
    ScriptParam param(mLocData + 1);
    ScriptTrigger(&param);
}

void Fireworks::LoopExecute() {
    if (mState == 0) {
        Slot8();
    }
    MapManager::instance_->ForEachArea(fn_8041CD24, &mLight);

    float lightSize = 0.0f;
    for (int i = mUnk278.size() - 1; i >= 0; i--) {
        if (mUnk278[i].mUnk00 > 0) {
            mUnk278[i].mUnk00--;
        } else {
            mUnk278[i].mUnk04--;
            if (mUnk278[i].mUnk04 > 0) {
                lightSize += mUnk278[i].mUnk08;
            } else {
                mUnk278.erase(&mUnk278[i]);
            }
        }
    }

    float size = mLight.mSize.x;
    float diff = lightSize - size;
    if (lightSize != size) {
        size += diff * sUnk8087DF90;
    }
    mLight.mSize = atn::Vector2(size, size);

    if (mUnk218 > 0) {
        mUnk218--;
        if (mUnk218 <= 0) {
            mUnk218 = 0;
            int idx = -1;
            if (mState == 2) {
                idx = rand() % 6;
            } else if (mState >= 3) {
                idx = mState - 3;
            }
            if (idx >= 0) {
                atn::Vector3 pos(mPosition.x + mUnk1FC, mPosition.y + mUnk200, mPosition.z + mUnk204);
                pos.x += mUnk208 * ((float)(rand() % 1001) / 1000.0f) - mUnk208 / 2.0f;
                pos.y += mUnk20C * ((float)(rand() % 1001) / 1000.0f) - mUnk20C / 2.0f;
                pos.z += mUnk210 * ((float)(rand() % 1001) / 1000.0f) - mUnk210 / 2.0f;
                atn::eff::nbEffGroup(this, 0);
                atn::EffectManager::instance_->PlayEfp(mEfp[idx], pos, mRotation, mScale.x);
                atn::SE::Play(mSe[idx].c_str(), 1.0f, 0, -1);
                mLight.mCenter = atn::Vector2(pos.x, pos.z);
                if (!mUnk278.full()) {
                    mUnk278.push_back(mEfpLight[idx]);
                }
            }
        }
    } else {
        if (mUnk22C > 0) {
            mUnk22C--;
        }
        if (mUnk22C <= 0 && mState > 1) {
            mUnk22C = 0;
            bool launch = true;
            if (mUnk21C > 0) {
                mUnk220--;
            }
            if (mUnk21C > 0 && mUnk220 <= 0) {
                launch = false;
            }
            if (launch) {
                mUnk22C = mUnk224;
                if (mUnk228 > 0) {
                    mUnk22C += (rand() % mUnk228) - (mUnk228 / 2);
                }
                mUnk218 = mUnk214;
            }
        }
    }
}

void Fireworks::Draw() {
    if (Config::instance_->mDrawGimmickName != 0) {
        fn_803EDCF4();
    }
}

bool Fireworks::Slot5() {
    for (int i = 0; i < 6; i++) {
        if (mEfp[i].IsLoading()) {
            return true;
        }
    }
    return false;
}

void Fireworks::Slot6() {
    atn::CsvTab csv(mFile.GetBuffer(), mFile.GetSize());
    char buf[256];
    do {
        char* token = csv.GetNextCell();
        if (token[0] != ';') {
            if (strcmp(token, "EFP") == 0) {
                strcpy(buf, csv.GetNextCell());
                int idx = atoi(csv.GetNextCell());
                mEfp[idx].LoadRequest(buf);
            } else if (strcmp(token, "EFPLIGHT") == 0) {
                int idx = atoi(csv.GetNextCell());
                int a = atoi(csv.GetNextCell());
                float b = atn::atof(csv.GetNextCell());
                int c = atoi(csv.GetNextCell());
                mEfpLight[idx].mUnk00 = a;
                mEfpLight[idx].mUnk08 = b;
                mEfpLight[idx].mUnk04 = c;
            } else if (strcmp(token, "SE") == 0) {
                strcpy(buf, csv.GetNextCell());
                int idx = atoi(csv.GetNextCell());
                mSe[idx] = buf;
            } else if (strcmp(token, "LAUNCH") == 0) {
                mUnk21C = atoi(csv.GetNextCell());
                mUnk224 = atoi(csv.GetNextCell());
                mUnk228 = atoi(csv.GetNextCell());
            } else if (strcmp(token, "EXPLODE") == 0) {
                mUnk214 = atoi(csv.GetNextCell());
                mUnk1FC = atn::atof(csv.GetNextCell());
                mUnk200 = atn::atof(csv.GetNextCell());
                mUnk204 = atn::atof(csv.GetNextCell());
                mUnk208 = atn::atof(csv.GetNextCell());
                mUnk20C = atn::atof(csv.GetNextCell());
                mUnk210 = atn::atof(csv.GetNextCell());
            }
        }
    } while (csv.NextLine());
}

int Fireworks::ScriptTrigger(ScriptParam* param) {
    if (param == 0) {
        return 0;
    }
    Slot26(param->mState);
    mUnk218 = 1;
    return mState;
}

}  // namespace gmk
