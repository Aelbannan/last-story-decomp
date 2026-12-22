#ifndef GMK_MAPLIFT_H
#define GMK_MAPLIFT_H

#include "GimmickCommon.h"

namespace gmk {

struct MapLiftElem {
    unsigned char mPad00[0x0C];
};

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
    MapLiftElem mElems104[7];   // +0x104
};

} // namespace gmk

#endif // GMK_MAPLIFT_H
