#pragma once
#ifndef ATN_SHADER_H
#define ATN_SHADER_H

#include "atn/Material.h"
#include "atn/SimpleArray.h"
#include "std/vector.h"

namespace atn {

class LH_Model;
class MindowsFolder;

// sizeof 0x14 (allocated in 0x8008BD10). The name is in LastWorld_tools.rso.
class Shader {
public:
    Shader(LH_Model* model, const MaterialChunk* chunk);  // 0x800C41D0
    ~Shader();                                            // 0x800C49F0

    Material* fn_800C4A90();  // 0x800C4A90: creates a material with the settings of the chunk

    // Texture that the shader reads, sizeof 0xC. The names are descriptive.
    struct Slot {
        Slot() : mType(MaterialTexture::TYPE_NONE), mMap(-1), mDefault(0) {}  // 0x800C442C

        // For the sort in the constructor.
        bool operator<(const Slot& other) const {
            bool result = mType < other.mType;
            return result;
        }

        MaterialTexture::Type GetType() const { return mType; }
        int GetMap() const { return mMap; }

        MaterialTexture::Type mType;  // +0x00: MaterialTexture::mType of the texture
        int mMap;                     // +0x04: number of the texture in the chunk
        MaterialTexture* mDefault;    // +0x08: used if the material has none
    };

    SimpleArray<Slot> mSlots;     // +0x00: sorted by type (0x800C4444)
    SimpleArray<int> mSlotNo;     // +0x08: slot of each texture of the chunk
    const MaterialChunk* mChunk;  // +0x10
};

// Shaders for the levels of detail, sizeof 0x10 (allocated in 0x8008BD10). The name is in LastWorld_tools.rso.
class ShaderLod {
public:
    struct Entry {
        // The vector copies the entries member by member, not with memmove (0x800C507C).
        Entry& operator=(const Entry& other) {
            mShader = other.mShader;
            mDistance = other.mDistance;
            return *this;
        }

        Shader* mShader;  // +0x00
        float mDistance;  // +0x04
    };

    ShaderLod();   // 0x800C4E38
    ~ShaderLod();  // 0x800C4E50

    void fn_800C4ECC(Shader* shader, float distance);  // 0x800C4ECC: adds one
    void fn_800C4F38(Material** material) const;       // 0x800C4F38: creates a material for it
    void fn_800C4F70(MindowsFolder* parent);           // 0x800C4F70: adds the debug menu

    int mRefCount;                // +0x00
    std::vector<Entry> mShaders;  // +0x04
};

// All loaded shaders, sizeof 0x24. The name is unknown.
class Unk8087EFE0 {
public:
    Unk8087EFE0();              // inlined in 0x800C5644
    static void fn_800C5644();  // 0x800C5644: creates lbl_8087EFE0

    ShaderLod* fn_800C5F5C(const char* name) const;  // 0x800C5F5C
    ShaderLod* fn_800C5FF0(unsigned int crc) const;  // 0x800C5FF0
    // 0x800C607C: material that replaces a missing one, for a negative material number.
    Material* fn_800C607C(int materialNo);

private:
    // Inlined in the constructor, the names are descriptive.
    void AddModel(const char* name);
    void CreateShaderLods();
    Shader* FindShader(const char* name);  // inlined in 0x800C607C, the name is descriptive

    std::vector<Shader*> mShaders;        // +0x00
    std::vector<LH_Model*> mModels;       // +0x0C: files of the shaders
    std::vector<ShaderLod*> mShaderLods;  // +0x18
};

}  // namespace atn

extern "C" atn::Unk8087EFE0* lbl_8087EFE0;

#endif  // ATN_SHADER_H
