#include "Event/MotionData.h"

extern "C" Event::MotionObj* fn_80084320(unsigned int, int, const char*, const char*, int);
extern "C" Event::MotionObj* fn_800A03A0(Event::MotionObj*);
extern "C" void fn_800A03E4(Event::MotionObj*, const char*);
extern "C" int fn_800A0448(Event::MotionObj*);
extern "C" void fn_80473F88(Event::MotionObj*);
extern "C" void fn_80473E8C(Event::MotionObj*, int);

extern const char lbl_8073E780[];

namespace Event {

void MotionData::Load() {
    MotionObj* obj = fn_80084320(12, 4, lbl_8073E780, lbl_8073E780, 0);
    if (obj != 0) {
        obj = fn_800A03A0(obj);
    }
    mMotion = obj;
    fn_800A03E4(obj, GetName());
}

void MotionData::Release() {
    MotionObj* obj = mMotion;
    if (obj != 0) {
        fn_80473F88(obj);
        obj->mField08 = 0;
        MotionObj* obj2 = mMotion;
        if (obj2 != 0) {
            if (obj2 != 0) {
                fn_80473E8C(obj2, 0);
            }
            ::operator delete(obj2);
        }
        mMotion = 0;
    }
}

int MotionData::IsLoaded() {
    return fn_800A0448(mMotion) == 0;
}

}  // namespace Event
