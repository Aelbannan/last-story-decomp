#ifndef GMK_TODOMECOUNTUP_H
#define GMK_TODOMECOUNTUP_H

#include "GimmickCommon.h"

namespace gmk {

struct TodomeCountUpSub {
    unsigned char mPad00[0x7C]; // +0x00
    int mField7C;               // +0x7C
};

class TodomeCountUp : public GimmickCommon {
public:
    virtual bool Query();
    virtual bool Slot5();
    virtual bool Slot22();
    virtual void Draw();

protected:
    TodomeCountUpSub* mFieldF4; // +0xF4
    unsigned char mPadF8[0x10]; // +0xF8
    Event::PoseObj mPose2;      // +0x108
};

} // namespace gmk

#endif // GMK_TODOMECOUNTUP_H
