#pragma once
#ifndef EVENT_ACTIONACTORBEHAVIOR_H
#define EVENT_ACTIONACTORBEHAVIOR_H

#include "Event/ActionProcessor.h"

namespace Event {

class ActionActorBehavior : public ActionProcessor, public atn::SingletonNoStatic<ActionActorBehavior> {
public:
    virtual int vfunc0(Action* action);            // 0x80551104
    virtual int vfunc1(Action* action, int mode);  // 0x805510FC
    static ActionActorBehavior* instance_;
};

}  // namespace Event

#endif  // EVENT_ACTIONACTORBEHAVIOR_H
