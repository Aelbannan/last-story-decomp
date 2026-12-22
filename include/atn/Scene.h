#pragma once
#ifndef ATN_SCENE_H
#define ATN_SCENE_H

#include "atn/Color.h"
#include "atn/Vector4.h"

namespace atn {

// Only the members used so far are listed; the class continues past +0x164.
class Scene {
public:
    unsigned char mUnk000[0x2C];   // +0x000: unknown
    Color mUnk02C;                 // +0x02C: colour given to effects (0x80184188)
    unsigned char mUnk03C[0x118];  // +0x03C: unknown
    Vector4 mUnk154;               // +0x154: plane; -w * y is the height of water effects (0x80184188)
};

}  // namespace atn

#endif  // ATN_SCENE_H
