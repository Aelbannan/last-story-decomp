#pragma once
#ifndef ATN_MODELMATERIALSET_H
#define ATN_MODELMATERIALSET_H

#include "atn/SimpleArray.h"

namespace atn {

class Material;

// Materials of a model, sizeof 0x30 (inline destructor in 0x8008AA90). The class name is in the RSO;
// that it names this type is inferred from ModelBase::GetMaterialSet.
class ModelMaterialSet {
public:
    ~ModelMaterialSet();  // 0x800899DC, deletes the materials

    SimpleArray<Material*> mMaterials;  // +0x00
    SimpleArray<int> mLodMaterialNo[4]; // +0x08: per LOD, material number -> index in mMaterials (0x8008C62C)
    SimpleArray<int> mUnk28;            // +0x28: one fn_800804D0(material, 0xB) result per material
};

}  // namespace atn

#endif  // ATN_MODELMATERIALSET_H
