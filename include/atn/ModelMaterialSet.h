#pragma once
#ifndef ATN_MODELMATERIALSET_H
#define ATN_MODELMATERIALSET_H

#include "atn/Material.h"
#include "atn/SimpleArray.h"

namespace atn {

// Materials of a model, sizeof 0x30 (inline destructor in 0x8008AA90). The class name is in the RSO;
// that it names this type is inferred from ModelBase::GetMaterialSet.
class ModelMaterialSet {
public:
    ModelMaterialSet() {}
    ~ModelMaterialSet();  // 0x800899DC

    void fn_80089AD4();       // 0x80089AD4: frees the textures
    int fn_80089B5C() const;  // 0x80089B5C: is a texture still loading

    // Both inlined in ModelBase::IsLoading, the names are descriptive.
    int IsTextureLoading() const {
        int loading = 0;
        for (unsigned int i = 0; i < mMaterials.size(); i++) {
            for (int j = 0; j < mMaterials[i]->mTextureNum; j++) {
                Texture* texture = mMaterials[i]->mTextures[j].mTexture;
                if (texture != 0 && texture->IsLoading()) {
                    loading = 1;
                }
            }
        }
        return loading;
    }
    void InitMaterials() {
        for (unsigned int i = 0; i < mMaterials.size(); i++) {
            mMaterials[i]->fn_80081BD0();
        }
    }

    SimpleArray<Material*> mMaterials;  // +0x00
    SimpleArray<int> mLodMaterialNo[4]; // +0x08: per LOD, material number -> index in mMaterials (0x8008C62C)
    SimpleArray<int> mUnk28;            // +0x28: one fn_800804D0(material, 0xB) result per material
};

}  // namespace atn

#endif  // ATN_MODELMATERIALSET_H
