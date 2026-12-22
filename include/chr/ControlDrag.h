#pragma once
#ifndef CHR_CONTROL_DRAG_H
#define CHR_CONTROL_DRAG_H

#include "chr/ControlBase.h"

namespace chr {

// Vtable 0x80780788.
class ControlDraggingStart : public ControlBase {
public:
    ControlDraggingStart(CharaTask* owner, CharaTask* target);  // 0x801B2888
    virtual int VFunc01();  // slot 1, 0x801B2934
};

// Vtable 0x80780710.
class ControlDraggedStart : public ControlBase {
public:
    ControlDraggedStart(CharaTask* owner, CharaTask* target);  // 0x801B2984
    virtual int VFunc01();  // slot 1, 0x801B2A30
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x801B2A80
};

// Vtable 0x80780698.
class ControlDragged : public ControlBase {
public:
    ControlDragged(CharaTask* owner);  // inlined in ControlDraggedStart::VFunc02
    virtual int VFunc01();  // slot 1, 0x801B2E14
};

}  // namespace chr

#endif  // CHR_CONTROL_DRAG_H
