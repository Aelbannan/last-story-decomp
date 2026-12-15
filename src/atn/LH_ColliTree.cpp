#include "atn/LH_ColliTree.h"

namespace atn {
class Loader;
} // namespace atn

extern "C" atn::LoadCore* fn_80472DCC(atn::Loader* loader, const char* name, int flag);
extern "C" atn::Loader* lbl_8087F518;

namespace atn {

void LH_ColliTree::VFunc01(const char* name) {
    Release();
    mCore = fn_80472DCC(lbl_8087F518, name, 1);
}

} // namespace atn
