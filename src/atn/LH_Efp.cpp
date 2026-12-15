#include "atn/LH_Efp.h"

namespace atn {
class Loader;
} // namespace atn

extern "C" atn::LoadCore* fn_80473C88(atn::Loader* loader, const char* name, int flag);
extern "C" atn::Loader* lbl_8087F518;

namespace atn {

void LH_Efp::VFunc01(const char* name) {
    Release();
    mCore = fn_80473C88(lbl_8087F518, name, 1);
}

} // namespace atn
