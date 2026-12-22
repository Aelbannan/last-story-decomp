#pragma once
#ifndef CHR_CONTROL_SITTING_H
#define CHR_CONTROL_SITTING_H

#include "chr/ControlBase.h"

namespace chr {

// Vtable 0x80782260.
class ControlSitting : public ControlBase {
public:
    virtual int VFunc01();  // slot 1, 0x801C9C68
};

}  // namespace chr

#endif  // CHR_CONTROL_SITTING_H
