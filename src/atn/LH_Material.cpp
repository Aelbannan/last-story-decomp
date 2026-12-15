#include "atn/LH_Material.h"

namespace atn {
class Loader;
} // namespace atn

extern "C" atn::LoadCore* fn_80474678(atn::Loader* loader, const char* name, int flag);
extern "C" atn::Loader* lbl_8087F518;

namespace atn {

void LH_Material::VFunc01(const char* name) {
    Release();
    mCore = fn_80474678(lbl_8087F518, name, 1);
}

} // namespace atn
