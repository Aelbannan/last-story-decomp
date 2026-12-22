#include "Event/MotionData.h"

extern "C" Event::MotionObj* __nw__FUl9MemoryTagPCcPCci(unsigned int, int, const char*, const char*, int);
extern "C" Event::MotionObj* fn_800A03A0(Event::MotionObj*);
extern "C" void fn_800A03E4(Event::MotionObj*, const char*);
extern "C" int fn_800A0448(Event::MotionObj*);
extern const char lbl_8073E780[];

namespace Event {

void MotionData::Load() {
    MotionObj* obj = __nw__FUl9MemoryTagPCcPCci(12, 4, lbl_8073E780, lbl_8073E780, 0);
    if (obj != 0) {
        obj = fn_800A03A0(obj);
    }
    mMotion = obj;
    fn_800A03E4(obj, GetName());
}

void MotionData::Release() {
    MotionObj* obj = mMotion;
    if (obj != 0) {
        obj->Release();
        obj->mField08 = 0;
        MotionObj* obj2 = mMotion;
        if (obj2 != 0) {
            obj2->MotionObj::~MotionObj();
            ::operator delete(obj2);
        }
        mMotion = 0;
    }
}

int MotionData::IsLoaded() const {
    return fn_800A0448(mMotion) == 0;
}

}  // namespace Event
