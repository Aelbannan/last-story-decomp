#include "atn/LH_ColliObject.h"

#include "atn/Loader.h"

namespace atn {
class Loader;
} // namespace atn

extern "C" atn::LoadCore* fn_80472A9C(atn::Loader* loader, const char* name, int flag);

namespace atn {

void LH_ColliObject::VFunc01(const char* name) {
    Release();
    mCore = fn_80472A9C(atn::Loader::sInstance, name, 1);
}

} // namespace atn
