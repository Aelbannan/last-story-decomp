#include "atn/LH_MotionCommandData.h"
#include "atn/LoadMotionCommandData.h"
#include "atn/Loader.h"

namespace atn {

void LH_MotionCommandData::VFunc01(const char* name) {
    LoadMotionCommandData* core;
    Release();
    core = Loader::sInstance->Request<LoadMotionCommandData>(name, 1);
    mCore = core;
    core->mCallback = mLoadParam;
}

MotionCommandSub* LH_MotionCommandData::fn_80476CE4() const {
    return mCore != 0 ? &((LoadMotionCommandData*)mCore)->mSub : 0;
}

} // namespace atn
