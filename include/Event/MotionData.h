#ifndef EVENT_MOTIONDATA_H
#define EVENT_MOTIONDATA_H

#include "Event/CommonData.h"
#include "atn/Motion.h"

namespace Event {

class MotionData : public CommonData {
public:
    virtual void load();
    virtual void release();
    virtual int check() const;

private:
    atn::Motion* mMotion;  // +0x18
};

}  // namespace Event

#endif  // EVENT_MOTIONDATA_H
