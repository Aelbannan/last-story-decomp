#pragma once
#ifndef EVENT_BEHAVIORFOLLOW_H
#define EVENT_BEHAVIORFOLLOW_H

#include "atn/Singleton_Event/BehaviorFollow_.h"

namespace Event {

class Action;

class BehaviorFollow : public atn::Singleton_Event::BehaviorFollow_ {
public:
    virtual int vfunc0(Action* action);
    virtual int vfunc1(Action* action, int mode);
};
}  // namespace Event

#endif  // EVENT_BEHAVIORFOLLOW_H
