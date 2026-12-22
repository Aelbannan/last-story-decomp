#pragma once
#ifndef CHR_CONTROL_ONE_MOTION_H
#define CHR_CONTROL_ONE_MOTION_H

#include "chr/ControlBase.h"

namespace chr {

// Vtable 0x80781CE8.
class ControlOneMotion : public ControlBase {
public:
    virtual int VFunc01();  // slot 1, 0x801C3F54
};

// Vtable 0x80781C70.
class ControlOneMotionTarget : public ControlBase {
public:
    virtual int VFunc01();  // slot 1, 0x801C40A4
};

// Vtable 0x80781BF8.
class ControlOneMotionTransition : public ControlBase {
public:
    virtual int VFunc01();  // slot 1, 0x801C4500
};

}  // namespace chr

#endif  // CHR_CONTROL_ONE_MOTION_H
