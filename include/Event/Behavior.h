#pragma once
#ifndef EVENT_BEHAVIOR_H
#define EVENT_BEHAVIOR_H

namespace Event {
class ActionProcessor;
}

// The three objects behind the action "actor.behavior". The name of the header is descriptive.
void fn_8010D98C();                             // 0x8010D98C: sets them
Event::ActionProcessor* fn_8010DB54(int type);  // 0x8010DB54: BehaviorMoveTo, BehaviorFollow or BehaviorGesture

#endif  // EVENT_BEHAVIOR_H
