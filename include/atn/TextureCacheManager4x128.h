#ifndef ATN_TEXTURECACHEMANAGER4X128_H
#define ATN_TEXTURECACHEMANAGER4X128_H

namespace atn {

class TextureCacheManager4x128 {
public:
    virtual ~TextureCacheManager4x128();
    virtual char* GetEntry(int tex, int index);
};

}  // namespace atn

#endif  // ATN_TEXTURECACHEMANAGER4X128_H
