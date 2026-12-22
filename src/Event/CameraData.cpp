#include "Event/CameraData.h"

extern "C" Event::CameraObj* __nw__FUl9MemoryTagPCcPCci(unsigned int, int, const char*, const char*, int);
extern "C" void Release__Q23atn10LoadHandleFv(Event::CameraObj*);
extern "C" bool IsLoading__Q23atn10LoadHandleCFv(Event::CameraObj*);

extern const char lbl_8073E780[];

namespace Event {

void CameraData::Load() {
    CameraObj* obj = __nw__FUl9MemoryTagPCcPCci(8, 4, lbl_8073E780, lbl_8073E780, 0);
    obj = new (obj) CameraObj;
    mCamera = obj;
    obj->Load(GetName());
}

void CameraData::Release() {
    if (mCamera != 0) {
        Release__Q23atn10LoadHandleFv(mCamera);
        delete mCamera;
        mCamera = 0;
    }
}

int CameraData::IsLoaded() const {
    return IsLoading__Q23atn10LoadHandleCFv(mCamera) == 0;
}

}  // namespace Event
