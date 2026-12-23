#include "Event/MotionData.h"

#include "MemoryTag.h"

namespace Event {

void MotionData::Load() {
    mMotion = new (MEMORY_TAG_4, "", "", 0) atn::Motion;
    mMotion->LoadRequest(GetName());
}

void MotionData::Release() {
    if (mMotion != 0) {
        mMotion->Release();
        delete mMotion;
        mMotion = 0;
    }
}

int MotionData::IsLoaded() const {
    return mMotion->IsLoading() == 0;
}

}  // namespace Event
