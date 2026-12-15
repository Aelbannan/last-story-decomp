#ifndef ATN_TEXTURECACHEMANAGER8X32_H
#define ATN_TEXTURECACHEMANAGER8X32_H

namespace atn {

class TextureCacheManager8x32 {
public:
    virtual ~TextureCacheManager8x32();
    virtual char* GetEntry(int tex, int index);
};

}  // namespace atn

#endif  // ATN_TEXTURECACHEMANAGER8X32_H
