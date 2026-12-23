#pragma once
#ifndef ATN_POSTFXGODRAY_H
#define ATN_POSTFXGODRAY_H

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

private:
    char mPad00[0x34];
    Texture mChild38;
};

}  // namespace atn

#endif  // ATN_POSTFXGODRAY_H
