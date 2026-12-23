#include "atn/LH_Texture.h"

#include "atn/LoadTexture.h"
#include "atn/Loader.h"

namespace atn {

void LH_Texture::VFunc01(const char* name) {
    Release();
    mCore = Loader::sInstance->Request<LoadTexture>(name, 1);
}

} // namespace atn
