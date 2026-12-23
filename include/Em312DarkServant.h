#pragma once
#ifndef EM312DARKSERVANT_H
#define EM312DARKSERVANT_H

#include "SpecialEnemyBase.h"
#include "atn/EfpFile.h"

namespace gs {
struct NpcSetPoint;
}

// sizeof 0x1598 (operator new before 0x805A5BF0). Constructor 0x8030DA20, destructor 0x8030DC9C, vtable 0x80788220.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
class Em312DarkServant : public SpecialEnemyBase {
public:
    // sizeof 0x10.
    struct Unk14EC {
        int mSkillId;   // +0x00
        int mUnk04;     // +0x04
        int mCoolTime;  // +0x08
        int mUnk0C;     // +0x0C, timer
    };

    // sizeof 0x10.
    struct Unk152C {
        int mUnk00;    // +0x00, motion number (0x8030DA4C)
        float mUnk04;  // +0x04
        int mUnk08;    // +0x08
        int mUnk0C;    // +0x0C
    };

    Em312DarkServant(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~Em312DarkServant();                          // slot 0  0x8030DC9C
    virtual bool Query();                                 // slot 1  0x8030DD40
    virtual void LoopExecute();                           // slot 2  0x8030E160
    virtual void Draw();                                  // slot 3  0x8030E258
    virtual void SetMindows(atn::MindowsFolder* folder);  // slot 10 0x80310098
    virtual void DamagedSub(AttackInfo& info);            // slot 14 0x8030E36C
    virtual void vfunc61();                               // slot 61 0x8030E6C0
    virtual void SetActionMode(int mode);                 // slot 62 0x8030E710
    virtual void vfunc63();                               // slot 63 0x8030EA28
    virtual void vfunc64();                               // slot 64 0x8030F564
    virtual bool vfunc65(AttackInfo& info);               // slot 65 0x8030E26C

    // Names unknown.
    bool fn_8030E490() const;
    void fn_8030E4AC();
    void fn_8030E530();

    CharaTask* mUnk14D4;      // +0x14D4, 0x8030DA70
    int mUnk14D8;             // +0x14D8, 0x8030DA74
    int mUnk14DC;             // +0x14DC, 0x8030DA78
    int mUnk14E0;             // +0x14E0, 0x8030DA7C
    float mMoveRadius;        // +0x14E4, debug label "MoveRadius"
    float mAttackLength;      // +0x14E8, debug label "AttackLength"
    Unk14EC mUnk14EC[4];      // +0x14EC, debug labels "SkillId" (+0x00) and "CoolTime" (+0x08)
    Unk152C mUnk152C[4];      // +0x152C, indexed with stride 0x10, 0x8030DAE4
    int mUnk156C;             // +0x156C, 0x8030E6F8
    int mBreathIntervalInit;  // +0x1570, debug label "BreathIntervalInit"
    int mBreathInterval;      // +0x1574, debug label "BreathInterval"
    int mAttackCountMax;      // +0x1578, debug label "AttackCountMax"
    int mDamageCountMax;      // +0x157C, debug label "DamageCountMax"
    atn::EfpFile mUnk1580;    // +0x1580, constructed at 0x8030DB40
    atn::EfpFile mUnk158C;    // +0x158C, constructed at 0x8030DB48
};

#endif  // EM312DARKSERVANT_H
