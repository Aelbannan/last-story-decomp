#pragma once
#ifndef EVENT_BEHAVIORMOVETO_H
#define EVENT_BEHAVIORMOVETO_H

#include "atn/Singleton_Event/BehaviorMoveTo_.h"

namespace Event {

class Action;

class BehaviorMoveTo : public atn::Singleton_Event::BehaviorMoveTo_ {
public:
    virtual int vfunc0(Action* action);
    virtual int vfunc1(Action* action, int mode);
};
}  // namespace Event

#endif  // EVENT_BEHAVIORMOVETO_H
