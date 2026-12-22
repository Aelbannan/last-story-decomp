#pragma once
#ifndef CHR_CONTROL_CAUGHT_H
#define CHR_CONTROL_CAUGHT_H

#include "chr/ControlBase.h"

namespace chr {

// Vtable 0x8077F218.
class ControlCaught : public ControlBase {
public:
    virtual ~ControlCaught();  // slot 0, 0x801A2C6C
    virtual int VFunc01();  // slot 1, 0x801A2414
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x801A24E4
    virtual void VFunc05();  // slot 5, 0x801A24E0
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
