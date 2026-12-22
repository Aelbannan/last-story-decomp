#pragma once
#ifndef CHR_CONTROL_RIDE_H
#define CHR_CONTROL_RIDE_H

#include "chr/ControlBase.h"

namespace chr {

// Vtable 0x80781F70.
class ControlRide : public ControlBase {
public:
    virtual int VFunc01();  // slot 1, 0x801C6F90
    virtual void VFunc05();  // slot 5, 0x801C702C

private:
    CharaTask* mUnk08;  // +0x08
    int mUnk0C;         // +0x0C, step: 0, 1, 2
};

// Vtable 0x80781EF8.
class ControlRideBeast : public ControlBase {
public:
    virtual ~ControlRideBeast();  // slot 0, 0x801C78D8
    virtual int VFunc01();  // slot 1, 0x801C71A8
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x801C7390
    virtual void VFunc05();  // slot 5, 0x801C7350
};

}  // namespace chr

#endif  // CHR_CONTROL_RIDE_H
