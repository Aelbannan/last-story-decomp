#include "atn/LH_Efp.h"

#include "atn/Loader.h"

namespace atn {
class Loader;
} // namespace atn

extern "C" atn::LoadCore* fn_80473C88(atn::Loader* loader, const char* name, int flag);

namespace atn {

void LH_Efp::VFunc01(const char* name) {
    Release();
    mCore = fn_80473C88(atn::Loader::sInstance, name, 1);
}

} // namespace atn
