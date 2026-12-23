#pragma once
#ifndef EM202_01_BSPIDER_H
#define EM202_01_BSPIDER_H

#include "EnemyTask.h"
#include "atn/EffFile.h"
#include "atn/EfpFile.h"
#include "atn/SoundHandle.h"

// sizeof 0x1540 (operator new before 0x805A560C). Constructor 0x8026FC0C, destructor 0x8026FDD0, vtable 0x80784F48.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
class Em202_01_BSpider : public EnemyTask {
public:
    Em202_01_BSpider(atn::Task* parent, int charaId);

    virtual ~Em202_01_BSpider();                    // slot 0  0x8026FDD0
    virtual bool Query();                           // slot 1  0x8026FECC
    virtual void LoopExecute();                     // slot 2  0x8026FFE4
    virtual void Draw();                            // slot 3  0x80270500
    virtual void Damaged(AttackInfo& info, int a);  // slot 13 0x80270774
    virtual void DamagedSub(AttackInfo& info);      // slot 14 0x802709E0
    virtual void StartGuarded(int a);               // slot 29 0x80271074
    virtual void vfunc57();                         // slot 57 0x80271654

    CharaTask* mUnk14B0;          // +0x14B0, 0x8026FC44
    CharaTask* mUnk14B4;          // +0x14B4, 0x8026FC48
    int mUnk14B8;                 // +0x14B8, 0x8026FC4C
    int mUnk14BC;                 // +0x14BC, 0x8026FC50
    int mUnk14C0;                 // +0x14C0, 0x8026FC54
    int mUnk14C4;                 // +0x14C4, 0x8027124C
    int mUnk14C8;                 // +0x14C8, 0x8026FC58
    unsigned char mUnk14CC[0x4];  // +0x14CC, unknown
    int mUnk14D0;                 // +0x14D0, 0x80271164
    unsigned char mUnk14D4[0x4];  // +0x14D4, unknown
    int mUnk14D8;                 // +0x14D8, 0x8026FC5C
    int mUnk14DC;                 // +0x14DC, 0x8026FC60
    float mUnk14E0;               // +0x14E0, 0x8026FC64
    float mUnk14E4;               // +0x14E4, 0x8026FC68
    int mUnk14E8;                 // +0x14E8, 0x802725E4
    int mUnk14EC;                 // +0x14EC, 0x8026FC6C
    float mUnk14F0;               // +0x14F0, 0x8026FC70
    float mUnk14F4;               // +0x14F4, 0x8026FC74
    float mUnk14F8;               // +0x14F8, 0x8026FC78
    float mUnk14FC;               // +0x14FC, 0x8026FC7C
    atn::EffFile mUnk1500;        // +0x1500, constructed at 0x8026FC80
    atn::EfpFile mUnk150C;        // +0x150C, constructed at 0x8026FC88
    atn::EfpFile mUnk1518;        // +0x1518, constructed at 0x8026FC90
    atn::EfpFile mUnk1524;        // +0x1524, constructed at 0x8026FC98
    atn::EfpFile mUnk1530;        // +0x1530, constructed at 0x8026FCA0
    atn::SoundHandle mUnk153C;    // +0x153C, constructed at 0x8026FCA8
};

#endif  // EM202_01_BSPIDER_H
