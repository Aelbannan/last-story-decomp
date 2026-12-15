#ifndef GMK_INTERACTIONSPOT_H
#define GMK_INTERACTIONSPOT_H

#include "GimmickCommon.h"

namespace gmk {

struct InteractionSpotModel {
    unsigned char mPad00[0x7C];
    int mField7C;
};

class InteractionSpot : public GimmickCommon {
public:
    virtual ~InteractionSpot();
    virtual bool Query();
    virtual void Draw();
    virtual int Slot14(int* arg);
    virtual bool Slot22();

private:
    InteractionSpotModel* mFieldF4; // +0xF4
};

} // namespace gmk

#endif // GMK_INTERACTIONSPOT_H
