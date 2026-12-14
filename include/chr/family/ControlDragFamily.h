#ifndef CHR_FAMILY_CONTROL_DRAG_FAMILY_H
#define CHR_FAMILY_CONTROL_DRAG_FAMILY_H

#include "chr/ControlBase.h"

namespace chr {

class ControlDraggingStart : public ControlBase {
public:
    ~ControlDraggingStart();
    int OnUpdate();
};

class ControlDragged : public ControlBase {
public:
    ~ControlDragged();
    int OnUpdate();
};

}  // namespace chr

#endif  // CHR_FAMILY_CONTROL_DRAG_FAMILY_H
