#ifndef EVENT_MOTIONDATA_H
#define EVENT_MOTIONDATA_H

#include "atn/Motion.h"
#include "Event/CommonDataW4.h"

namespace Event {

class MotionData : public CommonData {
public:
    virtual void Load();
    virtual void Release();
    virtual int IsLoaded() const;

private:
    atn::Motion* mMotion;  // +0x18
};

}  // namespace Event

#endif  // EVENT_MOTIONDATA_H
