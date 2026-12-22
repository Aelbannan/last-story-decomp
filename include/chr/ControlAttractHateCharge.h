#pragma once
#ifndef CHR_CONTROL_ATTRACT_HATE_CHARGE_H
#define CHR_CONTROL_ATTRACT_HATE_CHARGE_H

#include "chr/ControlBase.h"

namespace chr {

// Vtable 0x80780F50.
class ControlAttractHateCharge : public ControlBase {
public:
    virtual int VFunc01();  // slot 1, 0x801B74FC
    virtual void VFunc05();  // slot 5, 0x801B779C
};

// Vtable 0x80780ED8.
class ControlOverdrive : public ControlBase {
public:
    virtual int VFunc01();  // slot 1, 0x801B79D8
};

}  // namespace chr

#endif  // CHR_CONTROL_ATTRACT_HATE_CHARGE_H
