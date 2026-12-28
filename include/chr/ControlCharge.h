#pragma once
#ifndef CHR_CONTROL_CHARGE_H
#define CHR_CONTROL_CHARGE_H

#include "chr/ControlMoveCursor.h"

namespace db {
struct Skill;
}

namespace chr {

// Vtable 0x8077F580.
class ControlCharge : public ControlMoveCursor {
public:
    ControlCharge(CharaTask* owner, int a, const atn::Vector3* position, int c);  // 0x801A2CEC
    virtual int VFunc01();  // slot 1, 0x801A34D4
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x801A3DFC

private:
    bool IsTacViewWind() const;  // inlined, the name is descriptive

    float mUnk28;             // +0x28, mUnk58 of the skill
    float mUnk2C;             // +0x2C, time of the charge
    int mUnk30;               // +0x30, set when the charge is complete
    int mUnk34;               // +0x34, set when the effect of the full charge starts
    int mUnk38;               // +0x38, mUnk08 comes from the constructor argument position
    int mUnk3C;               // +0x3C, constructor argument c
    const db::Skill* mUnk40;  // +0x40, skill of the owner
};

// Base of the charge attack controls.
class ControlChargeAttackBase : public ControlBase {
public:
    ControlChargeAttackBase(CharaTask* owner, const atn::Vector3& position, float time, int a);  // 0x801A4B00
    virtual atn::Vector3 VFunc04() const;  // slot 4, 0x801A4DB0
    virtual int VFunc07();  // slot 7, 0x801A4DDC
    virtual int VFunc08() const;  // slot 8, 0x801A4DC4
    virtual int VFunc15() { return VFunc07(); }  // slot 15, 0x801A766C
    virtual int VFunc16() { return 0x23; }  // slot 16, 0x801A7664
    virtual atn::Vector3 VFunc17() const { return mUnk08; }  // slot 17, 0x801A7650
    virtual int VFunc19() { return mUnk28; }  // slot 19, 0x801A7648

protected:
    void Hit(const db::Skill* skill, const atn::Vector3& position, const atn::Vector3& rotation);  // inlined, the name is descriptive

    atn::Vector3 mUnk08;  // +0x08, goal
    atn::Vector3 mUnk14;  // +0x14, start
    float mUnk20;         // +0x20, time left
    float mUnk24;         // +0x24, time at the start
    int mUnk28;           // +0x28, set at the hit
};

// Vtable 0x8077F488, sizeof 0x2C.
class ControlChargeAttack : public ControlChargeAttackBase {
public:
    ControlChargeAttack(CharaTask* owner, const atn::Vector3& position, int a);  // 0x801A59F4
    virtual int VFunc01();  // slot 1, 0x801A5BDC
};

// Vtable 0x8077F408, sizeof 0x30.
class ControlHighJumpAttack : public ControlChargeAttackBase {
public:
    ControlHighJumpAttack(CharaTask* owner, const atn::Vector3& position, int a, float height);  // 0x801A5E90
    virtual int VFunc01();  // slot 1, 0x801A6364
    virtual void VFunc05();  // slot 5, 0x801A6734

private:
    float mUnk2C;  // +0x2C, height of the jump
};

// Vtable 0x8077F388, sizeof 0x30.
class ControlQuarkSeirenAttack : public ControlChargeAttackBase {
public:
    ControlQuarkSeirenAttack(CharaTask* owner, const atn::Vector3& position, int a, float height);  // 0x801A6750
    virtual int VFunc01();  // slot 1, 0x801A6CFC
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x801A6F58
    virtual void VFunc05();  // slot 5, 0x801A6F54

private:
    float mUnk2C;  // +0x2C, last constructor argument
};

// Vtable 0x8077F310.
class ControlZanTackle : public ControlBase {
public:
    explicit ControlZanTackle(CharaTask* owner);  // 0x801A72EC
    virtual int VFunc01();  // slot 1, 0x801A73A4
    virtual void VFunc05();  // slot 5, 0x801A7644

private:
    int mUnk08;    // +0x08, hit id
    float mUnk0C;  // +0x0C, mTurnRate of the owner
};

// Moves the goal of an attack to a place that the owner can reach from the start (0x801A4E08).
void fn_801A4E08(CharaTask* owner, const atn::Vector3& start, atn::Vector3& goal);

}  // namespace chr

#endif  // CHR_CONTROL_CHARGE_H
