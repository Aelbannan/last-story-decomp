#pragma once
#ifndef HOMINGBULLET_H
#define HOMINGBULLET_H

#include "Bullet.h"

// How a bullet follows its target, sizeof 0x24. The name is in LastWorld_tools.rso (argument of BattleTask::Throw).
class HomingParam {
public:
    HomingParam()
        : mTarget(0),
          mUnk04(0.0f),
          mSpeed(-1.0f),
          mUnk0C(10.0f),
          mUnk10(0.094247781f),
          mUnk14(300.0f),
          mUnk18(5.0f),
          mUnk1C(0),
          mHitId(-1) {}

    bool IsActive() const { return mUnk14 > 0.0f; }  // inlined at 0x80441A58; the name is descriptive

    CharaTask* mTarget;  // +0x00
    float mUnk04;        // +0x04
    float mSpeed;        // +0x08, given to Bullet::ShootMain
    float mUnk0C;        // +0x0C
    float mUnk10;        // +0x10, radians
    float mUnk14;        // +0x14
    float mUnk18;        // +0x18
    int mUnk1C;          // +0x1C, node of the target (0x80441B40)
    int mHitId;          // +0x20, 0 or less takes a new one
};

// Bullet that follows a character, sizeof 0xC8. Vtable 0x8078F2B8. BattleTask owns 32 of them. The class name is in
// LastWorld_tools.rso.
class HomingBullet : public Bullet {
public:
    HomingBullet();                                  // 0x80441590
    virtual ~HomingBullet() {}                       // slot 0 0x800F1EE0
    virtual void End(int record, int arg1);          // slot 1 0x8044187C
    virtual void Execute();                          // slot 2 0x80441918
    virtual void vfunc3(const atn::Matrix3x4* matrix);  // slot 3 0x80441E54, sets mMatrix
    virtual void ClearUsed();                        // slot 4 0x80441E88
    virtual int HitChara(CharaTask* chara, const atn::Vector3& position);  // slot 5 0x80441F24
    virtual void Reflect(CharaTask* chara, const atn::Vector3& position, atn::Vector3 direction);  // slot 6 0x80442A9C
    virtual CharaTask* GetTarget();                  // slot 7 0x80442B48, returns the target
    // Fires the bullet. The name is descriptive.
    virtual void Fire(const BulletParam& param, const atn::Vector3& position, const atn::Vector3& direction,
                        CharaTask* owner, const HomingParam& homing, unsigned int flags);  // slot 8 0x80441610

    // Sends the bullet on its way again, to another target.
    void fn_80441E8C(const atn::Vector3& direction, CharaTask* owner, CharaTask* target);  // 0x80441E8C

private:
    HomingParam mHoming;  // +0xA0
    float mUnkC4;         // +0xC4
};

#endif  // HOMINGBULLET_H
