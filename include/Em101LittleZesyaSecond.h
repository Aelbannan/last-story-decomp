#pragma once
#ifndef EM101LITTLEZESYASECOND_H
#define EM101LITTLEZESYASECOND_H

#include "EnemyTask.h"
#include "atn/EfpFile.h"
#include "atn/LH_Binary.h"
#include "atn/MindowsScopePtr.h"
#include "atn/Vector3.h"

namespace gs {
struct NpcSetPoint;
}

// sizeof 0x1558 (operator new before 0x805A6034). Constructor 0x8025FE60, destructor 0x80262840, vtable 0x80784AC8.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
class Em101LittleZesyaSecond : public EnemyTask {
public:
    Em101LittleZesyaSecond(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~Em101LittleZesyaSecond();                    // slot 0  0x80262840
    virtual bool Query();                                 // slot 1  0x80260218
    virtual void LoopExecute();                           // slot 2  0x802604E0
    virtual void Damaged(AttackInfo& info, int a);        // slot 13 0x80260EBC
    virtual void DamagedSub(AttackInfo& info);            // slot 14 0x80260F88
    virtual int GetMagicGuardType(CharaTask* attacker, const db::Skill* skill,
                                  const atn::Vector3& a, const atn::Vector3& b) const;  // slot 17 0x802626E4
    virtual int GetOverrideAttackBonus(int a, const CharaTask* b) const;  // slot 40 0x802627E8

    atn::LH_Binary mUnk14B0;        // +0x14B0, constructed at 0x8025FE98
    CharaTask* mUnk14B8;            // +0x14B8, 0x80260514
    int mUnk14BC;                   // +0x14BC, 0x8025FEC0
    int mUnk14C0;                   // +0x14C0, 0x8025FEC4
    int mUnk14C4;                   // +0x14C4, 0x8025FEC8
    const db::Skill* mUnk14C8;      // +0x14C8, 0x8025FECC
    int mUnk14CC;                   // +0x14CC, 0x8025FED0
    int mUnk14D0;                   // +0x14D0, 0x8025FED4
    int mUnk14D4;                   // +0x14D4, 0x8025FED8
    int mUnk14D8;                   // +0x14D8, 0x8025FEDC
    unsigned char mUnk14DC[0xC];    // +0x14DC, unknown
    int mUnk14E8;                   // +0x14E8, 0x8025FEE0
    atn::Vector3 mUnk14EC;          // +0x14EC, 0x80260B48
    atn::Vector3 mUnk14F8;          // +0x14F8, 0x80260B3C
    float mUnk1504;                 // +0x1504, 0x8025FEFC
    atn::Vector3 mUnk1508;          // +0x1508, 0x80261384
    atn::Vector3 mUnk1514;          // +0x1514, 0x802605D4
    atn::EfpFile mUnk1520;          // +0x1520, constructed at 0x8025FF18
    atn::EfpFile mUnk152C;          // +0x152C, constructed at 0x8025FF20
    atn::EfpFile mUnk1538;          // +0x1538, constructed at 0x8025FF28
    float mUnk1544;                 // +0x1544, 0x80260B60
    int mUnk1548;                   // +0x1548, 0x8025FF38
    int mUnk154C;                   // +0x154C, 0x8025FF4C
    atn::MindowsScopePtr mUnk1550;  // +0x1550, destroyed at 0x80262888
    int mDebugDisp;                 // +0x1554, debug label "DebugDisp"
};

#endif  // EM101LITTLEZESYASECOND_H
