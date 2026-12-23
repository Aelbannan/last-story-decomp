#pragma once
#ifndef ATN_SHADER_H
#define ATN_SHADER_H

#include "std/vector.h"

namespace atn {

class LH_Model;
class Material;
class MaterialChunk;

// sizeof 0x14 (allocated in 0x8008BD10). The name is in LastWorld_tools.rso.
class Shader {
public:
    Shader(LH_Model* model, MaterialChunk* chunk);  // 0x800C41D0
    ~Shader();                                      // 0x800C49F0

    MaterialChunk* mUnk00;       // +0x00
    unsigned char mUnk04[0xC];   // +0x04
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
};

}  // namespace atn

extern "C" atn::Unk8087EFE0* lbl_8087EFE0;

#endif  // ATN_SHADER_H
