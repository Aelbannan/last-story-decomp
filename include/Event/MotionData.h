#ifndef EVENT_MOTIONDATA_H
#define EVENT_MOTIONDATA_H

#include "Event/CommonDataW4.h"

namespace Event {

struct MotionBase {
    ~MotionBase();
    int mField00;
    int mField04;
};

struct MotionObj : MotionBase {
    int mField08;
};

class MotionData : public CommonData {
public:
    virtual void Load();
    virtual void Release();
    virtual int IsLoaded();

private:
    MotionObj* mMotion;
};

}  // namespace Event

#endif  // EVENT_MOTIONDATA_H
