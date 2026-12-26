#pragma once
#ifndef ATN_COMPOSITEDTEXTUREHANDLE_H
#define ATN_COMPOSITEDTEXTUREHANDLE_H

namespace atn {

class CompositedTexture;
class Texture;

// Counted reference to a CompositedTexture, sizeof 4. The names of the two classes are in LastWorld_tools.rso, those
// of the methods are unknown.
class CompositedTextureHandle {
public:
    CompositedTextureHandle();       // 0x800D87A4
    void fn_800D87B0();              // 0x800D87B0: adds a reference
    void fn_800D87C4();              // 0x800D87C4: gives the reference back
    Texture* fn_800D8808() const;    // 0x800D8808

    CompositedTexture* GetTexture() const { return mTexture; }
    CompositedTextureHandle& operator=(const CompositedTextureHandle& other) {  // inlined in 0x80095750
        const_cast<CompositedTextureHandle&>(other).fn_800D87B0();
        mTexture = other.mTexture;
        return *this;
    }

    CompositedTexture* mTexture;  // +0x00
};

}  // namespace atn

#endif  // ATN_COMPOSITEDTEXTUREHANDLE_H
