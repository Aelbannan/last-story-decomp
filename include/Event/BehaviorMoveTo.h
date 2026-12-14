#pragma once
#ifndef EVENT_BEHAVIORMOVETO_H
#define EVENT_BEHAVIORMOVETO_H

#include "atn/Singleton_Event/BehaviorMoveTo_.h"

class BehaviorParam;

namespace Event {
class BehaviorMoveTo : public atn::Singleton_Event::BehaviorMoveTo_ {
public:
    virtual int vfunc0(BehaviorParam* param);
    virtual int vfunc1(BehaviorParam* param, int mode);
};
}  // namespace Event

#endif  // EVENT_BEHAVIORMOVETO_H
