#pragma once
#ifndef ATN_LENSFLARE_H
#define ATN_LENSFLARE_H

#include "Event/PoseData.h"
#include "atn/PostFxChild.h"

namespace atn {

struct LensFlareExtraOwner {
    int mField0;
    Event::PoseExtraBase* mExtra;
};

class LensFlare {
public:
    virtual LensFlare* Destroy(int flag);
    int CheckChildren();
    void DebugDraw();
    virtual int GetObjectType();
    virtual void Render();
    virtual int GetTreeType();
    virtual void Update();
    virtual void EmptySlot5();

private:
    char mPad00[0x14];
    LensFlareExtraOwner mOwner18;
    PostFxChild mChild20[6];
    int mField140;
};

}  // namespace atn

#endif  // ATN_LENSFLARE_H
