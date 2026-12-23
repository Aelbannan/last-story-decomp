#pragma once
#ifndef ATN_LIGHT_H
#define ATN_LIGHT_H

#include "atn/Color.h"
#include "atn/Vector3.h"

namespace atn {

// Light of a scene, sizeof 0x44. The class and the constructor are in LastWorld_tools.rso, as are GetColor() const,
// GetDirection() const, SetColor(const Color&) and SetDirection(const Vector3&), which are not identified yet.
class Light {
public:
    Light();  // 0x80079044: black, direction (0, 1, 0), type 4

    // Makes it a directional light (type 1); the position becomes -10000 times the direction. The name is unknown.
    void fn_800790D0(const Vector3& direction, const Color& color);  // 0x800790D0

    int mUnk00;          // +0x00
    int mType;           // +0x04: 1 to 4
    Vector3 mPosition;   // +0x08
    Vector3 mDirection;  // +0x14
    int mUnk20;          // +0x20
    float mUnk24[4];     // +0x24: only the first one is set by the constructor
    Color mColor;        // +0x34
};

}  // namespace atn

#endif  // ATN_LIGHT_H
