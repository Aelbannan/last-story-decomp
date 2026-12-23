#pragma once
#ifndef CHR_CONTROL_ATTACK_H
#define CHR_CONTROL_ATTACK_H

#include "chr/ControlBase.h"
#include "atn/static_vector.h"

class HomingBullet;

namespace db {
struct Skill;
}

namespace chr {

// Base of the attack controls. Its own vtable label is 0x8077D578.
// Vtable 0x8077D580.
class ControlAttackBase : public ControlBase {
public:
    // Times of the hits of an attack motion.
    struct Unk08 {
        int mUnk00;       // +0x00, not read here
        int mCount;       // +0x04, number of hits
        float mStart[4];  // +0x08, first frame of each hit
        float mEnd[4];    // +0x18, last frame of each hit
        int mUnk28[4];    // +0x28
        int mUnk38[4];    // +0x38
        int mUnk48[4];    // +0x48
    };

    ControlAttackBase(CharaTask* owner, const atn::Vector3& direction)
        : ControlBase(owner), mUnk08(0), mUnk0C(0), mUnk10(direction) {}
    virtual atn::Vector3 VFunc04() const { return mUnk10; }  // slot 4, 0x8018EBB0
    virtual float VFunc06();  // slot 6, 0x801897B4
    virtual int VFunc07();  // slot 7, 0x80189634
    virtual int VFunc08();  // slot 8, 0x8018982C
    virtual int VFunc09();  // slot 9, 0x80189A14
    virtual int VFunc10();  // slot 10, 0x801899B0
    virtual int VFunc11();  // slot 11, 0x80189A30
    virtual int VFunc12(int a);  // slot 12, 0x80189A8C
    virtual float VFunc22();  // slot 22, 0x80189B28

protected:
    void SetHitTimes();  // inlined in every constructor, the name is descriptive

    const Unk08* mUnk08;  // +0x08, times of the hits, or null
    int mUnk0C;           // +0x0C, set at the first hit
    atn::Vector3 mUnk10;  // +0x10, direction
};

// Vtable 0x8077D500.
class ControlAttack : public ControlAttackBase {
public:
    ControlAttack(CharaTask* owner, const atn::Vector3& direction);  // 0x80189CB4
    virtual int VFunc01();  // slot 1, 0x8018A4D0
};

// Vtable 0x8077D480.
class ControlAttackNext : public ControlAttackBase {
public:
    ControlAttackNext(CharaTask* owner, const atn::Vector3& direction);  // 0x8018A8CC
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
    ControlDashAttack(CharaTask* owner, const atn::Vector3& target);  // 0x8018B6A0
    virtual int VFunc01();  // slot 1, 0x8018B87C

private:
    atn::Vector3 mUnk1C;  // +0x1C, target position
    atn::Vector3 mUnk28;  // +0x28, start position
};

// Vtable 0x8077D308.
class ControlJumpAttack : public ControlAttackBase {
public:
    ControlJumpAttack(CharaTask* owner, const atn::Vector3& target, const atn::Vector3& move);  // 0x8018BB7C
    virtual int VFunc01();  // slot 1, 0x8018BD74
    virtual atn::Vector3 VFunc03() const;  // slot 3, 0x8018C084

private:
    atn::Vector3 mUnk1C;  // +0x1C, target position
    atn::Vector3 mUnk28;  // +0x28, start position
    atn::Vector3 mUnk34;  // +0x34, way of the jump
};

// Vtable 0x8077D288.
class ControlJumpAttack2 : public ControlAttackBase {
public:
    ControlJumpAttack2(CharaTask* owner, const atn::Vector3& target, const atn::Vector3& move);  // 0x8018C0EC
    virtual int VFunc01();  // slot 1, 0x8018C2E0
    virtual atn::Vector3 VFunc03() const;  // slot 3, 0x8018C650

private:
    atn::Vector3 mUnk1C;  // +0x1C, target position
    atn::Vector3 mUnk28;  // +0x28, start position
    atn::Vector3 mUnk34;  // +0x34, way of the jump
};

// Vtable 0x8077D208.
class ControlMultiAttack : public ControlAttackBase {
public:
    ControlMultiAttack(CharaTask* owner, const atn::Vector3& direction);  // 0x8018C6B8
    virtual int VFunc01();  // slot 1, 0x8018C84C
    virtual void VFunc05();  // slot 5, 0x8018CADC
};

// Vtable 0x8077D188.
class ControlSideWallAttack : public ControlAttackBase {
public:
    ControlSideWallAttack(CharaTask* owner, const atn::Vector3& direction);  // 0x8018CAEC
    virtual int VFunc01();  // slot 1, 0x8018CC74
};

// Vtable 0x8077D108.
class ControlGuardCounter : public ControlAttackBase {
public:
    ControlGuardCounter(CharaTask* owner, const atn::Vector3& direction);  // 0x8018CEF8
    virtual int VFunc01();  // slot 1, 0x8018D160
    virtual void VFunc05();  // slot 5, 0x8018D49C

    void SetUnk1C(int a) { mUnk1C = a; }  // inlined in 0x80261948; the name is descriptive

private:
    int mUnk1C;  // +0x1C, set by the constructor 0x8018CEF8
};

// Vtable 0x8077D088.
class ControlHitBackBullet : public ControlAttackBase {
public:
    ControlHitBackBullet(CharaTask* owner, const atn::Vector3& direction, HomingBullet* bullet);  // 0x8018D4AC
    virtual int VFunc01();  // slot 1, 0x8018D840
    virtual void VFunc05();  // slot 5, 0x8018DA70

private:
    atn::static_vector<HomingBullet*, 8> mUnk1C;  // +0x1C, bullets to hit back
};

// Vtable 0x8077D008.
class ControlSwapAttack : public ControlAttackBase {
public:
    ControlSwapAttack(CharaTask* owner, CharaTask* target);  // 0x8018DAE4
    virtual int VFunc01();  // slot 1, 0x8018DD34
    virtual void VFunc05();  // slot 5, 0x8018E434

private:
    CharaTask* mUnk1C;    // +0x1C, target
    atn::Vector3 mUnk20;  // +0x20, start position
    atn::Vector3 mUnk2C;  // +0x2C, rotation
    float mUnk38;         // +0x38, timer
};

// Vtable 0x8077CF88.
class ControlAttackLastOne : public ControlAttackBase {
public:
    ControlAttackLastOne(CharaTask* owner, const atn::Vector3& direction, CharaTask* target, int kind,
                         const db::Skill* skill);  // 0x8018E438
    virtual int VFunc01();  // slot 1, 0x8018E5BC
    virtual void VFunc05();  // slot 5, 0x8018EB70

private:
    int mUnk1C;               // +0x1C, hit id
    int mUnk20;               // +0x20, number of the current hit
    bool mUnk24;              // +0x24
    bool mUnk25;              // +0x25
    int mUnk28;               // +0x28, number of hits so far
    int mUnk2C;               // +0x2C, kind of the attack, 9 to 12
    const db::Skill* mUnk30;  // +0x30, skill of the second hit
    CharaTask* mUnk34;        // +0x34, target, may be null
};

}  // namespace chr

#endif  // CHR_CONTROL_ATTACK_H
