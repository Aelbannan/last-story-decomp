#pragma once
#ifndef BULLET_H
#define BULLET_H

#include "atn/Matrix3x4.h"
#include "atn/Vector3.h"

class CharaTask;

namespace atn {
class EffFile;
class EfpFile;
}  // namespace atn

namespace db {
struct Skill;
}

// What a bullet looks like and does, sizeof 0x1C. The name is in LastWorld_tools.rso.
struct BulletParam {
    BulletParam() : mUnk00(0.1f), mEff(0), mUnk08(0), mUnk10(0), mUnk14(0.0f), mUnk18(1.0f) {}

    float mUnk00;               // +0x00
    const atn::EffFile* mEff;   // +0x04, played by 0x8010F018 while the bullet flies, may be null
    const atn::EfpFile* mUnk08; // +0x08, tested only (0x801109C8)
    const db::Skill* mSkill;    // +0x0C
    int mUnk10;                 // +0x10
    float mUnk14;               // +0x14
    float mUnk18;               // +0x18
};

// Projectile of a skill, sizeof 0xA0. Vtable 0x80779F10. BattleTask owns 256 of them. The class name is in
// LastWorld_tools.rso.
class Bullet {
public:
    Bullet();                                       // 0x8010ED4C
    virtual ~Bullet();                              // slot 0 0x8010EE38
    virtual void vfunc1(int arg0, int arg1);        // slot 1 0x8010F30C, ends the bullet
    virtual void vfunc2();                          // slot 2 0x8010F720, checks what the bullet hits
    // Moves the bullet. Only the version of HomingBullet reads the matrix.
    virtual void vfunc3(const atn::Matrix3x4* matrix);  // slot 3 0x8010FF74
    virtual void vfunc4() { mFlags &= ~0x10000; }   // slot 4 0x80101330, clears the in-use flag

    // Called at 0x80110990 with the character that is hit. Does the bullet go on after it?
    virtual int vfunc5(CharaTask* chara, const atn::Vector3& position) { return 0; }  // slot 5 0x80112218
    // Throws the bullet back from position to its owner; direction is returned.
    virtual void vfunc6(CharaTask* chara, const atn::Vector3& position, atn::Vector3* direction);  // slot 6 0x80110768
    virtual CharaTask* vfunc7();                    // slot 7 0x80110760, target of a homing bullet

    // Fires the bullet. The speed is taken from the skill if it is not above 0.
    void fn_8010EE78(const BulletParam& param, const atn::Vector3& position, const atn::Vector3& direction,
                     CharaTask* owner, int hitId, unsigned int flags, float speed);  // 0x8010EE78

    // The same for a gimmick (mUnk8C) in place of the owner.
    void fn_8010EFC8(const BulletParam& param, const atn::Vector3& position, const atn::Vector3& direction, int arg3,
                     int hitId, unsigned int flags, float speed);  // 0x8010EFC8
    void fn_8010F26C(const BulletParam& param);  // 0x8010F26C: plays the effect of the bullet
    void fn_8010F41C();                          // 0x8010F41C: ends its effects

    BulletParam GetParam() const { return mParam; }  // inlined at 0x80196A98, the name is descriptive
    // Inlined at 0x8018D840, the names are descriptive.
    const atn::Vector3& GetPosition() const { return mPosition; }
    CharaTask* GetOwner() const { return mOwner; }
    bool IsUsed() const { return (mFlags & 0x10000) == 0x10000; }  // inlined at 0x801010A0, the name is descriptive
    // Inlined at 0x804662A0; the names are descriptive.
    void SetFlags(unsigned int flags) { mFlags |= flags; }

    // Inlined at 0x803402C0, the names are descriptive.
    void AddFlags(unsigned int flags) { mFlags |= flags; }
    atn::Vector3 GetVelocity() const { return mVelocity; }
    const atn::Vector3& GetUnk20() const { return mVelocity; }  // inlined in 0x8056C3DC, the name is unknown
    void SetVelocity(const atn::Vector3& velocity) { mVelocity = velocity; }
    float GetUnk78() const { return mUnk78; }

    // Inlined in 0x80101340, the names are descriptive.
    void ClearUnk2000000() {  // inlined in 0x800F3EF4
        if ((mFlags & 0x2000000) == 0x2000000) {
            mFlags &= ~0x2000000;
        }
    }
    bool IsHit() const { return (mFlags & 0x20000) == 0x20000; }
    const CharaTask* GetHitChara() const { return mUnk9C; }

protected:
    // The part shared with HomingBullet. A new hit id is taken if hitId is negative.
    void fn_8010F018(const BulletParam& param, const atn::Vector3& position, const atn::Vector3& direction, int hitId,
                     unsigned int flags, int arg5, float speed);  // 0x8010F018
    void fn_8010F4BC();                                           // 0x8010F4BC, updates mMatrix

    unsigned int mFlags;      // +0x04, 0x10000: in use
    atn::Vector3 mPosition;   // +0x08
    atn::Vector3 mUnk14;      // +0x14, position of the frame before
    atn::Vector3 mVelocity;   // +0x20, a second
    atn::Matrix3x4 mMatrix;   // +0x2C
    BulletParam mParam;       // +0x5C
    float mUnk78;             // +0x78, distance flown
    int mUnk7C;               // +0x7C, hit id
    float mSpeed;             // +0x80
    int mUnk84;               // +0x84
    CharaTask* mOwner;        // +0x88
    int mUnk8C;               // +0x8C
    int mUnk90;               // +0x90, +0x48 of the owner
    float mUnk94;             // +0x94, seconds until the bullet ends, negative before it hits
    int mUnk98;               // +0x98, starts as mUnk10 of the parameters
    CharaTask* mUnk9C;        // +0x9C, character hit
};

#endif  // BULLET_H
