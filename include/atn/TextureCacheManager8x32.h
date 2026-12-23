#ifndef ATN_TEXTURECACHEMANAGER8X32_H
#define ATN_TEXTURECACHEMANAGER8X32_H

#include "atn/ITextureCacheManager.h"

namespace atn {

// Sizeof 0x1AC. The names of the members are descriptive.
class TextureCacheManager8x32 : public ITextureCacheManager {
public:
    TextureCacheManager8x32();  // 0x800D69A8
    virtual ~TextureCacheManager8x32();
    virtual GXTexRegion* GetEntry(const GXTexObj* texture, GXTexMapID map);

    int mNext;                 // +0x004
    int mNum;                  // +0x008: 8
    GXTexRegion mRegions[8];   // +0x00C: for textures with mipmaps or 32 bits, see the next two
    GXTexRegion mRegions1[8];  // +0x08C
    GXTexRegion mRegions2[8];  // +0x10C
    unsigned char mUnk18C[0x20];  // +0x18C, unknown
};

}  // namespace atn

#endif  // ATN_TEXTURECACHEMANAGER8X32_H
