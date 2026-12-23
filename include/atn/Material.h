#pragma once
#ifndef ATN_MATERIAL_H
#define ATN_MATERIAL_H

#include "atn/Color.h"

#include <revolution/GX.h>

namespace atn {

// Only the members used so far are listed.
class Material {
public:
    ~Material();  // 0x8007C3F8

    unsigned int GetCrc() const { return mCrc; }             // 0x804AC3D0, name descriptive
    GXColor GetUnk18() const { return mUnk18; }              // 0x8000DD98
    void SetUnk18(const GXColor& color) { mUnk18 = color; }  // 0x80316F9C

    unsigned int mCrc;           // +0x00, of the name (0x80093D98)
    unsigned char mUnk04[0x14];  // +0x04, unknown
    GXColor mUnk18;              // +0x18
    GXColor mUnk1C;              // +0x1C, third color of 0x80094958
    GXColor mUnk20;              // +0x20, second color of 0x80094958
    unsigned char mUnk24[0x20];  // +0x24, unknown
    int mUnk44;                  // +0x44, highest bits of the sort key (0x800BC438)
};

// Weak at 0x8000DD14, name unknown.
inline Color fn_8000DD14(const GXColor& color) {
    Color result;
    result.r = color.r / 255.0f;
    result.g = color.g / 255.0f;
    result.b = color.b / 255.0f;
    result.a = color.a / 255.0f;
    return result;
}

// Weak at 0x80316FC0, name unknown.
inline GXColor fn_80316FC0(const Color& color) {
    GXColor result;
    result.r = 255.0f * color.r;
    result.g = 255.0f * color.g;
    result.b = 255.0f * color.b;
    result.a = 255.0f * color.a;
    return result;
}

}  // namespace atn

#endif  // ATN_MATERIAL_H
