#include "MapPartsLocatorSet.h"

#include "Config.h"
#include "MapPartsArea.h"
#include "MemoryTag.h"
#include "TownTask.h"
#include "atn/ChunkFile.h"
#include "atn/Crc.h"
#include "atn/File.h"
#include "atn/RenderManager.h"
#include "atn/StringUtil.h"

#include <stdio.h>
#include <string.h>

MapPartsLocatorSet* MapPartsLocatorSet::SetTask(atn::Task* parent, int type, atn::CsvTab& csv) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) MapPartsLocatorSet(parent, type, csv);
    }
    return 0;
}

MapPartsLocatorSet::MapPartsLocatorSet(atn::Task* parent, int type, atn::CsvTab& csv)
    : MapPartsBase(parent, type), mHideY(0.0f), mLightMapName(""), mModelFlags(9), mOcclusionModel(9),
      mParsed(0), mLightMapSet(0), mHideBirdView(0), mVisible(1), mHasOcclusionModel(0), mHasMergedModel(0) {
    const char* path = csv.GetNextCell();
    mFile.VFunc01(path);
    mName = mFile.GetName();

    if (Config::instance_->mUnk5B0 != 0) {
        char buf[0x100];
        sprintf(buf, "merge_%s_occ.model",
                atn::FileGetNameWithoutExtension(atn::FileGetLeaf(path)).c_str());
        if (atn::FileExist(buf)) {
            mHasOcclusionModel = 1;
            mOcclusionModel.LoadRequest(buf, 0);
        }
    }

    if (Config::instance_->mUnk5B4 != 0) {
        char buf[0x100];
        sprintf(buf, "merge_%s_loc.model",
                atn::FileGetNameWithoutExtension(atn::FileGetLeaf(path)).c_str());
        if (atn::FileExist(buf)) {
            mHasMergedModel = 1;
            mMergedModel.reset(new (MEMORY_TAG_12, "", "", 0) atn::ModelBase(9));
            mMergedModel->LoadRequest(buf, 0);
        }
    }

    const char* word = csv.GetNextCell();
    do {
        if (strcmp(word, "HIDE_BIRDVIEW") == 0) {
            mHideY = 1e16f;
            mHideBirdView = 1;
        } else if (strcmp(word, "HIDE_BIRDVIEW_Y") == 0) {
            mHideBirdView = 1;
            mHideY = atn::atof(csv.GetNextCell());
        } else if (strcmp(word, "LMAP") == 0) {
            mLightMapName = csv.GetNextCell();
        } else if (strcmp(word, "REFLECT") == 0) {
            mModelFlags |= 0x400;
        } else if (strcmp(word, "REFRACT") == 0) {
            mModelFlags |= 0x800;
        } else if (strcmp(word, "FORCE_REFLECT") == 0) {
            mModelFlags |= 0x1400;
        } else if (strcmp(word, "FORCE_REFRACT") == 0) {
            mModelFlags |= 0x1800;
        } else if (strcmp(word, "NO_SHADOW") == 0) {
            mModelFlags &= ~0x8;
        } else if (strcmp(word, "SHADOW_RECEIVER") == 0) {
            mModelFlags |= 0x8;
        } else if (strcmp(word, "NO_CLOUD_MAP") == 0) {
            mModelFlags |= 0x200000;
        } else if (strcmp(word, "CLOUD_MAP") == 0) {
            mModelFlags |= 0x100000;
        } else if (strcmp(word, "PROJECTED_SHADOW") == 0) {
            mModelFlags |= 0x8000;
        }
        word = csv.GetNextCell();
    } while (word != 0 && strcmp("", word) != 0);

    if (!mHideBirdView && strstr(mName.c_str(), "_hide.") != 0) {
        mHideBirdView = 1;
        mHideY = 1e16f;
    }
}

MapPartsLocatorSet::~MapPartsLocatorSet() {
    for (unsigned int i = 0; i < mBuildings.size(); i++) {
        delete mBuildings[i];
    }
}

bool MapPartsLocatorSet::Query() {
    if (mFile.IsLoading()) {
        return false;
    }
    if (!mParsed) {
        mParsed = 1;
        fn_8049B1F0();
        mFile.Release();
    }
    if (mTexture.IsLoading()) {
        return false;
    }
    if (!mHasMergedModel && !mLightMapSet) {
        mLightMapSet = 1;
        if (mTexture.IsValid()) {
            for (unsigned int i = 0; i < mBuildings.size(); i++) {
                mBuildings[i]->mInstance.mLightMap = &mTexture;
            }
        }
    }
    bool ready = true;
    if (mHasMergedModel) {
        bool notLoading = !mMergedModel->IsLoading();
        ready = mHasMergedModel && notLoading;
    } else {
        for (unsigned int i = 0; i < mBuildings.size(); i++) {
            ready = ready && mBuildings[i]->Query();
        }
    }
    if (mHasOcclusionModel) {
        ready = ready && !mOcclusionModel.IsLoading();
    }
    if (ready && IsChildTaskAllQueried()) {
        mBox = Slot7(0);
        return true;
    }
    return false;
}

void MapPartsLocatorSet::LoopExecute() {
    if (!mVisible) {
        return;
    }
    if (mHasMergedModel) {
        mMergedModel->fn_80092A4C();
        mMergedModel->fn_800902C0((atn::MotionBuffer*)0, boost::function<void(atn::MotionBuffer*, int)>());
    } else {
        for (unsigned int i = 0; i < mBuildings.size(); i++) {
            mBuildings[i]->Execute();
        }
    }
}

