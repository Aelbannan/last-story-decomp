#include "atn/LH_Material.h"

#include "atn/LoadMaterial.h"
#include "atn/Loader.h"
#include "atn/Material.h"

namespace atn {

LoadMaterial::~LoadMaterial() {
    for (std::vector<Material*>::iterator material = mMaterials.begin(); material != mMaterials.end(); ++material) {
        delete *material;
    }
}

void LoadMaterial::VFunc01() {}

void LH_Material::VFunc01(const char* name) {
    Release();
    mCore = Loader::sInstance->Request<LoadMaterial>(name, 1);
}

} // namespace atn
