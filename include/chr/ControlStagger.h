#pragma once
#ifndef CHR_CONTROL_STAGGER_H
#define CHR_CONTROL_STAGGER_H

#include "chr/ControlBase.h"

namespace chr {

// Vtable 0x807820F8.
class ControlStagger : public ControlBase {
public:
    ControlStagger(CharaTask* owner, int time, int a);  // 0x801C82F8
    virtual int VFunc01();  // slot 1, 0x801C87D8

private:
    int mUnk08[5];  // +0x08, not recovered
};

// Vtable 0x80782080.
class ControlSlip : public ControlBase {
public:
    ControlSlip(CharaTask* owner, int a);  // 0x801C8938
    virtual int VFunc01();  // slot 1, 0x801C8B88

private:
    atn::Vector3 mUnk08;  // +0x08
    int mUnk14;           // +0x14
};

}  // namespace chr

#endif  // CHR_CONTROL_STAGGER_H
