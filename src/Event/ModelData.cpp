#include "Event/ModelData.h"
#include "MemoryTag.h"
#include "atn/Model.h"

namespace Event {

void ModelData::Load() {
    mModel = new (MEMORY_TAG_4, "", "", 0) atn::Model(0x100, 0x28);
    mModel->LoadRequest(GetName(), 0);
}

void ModelData::Release() {
    if (mModel != 0) {
        delete mModel;
        mModel = 0;
    }
}

int ModelData::IsLoaded() const {
    return mModel->IsLoading() == 0;
}

}  // namespace Event
