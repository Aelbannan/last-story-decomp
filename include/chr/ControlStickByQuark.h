#pragma once
#ifndef CHR_CONTROL_STICK_BY_QUARK_H
#define CHR_CONTROL_STICK_BY_QUARK_H

#include "chr/ControlBase.h"
#include "atn/SoundHandle.h"

namespace chr {

// Vtable 0x8077E588.
class ControlThrownAway : public ControlBase {
public:
    ControlThrownAway(CharaTask* owner, const atn::Matrix3x4* a, int b);  // 0x80199348
    virtual ~ControlThrownAway();  // slot 0, 0x801993EC
    virtual int VFunc01();  // slot 1, 0x80199450
    virtual atn::Vector3 VFunc03() const;  // slot 3, 0x80199760

private:
    const atn::Matrix3x4* mUnk08;  // +0x08, stored in the owner while thrown
    int mUnk0C;                 // +0x0C
};

// Vtable 0x8077E330.
class ControlThreadCatch : public ControlBase {
public:
    ControlThreadCatch(CharaTask* owner, CharaTask* enemy, int a);  // 0x8019B29C
    virtual ~ControlThreadCatch();  // slot 0, 0x8019B630
    virtual int VFunc01();  // slot 1, 0x8019B6A8
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x8019BA1C
    virtual void VFunc05();  // slot 5, 0x8019BA08

private:
    int mUnk08;                // +0x08
    CharaTask* mUnk0C;         // +0x0C
    int mUnk10[3];             // +0x10, not recovered
    int mUnk1C;                // +0x1C, starts at 90
    atn::SoundHandle mUnk20;  // +0x20
    int mUnk24;                // +0x24
};

// Vtable 0x8077DE08.
class ControlReflectLaser : public ControlBase {
public:
    virtual ~ControlReflectLaser();  // slot 0, 0x8019FE4C
    virtual int VFunc01();  // slot 1, 0x8019FEC4
};

// Vtable 0x8077ED08.
class ControlStickByQuark : public ControlBase {
public:
    ControlStickByQuark(CharaTask* owner, CharaTask* enemy);  // 0x80192908
    virtual ~ControlStickByQuark();  // slot 0, 0x801A0428
    virtual int VFunc01();  // slot 1, 0x80192948
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x80193074
    virtual void VFunc05();  // slot 5, 0x8019355C

private:
    CharaTask* mUnk08;  // +0x08
    bool mUnk0C;        // +0x0C
    bool mUnk0D;        // +0x0D
    bool mUnk0E;        // +0x0E
    int mUnk10;         // +0x10, starts at 30
};

// Vtable 0x8077EC90.
class ControlThrust : public ControlBase {
public:
    ControlThrust(CharaTask* owner, CharaTask* enemy, const atn::Vector3 offset, int a);  // 0x8019356C
    virtual ~ControlThrust();  // slot 0, 0x801A0468
    virtual int VFunc01();  // slot 1, 0x801937CC

private:
    atn::Vector3 mUnk08;  // +0x08
    float mUnk14;         // +0x14
    CharaTask* mUnk18;    // +0x18
    int mUnk1C;           // +0x1C
    int mUnk20;           // +0x20
    int mUnk24;           // +0x24
};

// Vtable 0x8077EC18.
class ControlThrustForCrab : public ControlBase {
public:
    ControlThrustForCrab(CharaTask* owner, CharaTask* enemy);  // 0x80193EF8
    virtual ~ControlThrustForCrab();  // slot 0, 0x801A04A8
    virtual int VFunc01();  // slot 1, 0x80194334

private:
    atn::Vector3 mUnk08;  // +0x08
    atn::Vector3 mUnk14;  // +0x14
    int mUnk20;           // +0x20, not set by the constructor
};

// Vtable 0x8077EBA0.
class ControlThrustForKraken : public ControlBase {
public:
    ControlThrustForKraken(CharaTask* owner, CharaTask* enemy, const atn::Vector3 offset);  // 0x80194550
    virtual ~ControlThrustForKraken();  // slot 0, 0x801A04E8
    virtual int VFunc01();  // slot 1, 0x80194790
    virtual atn::Vector3 VFunc03() const;  // slot 3, 0x80194D5C

private:
    atn::Vector3 mUnk08;  // +0x08
    atn::Vector3 mUnk14;  // +0x14
    atn::Vector3 mUnk20;  // +0x20
    atn::Vector3 mUnk2C;  // +0x2C
    atn::Vector3 mUnk38;  // +0x38
};

// Vtable 0x8077EB28.
class ControlThrustForQuarkStand : public ControlBase {
public:
    ControlThrustForQuarkStand(CharaTask* owner, CharaTask* target, int a);  // 0x80194E2C
    virtual ~ControlThrustForQuarkStand();  // slot 0, 0x801A0528
    virtual int VFunc01();  // slot 1, 0x801953B8
    virtual void VFunc05();  // slot 5, 0x801957D4
    virtual int VFunc19() { return mUnk28; }  // slot 19, 0x801A0420

private:
    void Hit(const db::Skill* skill, const atn::Vector3& position,
             const atn::Vector3& rotation);  // inlined in VFunc01, name descriptive

