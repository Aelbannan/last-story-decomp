#pragma once
#ifndef EVENT_ANIMATIONDATA_H
#define EVENT_ANIMATIONDATA_H

#include "Event/CommonData.h"

namespace Event {

struct AnimationObject : atn::Task {
public:
    using atn::Task::mFlags;
};

class AnimationData : public CommonData {
public:
    virtual void load();
    virtual void release();
    virtual int check() const;

private:
    AnimationObject* mObject;
    int mType;
};

}  // namespace Event

#endif  // EVENT_ANIMATIONDATA_H
