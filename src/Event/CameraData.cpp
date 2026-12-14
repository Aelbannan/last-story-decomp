#include "Event/CameraData.h"

extern "C" Event::CameraObj* fn_80084320(unsigned int, int, const char*, const char*, int);
extern "C" void fn_80473F88(Event::CameraObj*);
extern "C" bool fn_80473F50(Event::CameraObj*);

extern const char lbl_8073E780[];

namespace Event {

void CameraData::Load() {
    CameraObj* obj = fn_80084320(8, 4, lbl_8073E780, lbl_8073E780, 0);
    obj = new (obj) CameraObj;
    mCamera = obj;
    obj->Load(GetName());
}

void CameraData::Release() {
    if (mCamera != 0) {
        fn_80473F88(mCamera);
        delete mCamera;
        mCamera = 0;
    }
}

int CameraData::IsLoaded() {
    return !fn_80473F50(mCamera);
}

}  // namespace Event
