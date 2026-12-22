#include "atn/LH_Texture.h"

#include "atn/Loader.h"

namespace atn {
class Loader;
} // namespace atn

extern "C" atn::LoadCore* fn_80478204(atn::Loader* loader, const char* name, int flag);

namespace atn {

void LH_Texture::VFunc01(const char* name) {
    Release();
    mCore = fn_80478204(atn::Loader::sInstance, name, 1);
}

} // namespace atn
