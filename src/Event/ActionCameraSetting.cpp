#include "Event/ActionCameraSetting.h"

extern "C" void fn_80481818(Event::SettingCameraSlot*);
extern "C" void fn_80112840(Event::SettingCameraSub*);
extern "C" Event::SettingCameraRef* fn_805381A4(Event::SettingNode*);
extern "C" Event::SettingCameraRef* fn_805381CC(Event::SettingNode*);

namespace Event {

static inline int GetParamInt(SettingNode* node, int index) {
    SettingParamValue* param = (index < node->count) ? &node->values[index] : 0;
    return param->intValue;
}

static inline float GetParamFloat(SettingNode* node, int index) {
    SettingParamValue* param = (index < node->count) ? &node->values[index] : 0;
    return param->value;
}

int ActionCameraSetting::Update(SettingNode* node) {
    SettingCameraRef* ref = fn_805381A4(node);
    SettingCameraRef* cam = fn_805381CC(node);
    float diff = (float)(node->field10 + node->field18) - cam->field198;
    float factor;
    if (diff > lbl_80887E78) {
        factor = lbl_8087F540->fieldB4 / diff;
        if (factor > lbl_80887E7C) {
            factor = lbl_80887E7C;
        }
    } else {
        factor = lbl_80887E7C;
    }
    SettingCameraSlot* slot = &lbl_8087F540[ref->index];
    float value1 = GetParamFloat(node, 1);
    if (lbl_80887E78 != value1) {
        float current = slot->sub.field50;
        float target = lbl_80887E70 * value1;
        float result = factor * (target - current) + current;
        slot->sub.field1FC = result;
        slot->sub.field50 = result;
    }
    float value2 = GetParamFloat(node, 2);
    if (lbl_80887E78 != value2) {
        float current = slot->sub.field54;
        slot->sub.field54 = factor * (value2 - current) + current;
    }
    if (lbl_80887E78 != GetParamFloat(node, 3)) {
    }
    if (lbl_80887E78 != GetParamFloat(node, 4)) {
    }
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
