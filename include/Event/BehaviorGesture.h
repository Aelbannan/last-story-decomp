#pragma once
#ifndef EVENT_BEHAVIORGESTURE_H
#define EVENT_BEHAVIORGESTURE_H

#include "atn/Singleton_Event/BehaviorGesture_.h"

namespace Event {

class Action;

class BehaviorGesture : public atn::Singleton_Event::BehaviorGesture_ {
public:
    virtual int vfunc0(Action* action);
    virtual int vfunc1(Action* action, int mode);
};
}  // namespace Event

#endif  // EVENT_BEHAVIORGESTURE_H
