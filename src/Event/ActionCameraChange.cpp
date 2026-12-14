#include "Event/ActionCameraChange.h"

namespace Event {

int ActionCameraChange::Update(ChangeNode* node) {
    (void)node;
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
