#include "MapPartsGimmickLoc.h"

#include "AreaEffConfig.h"
#include "GimmickCommon.h"
#include "GimmickManager.h"
#include "MapManager.h"
#include "MapPartsArea.h"
#include "MemoryTag.h"
#include "TownTask.h"
#include "atn/Crc.h"
#include "atn/EffectManager.h"
#include "atn/File.h"
#include "atn/LocatorFile.h"
#include "atn/MatrixUtil.h"
#include "atn/RenderManager.h"
#include "atn/StringUtil.h"
#include "boost/function.hpp"

#include <stdlib.h>
#include <string.h>

extern "C" {
// Turns the offsets in a loaded file into pointers; the callback gets the other sections of the file.
void fn_804714A4(int* file);
void fn_804714B0(int* file, char* buffer, unsigned int size, boost::function<void(int, void*, void*)>* callback,
                 int flags);

// Both work on all children of the task: show them again, and hide them.
void fn_800D4DB8(atn::Task* task);
void fn_800D4558(atn::Task* task);
}

MapPartsGimmickLoc* MapPartsGimmickLoc::SetTask(atn::Task* parent, int type, atn::CsvTab& csv) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) MapPartsGimmickLoc(parent, type, csv);
    }
    return 0;
}

MapPartsGimmickLoc::MapPartsGimmickLoc(atn::Task* parent, int type, atn::CsvTab& csv)
    : MapPartsBase(parent, type), mUnk50(0), mActive(0), mName(""), mVisible(true), mHideBirdView(false),
      mPosition(0.0f, 0.0f, 0.0f), mHideY(0.0f) {
    mFile.VFunc01(csv.GetNextCell());
    Slot8(csv);
}

MapPartsGimmickLoc::~MapPartsGimmickLoc() {
    for (unsigned int i = 0; i < mSwings.size(); i++) {
        delete mSwings[i];
    }
}

void MapPartsGimmickLoc::Slot8(atn::CsvTab& csv) {
    const char* word = csv.GetNextCell();
    do {
        if (strcmp(word, "") != 0) {
            if (strcmp(word, "POSITION") == 0) {
                mPosition.x = atn::atof(csv.GetNextCell());
                mPosition.y = atn::atof(csv.GetNextCell());
                mPosition.z = atn::atof(csv.GetNextCell());
            } else if (strcmp(word, "HIDE_BIRDVIEW") == 0) {
                mHideBirdView = true;
                mHideY = 1e16f;
            } else if (strcmp(word, "HIDE_BIRDVIEW_Y") == 0) {
                mHideBirdView = true;
                mHideY = atn::atof(csv.GetNextCell());
            } else {
                break;
            }
        }
        word = csv.GetNextCell();
    } while (word != 0 && strcmp("", word) != 0);
}

bool MapPartsGimmickLoc::Query() {
    switch (mUnk50) {
    case 0:
        if (mFile.IsLoading()) {
            return false;
        }
        {
            int file;
            fn_804714A4(&file);
            boost::function<void(int, void*, void*)> callback;
            fn_804714B0(&file, mFile.GetBuffer(), mFile.GetSize(), &callback, 0);
        }
        if (mFile.GetState() == 3) {
            const atn::LocatorFile* file = (const atn::LocatorFile*)(mFile.GetBuffer() + 0x10);
            if (mName == "" && strcmp(file->mTextureName, "") != 0) {
                std::string path = atn::FileGetBranchPath(mFile.GetName());
                path += "/textures/";
                path += file->mTextureName;
                mName = path.c_str();
            }
            if (!(mName == "")) {
                mTexture.LoadRequest(mName.c_str());
            }
        }
        mUnk50 = 1;
    case 1:
        if (mTexture.IsLoading()) {
            return false;
        }
        fn_804985E4();
        mUnk50 = 3;
    case 3:
        for (unsigned int i = 0; i < mBeInfos.size(); i++) {
            if (mBeInfos[i].mFile.IsLoading()) {
                return false;
            }
        }
        for (unsigned int i = 0; i < mSwings.size(); i++) {
            if (!mSwings[i]->fn_803FFF40()) {
                return false;
            }
        }
        if (!IsChildTaskAllQueried()) {
            return false;
        }
        mUnk50 = 4;
        break;
    }
    if (mUnk50 == 4) {
        if (mActive == 0) {
            mActive = 1;
            for (unsigned int i = 0; i < mBeInfos.size(); i++) {
                mBeInfos[i].mWait = mBeInfos[i].mInterval > 0 ? rand() % mBeInfos[i].mInterval : 0;
            }
        }
        if (TownTask::instance_ != 0 && TownTask::instance_->IsQueriedTask()) {
            GimmickManager::instance_->Start(this);
        }
        return true;
    }
    return false;
}

