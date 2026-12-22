#include "atn/LH_Effect.h"

#include "atn/Loader.h"

namespace atn {
class Loader;
} // namespace atn

extern "C" atn::LoadCore* fn_8047392C(atn::Loader* loader, const char* name, int flag);

namespace atn {

void LH_Effect::VFunc01(const char* name) {
    Release();
    mCore = fn_8047392C(atn::Loader::sInstance, name, 1);
}

} // namespace atn
