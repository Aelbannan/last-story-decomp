#pragma once
#ifndef EVENT_ACTIONPROCESSOR_H
#define EVENT_ACTIONPROCESSOR_H

#include "Event/Action.h"
#include "atn/SingletonNoStatic.h"

namespace Event {

// Code of one type of Action. The class name is in the RTTI (0x80779E28); both functions are pure.
class ActionProcessor {
public:
    // The calls that vfunc1 receives. The names are descriptive.
    enum Mode {
        MODE_START = 0,
        MODE_FADE_OUT = 2,
        MODE_END = 3,
        MODE_STOP = 4,
        MODE_UNK5 = 5,
        MODE_IMPORT = 6,  // the positions of the action are converted once
    };

    virtual int vfunc0(Action* action) = 0;            // every frame of the action
    virtual int vfunc1(Action* action, int mode) = 0;
};

}  // namespace Event

#endif  // EVENT_ACTIONPROCESSOR_H
