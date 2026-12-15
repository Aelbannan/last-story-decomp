// Auto-generated scaffold for Event::ActionActorPosition
// vtable: 0x80794D48
#include "Event/ActionActorPosition.h"

extern "C" Event::PositionRef* fn_805381CC(Event::PositionNode* node);
extern "C" void fn_80551198(Event::PositionNode* node, Event::PositionSlot* slot, float value);

namespace Event {

int ActionActorPosition::vfunc0(PositionNode* node) {
    int field18 = node->field18;
    int field10 = node->field10;
    PositionRef* ref = fn_805381CC(node);
    float value = (float)(field10 + field18);
    value -= ref->field198;
    if (value < lbl_8087F540->fieldB4) {
        value = lbl_80887E30;
    }
    fn_80551198(node, lbl_8087F540, value);
    return 0;
}

// slot 1 0x80552464
int ActionActorPosition::vfunc1(PositionNode* node, int mode) {
    (void)node;
    (void)mode;
    return 0;
}

}  // namespace Event
