#pragma once
#ifndef CHR_CONTROL_STICK_BY_QUARK_H
#define CHR_CONTROL_STICK_BY_QUARK_H

#include "chr/ControlBase.h"
#include "chr/DoubleFunction.h"
#include "atn/SoundHandle.h"

class Bullet;
class Em302Kraken;
class EnemyQuarkStand;

namespace chr {

// Vtable 0x8077ED08.
class ControlStickByQuark : public ControlBase {
public:
    ControlStickByQuark(CharaTask* owner, EnemyQuarkStand* quark);  // 0x80192908
    virtual int VFunc01();  // slot 1, 0x80192948
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x80193074
    virtual void VFunc05();  // slot 5, 0x8019355C
    void fn_80192FB4();  // 0x80192FB4, called by EnemyQuarkStand at 0x8034B8CC


private:
    EnemyQuarkStand* mUnk08;  // +0x08, who holds the owner
    bool mUnk0C;              // +0x0C, the owner got free
    bool mUnk0D;              // +0x0D, the hit has started
    bool mUnk0E;              // +0x0E, the owner is thrown off
    int mUnk10;               // +0x10, button presses left until the owner gets free
};

// Vtable 0x8077EC90.
class ControlThrust : public ControlBase {
public:
    ControlThrust(CharaTask* owner, CharaTask* target, atn::Vector3 offset, int canRepeat);  // 0x8019356C
    virtual int VFunc01();  // slot 1, 0x801937CC

private:
    bool CanRepeat() const;                                                  // inlined in VFunc01, name descriptive
    void Hit(const atn::Vector3& position, const atn::Vector3& rotation);  // inlined in VFunc01, name descriptive

    atn::Vector3 mUnk08;  // +0x08, movement per frame of the approach
    float mUnk14;         // +0x14, turn per frame of the approach
    CharaTask* mUnk18;    // +0x18, target
    int mUnk1C;           // +0x1C, can the thrust be repeated
    int mUnk20;           // +0x20, how often it was repeated
    int mUnk24;           // +0x24, the motion runs backwards for another thrust
};

// Vtable 0x8077EC18.
class ControlThrustForCrab : public ControlBase {
public:
    ControlThrustForCrab(CharaTask* owner, CharaTask* target);  // 0x80193EF8
    virtual int VFunc01();  // slot 1, 0x80194334

private:
    void Hit(const atn::Vector3& position, const atn::Vector3& rotation);  // inlined in VFunc01, name descriptive

    atn::Vector3 mUnk08;  // +0x08, movement per frame to the target
    atn::Vector3 mUnk14;  // +0x14, movement per frame back
    int mUnk20;           // +0x20, not used (size from 0x8016C1E0)
};

// Vtable 0x8077EBA0.
class ControlThrustForKraken : public ControlBase {
public:
    ControlThrustForKraken(CharaTask* owner, Em302Kraken* target, const atn::Vector3 position);  // 0x80194550
    virtual int VFunc01();  // slot 1, 0x80194790
    virtual atn::Vector3 VFunc03() const;  // slot 3, 0x80194D5C

private:
    void Hit(const atn::Vector3& position, const atn::Vector3& rotation);  // inlined in VFunc01, name descriptive

    atn::Vector3 mUnk08;  // +0x08, start of the thrust
    atn::Vector3 mUnk14;  // +0x14, target
    atn::Vector3 mUnk20;  // +0x20, position after the thrust
    atn::Vector3 mUnk2C;  // +0x2C, direction at the end of the approach
    atn::Vector3 mUnk38;  // +0x38, direction at its start
};

// Vtable 0x8077EB28.
class ControlThrustForQuarkStand : public ControlBase {
public:
    ControlThrustForQuarkStand(CharaTask* owner, CharaTask* target, int kind);  // 0x80194E2C
    virtual int VFunc01();  // slot 1, 0x801953B8
    virtual void VFunc05();  // slot 5, 0x801957D4
    virtual int VFunc19() { return mUnk28; }  // slot 19, 0x801A0420

private:
    void Hit(const db::Skill* skill, const atn::Vector3& position,
             const atn::Vector3& rotation);  // inlined in VFunc01, name descriptive

    CharaTask* mUnk08;    // +0x08, target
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
    virtual int VFunc01();  // slot 1, 0x80195AD0
    virtual atn::Vector3 VFunc03() const;  // slot 3, 0x801963F4
    virtual void VFunc05();  // slot 5, 0x8019640C
    virtual void VFunc14();  // slot 14, 0x80196408
    virtual int VFunc19() { return mUnk38; }  // slot 19, 0x801A0418

private:
    CharaTask* mUnk08;    // +0x08, target
    int mUnk0C;           // +0x0C, not recovered
    atn::Vector3 mUnk10;  // +0x10
    atn::Vector3 mUnk1C;  // +0x1C, goal of the movement
    atn::Vector3 mUnk28;  // +0x28, start of the movement
    float mUnk34;         // +0x34, timer
    bool mUnk38;          // +0x38, set when the hit is done
    bool mUnk39;          // +0x39, set when the way back is known
};

// Vtable 0x8077EA38.
class ControlThrustForCocoon : public ControlBase {
public:
    ControlThrustForCocoon(CharaTask* owner, CharaTask* target, int skillId);  // 0x80196428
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
    virtual int VFunc01();  // slot 1, 0x80196A98

