#pragma once
#ifndef EVENT_BEHAVIORFOLLOW_H
#define EVENT_BEHAVIORFOLLOW_H

#include "Event/ActionProcessor.h"
#include "atn/Singleton.h"

namespace Event {

class BehaviorFollow : public ActionProcessor, public atn::Singleton<BehaviorFollow> {
public:
    virtual int vfunc0(Action* action);
    virtual int vfunc1(Action* action, int mode);
};

}  // namespace Event

#endif  // EVENT_BEHAVIORFOLLOW_H