    int mUnk08;           // +0x08, not recovered
    int mUnk0C;           // +0x0C, 2 selects the slow motion variant
    atn::Vector3 mUnk10;  // +0x10, position at the end of the approach
    atn::Vector3 mUnk1C;  // +0x1C, position at its start
    int mUnk28;           // +0x28, set when the hit is done
    atn::Vector3 mUnk2C;  // +0x2C, movement per frame after the hit
};

// Vtable 0x8077EAB0.
class ControlThrustForGhoul : public ControlBase {
public:
    // Moves the owner against a node of the target; the name of the node is not used.
    ControlThrustForGhoul(CharaTask* owner, CharaTask* target, const char* node);  // 0x801957F0
    virtual ~ControlThrustForGhoul();  // slot 0, 0x801A0568
    virtual int VFunc01();  // slot 1, 0x80195AD0
    virtual atn::Vector3 VFunc03() const;  // slot 3, 0x801963F4
    virtual void VFunc05();  // slot 5, 0x8019640C
    virtual void VFunc14();  // slot 14, 0x80196408
    virtual int VFunc19() { return mUnk38; }  // slot 19, 0x801A0418

private:
    int mUnk08[2];        // +0x08, not recovered
    atn::Vector3 mUnk10;  // +0x10
    int mUnk1C[7];        // +0x1C, not recovered
    bool mUnk38;          // +0x38
};

// Vtable 0x8077EA38.
class ControlThrustForCocoon : public ControlBase {
public:
    virtual ~ControlThrustForCocoon();  // slot 0, 0x801A05A8
    virtual int VFunc01();  // slot 1, 0x80196548

private:
    void Hit(const atn::Vector3& position, const atn::Vector3& rotation);  // inlined in VFunc01, name descriptive

    atn::Vector3 mUnk08;  // +0x08, position at the end of the approach
    atn::Vector3 mUnk14;  // +0x14, position at its start
    float mUnk20;         // +0x20, direction to turn to
    CharaTask* mUnk24;    // +0x24, the control ends early when this one is dead
    int mUnk28;           // +0x28, skill id of the hit
    bool mUnk2C;          // +0x2C, set when the hit is done
};

// Vtable 0x8077E9C0.
class ControlAbsorbed : public ControlBase {
public:
    ControlAbsorbed(CharaTask* owner);  // 0x80196974
    virtual int VFunc01();  // slot 1, 0x80196A18
};

// Vtable 0x8077E948.
class ControlStickSword : public ControlBase {
public:
    virtual int VFunc01();  // slot 1, 0x80196A20

private:
    CharaTask* mUnk08;  // +0x08
};

// Vtable 0x8077E8D0.
class ControlStickSwordSp : public ControlBase {
public:
    virtual ~ControlStickSwordSp();  // slot 0, 0x801A0668
    virtual int VFunc01();  // slot 1, 0x80196A98
    
