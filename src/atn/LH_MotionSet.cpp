#include "atn/LH_MotionSet.h"
#include "atn/LoadMotionSet.h"
#include "atn/Loader.h"

namespace atn {
class Loader;
} // namespace atn

extern "C" atn::LoadMotionSet* fn_8047749C(atn::Loader* loader, const char* name, int flag);

namespace atn {

void LH_MotionSet::VFunc01(const char* name) {
    LoadMotionSet* core;
    Release();
    core = fn_8047749C(atn::Loader::sInstance, name, 1);
    mCore = core;
    core->mLoadParam = mLoadParam;
}

} // namespace atn
