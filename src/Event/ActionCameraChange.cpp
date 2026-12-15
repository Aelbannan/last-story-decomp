#include "Event/ActionCameraChange.h"

extern "C" int fn_800A555C(Event::ChangeGlobal* global, int arg0, int arg1);
extern "C" int fn_8001260C(int value);
extern "C" int fn_8004ECC0(Event::ChangeGlobal2* global, int* out, Event::ChangeVec3* a, Event::ChangeVec3* b, int arg0, int arg1, int arg2);
extern "C" float PSVECMag(Event::ChangeVec3* vec);

namespace Event {

static inline ChangeParamValue* GetEntry(ChangeNode* node, int index) {
    return (index >= 0 && index < node->count) ? &node->values[index] : 0;
}

int ActionCameraChange::Update(ChangeNode* node) {
    int entry5 = GetEntry(node, 5)->value;
    int mode = GetEntry(node, 0)->value;
    if (mode == 0) {
        if (fn_800A555C(lbl_8087EF70, 0, 6) != 0) {
            int values[4];
            int selected = 0;
            int stop = 3;
            int current = lbl_8087F540->field1A38;
            for (int i = 0; i < 4; i++) {
                int value = GetEntry(node, i + 1)->value;
                values[i] = value;
                if (current == value - 1) {
                    selected = i;
                }
                if (value == 0) {
                    stop = i;
                    break;
                }
            }
            selected++;
            if (selected > stop) {
                selected = 0;
            }
            int result = values[selected] - 1;
            result = result < 0 ? 0 : result;
            lbl_8087F540->field1A38 = result;
        }
    } else if (mode == 1) {
        int field38 = node->field38;
        if (field38 != 0) {
            field38--;
        } else {
            float best = lbl_80887ED4;
            int selected = 0;
            for (int i = 0; i < 4; i++) {
                int value = GetEntry(node, i + 1)->value;
                if (value != 0) {
                    ChangeSlot* slot = &lbl_8087F540->slots[value - 1];
                    ChangeVec3 diff;
                    diff.x = slot->vecB.x - slot->vecA.x;
                    diff.y = slot->vecB.y - slot->vecA.y;
                    diff.z = slot->vecB.z - slot->vecA.z;
                    float mag = PSVECMag(&diff);
                    if (mag < best) {
                        best = mag;
                        selected = value - 1;
                    }
                }
            }
            if (selected != lbl_8087F540->field1A38) {
                int result = selected < 0 ? 0 : selected;
                lbl_8087F540->field1A38 = result;
                field38 = entry5;
            }
        }
        node->field38 = field38;
    } else if (mode == 2) {
        int field38 = node->field38;
        if (field38 != 0) {
            field38--;
        } else {
            int selected = 0;
            for (int i = 0; i < 4; i++) {
                int value = GetEntry(node, i + 1)->value;
                if (value != 0) {
                    ChangeSlot* slot = &lbl_8087F540->slots[value - 1];
                    int arg = 0;
                    if (slot->field308 != 0) {
                        arg = fn_8001260C(slot->field308);
                    }
                    int local;
                    int first = fn_8004ECC0(lbl_8087EE98, &local, &slot->vecA, &slot->vecB, 0, arg, 0);
                    int second = fn_8004ECC0(lbl_8087EE98, &local, &slot->vecB, &slot->vecA, 0, arg, 0);
                    if (first == 0 && second == 0) {
                        selected = value - 1;
                        break;
                    }
                }
            }
            if (selected != lbl_8087F540->field1A38) {
                int result = selected < 0 ? 0 : selected;
                lbl_8087F540->field1A38 = result;
                field38 = entry5;
            }
        }
        node->field38 = field38;
    }
    return 0;
}

int ActionCameraChange::Execute(ChangeNode* node, int mode) {
    switch (mode) {
    case 0:
        node->field38 = 0;
        break;
    case 3:
    case 4:
        lbl_8087F540->field1A38 = 0;
        break;
    default:
        break;
    }
    return 0;
}

}  // namespace Event
