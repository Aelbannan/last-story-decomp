#pragma once
#ifndef ATN_POSTFXMANAGER_H
#define ATN_POSTFXMANAGER_H

#include "atn/PostFxGamma.h"
#include "atn/PostFxGodRay.h"
#include "atn/PostFxRain.h"
#include "atn/Task.h"

namespace atn {

struct PostFxManagerGroup {
    unsigned char mBytes[0xFC];
};

class PostFxManager : public Task {
public:
    static PostFxManager* GetInstance();

    virtual ~PostFxManager();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();

    // sizeof 0xB0 at most, set up by 0x800AFEBC. The type name is unknown.
    struct Unk118 {
        unsigned char mUnk00[0xB0];
    };
    Unk118* GetUnk118() { return &mUnk118; }

    unsigned char mPad48[0xD0];
    Unk118 mUnk118;  // +0x118
    PostFxManagerGroup mGroup1C8;
    PostFxGodRay mGodRay;
    unsigned char mPad32C[0x14];
    PostFxRain mRain;
    PostFxGamma mGamma;
    unsigned char mPad778[4];
};

}  // namespace atn

extern atn::PostFxManager* lbl_8087EF8C;  // set by 0x800A8FF0, the original name is unknown

namespace atn {

// Weak function at 0x804ABF20; the name is descriptive.
inline PostFxManager* PostFxManager::GetInstance() { return lbl_8087EF8C; }

}  // namespace atn

#endif  // ATN_POSTFXMANAGER_H
