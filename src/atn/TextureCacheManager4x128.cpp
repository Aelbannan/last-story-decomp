#include "atn/TextureCacheManager4x128.h"

extern "C" char* fn_800D6898(atn::TextureCacheManager4x128*, int, int);

namespace atn {

TextureCacheManager4x128::~TextureCacheManager4x128() {}

char* TextureCacheManager4x128::GetEntry(int tex, int index) {
    return fn_800D6898(this, tex, index);
}

}  // namespace atn
