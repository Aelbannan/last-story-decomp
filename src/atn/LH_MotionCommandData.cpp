#include "atn/LH_MotionCommandData.h"
#include "atn/LoadMotionCommandData.h"
#include "atn/Loader.h"

namespace atn {
class Loader;
} // namespace atn

extern "C" atn::LoadMotionCommandData* fn_80476AC8(atn::Loader* loader, const char* name, int flag);

namespace atn {

void LH_MotionCommandData::VFunc01(const char* name) {
    LoadMotionCommandData* core;
    Release();
    core = fn_80476AC8(atn::Loader::sInstance, name, 1);
    mCore = core;
    core->mCallback = mLoadParam;
}

} // namespace atn
