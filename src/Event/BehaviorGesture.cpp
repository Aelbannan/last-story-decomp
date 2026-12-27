#include "Event/BehaviorGesture.h"
#include "Event/Action.h"
#include "Event/Actor.h"
#include "Event/Sequence.h"
#include "atn/Pad.h"
#include "atn/Vector3.h"

using atn::Vector3;

namespace Event {

// The actor whose section runs the action.
inline Actor* FindActor(Action* action) {
    Section* section = action->fn_805381A4();
    Sequence* sequence = action->fn_805381CC();
    return sequence->fn_80551D24().Find(section->fn_80224618());
}

int BehaviorGesture::vfunc0(Action* action) {
    Actor* actor = FindActor(action);
    int ids[4];
    int values[4];
    ids[0] = action->GetParamInt(0);
    values[0] = action->GetParamInt(1);
    ids[1] = action->GetParamInt(2);
    values[1] = action->GetParamInt(3);
    ids[2] = action->GetParamInt(4);
    values[2] = action->GetParamInt(5);
    ids[3] = action->GetParamInt(6);
    values[3] = action->GetParamInt(7);
    for (int i = 0; i < 4; i++) {
        if (atn::Pad::instance_->Press(atn::Pad::PORT_0, static_cast<atn::Pad::Key>(ids[i]))) {
            actor->fn_800119C0(0, values[i], 0, 10, 0, 0, 1, 1.0f, 0.0f);
        }
    }
    return 0;
}

int BehaviorGesture::vfunc1(Action* action, int mode) {
    (void)mode;
    return 0;
}

}  // namespace Event
