#pragma once
#ifndef CHR_CONTROL_DROP_DOWN_H
#define CHR_CONTROL_DROP_DOWN_H

#include "chr/ControlBase.h"

namespace chr {

// Vtable 0x807808A0.
class ControlDropDown : public ControlBase {
public:
    ControlDropDown(CharaTask* owner, const atn::Vector3& velocity);  // 0x801B2EDC
    virtual int VFunc01();  // slot 1, 0x801B3098

protected:
    float mUnk08;         // +0x08
    atn::Vector3 mUnk0C;  // +0x0C
    int mUnk18;           // +0x18
    atn::Vector3 mUnk1C;  // +0x1C
    float mUnk28;         // +0x28
    bool mUnk2C;          // +0x2C
    bool mUnk2D;          // +0x2D
    int mUnk30;           // +0x30
};

// Vtable 0x80780820.
class ControlDropDownQuadruped : public ControlDropDown {
public:
    ControlDropDownQuadruped(CharaTask* owner, const atn::Vector3& velocity);  // 0x801B3E70
    virtual int VFunc01();  // slot 1, 0x801B3EEC
};

}  // namespace chr

#endif  // CHR_CONTROL_DROP_DOWN_H