// Random value between two others. The name is descriptive.
inline float Random(float min, float max) {
    return (max - min) * (rand() % 1001 / 1000.0f) + min;
}

void MapPartsGimmickLoc::LoopExecute() {
    if (mVisible) {
        atn::EffectManager* effects = atn::EffectManager::instance_;
        if (mActive == 1) {
            for (unsigned int i = 0; i < mBeInfos.size(); i++) {
                if (mBeInfos[i].mMode == 0) {
                    mBeInfos[i].UpdateMatrix();
                    effects->SetUnkB8(1);
                    if (mBeInfos[i].mName == "be002_014") {
                        effects->fn_8031564C(1);
                    }
                    atn::eff::nbEffGroup(&mBeInfos[i], 0);
                    effects->PlayEx(&mBeInfos[i].mFile, -1, 5, &mBeInfos[i].mMatrix, 0, 0,
                                    mBeInfos[i].mScale + Random(-mBeInfos[i].mScaleRange, mBeInfos[i].mScaleRange),
                                    &mBeInfos[i].mColor, 0, -1, 1);
                    if ((mBeInfos[i].mFlags & 1) == 1) {
                        effects->GroupSetFlag(&mBeInfos[i], 0, 8);
                    }
                    effects->GroupSetFlag(&mBeInfos[i], 0, 0x40);
                    if (mBeInfos[i].mFrames > 0 || mBeInfos[i].mInterval > 0) {
                        int frames = mBeInfos[i].mFrames;
                        if (mBeInfos[i].mInterval > 0) {
                            frames += rand() % (mBeInfos[i].mInterval * 2) - mBeInfos[i].mInterval;
                        }
                        effects->fn_8023A108(&mBeInfos[i], 0, frames);
                    }
                    effects->SetUnkB8(0);
                    if (mBeInfos[i].mName == "be002_014") {
                        effects->fn_8031564C(0);
                    }
                }
            }
            mActive = 2;
        } else if (mActive == 2) {
            for (unsigned int i = 0; i < mBeInfos.size(); i++) {
                if (mBeInfos[i].mMode == 1) {
                    if (mBeInfos[i].mWait <= 0) {
                        mBeInfos[i].UpdateMatrix();
                        effects->SetUnkB8(1);
                        atn::eff::nbEffGroup(&mBeInfos[i], 0);
                        effects->PlayEx(&mBeInfos[i].mFile, -1, 5, &mBeInfos[i].mMatrix, 0, 0,
                                        mBeInfos[i].mScale + Random(-mBeInfos[i].mScaleRange, mBeInfos[i].mScaleRange),
                                        &mBeInfos[i].mColor, 0, -1, 1);
                        effects->SetUnkB8(0);
                        if ((mBeInfos[i].mFlags & 1) == 1) {
                            effects->GroupSetFlag(&mBeInfos[i], 0, 8);
                        }
                        effects->GroupSetFlag(&mBeInfos[i], 0, 0x40);
                        mBeInfos[i].mWait = mBeInfos[i].mFrames;
                        if (mBeInfos[i].mInterval > 0) {
                            mBeInfos[i].mWait += rand() % (mBeInfos[i].mInterval * 2) - mBeInfos[i].mInterval;
                        }
                    } else {
                        mBeInfos[i].mWait--;
                    }
                }
                mBeInfos[i].UpdateMatrix();
            }
        }
        for (unsigned int i = 0; i < mSwings.size(); i++) {
            mSwings[i]->fn_804003E0();
        }
    }
}

void MapPartsGimmickLoc::Draw() {
    if (mVisible) {
        for (unsigned int i = 0; i < mSwings.size(); i++) {
            mSwings[i]->fn_804006E0();
        }
    }
}

