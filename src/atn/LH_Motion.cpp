#include "atn/LH_Motion.h"

namespace atn {
class Loader;
} // namespace atn

extern "C" atn::LoadCore* fn_804766B0(atn::Loader* loader, const char* name, int flag);
extern "C" atn::Loader* lbl_8087F518;

namespace atn {

void LH_Motion::VFunc01(const char* name) {
    Release();
    mCore = fn_804766B0(lbl_8087F518, name, 1);
}

} // namespace atn
