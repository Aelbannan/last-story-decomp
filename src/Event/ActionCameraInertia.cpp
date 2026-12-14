#include "Event/ActionCameraInertia.h"

extern "C" void fn_80481818(Event::InertiaCameraSlot*);
extern "C" void fn_80112974(Event::InertiaCameraSub*, float, float, int);
extern "C" Event::InertiaCameraRef* fn_805381A4(Event::InertiaNode*);

extern float lbl_80887E7C;

namespace Event {

static float GetParamValue(InertiaNode* node, int index) {
    InertiaParamValue* param = (index < node->count) ? &node->values[index] : 0;
    return param->value;
}

int ActionCameraInertia::Update(InertiaNode* node) {
    (void)node;
    return 0;
}

int ActionCameraInertia::Execute(InertiaNode* node, int mode) {
    switch (mode) {
    case 0: {
        fn_80481818(lbl_8087F540);
        InertiaCameraRef* ref = fn_805381A4(node);
        float first = GetParamValue(node, 0);
        float second = GetParamValue(node, 1);
        fn_80112974(&lbl_8087F540[ref->index].sub, first, second, 1);
        break;
    }
    case 3:
    case 4: {
        InertiaCameraRef* ref = fn_805381A4(node);
        float value = lbl_80887E7C;
        fn_80112974(&lbl_8087F540[ref->index].sub, value, value, 0);
        break;
    }
    default:
        break;
    }
    return 0;
}

}  // namespace Event
