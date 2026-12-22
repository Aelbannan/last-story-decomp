#ifndef GMK_INTERACTIONSPOT_H
#define GMK_INTERACTIONSPOT_H

#include "GimmickCommon.h"
#include "gs/GimmickPoint.h"

namespace gmk {

class InteractionSpot : public GimmickCommon {
public:
    virtual ~InteractionSpot();
    virtual bool Query();
    virtual void Draw();
    virtual int ScriptTrigger(ScriptParam* param);
    virtual bool Slot22();

private:
    const gs::GimmickPoint* mPoint;  // +0xF4
};

} // namespace gmk

#endif // GMK_INTERACTIONSPOT_H
