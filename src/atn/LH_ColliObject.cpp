#include "atn/LH_ColliObject.h"

namespace atn {
class Loader;
} // namespace atn

extern "C" atn::LoadCore* fn_80472A9C(atn::Loader* loader, const char* name, int flag);
extern "C" atn::Loader* lbl_8087F518;

namespace atn {

void LH_ColliObject::VFunc01(const char* name) {
    Release();
    mCore = fn_80472A9C(lbl_8087F518, name, 1);
}

} // namespace atn
