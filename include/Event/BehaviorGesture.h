#pragma once
#ifndef EVENT_BEHAVIORGESTURE_H
#define EVENT_BEHAVIORGESTURE_H

#include "atn/Singleton_Event/BehaviorGesture_.h"

class BehaviorParam;

namespace Event {
class BehaviorGesture : public atn::Singleton_Event::BehaviorGesture_ {
public:
    virtual int vfunc0(BehaviorParam* param);
    virtual int vfunc1(BehaviorParam* param, int mode);
};
}  // namespace Event

#endif  // EVENT_BEHAVIORGESTURE_H
