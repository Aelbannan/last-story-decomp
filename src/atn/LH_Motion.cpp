#include "atn/LH_Motion.h"

#include "atn/Loader.h"

namespace atn {
class Loader;
} // namespace atn

extern "C" atn::LoadCore* fn_804766B0(atn::Loader* loader, const char* name, int flag);

namespace atn {

void LH_Motion::VFunc01(const char* name) {
    Release();
    mCore = fn_804766B0(atn::Loader::sInstance, name, 1);
}

} // namespace atn
