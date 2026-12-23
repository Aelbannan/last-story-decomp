#pragma once
#ifndef ATN_SHADER_H
#define ATN_SHADER_H

#include "atn/SimpleArray.h"
#include "std/vector.h"

namespace atn {

class LH_Model;
class Material;
class MaterialChunk;
class MaterialTexture;

// sizeof 0x14 (allocated in 0x8008BD10). The name is in LastWorld_tools.rso.
class Shader {
public:
    Shader(LH_Model* model, MaterialChunk* chunk);  // 0x800C41D0
    ~Shader();                                      // 0x800C49F0

    // Texture that the shader reads, sizeof 0xC. The names are descriptive.
    struct Slot {
        Slot() {}  // 0x800C442C

        int mType;                  // +0x00: of the texture (MaterialTexture::mType)
        int mMap;                   // +0x04: number of the texture in the chunk
        MaterialTexture* mDefault;  // +0x08: used if the material has none
    };

    SimpleArray<Slot> mSlots;    // +0x00: sorted by type (0x800C4444)
    SimpleArray<int> mSlotNo;    // +0x08: slot of each texture of the chunk
    MaterialChunk* mChunk;       // +0x10
};

// Shaders for the levels of detail, sizeof 0x10 (allocated in 0x8008BD10). The name is in LastWorld_tools.rso.
class ShaderLod {
public:
    struct Entry {
        Shader* mShader;  // +0x00
        float mDistance;  // +0x04
    };

    ShaderLod();   // 0x800C4E38
    ~ShaderLod();  // 0x800C4E50

    void fn_800C4ECC(Shader* shader, float distance);  // 0x800C4ECC: adds one
    void fn_800C4F38(Material** material);             // 0x800C4F38: creates a material for it

    int mRefCount;               // +0x00
    std::vector<Entry> mShaders;  // +0x04
};

// All loaded shaders. The name is unknown.
class Unk8087EFE0 {
public:
    ShaderLod* fn_800C5F5C(const char* name);  // 0x800C5F5C
    ShaderLod* fn_800C5FF0(unsigned int crc);  // 0x800C5FF0
    // 0x800C607C: material that replaces a missing one, for a negative material number.
    Material* fn_800C607C(int materialNo);
};

}  // namespace atn

extern "C" atn::Unk8087EFE0* lbl_8087EFE0;

#endif  // ATN_SHADER_H