void MapPartsGimmickLoc::fn_804985E4() {
    if (mFile.GetState() == 3) {
        const atn::LocatorFile* file = (const atn::LocatorFile*)(mFile.GetBuffer() + 0x10);
        std::string path = atn::FileGetBranchPath(mFile.GetName());
        std::vector<const atn::Locator*> effects;
        std::vector<std::pair<const atn::Locator*, int> > swings;
        for (int i = 0; i < file->mCount; i++) {
            const atn::Locator* locator = file->GetLocator(i);
            const char* name = locator->mName;
            if (strncmp(name, "gm", 2) == 0) {
                int id = atoi(name + 2) * 1000 + atoi(locator->mName + 6);
                int no = atoi(locator->mName + 10);
                int isSwing = 0;
                int flags = 0;
                if (TownTask::GetInstance() != 0 && id / 1000 == 10) {
                    switch (TownTask::GetInstance()->GetMapId()) {
                    case 1:
                    case 3:
                    case 6:
                        switch (id) {
                        case 10017:
                        case 10018:
                        case 10033:
                        case 10034:
                        case 10036:
                        case 10045:
                        case 10046:
                        case 10047:
                            flags = 1;
                            isSwing = 1;
                            break;
                        case 10013:
                        case 10019:
                        case 10020:
                        case 10021:
                            flags = 0;
                            isSwing = 1;
                            break;
                        }
                        break;
                    case 2:
                    case 4:
                    case 5:
                        switch (id) {
                        case 10017:
                        case 10018:
                        case 10033:
                        case 10034:
                        case 10036:
                        case 10045:
                        case 10046:
                        case 10047:
                            flags = 3;
                            isSwing = 1;
                            break;
                        case 10013:
                        case 10019:
                        case 10020:
                        case 10021:
                            flags = 2;
                            isSwing = 1;
                            break;
                        }
                        break;
                    }
                }
                if (isSwing) {
                    swings.push_back(std::make_pair(locator, flags));
                } else {
                    atn::Vector3 rotation(atn::math::DegreeToRadian(locator->mRotation.x),
                                          atn::math::DegreeToRadian(locator->mRotation.y),
                                          atn::math::DegreeToRadian(locator->mRotation.z));
                    const char* text = locator->mParam->mText;
                    atn::Csv csv(text, strlen(text));
                    csv.fn_80499388(1);
                    csv.GetNextCell();
                    int state = atoi(csv.GetNextCell());
                    int attribute = atoi(csv.GetNextCell());
                    GimmickCommon* gimmick = GimmickCommon::SetTask(this, id, no);
                    if (gimmick != 0) {
                        gimmick->SetPosition(locator->mPosition + mPosition);
                        gimmick->SetRotation(rotation);
                        gimmick->SetScale(locator->mScale);
                        gimmick->SetUnk58(state);
                        gimmick->fn_803EDB0C(&mTexture, locator);
                        gimmick->SetUnkA4(attribute);
                    }
                }
            } else if (strncmp(name, "be", 2) == 0) {
                effects.push_back(locator);
            }
        }

        if (!swings.empty()) {
            mSwings.Create(swings.size(), MEMORY_TAG_6, "SwingObjectInstances");
            for (unsigned int i = 0; i < swings.size(); i++) {
                const atn::Locator* locator = swings[i].first;
                int id = atoi(locator->mName + 2) * 1000 + atoi(locator->mName + 6);
                int no = atoi(locator->mName + 10);
                atn::Vector3 rotation(atn::math::DegreeToRadian(locator->mRotation.x),
                                      atn::math::DegreeToRadian(locator->mRotation.y),
                                      atn::math::DegreeToRadian(locator->mRotation.z));
                const char* text = locator->mParam->mText;
                atn::Csv csv(text, strlen(text));
                csv.fn_80499388(1);
                csv.GetNextCell();
                if ((atoi(csv.GetNextCell()) & 2) == 2) {
                    swings[i].second |= 2;
                }
                mSwings[i] =
                    new (MEMORY_TAG_6, "", "", 0) gmk::SwingObjectInstance(id, no, locator, swings[i].second);
                atn::Matrix3x4 matrix = atn::ScaleMatrix(locator->mScale);
                matrix.fn_801495E8(atn::EulerMatrix(rotation));
                matrix.fn_801495E8(atn::TransMatrix(locator->mPosition + mPosition));
                mSwings[i]->GetInstance()->fn_8009EE30(matrix);
                mSwings[i]->SetLightMap(&mTexture);
                const atn::LocatorParam* param = locator->mParam;
                mSwings[i]->GetInstance()->SetLightMapRect(param->mLightMapOffset, param->mLightMapScale);
            }
        }

        mBeInfos.Create(effects.size(), MEMORY_TAG_7, "BeInfoList");
        std::string directory("/map/be/");
        for (unsigned int i = 0; i < effects.size(); i++) {
            const atn::Locator* locator = effects[i];
            const char* text = locator->mParam->mText;
            atn::Csv csv(text, strlen(text));
            csv.fn_80499388(1);
            atn::Vector3 rotation(atn::math::DegreeToRadian(locator->mRotation.x),
                                  atn::math::DegreeToRadian(locator->mRotation.y),
                                  atn::math::DegreeToRadian(locator->mRotation.z));
            mBeInfos[i].mName = csv.GetNextCell();
            mBeInfos[i].mFile.LoadRequest((directory + mBeInfos[i].mName.c_str() + ".eff").c_str());
            mBeInfos[i].mPosition = locator->mPosition + mPosition;
            mBeInfos[i].mRotation = rotation;
            mBeInfos[i].mScale = locator->mScale.x;
            mBeInfos[i].UpdateMatrix();
            mBeInfos[i].mColor.Set(1.0f, 1.0f, 1.0f, 1.0f);
            mBeInfos[i].mMode = atoi(csv.GetNextCell());
            mBeInfos[i].mFrames = atoi(csv.GetNextCell());
            mBeInfos[i].mInterval = atoi(csv.GetNextCell());
            mBeInfos[i].mScaleRange = atn::atof(csv.GetNextCell());
            mBeInfos[i].mFlags = atoi(csv.GetNextCell());
            mBeInfos[i].mWait = mBeInfos[i].mInterval > 0 ? rand() % mBeInfos[i].mInterval : 0;
        }
    }
}

