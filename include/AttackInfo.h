#pragma once
#ifndef ATTACKINFO_H
#define ATTACKINFO_H

#include "atn/Vector3.h"

class CharaTask;

namespace db {
struct Skill;
}

namespace Battle {

// A damage or a recovery, shown by BattleTask::PopupDamage, sizeof 0x20. AttackInfo has one, which its constructor sets
// before 0x800E2A24 clears the whole object (0x804F2B8C). The type name is in LastWorld_tools.rso
// (ApplySkillChara__6BattleFPQ26Battle11ApplyResult...), the member names are descriptive.
struct ApplyResult {
    ApplyResult()
        : mKind(0), mAmount(0), mUnk08(0), mLevelChange(0), mComboCount(0), mElement(-1), mDefeated(0),
          mUnk1C_40(0), mUnk1C_20(0), mUnk1C_10(0) {
        mUnk18 = -1;
    }

    // Does the kind change the HP?
    bool IsDamage() const { return mKind == 1 || mKind == 4 || mKind == 5; }

    // Inlined in 0x800E2A24; the name is descriptive.
    void Clear() {
        mKind = 0;
        mAmount = 0;
        mUnk08 = 0;
        mLevelChange = 0;
        mComboCount = 0;
        mElement = -1;
        mDefeated = 0;
        mUnk1C_40 = 0;
        mUnk1C_20 = 0;
        mUnk1C_10 = 0;
        mUnk18 = -1;
    }

    int mKind;                    // +0x00, 1, 3 or 4 where it is set
    int mAmount;                  // +0x04, negative for a recovery
    int mUnk08;                   // +0x08
    int mLevelChange;             // +0x0C
    int mComboCount;              // +0x10, a copy of CharaTask::mComboCount in one place
    int mElement;                 // +0x14, initially -1
    int mUnk18;                   // +0x18, initially -1
    unsigned int mDefeated : 1;   // +0x1C, tested by 0x80151448, 0x8015076C and 0x803111AC
    unsigned int mUnk1C_40 : 1;   //        this and the next two are tested by 0x80151448
    unsigned int mUnk1C_20 : 1;
    unsigned int mUnk1C_10 : 1;
    unsigned int mUnk1C_0F : 28;  //        never cleared, no access seen
};

}  // namespace Battle

// One hit, passed to CharaTask::Damaged and DamagedSub. sizeof 0x98.
// The type name is in LastWorld_tools.rso (DamagedSub__9CharaTaskFR10AttackInfo); the member names are not.
struct AttackInfo {
    AttackInfo() { Clear(); }  // inlined in 0x804F2998

    void Clear();  // 0x800E2A24, name descriptive: sets the initial values; also used on an object that exists already (0x800FABE0)

    CharaTask* mAttacker;       // +0x00, 0 if nobody attacked
    CharaTask* mTarget;         // +0x04, the character that is hit (0x800FDF14)
    const db::Skill* mSkill;    // +0x08
    unsigned int mFlags;        // +0x0C, bit flags
    atn::Vector3 mForce;        // +0x10, set in 59 places
    atn::Vector3 mHitPosition;  // +0x1C, place of the hit
    atn::Vector3 mDirection;    // +0x28, direction: BattleCharaTask::DamagedSub scales it for the knock-back
    int mHitId;                 // +0x34, goes to CharaTask::DamageInfo +0x00 (0x8015076C)
    int mTime;                  // +0x38, goes to CharaTask::DamageInfo +0x04
    int mArmsCategory;          // +0x3C, initially 3
    int mDamageSphereNo;        // +0x40, initially -1
    int mKind;                  // +0x44, initially 4
    int mIsGuarded;             // +0x48, the target has guarded the hit
    int mIsDamagePopupShown;    // +0x4C, initially 1
    unsigned int mIgnoreFlags;  // +0x50, bit flags; 0x40 is tested by 0x80151448
    int mDamageMotion;          // +0x54, initially -1
    int mKnockdownMotion;       // +0x58, initially -1
    float mAttackPowerRate;     // +0x5C
    float mUnk60;               // +0x60
    Battle::ApplyResult mResult;     // +0x64
    int mEffectKind;            // +0x84, initially 3
    int mHitEffectType;         // +0x88, initially 2; often a copy of db::Skill +0xC4
    int mIsHateAdded;           // +0x8C, the hate of the hit is already counted
    int mIsPopupShown;          // +0x90, 0 or 1 where it is set
    unsigned int mResultFlags;  // +0x94, bit flags
};

#endif  // ATTACKINFO_H
