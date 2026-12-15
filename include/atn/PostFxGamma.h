#pragma once
#ifndef ATN_POSTFXGAMMA_H
#define ATN_POSTFXGAMMA_H

#include "atn/PostFxChild.h"

namespace atn {

class PostFxGamma {
public:
    virtual PostFxGamma* Destroy(int flag);
    virtual int GetObjectType();
    virtual void Render();
    virtual int GetTreeType();
    virtual void Update();
    virtual void EmptySlot5();

private:
    char mPad00[0x134];
    PostFxChild mChild138;
    char mPad168[0x8];
    PostFxChild mChild170[8];
    PostFxChild mChild2F0;
    PostFxChild mChild320;
};

}  // namespace atn

#endif  // ATN_POSTFXGAMMA_H
