#pragma once
#ifndef CHR_CONTROL_CAUGHT_H
#define CHR_CONTROL_CAUGHT_H

#include "chr/ControlBase.h"

namespace chr {

// Vtable 0x8077F218.
class ControlCaught : public ControlBase {
public:
    ControlCaught(CharaTask* owner, const atn::Matrix3x4* node, int a, int motionNo, int b);  // 0x801A2290
    virtual ~ControlCaught();  // slot 0, 0x801A2C6C
    virtual int VFunc01();  // slot 1, 0x801A2414
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x801A24E4
    virtual void VFunc05();  // slot 5, 0x801A24E0

    const atn::Matrix3x4* mUnk08;  // +0x08, node that holds the owner, 0x801A23F0
    int mUnk0C;                    // +0x0C, constructor argument 3; the Ivy lets go when it is used up (0x80312CA8)
    int mUnk10;                    // +0x10, motion, 0x801A22CC
    int mUnk14;                    // +0x14, motion, 0x801A22D0
    bool mUnk18;                   // +0x18, 0x801A22D4
    bool mUnk19;                   // +0x19, 0x801A22D8
    bool mUnk1A;                   // +0x1A, 0x801A22DC
};

// Vtable 0x8077F1A0.
class ControlRelease : public ControlBase {
public:
    ControlRelease(CharaTask* owner, int motionNo);  // 0x801A2A48
    virtual int VFunc01();  // slot 1, 0x801A2B58

private:
    int mUnk08;  // +0x08, the owner has condition 0x20
};

}  // namespace chr

#endif  // CHR_CONTROL_CAUGHT_H
