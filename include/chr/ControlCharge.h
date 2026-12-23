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
    ControlCharge(CharaTask* owner, int a, const atn::Vector3* b, int c);  // 0x801A2CEC
    virtual int VFunc01();  // slot 1, 0x801A34D4
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x801A3DFC

private:
    float mUnk28;  // +0x28
    float mUnk2C;  // +0x2C
    int mUnk30;    // +0x30
    int mUnk34;    // +0x34
    int mUnk38;    // +0x38
    int mUnk3C;    // +0x3C, constructor argument c
    int mUnk40;    // +0x40
};

// Vtable 0x8077F488.
class ControlChargeAttack : public ControlChargeAttackBase {
public:
    virtual int VFunc01();  // slot 1, 0x801A5BDC
};

// Vtable 0x8077F408.
class ControlHighJumpAttack : public ControlChargeAttackBase {
public:
    ControlHighJumpAttack(CharaTask* owner, const atn::Vector3& position, float a, int b);  // 0x801A5E90
    virtual int VFunc01();  // slot 1, 0x801A6364
    virtual void VFunc05();  // slot 5, 0x801A6734

private:
    atn::Vector3 mUnk08;  // +0x08
    atn::Vector3 mUnk14;  // +0x14
    int mUnk20[3];        // +0x20, not recovered
    float mUnk2C;         // +0x2C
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
