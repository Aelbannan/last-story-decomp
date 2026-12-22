#include "atn/LH_ColliTree.h"

#include "atn/Loader.h"

namespace atn {
class Loader;
} // namespace atn

extern "C" atn::LoadCore* fn_80472DCC(atn::Loader* loader, const char* name, int flag);

namespace atn {

void LH_ColliTree::VFunc01(const char* name) {
    Release();
    mCore = fn_80472DCC(atn::Loader::sInstance, name, 1);
}

} // namespace atn