    int fn_80196C68() const;  // 0x80196C68, not virtual, called by 0x8015EB2C

private:
    int mUnk08[3];   // +0x08, not recovered
    Bullet* mUnk14;  // +0x14, ends with the motion
    int mUnk18;      // +0x18, state
};

// Vtable 0x8077E858.
class ControlMatHoldGuard : public ControlBase {
public:
    virtual int VFunc01();  // slot 1, 0x80196CD4
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x801971B8
    virtual void VFunc05();  // slot 5, 0x80197518

private:
    atn::Matrix3x4* mUnk08;  // +0x08, node that holds the owner
    int mUnk0C;              // +0x0C, button presses left until the owner gets free
};

// Vtable 0x8077E7E0.
class ControlMatHoldPre : public ControlBase {
public:
    ControlMatHoldPre(CharaTask* owner, CharaTask* holder);  // 0x80197528
    virtual int VFunc01();  // slot 1, 0x801975F4

private:
    CharaTask* mUnk08;  // +0x08, who holds the owner
};

// Vtable 0x8077E768.
class ControlMatHold : public ControlBase {
public:
    ControlMatHold(CharaTask* owner, atn::Matrix3x4* node);  // 0x801978C0
    virtual int VFunc01();  // slot 1, 0x80197994
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x80197A68
    virtual void VFunc05();  // slot 5, 0x80197DC8

private:
    atn::Matrix3x4* mUnk08;  // +0x08, node that holds the owner
    int mUnk0C;              // +0x0C, button presses left until the owner gets free
};

// Vtable 0x8077E6F0.
class ControlMatHoldRelease : public ControlBase {
public:
    ControlMatHoldRelease(CharaTask* owner);  // 0x801980B4
    virtual int VFunc01();  // slot 1, 0x80198400
};

// Vtable 0x8077E678.
class ControlMatHoldDamage : public ControlBase {
public:
    ControlMatHoldDamage(CharaTask* owner);  // 0x80198528
    virtual int VFunc01();  // slot 1, 0x80198874
};

// Vtable 0x8077E600.
class ControlThrown : public ControlBase {
public:
    ControlThrown(CharaTask* owner, const atn::Vector3& target, int time);  // 0x80198C08
    virtual int VFunc01();  // slot 1, 0x8019905C
    virtual atn::Vector3 VFunc03() const;  // slot 3, 0x80199334

private:
    atn::Vector3 mUnk08;  // +0x08, target
    atn::Vector3 mUnk14;  // +0x14, velocity
    int mUnk20;           // +0x20, timer
    int mUnk24;           // +0x24, state
    int mUnk28;           // +0x28, button presses left until the owner recovers
    int mUnk2C;           // +0x2C, the owner recovers
};

// Vtable 0x8077E588.
class ControlThrownAway : public ControlBase {
public:
    ControlThrownAway(CharaTask* owner, atn::Matrix3x4* matrix, int time);  // 0x80199348
    virtual ~ControlThrownAway();  // slot 0, 0x801993EC
    virtual int VFunc01();  // slot 1, 0x80199450
    virtual atn::Vector3 VFunc03() const;  // slot 3, 0x80199760

private:
    atn::Matrix3x4* mUnk08;  // +0x08, stored in the owner while thrown
    int mUnk0C;              // +0x0C
};

// Vtable 0x8077E510.
class ControlThrownAvoid : public ControlBase {
public:
    ControlThrownAvoid(CharaTask* owner, atn::Matrix3x4* node, const atn::Vector3& velocity);  // 0x80199788
    virtual int VFunc01();  // slot 1, 0x80199AFC
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x8019A0C4
    virtual atn::Vector3 VFunc03() const;  // slot 3, 0x8019A020

private:
    atn::Matrix3x4* mUnk08;  // +0x08, node that holds the owner
    atn::Vector3 mUnk0C;     // +0x0C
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

// Vtable 0x8077E330.
class ControlThreadCatch : public ControlBase {
public:
    ControlThreadCatch(CharaTask* owner, CharaTask* catcher, int playSound);  // 0x8019B29C
    virtual ~ControlThreadCatch();  // slot 0, 0x8019B630
    virtual int VFunc01();  // slot 1, 0x8019B6A8
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x8019BA1C
    virtual void VFunc05();  // slot 5, 0x8019BA08

private:
    int mUnk08;               // +0x08, state
    CharaTask* mUnk0C;        // +0x0C, who has caught the owner
    atn::Vector3 mUnk10;      // +0x10, direction of the movement
    int mUnk1C;               // +0x1C, how much is left until the owner gets free
    atn::SoundHandle mUnk20;  // +0x20
    int mUnk24;               // +0x24, play a sound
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
    ControlBoundShade(CharaTask* owner, int time, int skillId, int count);  // 0x8019BFF0
    virtual int VFunc01();  // slot 1, 0x8019C104
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x8019C234

private:
    int mUnk08;  // +0x08, state
    int mUnk0C;  // +0x0C, length in frames
    int mUnk10;  // +0x10, timer
    int mUnk14;  // +0x14, button presses left until the owner gets free
    int mUnk18;  // +0x18, skill id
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
    ControlAbsorbedHP(CharaTask* owner, CharaTask* attacker, const db::Skill* skill);  // 0x8019DA50
    virtual int VFunc01();  // slot 1, 0x8019DBA4
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x8019DF0C

private:
    atn::Vector3 mUnk08;      // +0x08, position in front of the attacker
    int mUnk14;               // +0x14, button presses left until the owner gets free
    int mUnk18;               // +0x18, frames until the next damage
    CharaTask* mUnk1C;        // +0x1C, attacker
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
    ControlCliffhangZanGurg(CharaTask* owner, const atn::Vector3 start, const atn::Vector3 end, const atn::Vector3 endDirection);  // 0x8019E4F4
    virtual int VFunc01();  // slot 1, 0x8019E670
    virtual atn::Vector3 VFunc03() const;  // slot 3, 0x8019EAF0
    virtual int VFunc10() { return mUnk0C; }  // slot 10, 0x801A0410

private:
    int mUnk08;           // +0x08, state
    int mUnk0C;           // +0x0C, counts the button presses
    atn::Vector3 mUnk10;  // +0x10, start
    atn::Vector3 mUnk1C;  // +0x1C, goal
    atn::Vector3 mUnk28;  // +0x28, direction at the start
    atn::Vector3 mUnk34;  // +0x34, direction at the goal
};

// Vtable 0x8077DF70.
class ControlEndCliffhangZanGurg : public ControlBase {
public:
    ControlEndCliffhangZanGurg(CharaTask* owner, const atn::Vector3 center);  // 0x8019EB7C
    virtual int VFunc01();  // slot 1, 0x8019EC68
    virtual atn::Vector3 VFunc03() const;  // slot 3, 0x8019EF70

private:
    atn::Vector3 mUnk08;  // +0x08, centre of the movement
    atn::Vector3 mUnk14;  // +0x14, start of the movement relative to the centre
};

// Vtable 0x8077DEF8.
class ControlStickZanGurgStand : public ControlBase {
public:
    ControlStickZanGurgStand(CharaTask* owner, const atn::Vector3 position, const atn::Vector3 direction);  // 0x8019F0A8
    virtual int VFunc01();  // slot 1, 0x8019F398
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x8019F5BC
    virtual atn::Vector3 VFunc03() const;  // slot 3, 0x8019F530

private:
    atn::Vector3 mUnk08;  // +0x08, position
    atn::Vector3 mUnk14;  // +0x14, direction
};

// Vtable 0x8077DE80.
class ControlStickZanGurgCliff : public ControlBase {
public:
    ControlStickZanGurgCliff(CharaTask* owner, const atn::Vector3 position, const atn::Vector3 direction);  // 0x8019F8E8
    virtual int VFunc01();  // slot 1, 0x8019F998
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x8019FC6C
    virtual atn::Vector3 VFunc03() const;  // slot 3, 0x8019FBE0

private:
    atn::Vector3 mUnk08;  // +0x08
    atn::Vector3 mUnk14;  // +0x14
};

// Vtable 0x8077DE08.
class ControlReflectLaser : public ControlBase {
public:
    ControlReflectLaser(CharaTask* owner, const atn::Vector3& direction);  // removed by the linker, see the source
    virtual ~ControlReflectLaser();  // slot 0, 0x8019FE4C
    virtual int VFunc01();  // slot 1, 0x8019FEC4

    void fn_80319998() { mUnk4C = 1; }  // 0x80319998

private:
    atn::Vector3 mUnk08;    // +0x08, direction of the laser
    atn::Matrix3x4 mUnk14;  // +0x14
    int mUnk44;             // +0x44, not recovered
    float mUnk48;           // +0x48, length
    int mUnk4C;             // +0x4C, end the control
};

}  // namespace chr

#endif  // CHR_CONTROL_STICK_BY_QUARK_H
