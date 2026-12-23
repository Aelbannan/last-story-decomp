#pragma once
#ifndef ATN_MATERIAL_H
#define ATN_MATERIAL_H

#include <revolution/GX.h>

namespace atn {

// Only the members used so far are listed.
class Material {
public:
    ~Material();  // 0x8007C3F8

    void SetUnk18(const GXColor& color) { mUnk18 = color; }

    unsigned char mUnk00[0x18];  // +0x00, unknown
    GXColor mUnk18;              // +0x18
    GXColor mUnk1C;              // +0x1C, third color of 0x80094958
    GXColor mUnk20;              // +0x20, second color of 0x80094958
};

}  // namespace atn

#endif  // ATN_MATERIAL_H
