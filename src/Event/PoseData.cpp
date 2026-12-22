#include "Event/PoseData.h"

extern "C" Event::PoseObj* __nw__FUl9MemoryTagPCcPCci(unsigned int, int, const char*, const char*, int);
extern "C" void Release__Q23atn10LoadHandleFv(Event::PoseObj*);
extern "C" int IsLoading__Q23atn10LoadHandleCFv(Event::PoseObj*);

extern const char lbl_8073E780[];

namespace Event {

void PoseData::Load() {
    PoseObj* obj = __nw__FUl9MemoryTagPCcPCci(8, 4, lbl_8073E780, lbl_8073E780, 0);
    obj = new (obj) PoseObj;
    mPose = obj;
    obj->Load(GetName());
}

void PoseData::Release() {
    if (mPose != 0) {
        Release__Q23atn10LoadHandleFv(mPose);
        delete mPose;
        mPose = 0;
        PoseExtra* extra = mField1C;
        if (extra != 0) {
            if (extra->mField08 != 0) {
                PoseExtraOwner* owner = static_cast<PoseExtraOwner*>(extra->mField08);
                owner->ReleaseExtra();
            }
            delete extra;
        }
        mField1C = 0;
    }
}

int PoseData::IsLoaded() {
    if (mField1C != 0) {
        return 1;
    }
    return IsLoading__Q23atn10LoadHandleCFv(mPose) == 0;
}

}  // namespace Event
