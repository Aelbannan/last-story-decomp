#pragma once
#ifndef UNK800C16C0_H
#define UNK800C16C0_H

#include "atn/Texture.h"
#include "atn/SimpleArray.h"
#include "atn/Vector2.h"
#include "atn/Vector3.h"

// Projected texture of a light that moves, turns and changes its picture. sizeof 0x50, the real class is unknown and
// the name is the address of its first function. Used by gmk::CharaLight, gmk::RoomLight, gmk::Fireworks and the map
// (0x8047CF7C, 0x8049F4F4). The destructor is always inlined: it only destroys the array.
class Unk800C16C0 {
public:
    Unk800C16C0();                     // 0x800C16C0
    Unk800C16C0(const char* texture);  // 0x800C1720

    void fn_800C1814(const char* texture);  // loads one texture
    void fn_800C18BC();                     // adds the two speeds and goes to the next texture
    bool fn_800C1990();                     // is one of the textures loading

    int mUnk00;                 // +0x00, 1
    atn::Vector2 mUnk04;        // +0x04, position, moved by mUnk14
    float mUnk0C;               // +0x0C
    float mUnk10;               // +0x10
    atn::Vector2 mUnk14;        // +0x14, added to mUnk04 every frame
    float mUnk1C;               // +0x1C, angle in degrees, kept from -180 to 180
    float mUnk20;               // +0x20, added to mUnk1C every frame
    atn::Vector3 mUnk24;        // +0x24
    float mUnk30;               // +0x30
    float mUnk34;               // +0x34
    float mUnk38;               // +0x38
    atn::SimpleArray<atn::Texture> mUnk3C;  // +0x3C, textures
    int mUnk44;                 // +0x44, texture shown now
    int mUnk48;                 // +0x48, frames for one texture, 0 to keep the first
    int mUnk4C;                 // +0x4C, timer
};

#endif  // UNK800C16C0_H
