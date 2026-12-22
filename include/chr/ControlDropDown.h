#pragma once
#ifndef CHR_CONTROL_DROP_DOWN_H
#define CHR_CONTROL_DROP_DOWN_H

#include "chr/ControlBase.h"

namespace chr {

// Vtable 0x807808A0.
class ControlDropDown : public ControlBase {
public:
    ControlDropDown(CharaTask* owner, const atn::Vector3& a);  // 0x801B2EDC
    virtual ~ControlDropDown();  // slot 0, 0x801B3EAC
    virtual int VFunc01();  // slot 1, 0x801B3098

protected:
    int mUnk08;           // +0x08, not recovered
    atn::Vector3 mUnk0C;  // +0x0C
    int mUnk18[7];        // +0x18, not recovered
};

// Vtable 0x80780820.
class ControlDropDownQuadruped : public ControlDropDown {
public:
    ControlDropDownQuadruped(CharaTask* owner, const atn::Vector3& a);  // 0x801B3E70
    virtual int VFunc01();  // slot 1, 0x801B3EEC
};

}  // namespace chr

#endif  // CHR_CONTROL_DROP_DOWN_H
