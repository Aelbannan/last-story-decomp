#pragma once
#ifndef CHR_CONTROL_STAGGER_H
#define CHR_CONTROL_STAGGER_H

#include "chr/ControlBase.h"

namespace chr {

// The names of the members and the methods are descriptive, unless a comment says something else.

// Vtable 0x807820F8.
class ControlStagger : public ControlBase {
public:
    ControlStagger(CharaTask* owner, int time, int kind);  // 0x801C82F8
    virtual int Execute();  // slot 1, 0x801C87D8

private:
    int mTimer;                   // +0x08
    atn::Vector3 mMoveDirection;  // +0x0C
    float mMoveSpeed;             // +0x18
};

// Vtable 0x80782080.
class ControlSlip : public ControlBase {
public:
    ControlSlip(CharaTask* owner, int inPlace);  // 0x801C8938
    virtual int Execute();  // slot 1, 0x801C8B88

private:
    atn::Vector3 mDirection;  // +0x08
    int mInPlace;             // +0x14
};

}  // namespace chr

#endif  // CHR_CONTROL_STAGGER_H
