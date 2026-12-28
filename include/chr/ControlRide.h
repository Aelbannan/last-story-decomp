#pragma once
#ifndef CHR_CONTROL_RIDE_H
#define CHR_CONTROL_RIDE_H

#include "chr/ControlBase.h"

namespace chr {

// Vtable 0x80781F70.
class ControlRide : public ControlBase {
public:
    ControlRide(CharaTask* owner, CharaTask* target) : ControlBase(owner), mUnk08(target), mUnk0C(0) {
        mOwner->mCtrlModeSub = 0x79;
    }
    virtual int VFunc01();  // slot 1, 0x801C6F90
    virtual void VFunc05();  // slot 5, 0x801C702C

private:
    CharaTask* mUnk08;  // +0x08
    int mUnk0C;         // +0x0C, step: 0, 1, 2
};

// Vtable 0x80781EF8.
class ControlRideBeast : public ControlBase {
public:
    ControlRideBeast(CharaTask* owner, CharaTask* beast);  // 0x801C706C
    virtual int VFunc01();  // slot 1, 0x801C71A8
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x801C7390
    virtual void VFunc05();  // slot 5, 0x801C7350

private:
    CharaTask* mUnk08;    // +0x08, the owner
    CharaTask* mUnk0C;    // +0x0C, the beast
    atn::Vector3 mUnk10;  // +0x10
    atn::Vector3 mUnk1C;  // +0x1C
    atn::Vector3 mUnk28;  // +0x28
    atn::Vector3 mUnk34;  // +0x34
};

}  // namespace chr

#endif  // CHR_CONTROL_RIDE_H
