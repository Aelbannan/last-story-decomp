#ifndef ATN_TEXTURECACHEMANAGER4X128_H
#define ATN_TEXTURECACHEMANAGER4X128_H

#include "atn/ITextureCacheManager.h"

namespace atn {

// Sizeof 0x1AC. The names of the members are descriptive.
class TextureCacheManager4x128 : public ITextureCacheManager {
public:
    TextureCacheManager4x128();  // 0x800D6A84
    virtual ~TextureCacheManager4x128();
    virtual GXTexRegion* GetEntry(const GXTexObj* texture, GXTexMapID map);

    int mNext;                 // +0x004
    int mNum;                  // +0x008: 4
    GXTexRegion mRegions[8];   // +0x00C: for textures with mipmaps or 32 bits, see the next two
    GXTexRegion mRegions1[8];  // +0x08C
    GXTexRegion mRegions2[8];  // +0x10C
    unsigned char mUnk18C[0x20];  // +0x18C, unknown
};

}  // namespace atn

#endif  // ATN_TEXTURECACHEMANAGER4X128_H
