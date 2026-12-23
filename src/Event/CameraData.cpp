#include "Event/CameraData.h"

#include "MemoryTag.h"

namespace Event {

void CameraData::Load() {
    mCamera = new (MEMORY_TAG_4, "", "", 0) atn::LH_Xsca;
    mCamera->VFunc01(GetName());
}

void CameraData::Release() {
    if (mCamera != 0) {
        mCamera->Release();
        delete mCamera;
        mCamera = 0;
    }
}

int CameraData::IsLoaded() const {
    return mCamera->IsLoading() == 0;
}

}  // namespace Event
