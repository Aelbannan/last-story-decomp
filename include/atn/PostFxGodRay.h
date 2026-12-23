#pragma once
#ifndef ATN_POSTFXGODRAY_H
#define ATN_POSTFXGODRAY_H

#include "atn/Color.h"
#include "atn/Texture.h"

namespace atn {

class PostFxGodRay {
public:
    virtual ~PostFxGodRay();
    virtual int GetObjectType();
    virtual void Render();
    virtual int GetTreeType();
    virtual void Update();
    virtual void EmptySlot5();

    char mPad00[0x24];
    Color mUnk28;  // +0x28: cleared for each map (0x8049ED90)
    Texture mChild38;
};

}  // namespace atn

#endif  // ATN_POSTFXGODRAY_H