void MapPartsLocatorSet::Draw() {
    if (!mVisible) {
        return;
    }
    int drawFlag = 1;
    if (mHasOcclusionModel && Config::instance_->mUnk5B0 != 0) {
        drawFlag = 0;
        mOcclusionModel.DrawRegister();
    }
    if (mHasMergedModel) {
        mMergedModel->DrawRegister();
        return;
    }
    bool visible = true;
    if (TownTask::instance_ != 0 && !TownTask::instance_->IsFreezeTask()) {
        if (!atn::RenderManager::instance_->mCamera.mFrustum.fn_800502A8(mBox)) {
            visible = false;
        }
    }
    if (visible && Config::instance_->mUnk018 != 0) {
        for (unsigned int i = 0; i < mBuildings.size(); i++) {
            mBuildings[i]->Draw(drawFlag);
        }
    }
}

atn::AABB MapPartsLocatorSet::Slot7(atn::AABBTree* tree) {
    atn::AABB box;
    box.mMin = atn::Vector3(1e16f, 1e16f, 1e16f);
    box.mMax = atn::Vector3(-1e16f, -1e16f, -1e16f);
    for (unsigned int i = 0; i < mBuildings.size(); i++) {
        if (mBuildings[i]->mInstance.mEntry->mModel.fn_8000DD04() != 0) {
            atn::AABB aabb;
            aabb.mMin = mBuildings[i]->mInstance.mEntry->mModel.fn_8000DD04()->GetMin();
            aabb.mMax = mBuildings[i]->mInstance.mEntry->mModel.fn_8000DD04()->GetMax();
            aabb = aabb.fn_8008F5F8(mBuildings[i]->mInstance.mMtx);
            box = box.fn_80070C98(aabb);
        }
    }
    if (mHasMergedModel) {
        box = box.fn_80070C98(mMergedModel->fn_80095300());
    }
    return box;
}

void MapPartsLocatorSet::fn_8049B1F0() {
    if (mFile.GetState() != 3) {
        return;
    }
    atn::ChunkFile chunkFile;
    chunkFile.fn_804714B0(mFile.GetBuffer(), mFile.GetSize(), atn::ChunkFile::Callback(), 0);

    const atn::LocatorFile* file = atn::GetFirstChunk<atn::LocatorFile>(mFile.GetBuffer());
    std::string branchPath = atn::FileGetBranchPath(mFile.GetName());
    if (mLightMapName == "" && strcmp(file->mTextureName, "") != 0) {
        std::string texPath(branchPath);
        texPath += "/textures/";
        texPath += file->mTextureName;
        mLightMapName = texPath.c_str();
    }
    if (!(mLightMapName == "")) {
        mTexture.LoadRequest(mLightMapName.c_str());
    }
    if (mHasMergedModel) {
        return;
    }

    mBuildings.Create(file->mCount, MEMORY_TAG_6);
    for (int i = 0; i < file->mCount; i++) {
        const atn::Locator* locator = file->GetLocator(i);
        char path[0x100];
        sprintf(path, "data/building/%s.building", locator->mParam->mText);
        if (file->mKind == atn::LocatorFile::KIND_LOCS) {
            const atn::LocatorEx* locatorEx = &static_cast<const atn::LocatorEx*>(file->mLocators)[i];
            mBuildings[i] = new (MEMORY_TAG_12, "", "", 0) MapLocatorInstance(path, *locatorEx);
        } else {
            mBuildings[i] = new (MEMORY_TAG_12, "", "", 0) MapLocatorInstance(path, *locator);
        }
        mBuildings[i]->mInstance.mAttributes = mModelFlags;
    }
}

void MapPartsLocatorSet::SetModelFlags(int flags) {
    if (mHasMergedModel) {
        mMergedModel->mAttributes |= flags;
    }
    for (unsigned int i = 0; i < mBuildings.size(); i++) {
        mBuildings[i]->mInstance.mAttributes = flags;
    }
    mModelFlags = flags;
}

void MapPartsLocatorSet::SetScene(atn::Scene* scene) {
    if (mHasMergedModel) {
        mMergedModel->mScene = scene;
        return;
    }
    for (unsigned int i = 0; i < mBuildings.size(); i++) {
        mBuildings[i]->mInstance.mScene = scene;
    }
}

void MapPartsLocatorSet::fn_8049B7CC(MapPartsArea* area) {
    for (unsigned int i = 0; i < mBuildings.size(); i++) {
        atn::Sphere sphere = mBuildings[i]->mInstance.mSphere;
        MapPartsArea::Area* found = area->fn_804962B0(sphere);
        if (found != 0) {
            mBuildings[i]->mInstance.mScene = &found->mScene;
        } else {
            atn::Scene* scene = atn::RenderManager::instance_->fn_800C16B4();
            mBuildings[i]->mInstance.mScene = scene;
        }
    }
}

void MapPartsLocatorSet::Slot9(unsigned int nameCrc, int visible) {
    std::string leaf = atn::FileGetLeaf(mName.c_str());
    if (nameCrc == atn::crc32(leaf.c_str()) || nameCrc == atn::crc32("<all>")) {
        mVisible = visible;
    }
}

bool MapPartsLocatorSet::Slot6(const atn::Vector3& pos) {
    return mHideBirdView && mHideY > 10.0f + pos.y;
}
