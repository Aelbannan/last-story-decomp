#pragma once
#ifndef ENEMYQUARKFIRST_H
#define ENEMYQUARKFIRST_H

#include "SpecialEnemyBase.h"
#include "atn/EfpFile.h"
#include "atn/MindowsScopePtr.h"
#include "atn/Vector3.h"

namespace gs {
struct NpcSetPoint;
}

// sizeof 0x1588 (operator new before 0x805A5F64). Constructor 0x80334CD8, destructor 0x803387DC, vtable 0x807891D4.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
class EnemyQuarkFirst : public SpecialEnemyBase {
public:
    EnemyQuarkFirst(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~EnemyQuarkFirst();                           // slot 0  0x803387DC
    virtual bool Query();                                 // slot 1  0x80334E74
    virtual void LoopExecute();                           // slot 2  0x80335374
    virtual void SetMindows(atn::MindowsFolder* folder);  // slot 10 0x80338568
    virtual void DamagedSub(AttackInfo& info);            // slot 14 0x80335788
    virtual int GetMagicGuardType(CharaTask* attacker, const db::Skill* skill,
                                  const atn::Vector3& a, const atn::Vector3& b) const;  // slot 17 0x803386FC
    virtual int GetOverrideAttackBonus(int a, const CharaTask* b) const;  // slot 40 0x80338770
    virtual void vfunc61();                               // slot 61 0x80335940
    virtual void SetActionMode(int mode);                 // slot 62 0x80335988
    virtual void vfunc63();                               // slot 63 0x80336518
    virtual void vfunc64();                               // slot 64 0x80336C8C
    virtual bool vfunc65(AttackInfo& info);               // slot 65 0x80335600

    int mPhase;                     // +0x14D4, debug label "Phase"
    int mUnk14D8;                   // +0x14D8, 0x80334D30
    int mUnk14DC;                   // +0x14DC, 0x80334D34
    float mUnk14E0;                 // +0x14E0, 0x80334D38
    CharaTask* mUnk14E4;            // +0x14E4, 0x80335890
    float mAttackDistance;          // +0x14E8, debug label "AttackDistance"
    float mUnk14EC;                 // +0x14EC, 0x803366C4
    float mUnk14F0;                 // +0x14F0, 0x803366D0
    float mUnk14F4;                 // +0x14F4, 0x803366D4
    atn::Vector3 mUnk14F8;          // +0x14F8, 0x80337420
    int mWaitFrame;                 // +0x1504, debug label "WaitFrame"
    int mChaseCancelFrame;          // +0x1508, debug label "ChaseCancelFrame"
    int mUnk150C;                   // +0x150C, 0x80334D48
    const db::Skill* mUnk1510;      // +0x1510, 0x80334D4C
    const db::Skill* mUnk1514;      // +0x1514, 0x8033510C
    const db::Skill* mUnk1518;      // +0x1518, 0x80334D50
    const db::Skill* mUnk151C;      // +0x151C, 0x80334D54
    const db::Skill* mUnk1520;      // +0x1520, 0x80335190
    const db::Skill* mUnk1524;      // +0x1524, 0x803351A4
    atn::EfpFile mUnk1528;          // +0x1528, constructed at 0x80334D58
    atn::EfpFile mUnk1534;          // +0x1534, constructed at 0x80334D60
    CharaTask* mUnk1540;            // +0x1540, 0x80334D6C
    int mUnk1544;                   // +0x1544, 0x80334D7C
    int mUnk1548;                   // +0x1548, 0x80334D84
    int mUnk154C;                   // +0x154C, 0x80334D88
    int mUnk1550;                   // +0x1550, 0x80334D8C
    int mUnk1554;                   // +0x1554, 0x80334D90
    int mUnk1558;                   // +0x1558, 0x80334D94
    int mUnk155C;                   // +0x155C, 0x80334D98
    int mUnk1560;                   // +0x1560, 0x80334D9C
    int mUnk1564;                   // +0x1564, 0x80334DA0
    int mUnk1568;                   // +0x1568, 0x80334DA4
    atn::MindowsScopePtr mUnk156C;  // +0x156C, destroyed at 0x80338824
    int mDebugDisp;                 // +0x1570, debug label "DebugDisp"
    int mDebugLog;                  // +0x1574, debug label "DebugLog"
    int mUnk1578;                   // +0x1578, 0x80334DB4
    int mUnk157C;                   // +0x157C, 0x80334DB8
    CharaTask* mUnk1580;            // +0x1580, 0x80334DBC
    // +0x1584: tail padding or an unused member
};

#endif  // ENEMYQUARKFIRST_H
