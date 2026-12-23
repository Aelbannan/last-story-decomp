#include "atn/TextureCacheManager4x128.h"

extern "C" GXTexRegion* fn_800D6898(atn::TextureCacheManager4x128*, const GXTexObj*, GXTexMapID);

namespace atn {

TextureCacheManager4x128::~TextureCacheManager4x128() {}

GXTexRegion* TextureCacheManager4x128::GetEntry(const GXTexObj* texture, GXTexMapID map) {
    return fn_800D6898(this, texture, map);
}

}  // namespace atn
