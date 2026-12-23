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
    virtual ~PostFxManager();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();

    unsigned char mPad48[0x180];
    PostFxManagerGroup mGroup1C8;
    PostFxGodRay mGodRay;
    unsigned char mPad32C[0x14];
    PostFxRain mRain;
    PostFxGamma mGamma;
    unsigned char mPad778[4];
};

}  // namespace atn

extern atn::PostFxManager* lbl_8087EF8C;  // set by 0x800A8FF0, the original name is unknown

#endif  // ATN_POSTFXMANAGER_H
