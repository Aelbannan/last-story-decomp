#pragma once
#ifndef ATN_POSTFXRAIN_H
#define ATN_POSTFXRAIN_H

#include "atn/PostFxChild.h"
#include "atn/SimpleArray.h"

namespace atn {

class PostFxRain {
public:
    // Element of mUnk80, sizeof 0x1C, constructor 0x800B0A44. 0x100 of them are allocated at 0x800B089C.
    struct Unk80 {
        Unk80() {}

        float mUnk00[7];  // +0x00
    };

    virtual ~PostFxRain();
    virtual int GetObjectType();
    virtual void Render();
    virtual int GetTreeType();
    virtual void Update();
    virtual void EmptySlot5();

private:
    char mPad00[0x7C];
    SimpleArray<Unk80> mUnk80;
    PostFxChild mChild88;
    PostFxChild mChildB8;
};

}  // namespace atn

#endif  // ATN_POSTFXRAIN_H
