#include "Event/PoseData.h"

#include "MemoryTag.h"

namespace Event {

void PoseData::Load() {
    mPose = new (MEMORY_TAG_4, "", "", 0) atn::LH_Binary;
    mPose->VFunc01(GetName());
}

void PoseData::Release() {
    if (mPose != 0) {
        mPose->Release();
        delete mPose;
        mPose = 0;
        delete mField1C;
        mField1C = 0;
    }
}

int PoseData::IsLoaded() {
    if (mField1C != 0) {
        return 1;
    }
    return mPose->IsLoading() == 0;
}

}  // namespace Event
