#pragma once
#ifndef CHR_CONTROL_DAMAGE_H
#define CHR_CONTROL_DAMAGE_H

#include "chr/ControlBase.h"

namespace chr {

// Vtable 0x80780080.
class ControlDamage : public ControlBase {
public:
    ControlDamage(CharaTask* owner, const atn::Vector3& direction, int a);  // 0x801AC434
    virtual int VFunc01();  // slot 1, 0x801ACA74

private:
    atn::Vector3 mUnk08;  // +0x08, direction
    float mUnk14;         // +0x14, timer
};

// Vtable 0x80780008.
class ControlGuard : public ControlBase {
public:
    ControlGuard(CharaTask* owner, const atn::Vector3& direction, CharaTask* attacker, float b);  // 0x801ACB38
    virtual int VFunc01();  // slot 1, 0x801ACE88

private:
    atn::Vector3 mUnk08;  // +0x08, direction
    CharaTask* mUnk14;    // +0x14, attacker
    float mUnk18;         // +0x18, timer
};

// Vtable 0x8077FF90.
class ControlAvoid : public ControlBase {
public:
    ControlAvoid(CharaTask* owner, const atn::Vector3& direction);  // 0x801ACF4C
    virtual int VFunc01();  // slot 1, 0x801AD2B4

private:
    atn::Vector3 mUnk08;  // +0x08, direction
};

// Vtable 0x8077FF18. sizeof 0x40 (operator new in 0x8018F254).
class ControlKnockdown : public ControlBase {
public:
    ControlKnockdown(CharaTask* owner, const atn::Vector3& direction, int a, int b);  // 0x801AD34C
    virtual ~ControlKnockdown();  // slot 0, 0x801B04F8
    virtual int VFunc01();  // slot 1, 0x801ADC14
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x801AE4E8
    virtual void VFunc05();  // slot 5, 0x801AE6D4
    
    int fn_801AE41C();  // 0x801AE41C, not virtual, called by 0x8015EB2C
    void SetUnk24(const boost::function<void()>& function) { mUnk24 = function; }  // inlined at 0x80353908

private:
    atn::Vector3 mUnk08;             // +0x08, direction
    int mUnk14;                      // +0x14, frames in this step
    int mUnk18;                      // +0x18, step: 0 thrown, 1 hit a wall, 2 falling, 3 landed
    float mUnk1C;                    // +0x1C, the owner's mUnk6B8 is cleared after this motion frame
    int mUnk20;                      // +0x20, triggers the gimmick that is hit
    boost::function<void()> mUnk24;  // +0x24, what the owner does next if set
    int mUnk38;                      // +0x38, looks for a wall behind the owner
    int mUnk3C;                      // +0x3C, the effect on landing in water is still to come
};

// Vtable 0x8077FEA0.
class ControlGetUp : public ControlBase {
public:
    ControlGetUp(CharaTask* owner);  // 0x801AE77C
    virtual int VFunc01();  // slot 1, 0x801AE8C8
};

// Vtable 0x8077FE28.
class ControlRevival : public ControlBase {
public:
    ControlRevival(CharaTask* owner, int time);  // 0x801AE978
    virtual int VFunc01();  // slot 1, 0x801AE9A4
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x801AEA04
    virtual void VFunc05();  // slot 5, 0x801AEF40
    virtual void VFunc14();  // slot 14, 0x801AEF54

private:
    int mUnk08;  // +0x08, timer
};

// Vtable 0x8077FDB0.
class ControlRevivalSkelton : public ControlBase {
public:
    ControlRevivalSkelton(CharaTask* owner, int time);  // 0x801AEF7C
    virtual int VFunc01();  // slot 1, 0x801AF020
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x801AF084
    virtual void VFunc05();  // slot 5, 0x801AF250

private:
    int mUnk08;  // +0x08, timer
};

// Vtable 0x8077FD38.
class ControlFallDead : public ControlBase {
public:
    ControlFallDead(CharaTask* owner, const atn::Vector3& a);  // 0x801AF264
    virtual ~ControlFallDead();  // slot 0, 0x801B0650
    virtual int VFunc01();  // slot 1, 0x801AF484
    
    int fn_801AF81C();  // 0x801AF81C, not virtual, called by 0x8015EB2C

private:
    int mUnk08;           // +0x08, step
    int mUnk0C;           // +0x0C, starts at 45
    atn::Vector3 mUnk10;  // +0x10
    atn::Vector3 mUnk1C;  // +0x1C
};

// Vtable 0x8077FCC0.
class ControlGuarded : public ControlBase {
public:
    ControlGuarded(CharaTask* owner, int a);  // 0x801AF888
    virtual ~ControlGuarded();  // slot 0, 0x801B0690
    virtual int VFunc01();  // slot 1, 0x801AF97C

private:
    int mUnk08;  // +0x08
};

// Vtable 0x8077FC48.
class ControlDamageLastOne : public ControlBase {
public:
    ControlDamageLastOne(CharaTask* owner, const atn::Vector3& direction, int type);  // 0x801AFAC0
    virtual ~ControlDamageLastOne();  // slot 0, 0x801B06D0
    virtual int VFunc01();  // slot 1, 0x801AFF1C
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x801B0300
    
    int fn_801B0260();  // 0x801B0260, not virtual, called by 0x8015EB2C

private:
    int mUnk08[6];  // +0x08, not recovered
    int mUnk20;     // +0x20
};

}  // namespace chr

#endif  // CHR_CONTROL_DAMAGE_H
