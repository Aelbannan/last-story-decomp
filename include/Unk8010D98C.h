#pragma once
#ifndef UNK8010D98C_H
#define UNK8010D98C_H

namespace Event {
class ActionProcessor;
}

// The three objects behind the action "actor.behavior". The original names are unknown.
extern "C" {
void fn_8010D98C();                             // 0x8010D98C: sets them
Event::ActionProcessor* fn_8010DB54(int type);  // 0x8010DB54: BehaviorMoveTo, BehaviorFollow or BehaviorGesture
}

#endif  // UNK8010D98C_H
