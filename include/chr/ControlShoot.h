#pragma once
#ifndef CHR_CONTROL_SHOOT_H
#define CHR_CONTROL_SHOOT_H

#include "chr/ControlBase.h"

namespace chr {

// Vtable 0x80782008.
class ControlShoot : public ControlBase {
public:
    virtual int VFunc01();  // slot 1, 0x801C815C

private:
    int mUnk08[7];  // +0x08, not recovered
    int mUnk24;     // +0x24, motion to return to
};

}  // namespace chr

#endif  // CHR_CONTROL_SHOOT_H
