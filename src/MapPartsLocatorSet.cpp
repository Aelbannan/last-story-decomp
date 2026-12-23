#include "MapPartsLocatorSet.h"
#include "MemoryTag.h"

MapPartsLocatorSet* MapPartsLocatorSet::SetTask(atn::Task* parent, int type, atn::CsvTab& csv) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) MapPartsLocatorSet(parent, type, csv);
    }
    return 0;
}

MapPartsLocatorSet::~MapPartsLocatorSet() {
    for (unsigned int i = 0; i < mBuildings.size(); i++) {
        delete mBuildings[i];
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

bool MapPartsLocatorSet::Slot6(const atn::Vector3& pos) {
    return mHideBirdView && mHideY > 10.0f + pos.y;
}
