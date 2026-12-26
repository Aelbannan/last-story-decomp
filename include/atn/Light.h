#pragma once
#ifndef ATN_LIGHT_H
#define ATN_LIGHT_H

#include "atn/Color.h"
#include "atn/Vector3.h"

namespace atn {

class MindowsFolder;

// Light of a scene, sizeof 0x44. The class, the constructor and the four accessors are in LastWorld_tools.rso.
class Light {
public:
    Light();  // 0x80079044: black, direction (0, 1, 0), type 4

    // Makes it a directional light (type 1); the position becomes -10000 times the direction. The name is unknown.
    void fn_800790D0(const Vector3& direction, const Color& color);  // 0x800790D0

    void fn_800791B4(const Vector3& position, float radius, const Color& color);  // 0x800791B4: point light
    void fn_80079210(const Vector3& position, const Vector3& direction, float, float, const Color& color);  // 0x80079210

    const Vector3& GetDirection() const { return mDirection; }                    // 0x8047CDFC
    void SetDirection(const Vector3& direction) { mDirection = direction; }       // 0x8047CDE8
    const Color& GetColor() const { return mColor; }                              // 0x8047CE28
    void SetColor(const Color& color) { mColor = color; }                         // 0x8047CE04
    void fn_80079BC8(MindowsFolder* folder);  // 0x80079BC8: adds the values to a debug folder

    void fn_800795DC();                       // 0x800795DC: draws it for the debug menu

    int mUnk00;          // +0x00
    int mType;           // +0x04: 1 to 4
    Vector3 mPosition;   // +0x08
    Vector3 mDirection;  // +0x14
    int mUnk20;          // +0x20
    float mUnk24;        // +0x24
    float mUnk28;        // +0x28: copied one by one at 0x8052E984; this and the next two are not set by the constructor
    float mUnk2C;        // +0x2C
    float mUnk30;        // +0x30
    Color mColor;        // +0x34
};

}  // namespace atn

#endif  // ATN_LIGHT_H
