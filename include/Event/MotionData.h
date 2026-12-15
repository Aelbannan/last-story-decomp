#ifndef EVENT_MOTIONDATA_H
#define EVENT_MOTIONDATA_H

#include "atn/LoadHandle.h"
#include "Event/CommonDataW4.h"

namespace Event {

struct MotionObj : atn::LoadHandle {
    int mField08;
};

class MotionData : public CommonData {
public:
    virtual void Load();
    virtual void Release();
    virtual int IsLoaded() const;

private:
    MotionObj* mMotion;
};

}  // namespace Event

#endif  // EVENT_MOTIONDATA_H
