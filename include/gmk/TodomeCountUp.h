#ifndef GMK_TODOMECOUNTUP_H
#define GMK_TODOMECOUNTUP_H

#include "GimmickCommon.h"
#include "gs/GimmickPoint.h"

namespace gmk {

class TodomeCountUp : public GimmickCommon {
public:
    virtual bool Query();
    virtual bool Slot5();
    virtual bool Slot22();
    virtual void Draw();

protected:
    const gs::GimmickPoint* mPoint;  // +0xF4
    unsigned char mPadF8[0x10]; // +0xF8
    atn::LH_Binary mUnk108;     // +0x108
};

} // namespace gmk

#endif // GMK_TODOMECOUNTUP_H
