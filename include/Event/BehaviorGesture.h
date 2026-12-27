#pragma once
#ifndef EVENT_BEHAVIORGESTURE_H
#define EVENT_BEHAVIORGESTURE_H

#include "Event/ActionProcessor.h"
#include "atn/Singleton.h"

namespace Event {

class BehaviorGesture : public ActionProcessor, public atn::Singleton<BehaviorGesture> {
public:
    virtual int vfunc0(Action* action);
    virtual int vfunc1(Action* action, int mode);
};

}  // namespace Event

#endif  // EVENT_BEHAVIORGESTURE_H
