#pragma once
#ifndef EVENT_ANIMATIONDATA_H
#define EVENT_ANIMATIONDATA_H

#include "Event/CommonData.h"

namespace Event {
class AnimationData : public CommonData {
public:
    virtual void load();
    virtual void release();
    virtual int check();
};
}  // namespace Event

#endif  // EVENT_ANIMATIONDATA_H
