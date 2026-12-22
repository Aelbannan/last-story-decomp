#pragma once
#ifndef CHR_CONTROL_TURN_QUADRUPED_H
#define CHR_CONTROL_TURN_QUADRUPED_H

#include "chr/ControlBase.h"

namespace chr {

// Vtable 0x80782170.
class ControlTurnQuadruped : public ControlBase {
public:
    virtual int VFunc01();  // slot 1, 0x801C900C
};

}  // namespace chr

#endif  // CHR_CONTROL_TURN_QUADRUPED_H