void MapPartsGimmickLoc::SetAreaEffConfig() {
    if (MapManager::instance_ != 0) {
        for (unsigned int i = 0; i < mBeInfos.size(); i++) {
            atn::Sphere sphere(mBeInfos[i].mPosition, 5.0f);
            MapPartsArea::Area* area = MapManager::instance_->FindArea(sphere);
            if (area != 0 && area->mEffConfig != 0) {
                mBeInfos[i].mColor = *area->mEffConfig->fn_80043014(0, mBeInfos[i].mName.c_str());
                if (mActive == 2) {
                    atn::EffectManager::instance_->fn_8023A184(&mBeInfos[i], 0, &mBeInfos[i].mColor);
                }
            }
        }
    }
}

void MapPartsGimmickLoc::fn_8049994C(const atn::Vector3& offset, const atn::Vector3& rotation) {
    for (unsigned int i = 0; i < mBeInfos.size(); i++) {
        mBeInfos[i].mPosition += offset;
        mBeInfos[i].mPosition.fn_80011410(atn::EulerMatrix(rotation));
        mBeInfos[i].mRotation += rotation;
    }
}

void MapPartsGimmickLoc::Start() {
    if (mActive == 0) {
        mActive = 1;
        for (unsigned int i = 0; i < mBeInfos.size(); i++) {
            mBeInfos[i].mWait = mBeInfos[i].mInterval > 0 ? rand() % mBeInfos[i].mInterval : 0;
        }
    }
}

void MapPartsGimmickLoc::Stop() {
    mActive = 0;
    atn::EffectManager* effects = atn::EffectManager::instance_;
    for (unsigned int i = 0; i < mBeInfos.size(); i++) {
        effects->GroupClear(&mBeInfos[i], 0, 0);
    }
}

void MapPartsGimmickLoc::fn_80499CCC(atn::Scene* scene) {
    for (GimmickCommon* gimmick = static_cast<GimmickCommon*>(mFirstChild); gimmick != 0;
         gimmick = static_cast<GimmickCommon*>(gimmick->GetNextSibling())) {
        gimmick->Slot13(scene);
    }
    for (unsigned int i = 0; i < mSwings.size(); i++) {
        mSwings[i]->SetScene(scene);
    }
}

void MapPartsGimmickLoc::fn_80499D60(MapPartsArea* areas) {
    for (unsigned int i = 0; i < mSwings.size(); i++) {
        atn::Sphere sphere = mSwings[i]->mInstance.mSphere;
        MapPartsArea::Area* area = areas->fn_804962B0(sphere);
        if (area != 0) {
            mSwings[i]->SetScene(&area->mScene);
        } else {
            mSwings[i]->SetScene(atn::RenderManager::instance_->fn_800C16B4());
        }
    }
}

void MapPartsGimmickLoc::Slot9(unsigned int nameCrc, int visible) {
    std::string name = atn::FileGetLeaf(mFile.GetName());
    if (nameCrc == atn::crc32(name.c_str()) || nameCrc == atn::crc32("<all>")) {
        mVisible = visible != 0;
        if (mVisible) {
            Start();
            fn_800D4DB8(this);
        } else {
            Stop();
            fn_800D4558(this);
        }
    }
}

bool MapPartsGimmickLoc::Slot6(const atn::Vector3& pos) {
    return mHideBirdView && mHideY > 10.0f + pos.y;
}
