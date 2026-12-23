#include "atn/LoadMaterial.h"

#include "atn/Material.h"

namespace atn {

LoadMaterial::~LoadMaterial() {
    for (std::vector<Material*>::iterator material = mMaterials.begin(); material != mMaterials.end(); ++material) {
        delete *material;
    }
}

void LoadMaterial::VFunc01() {}

} // namespace atn
