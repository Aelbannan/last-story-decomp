#include "atn/LH_Effect.h"

namespace atn {
class Loader;
} // namespace atn

extern "C" atn::LoadCore* fn_8047392C(atn::Loader* loader, const char* name, int flag);
extern "C" atn::Loader* lbl_8087F518;

namespace atn {

void LH_Effect::VFunc01(const char* name) {
    Release();
    mCore = fn_8047392C(lbl_8087F518, name, 1);
}

} // namespace atn
