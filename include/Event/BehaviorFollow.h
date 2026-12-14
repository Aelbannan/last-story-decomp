#pragma once
#ifndef EVENT_BEHAVIORFOLLOW_H
#define EVENT_BEHAVIORFOLLOW_H

#include "atn/Singleton_Event/BehaviorFollow_.h"

class BehaviorParam;

namespace Event {
class BehaviorFollow : public atn::Singleton_Event::BehaviorFollow_ {
public:
    virtual int vfunc0(BehaviorParam* param);
    virtual int vfunc1(BehaviorParam* param, int mode);
};
}  // namespace Event

#endif  // EVENT_BEHAVIORFOLLOW_H
