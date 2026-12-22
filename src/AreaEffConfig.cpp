#include "AreaEffConfig.h"

extern "C" void fn_80041B90(AreaEffConfig::Info* info, int flag);
extern "C" void fn_80041C0C(AreaEffConfig::Info* info, int flag);
extern "C" void fn_80041D44(AreaEffConfig* config);
extern "C" int IsLoading__Q23atn10LoadHandleCFv(Event::PoseObj* pose);
extern "C" void Release__Q23atn10LoadHandleFv(atn::LoadHandle* handle);
extern "C" void __destroy_new_array(AreaEffConfig::Info* items,
                                    void (*destroyEntry)(AreaEffConfig::Info*, int));

AreaEffConfig::InfoArray::~InfoArray() {
    if (mItems != 0) {
        __destroy_new_array(mItems, &fn_80041B90);
    }
    mItems = 0;
    mCount = 0;
}

AreaEffConfig::~AreaEffConfig() {}

bool AreaEffConfig::Query() {
    if (IsLoading__Q23atn10LoadHandleCFv(&mPoseObj) == 0) {
        fn_80041D44(this);
        Release__Q23atn10LoadHandleFv(&mPoseObj);
        mFlags |= 4;
        return true;
    }
    return false;
}
