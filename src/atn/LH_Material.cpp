#include "atn/LH_Material.h"

#include "atn/LoadMaterial.h"
#include "atn/Loader.h"

namespace atn {

void LH_Material::VFunc01(const char* name) {
    Release();
    mCore = Loader::sInstance->Request<LoadMaterial>(name, 1);
}

} // namespace atn
