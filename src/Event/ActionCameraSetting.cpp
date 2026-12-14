#include "Event/ActionCameraSetting.h"

extern "C" void fn_80481818(Event::SettingCameraSlot*);
extern "C" void fn_80112840(Event::SettingCameraSub*);
extern "C" Event::SettingCameraRef* fn_805381A4(Event::SettingNode*);

namespace Event {

static int GetParamInt(SettingNode* node, int index) {
    SettingParamValue* param = (index < node->count) ? &node->values[index] : 0;
    return param->intValue;
}

int ActionCameraSetting::Update(SettingNode* node) {
    (void)node;
    return 0;
}

int ActionCameraSetting::Execute(SettingNode* node, int mode) {
    if (mode == 0) {
        fn_80481818(lbl_8087F540);
        SettingCameraRef* ref = fn_805381A4(node);
        if (GetParamInt(node, 0) != 0) {
            fn_80112840(&lbl_8087F540[ref->index].sub);
        }
    }
    return 0;
}

}  // namespace Event