    int fn_80196C68();  // 0x80196C68, not virtual, called by 0x8015EB2C

private:
    int mUnk08[4];  // +0x08, not recovered
    int mUnk18;     // +0x18
};

// Vtable 0x8077E858.
class ControlMatHoldGuard : public ControlBase {
public:
    virtual ~ControlMatHoldGuard();  // slot 0, 0x801A06A8
    virtual int VFunc01();  // slot 1, 0x80196CD4
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x801971B8
    virtual void VFunc05();  // slot 5, 0x80197518

private:
    const atn::Matrix3x4* mUnk08;  // +0x08, node that holds the owner
    int mUnk0C;                    // +0x0C, button presses left until the owner gets free
};

// Vtable 0x8077E7E0.
class ControlMatHoldPre : public ControlBase {
public:
    virtual ~ControlMatHoldPre();  // slot 0, 0x801A06E8
    virtual int VFunc01();  // slot 1, 0x801975F4
};

// Vtable 0x8077E768.
class ControlMatHold : public ControlBase {
public:
    ControlMatHold(CharaTask* owner, const atn::Matrix3x4* node);  // 0x801978C0
    virtual ~ControlMatHold();  // slot 0, 0x801A0728
    virtual int VFunc01();  // slot 1, 0x80197994
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x80197A68
    virtual void VFunc05();  // slot 5, 0x80197DC8

private:
    const atn::Matrix3x4* mUnk08;  // +0x08, node that holds the owner
    int mUnk0C;                    // +0x0C, starts at 20
};

// Vtable 0x8077E6F0.
class ControlMatHoldRelease : public ControlBase {
public:
    ControlMatHoldRelease(CharaTask* owner);  // 0x801980B4
    virtual ~ControlMatHoldRelease();  // slot 0, 0x801A0768
    virtual int VFunc01();  // slot 1, 0x80198400
};

// Vtable 0x8077E678.
class ControlMatHoldDamage : public ControlBase {
public:
    ControlMatHoldDamage(CharaTask* owner);  // 0x80198528
    virtual ~ControlMatHoldDamage();  // slot 0, 0x801A07A8
    virtual int VFunc01();  // slot 1, 0x80198874
};

// Vtable 0x8077E600.
class ControlThrown : public ControlBase {
public:
    ControlThrown(CharaTask* owner, const atn::Vector3& target, int a);  // 0x80198C08
    virtual ~ControlThrown();  // slot 0, 0x801A07E8
    virtual int VFunc01();  // slot 1, 0x8019905C
    virtual atn::Vector3 VFunc03() const;  // slot 3, 0x80199334

private:
    atn::Vector3 mUnk08;  // +0x08
    atn::Vector3 mUnk14;  // +0x14
    int mUnk20;           // +0x20
    int mUnk24;           // +0x24
    int mUnk28;           // +0x28, starts at 15
    int mUnk2C;           // +0x2C
};

// Vtable 0x8077E510.
class ControlThrownAvoid : public ControlBase {
public:
    ControlThrownAvoid(CharaTask* owner, const atn::Matrix3x4* node, const atn::Vector3& a);  // 0x80199788
    virtual ~ControlThrownAvoid();  // slot 0, 0x801A0828
    virtual int VFunc01();  // slot 1, 0x80199AFC
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x8019A0C4
    virtual atn::Vector3 VFunc03() const;  // slot 3, 0x8019A020

private:
    const atn::Matrix3x4* mUnk08;  // +0x08, node that holds the owner
    atn::Vector3 mUnk0C;           // +0x0C
};

// Vtable 0x8077E498.
class ControlCaughtSkelton : public ControlBase {
public:
    ControlCaughtSkelton(CharaTask* owner, CharaTask* holder);  // 0x8019A3F4
    virtual int VFunc01();  // slot 1, 0x8019A524

private:
    CharaTask* mUnk08;             // +0x08
    const atn::Matrix3x4* mUnk0C;  // +0x0C, node of mUnk08 that holds the owner
    int mUnk10[3];                 // +0x10, no access seen; sizeof 0x1C (operator new before 0x80249720)
};

// Vtable 0x8077E420.
class ControlThrownSkelton : public ControlBase {
public:
    ControlThrownSkelton(CharaTask* owner, const atn::Vector3& target, const db::Skill* skill);  // 0x8019A580
    virtual ~ControlThrownSkelton();  // slot 0, 0x801A08A8
    virtual int VFunc01();  // slot 1, 0x8019A8A8
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x8019AC60

private:
    const db::Skill* mUnk08;  // +0x08
    atn::Vector3 mUnk0C;      // +0x0C, target
    atn::Vector3 mUnk18;      // +0x18; sizeof 0x24 (operator new before 0x80249AFC)
};

// Vtable 0x8077E3A8.
class ControlThrownBreakSkelton : public ControlBase {
public:
    ControlThrownBreakSkelton(CharaTask* owner);  // 0x8019AFE8
    virtual int VFunc01();  // slot 1, 0x8019B068
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x8019B0F0

private:
    int mUnk08[6];  // +0x08, no access seen; sizeof 0x20 (operator new before 0x802491E0)
};

// Vtable 0x8077E2B8.
class ControlThreadDead : public ControlBase {
public:
    ControlThreadDead(CharaTask* owner, CharaTask* enemy);  // 0x8019BD48
    virtual int VFunc01();  // slot 1, 0x8019BE14
    virtual void VFunc05();  // slot 5, 0x8019BE88

private:
    CharaTask* mUnk08;  // +0x08
};

// Vtable 0x8077E240.
class ControlThreadRelease : public ControlBase {
public:
    ControlThreadRelease(CharaTask* owner);  // 0x8019BE9C
    virtual int VFunc01();  // slot 1, 0x8019BF8C

private:
    int mUnk08;  // +0x08, already on the ground
};

// Vtable 0x8077E1C8.
class ControlBoundShade : public ControlBase {
public:
    ControlBoundShade(CharaTask* owner, CharaTask* enemy, int a, int time);  // 0x8019BFF0
    virtual ~ControlBoundShade();  // slot 0, 0x801A09A8
    virtual int VFunc01();  // slot 1, 0x8019C104
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x8019C234

private:
    int mUnk08;         // +0x08
    CharaTask* mUnk0C;  // +0x0C
    int mUnk10;         // +0x10
    int mUnk14;         // +0x14, constructor argument time
    int mUnk18;         // +0x18, constructor argument a
};

// Vtable 0x8077E150.
class ControlThrownSimple : public ControlBase {
public:
    virtual int VFunc01();  // slot 1, 0x8019D98C
    virtual atn::Vector3 VFunc03() const;  // slot 3, 0x8019DA3C

private:
    atn::Vector3 mUnk08;  // +0x08
    atn::Vector3 mUnk14;  // +0x14, velocity
    int mUnk20;           // +0x20, timer
};

// Vtable 0x8077E0D8.
class ControlAbsorbedHP : public ControlBase {
public:
    ControlAbsorbedHP(CharaTask* owner, CharaTask* enemy, const db::Skill* skill);  // 0x8019DA50
    virtual ~ControlAbsorbedHP();  // slot 0, 0x801A0A28
    virtual int VFunc01();  // slot 1, 0x8019DBA4
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x8019DF0C

private:
    atn::Vector3 mUnk08;  // +0x08
    int mUnk14;           // +0x14, starts at 30
    int mUnk18;           // +0x18, starts at 3
    CharaTask* mUnk1C;    // +0x1C
    const db::Skill* mUnk20;  // +0x20
};

// Vtable 0x8077E060.
class ControlAbsorbedHPReleased : public ControlBase {
public:
    ControlAbsorbedHPReleased(CharaTask* owner);  // inlined in ControlAbsorbedHP::VFunc02
    virtual int VFunc01();  // slot 1, 0x8019E4A4
};

// Vtable 0x8077DFE8.
class ControlCliffhangZanGurg : public ControlBase {
public:
    ControlCliffhangZanGurg(CharaTask* owner, const atn::Vector3 a, const atn::Vector3 b, const atn::Vector3 c);  // 0x8019E4F4
    virtual ~ControlCliffhangZanGurg();  // slot 0, 0x801A0AA8
    virtual int VFunc01();  // slot 1, 0x8019E670
    virtual atn::Vector3 VFunc03() const;  // slot 3, 0x8019EAF0
    virtual int VFunc10() { return mUnk0C; }  // slot 10, 0x801A0410

private:
    int mUnk08;           // +0x08
    int mUnk0C;           // +0x0C
    atn::Vector3 mUnk10;  // +0x10
    atn::Vector3 mUnk1C;  // +0x1C
    atn::Vector3 mUnk28;  // +0x28
    atn::Vector3 mUnk34;  // +0x34
};

// Vtable 0x8077DF70.
class ControlEndCliffhangZanGurg : public ControlBase {
public:
    ControlEndCliffhangZanGurg(CharaTask* owner, const atn::Vector3 a);  // 0x8019EB7C
    virtual ~ControlEndCliffhangZanGurg();  // slot 0, 0x801A0AE8
    virtual int VFunc01();  // slot 1, 0x8019EC68
    virtual atn::Vector3 VFunc03() const;  // slot 3, 0x8019EF70

private:
    atn::Vector3 mUnk08;  // +0x08
    atn::Vector3 mUnk14;  // +0x14
};

// Vtable 0x8077DEF8.
class ControlStickZanGurgStand : public ControlBase {
public:
    ControlStickZanGurgStand(CharaTask* owner, const atn::Vector3 a, const atn::Vector3 b);  // 0x8019F0A8
    virtual ~ControlStickZanGurgStand();  // slot 0, 0x801A0B28
    virtual int VFunc01();  // slot 1, 0x8019F398
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x8019F5BC
    virtual atn::Vector3 VFunc03() const;  // slot 3, 0x8019F530

private:
    atn::Vector3 mUnk08;  // +0x08
    atn::Vector3 mUnk14;  // +0x14
};

// Vtable 0x8077DE80.
class ControlStickZanGurgCliff : public ControlBase {
public:
    ControlStickZanGurgCliff(CharaTask* owner, const atn::Vector3 a, const atn::Vector3 b);  // 0x8019F8E8
    virtual ~ControlStickZanGurgCliff();  // slot 0, 0x801A0B68
    virtual int VFunc01();  // slot 1, 0x8019F998
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x8019FC6C
    virtual atn::Vector3 VFunc03() const;  // slot 3, 0x8019FBE0

private:
    atn::Vector3 mUnk08;  // +0x08
    atn::Vector3 mUnk14;  // +0x14
};

}  // namespace chr

#endif  // CHR_CONTROL_STICK_BY_QUARK_H
