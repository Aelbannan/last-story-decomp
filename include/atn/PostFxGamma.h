#pragma once
#ifndef ATN_POSTFXGAMMA_H
#define ATN_POSTFXGAMMA_H

#include "atn/Texture.h"

namespace atn {

class PostFxGamma {
public:
    virtual ~PostFxGamma();
    virtual int GetObjectType();
    virtual void Render();
    virtual int GetTreeType();
    virtual void Update();
    virtual void EmptySlot5();

private:
    char mPad00[0x134];
    Texture mChild138;
    char mPad168[0x8];
    Texture mChild170[8];
    Texture mChild2F0;
    Texture mChild320;
};

}  // namespace atn

#endif  // ATN_POSTFXGAMMA_H
