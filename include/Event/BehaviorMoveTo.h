#pragma once
#ifndef EVENT_BEHAVIORMOVETO_H
#define EVENT_BEHAVIORMOVETO_H

#include "Event/ActionProcessor.h"
#include "atn/Singleton.h"

namespace Event {

class BehaviorMoveTo : public ActionProcessor, public atn::Singleton<BehaviorMoveTo> {
public:
    virtual int vfunc0(Action* action);
    virtual int vfunc1(Action* action, int mode);
};

}  // namespace Event

#endif  // EVENT_BEHAVIORMOVETO_H
