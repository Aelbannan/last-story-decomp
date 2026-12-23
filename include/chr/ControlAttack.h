#pragma once
#ifndef CHR_CONTROL_ATTACK_H
#define CHR_CONTROL_ATTACK_H

#include "chr/ControlBase.h"
#include "atn/static_vector.h"

class HomingBullet;

namespace chr {

// Base of the attack controls. Its own vtable label is 0x8077D578.
// Vtable 0x8077D580.
class ControlAttackBase : public ControlBase {
public:
    virtual atn::Vector3 VFunc04() const { return mUnk10; }  // slot 4, 0x8018EBB0
    virtual float VFunc06();  // slot 6, 0x801897B4
    virtual bool VFunc07();  // slot 7, 0x80189634
    virtual bool VFunc08();  // slot 8, 0x8018982C
    virtual int VFunc09();  // slot 9, 0x80189A14
    virtual int VFunc10();  // slot 10, 0x801899B0
    virtual int VFunc11();  // slot 11, 0x80189A30
    virtual int VFunc12(int a);  // slot 12, 0x80189A8C
    virtual float VFunc22();  // slot 22, 0x80189B28
    
    struct Unk08;

protected:
    Unk08* mUnk08;        // +0x08, table of attack frames, or null
    int mUnk0C;           // +0x0C
    atn::Vector3 mUnk10;  // +0x10, direction
};

// Vtable 0x8077D500.
class ControlAttack : public ControlAttackBase {
public:
    virtual ~ControlAttack();  // slot 0, 0x8018EBC4
    virtual int VFunc01();  // slot 1, 0x8018A4D0
};

// Vtable 0x8077D480.
class ControlAttackNext : public ControlAttackBase {
public:
    virtual ~ControlAttackNext();  // slot 0, 0x8018EC04
    virtual int VFunc01();  // slot 1, 0x8018B090
};

// Vtable 0x8077D408.
class ControlAttackSetup : public ControlBase {
public:
    ControlAttackSetup(CharaTask* owner, int time);  // 0x8018B48C
    virtual int VFunc01();  // slot 1, 0x8018B610

    bool IsEnd() const { return mUnk08 <= 0.0f; }  // inlined at 0x802522D8, the name is descriptive

private:
    float mUnk08;  // +0x08, timer
};

// Vtable 0x8077D388.
class ControlDashAttack : public ControlAttackBase {
public:
    virtual ~ControlDashAttack();  // slot 0, 0x8018EC84
    virtual int VFunc01();  // slot 1, 0x8018B87C
};

// Vtable 0x8077D308.
class ControlJumpAttack : public ControlAttackBase {
public:
    virtual ~ControlJumpAttack();  // slot 0, 0x8018ECC4
    virtual int VFunc01();  // slot 1, 0x8018BD74
    virtual atn::Vector3 VFunc03() const;  // slot 3, 0x8018C084

private:
    atn::Vector3 mUnk1C;  // +0x1C
    atn::Vector3 mUnk28;  // +0x28
};

// Vtable 0x8077D288.
class ControlJumpAttack2 : public ControlAttackBase {
public:
    virtual ~ControlJumpAttack2();  // slot 0, 0x8018ED04
    virtual int VFunc01();  // slot 1, 0x8018C2E0
    virtual atn::Vector3 VFunc03() const;  // slot 3, 0x8018C650

private:
    atn::Vector3 mUnk1C;  // +0x1C
    atn::Vector3 mUnk28;  // +0x28
};

// Vtable 0x8077D208.
class ControlMultiAttack : public ControlAttackBase {
public:
    virtual ~ControlMultiAttack();  // slot 0, 0x8018ED44
    virtual int VFunc01();  // slot 1, 0x8018C84C
    virtual void VFunc05();  // slot 5, 0x8018CADC
};

// Vtable 0x8077D188.
class ControlSideWallAttack : public ControlAttackBase {
public:
    virtual ~ControlSideWallAttack();  // slot 0, 0x8018ED84
    virtual int VFunc01();  // slot 1, 0x8018CC74
};

// Vtable 0x8077D108.
class ControlGuardCounter : public ControlAttackBase {
public:
    ControlGuardCounter(CharaTask* owner, const atn::Vector3& direction);  // 0x8018CEF8
    virtual ~ControlGuardCounter();  // slot 0, 0x8018EDC4
    virtual int VFunc01();  // slot 1, 0x8018D160
    virtual void VFunc05();  // slot 5, 0x8018D49C

    void SetUnk1C(int a) { mUnk1C = a; }  // inlined in 0x80261948; the name is descriptive

private:
    int mUnk1C;  // +0x1C, set by the constructor 0x8018CEF8
};

// Vtable 0x8077D088.
class ControlHitBackBullet : public ControlAttackBase {
public:
    virtual ~ControlHitBackBullet();  // slot 0, 0x8018EE04
    virtual int VFunc01();  // slot 1, 0x8018D840
    virtual void VFunc05();  // slot 5, 0x8018DA70

private:
    atn::static_vector<HomingBullet*, 8> mUnk1C;  // +0x1C, capacity not known
};

// Vtable 0x8077D008.
class ControlSwapAttack : public ControlAttackBase {
public:
    ControlSwapAttack(CharaTask* owner, CharaTask* target);  // 0x8018DAE4
    virtual ~ControlSwapAttack();  // slot 0, 0x8018EE44
    virtual int VFunc01();  // slot 1, 0x8018DD34
    virtual void VFunc05();  // slot 5, 0x8018E434

private:
    CharaTask* mUnk1C;    // +0x1C
    atn::Vector3 mUnk20;  // +0x20
    atn::Vector3 mUnk2C;  // +0x2C
    float mUnk38;         // +0x38
};

// Vtable 0x8077CF88.
class ControlAttackLastOne : public ControlAttackBase {
public:
    // a: 9 to 12, selects the motion
    ControlAttackLastOne(CharaTask* owner, const atn::Vector3& direction, CharaTask* target, int a,
                         const db::Skill* skill);  // 0x8018E438
    virtual ~ControlAttackLastOne();  // slot 0, 0x8018EE84
    virtual int VFunc01();  // slot 1, 0x8018E5BC
    virtual void VFunc05();  // slot 5, 0x8018EB70

private:
    int mUnk1C;               // +0x1C, hit id
    int mUnk20;               // +0x20
    bool mUnk24;              // +0x24
    bool mUnk25;              // +0x25
    int mUnk28;               // +0x28
    int mUnk2C;               // +0x2C
    const db::Skill* mUnk30;  // +0x30
    CharaTask* mUnk34;        // +0x34
};

}  // namespace chr

#endif  // CHR_CONTROL_ATTACK_H
