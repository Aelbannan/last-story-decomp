#pragma once
#ifndef CHR_CONTROL_TURN_QUADRUPED_H
#define CHR_CONTROL_TURN_QUADRUPED_H

#include "chr/ControlBase.h"

namespace chr {

// Vtable 0x80782170.
class ControlTurnQuadruped : public ControlBase {
public:
    ControlTurnQuadruped(CharaTask* owner, float angle);  // 0x801C8F10
    virtual int VFunc01();  // slot 1, 0x801C900C

private:
    float mUnk08;         // +0x08
    int mUnk0C;           // +0x0C
    atn::Vector3 mUnk10;  // +0x10
};

}  // namespace chr

#endif  // CHR_CONTROL_TURN_QUADRUPED_H
