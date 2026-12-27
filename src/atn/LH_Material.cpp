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

void LoadMaterial::VFunc01() {
    if (mState == 2) {
        const char* buffer = GetBuffer();
        const char* text = buffer;
        int size = GetSize();
        while (text != 0 && text - buffer < (int)GetSize()) {
            Material* material = new (MEMORY_TAG_6, "", "", 0) Material(0);
            text = material->fn_8007C46C(GetName(), text, size);
            mMaterials.push_back(material);
            size = GetSize() - (text - buffer);
        }
        Clear();
        SetState(3);
    }
}

void LH_Material::VFunc01(const char* name) {
    Release();
    mCore = Loader::sInstance->Request<LoadMaterial>(name, 1);
}

const std::vector<Material*>& LH_Material::fn_80474860() const {
    return ((LoadMaterial*)mCore)->mMaterials;
}

int LH_Material::fn_8047486C() const {
    return mCore != 0 ? ((LoadMaterial*)mCore)->mMaterials.size() : 0;
}

} // namespace atn
