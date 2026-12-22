#pragma once
#ifndef CHR_CONTROL_CHARGE_H
#define CHR_CONTROL_CHARGE_H

#include "chr/ControlMoveCursor.h"

namespace chr {

// Base of the charge attack controls, found in the RTTI base lists.
// Vtable not located.
class ControlChargeAttackBase : public ControlBase {
public:
    virtual atn::Vector3 VFunc04() const;  // slot 4, 0x801A4DB0
    virtual bool VFunc07();  // slot 7, 0x801A4DDC
    virtual bool VFunc08();  // slot 8, 0x801A4DC4
    virtual bool VFunc15();  // slot 15, 0x801A766C
    virtual int VFunc16();  // slot 16, 0x801A7664
    virtual atn::Vector3 VFunc17();  // slot 17, 0x801A7650
    virtual int VFunc19();  // slot 19, 0x801A7648
};

// Vtable 0x8077F580.
class ControlCharge : public ControlMoveCursor {
public:
    virtual int VFunc01();  // slot 1, 0x801A34D4
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x801A3DFC
};

// Vtable 0x8077F488.
class ControlChargeAttack : public ControlChargeAttackBase {
public:
    virtual int VFunc01();  // slot 1, 0x801A5BDC
};

// Vtable 0x8077F408.
class ControlHighJumpAttack : public ControlChargeAttackBase {
public:
    virtual int VFunc01();  // slot 1, 0x801A6364
    virtual void VFunc05();  // slot 5, 0x801A6734
};

// Vtable 0x8077F388.
class ControlQuarkSeirenAttack : public ControlChargeAttackBase {
public:
    virtual int VFunc01();  // slot 1, 0x801A6CFC
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x801A6F58
    virtual void VFunc05();  // slot 5, 0x801A6F54
};

// Vtable 0x8077F310.
class ControlZanTackle : public ControlBase {
public:
    virtual int VFunc01();  // slot 1, 0x801A73A4
    virtual void VFunc05();  // slot 5, 0x801A7644
};

}  // namespace chr

#endif  // CHR_CONTROL_CHARGE_H
