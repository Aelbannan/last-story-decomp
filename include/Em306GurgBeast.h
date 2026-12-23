#pragma once
#ifndef EM306GURGBEAST_H
#define EM306GURGBEAST_H

#include "SpecialEnemyBase.h"
#include "atn/MindowsScopePtr.h"
#include "atn/Vector3.h"
#include "atn/static_vector.h"

namespace gs {
struct NpcSetPoint;
}

// sizeof 0x1568 (operator new before 0x805A546C). Constructor 0x802EE604, destructor 0x802EE7B8, vtable 0x8078778C.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
class Em306GurgBeast : public SpecialEnemyBase {
public:
    // Reached only through a pointer or stored in a list; real types unknown.
    struct Unk14F8;
    struct Unk1530;

    Em306GurgBeast(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~Em306GurgBeast();                            // slot 0  0x802EE7B8
    virtual bool Query();                                 // slot 1  0x802EE838
    virtual void LoopExecute();                           // slot 2  0x802EEBA8
    virtual void Draw();                                  // slot 3  0x802EEFE0
    virtual void SetMindows(atn::MindowsFolder* folder);  // slot 10 0x802F1490
    virtual void DamagedSub(AttackInfo& info);            // slot 14 0x802EF0FC
    virtual void vfunc61();                               // slot 61 0x802EF124
    virtual void SetActionMode(int mode);                 // slot 62 0x802EF16C
    virtual void vfunc63();                               // slot 63 0x802EF5FC
    virtual void vfunc64();                               // slot 64 0x802F0328
    virtual bool vfunc65(AttackInfo& info);               // slot 65 0x802EF01C

    int mUnk14D4;                              // +0x14D4, 0x802EE658
    atn::Vector3 mUnk14D8;                     // +0x14D8, 0x802EF264
    int mUnk14E4;                              // +0x14E4, 0x802EE6C0
    CharaTask* mUnk14E8;                       // +0x14E8, 0x802EE6BC
    int mUnk14EC;                              // +0x14EC, 0x802EE668
    int mUnk14F0;                              // +0x14F0, 0x802EE66C
    atn::static_vector<Unk14F8*, 8> mUnk14F4;  // +0x14F4, count and items, 0x802EE670; capacity up to the next known member
    int mUnk1518;                              // +0x1518, 0x802EE674
    atn::MindowsScopePtr mUnk151C;             // +0x151C, destroyed at 0x802EE7FC
    int mUnk1520;                              // +0x1520, 0x802EE67C, possibly the folder returned by CreateFolder
    int mUnk1524;                              // +0x1524, 0x802EE680
    int mUnk1528;                              // +0x1528, 0x802EE684
    CharaTask* mUnk152C;                       // +0x152C, 0x802EE6C4
    Unk1530* mUnk1530;                         // +0x1530, 0x802EE688
    int mUnk1534;                              // +0x1534, 0x802EE68C
    int mUnk1538;                              // +0x1538, 0x802EE690
    int mUnk153C;                              // +0x153C, 0x802EE694
    int mUnk1540;                              // +0x1540, 0x802EE698
    int mUnk1544;                              // +0x1544, 0x802EE69C
    int mUnk1548;                              // +0x1548, 0x802EE6A0
    int mUnk154C;                              // +0x154C, 0x802EE6A4
    int mUnk1550;                              // +0x1550, 0x802EE6A8
    int mUnk1554;                              // +0x1554, 0x802EE6AC
    int mUnk1558;                              // +0x1558, 0x802EE6B0
    int mUnk155C;                              // +0x155C, 0x802EE6B4
    float mUnk1560;                            // +0x1560, 0x802EE6B8
    // +0x1564: tail padding or an unused member
};

#endif  // EM306GURGBEAST_H
