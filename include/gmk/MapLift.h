#ifndef GMK_MAPLIFT_H
#define GMK_MAPLIFT_H

#include "GimmickCommon.h"
#include "atn/Motion.h"

namespace gmk {

class MapLift : public GimmickCommon {
public:
    virtual void Draw();
    virtual bool Slot5();
    virtual int ScriptTrigger(ScriptParam* param);

private:
    int mFieldF4;               // +0xF4
    int mFieldF8;               // +0xF8
    int mFieldFC;               // +0xFC
    int mField100;              // +0x100
    atn::Motion mMotions[7];    // +0x104
};

} // namespace gmk

#endif // GMK_MAPLIFT_H
