#pragma once
#ifndef CHR_CONTROL_STAGGER_H
#define CHR_CONTROL_STAGGER_H

#include "chr/ControlBase.h"

namespace chr {

// Vtable 0x807820F8.
class ControlStagger : public ControlBase {
public:
    virtual int VFunc01();  // slot 1, 0x801C87D8
};

// Vtable 0x80782080.
class ControlSlip : public ControlBase {
public:
    virtual int VFunc01();  // slot 1, 0x801C8B88
};

}  // namespace chr

#endif  // CHR_CONTROL_STAGGER_H
