#pragma once
#ifndef ENEMYTASHA_H
#define ENEMYTASHA_H

#include "BattleTask.h"
#include "SpecialEnemyBase.h"
#include "atn/ColliBase.h"
#include "atn/EffectManager.h"
#include "atn/EfpFile.h"
#include "atn/MindowsScopePtr.h"
#include "atn/Vector3.h"
#include "atn/static_vector.h"

namespace gs {
struct NpcSetPoint;
}

// Is the target in the range of the attack? The name is unknown.
extern "C" int fn_800FBA9C(BattleTask* battle, CharaTask* attacker, CharaTask* target, const db::Skill* skill, int a,
                           float b);

// sizeof 0x16C8 (operator new before 0x805A5FCC). Constructor 0x803559F8, destructor 0x8035B42C, vtable 0x807898B0.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
class EnemyTasha : public SpecialEnemyBase {
public:
    // sizeof 0x14.
    struct Unk158C {
        EventFlag mUnk00;  // +0x00
        EventFlag mUnk08;  // +0x08
        float mUnk10;      // +0x10
    };

    EnemyTasha(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~EnemyTasha();                                // slot 0  0x8035B42C
    virtual bool Query();                                 // slot 1  0x80355C98
    virtual void LoopExecute();                           // slot 2  0x803563E4
    virtual void SetMindows(atn::MindowsFolder* folder);  // slot 10 0x8035B034
    virtual void DamagedSub(AttackInfo& info);            // slot 14 0x80357004
    virtual int GetAttackedSpecialType(CharaTask* attacker);  // slot 24 0x8035B234
    virtual void StartAttackedSpecialType(int type, CharaTask* attacker);  // slot 25 0x8035B368
    virtual void vfunc61();                               // slot 61 0x80357344
    virtual void SetActionMode(int mode);                 // slot 62 0x803579FC
    virtual void vfunc63();                               // slot 63 0x80357F48
    virtual void vfunc64();                               // slot 64 0x80358A5C
    virtual int vfunc65(AttackInfo& info);               // slot 65 0x80356A98

    void fn_80355DD8(const char* buffer, unsigned int size);  // reads the text file
    void fn_80357330();                                       // takes the player as the target
    bool fn_8035738C(float rate, float limit);  // turns to the target, true if the step was at least limit degrees
    void fn_803576F8(float radius);             // chooses mUnk1534, a point around the target
    bool fn_8035A9F4();                         // prepares the attack after a warp
    bool fn_8035AB78();                         // is the HP low enough for the next event
    void fn_8035ACB8(int motionNo, int loop, float speed);  // starts a motion
    void fn_8035ACF0(int actionMode);                       // starts the effect of an action

    // Inlined wherever an action ends; the name is descriptive.
    void ClearEffect(int actionMode) {
        switch (actionMode) {
        case 11:
            atn::EffectManager::instance_->GroupClear(this, 1000, 1);
            break;
        case 14:
            atn::EffectManager::instance_->GroupClear(this, 5, 1);
            break;
        case 17:
            atn::EffectManager::instance_->GroupClear(this, 0, 1);
            break;
        }
    }

    // Inlined tests that leave a bool in a register (0x803568A0, 0x80356EF4); the names are descriptive.
    bool IsHaste() const {
        if (mUnk14E0 == 2 && mActionMode != 14) {
            return true;
        }
        return false;
    }
    bool IsSkillAction() const {
        if ((mActionMode >= 11 && mActionMode <= 13) || mActionMode == 15) {
            return true;
        }
        return false;
    }

    // Is the target in the active part of an attack that reaches this enemy? Inlined at 0x803568C8.
    bool IsAttackedBy(CharaTask* target) {
        if (target->IsUnkA() && target->mCtrlMode == 6 && (target->IsAttackingFrame() || target->fn_80158CA4()) &&
            fn_800FBA9C(BattleTask::instance_, target, this, target->mSkill, -1, 0.0f) >= 0) {
            return true;
        }
        return false;
    }

    // Both are inlined at 0x803569EC and 0x803581BC; the names are descriptive.
    void StartEvent();         // the first event that is not set yet
    int SelectAttack() const;  // number of the next attack

    // Is there a wall between two points? Inlined at 0x80358360 and 0x80358870.
    int IsWall(const atn::Vector3& start, const atn::Vector3& end) const {
        atn::ColliList* list = lbl_8087EE98;
        return list->fn_8004ED34(0, start, end, fn_80179D44() | 0x80000000, 0, 0);
    }

    int mPhase;                               // +0x14D4, debug label "Phase"
    int mUnk14D8;                             // +0x14D8, 0x80357A20
    int mUnk14DC;                             // +0x14DC, 0x80355A74
    int mUnk14E0;                             // +0x14E0, 0x80355A78
    int mUnk14E4;                             // +0x14E4, 0x80355A7C
    float mUnk14E8;                           // +0x14E8, 0x80355A80
    CharaTask* mUnk14EC;                      // +0x14EC, target of the current action, 0x80356858
    float mUnk14F0;                           // +0x14F0, 0x80355A84
    float mUnk14F4;                           // +0x14F4, 0x80355A88
    float mUnk14F8;                           // +0x14F8, 0x80355A8C
    float mAttackDistance;                    // +0x14FC, debug label "AttackDistance"
    atn::Vector3 mUnk1500;                    // +0x1500, end of the attack after a warp, 0x8035A804
    atn::Vector3 mUnk150C;                    // +0x150C, start of the attack after a warp, 0x8035A8B4
    int mWaitFrame;                           // +0x1518, debug label "WaitFrame"
    int mAttackChanceFrame;                   // +0x151C, debug label "AttackChanceFrame"
    int mChaseCancelFrame;                    // +0x1520, debug label "ChaseCancelFrame"
    float mUnk1524;                           // +0x1524, 0x80355AA0
    float mUnk1528;                           // +0x1528, 0x80355AA4
    float mUnk152C;                           // +0x152C, 0x80355AA8
    float mUnk1530;                           // +0x1530, 0x80355AAC
    atn::Vector3 mUnk1534;                    // +0x1534, 0x8035784C
    int mUnk1540;                             // +0x1540, 0x80355AB0
    bool mUnk1544;                            // +0x1544, 0x80355AB4
    bool mUnk1545;                            // +0x1545, 0x80355AB8
    float mUnk1548;                           // +0x1548, 0x80355ABC
    int mUnk154C;                             // +0x154C, 0x80355AC0
    int mUnk1550;                             // +0x1550, 0x80355AC4
    int mUnk1554;                             // +0x1554, 0x80355AC8
    float mUnk1558;                           // +0x1558, 0x80355ACC
    const db::Skill* mUnk155C;                // +0x155C, 0x80355AD0
    const db::Skill* mUnk1560;                // +0x1560, 0x80355AD4
    const db::Skill* mUnk1564;                // +0x1564, 0x80355AD8
    const db::Skill* mUnk1568;                // +0x1568, 0x80355ADC
    const db::Skill* mUnk156C;                // +0x156C, 0x80355AE0
    const db::Skill* mUnk1570;                // +0x1570, 0x80355AE4
    const db::Skill* mUnk1574;                // +0x1574, 0x80355AE8
    const db::Skill* mUnk1578[3];             // +0x1578, skills of the stances, indexed by mUnk14E0 (0x80357C3C)
    const db::Skill* mUnk1584;                // +0x1584, 0x80355AEC
    atn::static_vector<Unk158C, 8> mUnk1588;  // +0x1588, count and items, 0x80355AF0
    int mUnk162C;                             // +0x162C, 0x80355B3C
    int mUnk1630;                             // +0x1630, 0x80355B44
    atn::EfpFile mUnk1634;                    // +0x1634, constructed at 0x80355B48
    atn::EfpFile mUnk1640;                    // +0x1640, constructed at 0x80355B50
    atn::EfpFile mUnk164C;                    // +0x164C, constructed at 0x80355B58
    atn::EfpFile mUnk1658;                    // +0x1658, constructed at 0x80355B60
    EventFlag mUnk1664;                       // +0x1664, "ProvokeNotifyFlag" in the text file
    EventFlag mUnk166C;                       // +0x166C, "FullGuardActNotifyFlag" in the text file
    EventFlag mUnk1674;                       // +0x1674, "FullGuardHitNotifyFlag" in the text file
    EventFlag mUnk167C;                       // +0x167C, "FullGuardBreakNotifyFlag" in the text file
    EventFlag mUnk1684;                       // +0x1684, "HasteActNotifyFlag" in the text file
    EventFlag mUnk168C;                       // +0x168C, "HasteHitNotifyFlag" in the text file
    EventFlag mUnk1694;                       // +0x1694, "HasteBreakNotifyFlag" in the text file
    EventFlag mUnk169C;                       // +0x169C, "HasteStateNotifyFlag" in the text file
    EventFlag mUnk16A4;                       // +0x16A4, "PowerHitActNotifyFlag" in the text file
    EventFlag mUnk16AC;                       // +0x16AC, "PowerHitHitNotifyFlag" in the text file
    atn::MindowsScopePtr mUnk16B4;            // +0x16B4, destroyed at 0x8035B474
    int mDebugDisp;                           // +0x16B8, debug label "DebugDisp"
    int mDebugLog;                            // +0x16BC, debug label "DebugLog"
    float mBackstepDisRate;                   // +0x16C0, debug label "BackstepDisRate"
    int mAttackTest;                          // +0x16C4, debug label "AttackTest"
};

#endif  // ENEMYTASHA_H
