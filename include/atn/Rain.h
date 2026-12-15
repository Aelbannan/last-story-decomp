#pragma once
#ifndef ATN_RAIN_H
#define ATN_RAIN_H

#include "Event/PoseData.h"

namespace atn {

struct RainRenderArg {
    char mPad[0x2F8];
    int mField2F8;
};

struct RainQueryArg {
    char mPad[4];
};

struct RainSlot3Member {
    char mPad[4];
};

struct RainExtraOwner {
    int mField0;
    int mField4;
    Event::PoseExtraBase* mExtra;
};

class Rain {
public:
    virtual Rain* Destroy(int flag);
    virtual int GetObjectType();
    virtual void Render(RainRenderArg* arg);
    virtual int GetTreeType(int, int, RainQueryArg* arg);
    virtual void Update();
    virtual void EmptySlot5();
    void DebugDraw();

private:
    char mPad00[0x4];
    RainExtraOwner mOwner08;
    char mPad14[0x1C];
    RainSlot3Member mField30;
};

}  // namespace atn

#endif  // ATN_RAIN_H
