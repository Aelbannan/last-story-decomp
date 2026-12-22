#include "atn/LH_Xsca.h"

#include "atn/Loader.h"

namespace atn {
class Loader;
} // namespace atn

extern "C" atn::LoadCore* fn_80478518(atn::Loader* loader, const char* name, int flag);

namespace atn {

void LH_Xsca::VFunc01(const char* name) {
    Release();
    mCore = fn_80478518(atn::Loader::sInstance, name, 1);
}

} // namespace atn
