#pragma once
#ifndef ATN_MATERIAL_H
#define ATN_MATERIAL_H

#include <revolution/GX.h>

namespace atn {

// Only the member used so far is listed.
class Material {
public:
    ~Material();  // 0x8007C3F8

    void SetUnk18(const GXColor& color) { mUnk18 = color; }

    unsigned char mUnk00[0x18];  // +0x00, unknown
    GXColor mUnk18;              // +0x18
};

}  // namespace atn

#endif  // ATN_MATERIAL_H
