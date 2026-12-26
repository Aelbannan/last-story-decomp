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
    static PostFxManager* GetInstance();  // 0x804ABF20, name descriptive
    static PostFxManager* fn_800A8FF0(Task* parent);  // 0x800A8FF0: creates lbl_8087EF8C

    virtual ~PostFxManager();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();

    // sizeof 0xB0 at most, set up by 0x800AFEBC. The type name is unknown.
    struct Unk118 {
        unsigned char mUnk00[0xB0];
    };
    Unk118* GetUnk118() { return &mUnk118; }

    void fn_804ABF14() { mUnk54 = 0; }    // 0x804ABF14: frees the temporary buffers of 0x800A96AC

    unsigned char mPad48[0xC];
    int mUnk54;  // +0x54: cleared before a frame is drawn (0x800BE2B0)
    unsigned char mPad58[0xC0];
    Unk118 mUnk118;  // +0x118
    PostFxManagerGroup mGroup1C8;
    PostFxGodRay mGodRay;
    unsigned char mPad32C[0x14];
    PostFxRain mRain;
    PostFxGamma mGamma;
    int mUnk778;  // +0x778: set to 17 in Event::Dialog::fn_80228FD8, 14 in fn_80229240
};

}  // namespace atn

extern atn::PostFxManager* lbl_8087EF8C;  // set by 0x800A8FF0, the original name is unknown

namespace atn {

// Weak function at 0x804ABF20; the name is descriptive.
inline PostFxManager* PostFxManager::GetInstance() { return lbl_8087EF8C; }

}  // namespace atn

#endif  // ATN_POSTFXMANAGER_H
