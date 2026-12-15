#pragma once
#ifndef ATN_POSTFXRAIN_H
#define ATN_POSTFXRAIN_H

#include "Event/PoseData.h"
#include "atn/PostFxChild.h"

namespace atn {

struct PostFxRainExtraOwner {
    int mField0;
    Event::PoseExtraBase* mExtra;

    ~PostFxRainExtraOwner() {
        if (mExtra != 0) {
            if (mExtra != 0) {
                static_cast<Event::PoseExtraOwner&>(*mExtra).ReleaseExtra();
            }
        }
        mExtra = 0;
        mField0 = 0;
    }
};

class PostFxRain {
public:
    virtual PostFxRain* Destroy(int flag);
    virtual int GetObjectType();
    virtual void Render();
    virtual int GetTreeType();
    virtual void Update();
    virtual void EmptySlot5();

private:
    char mPad00[0x7C];
    PostFxRainExtraOwner mOwner80;
    PostFxChild mChild88;
    PostFxChild mChildB8;
};

}  // namespace atn

#endif  // ATN_POSTFXRAIN_H
