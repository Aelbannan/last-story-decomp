#pragma once
#ifndef EM315COFFIN_H
#define EM315COFFIN_H

#include "SpecialEnemyBase.h"
#include "atn/EffFile.h"
#include "atn/EfpFile.h"
#include "atn/Matrix3x4.h"
#include "atn/MindowsScopePtr.h"
#include "atn/Vector3.h"

namespace gs {
struct NpcSetPoint;
}

// sizeof 0x1660 (operator new before 0x805A5B88). Constructor 0x80313544, destructor 0x80313848, vtable 0x807885D0.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
class Em315Coffin : public SpecialEnemyBase {
public:
    // Reached only through a pointer or stored in a list; real types unknown.
    struct Unk1658;

    // sizeof 0x10.
    struct Unk15C8 {
        int mSkillId;   // +0x00
        int mUnk04;     // +0x04
        int mCoolTime;  // +0x08
        int mUnk0C;     // +0x0C
    };

    Em315Coffin(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~Em315Coffin();                               // slot 0  0x80313848
    virtual bool Query();                                 // slot 1  0x8031393C
    virtual void LoopExecute();                           // slot 2  0x80313E44
    virtual void Draw();                                  // slot 3  0x80313FC4
    virtual void vfunc8();                                // slot 8  0x80313FC0
    virtual void SetMindows(atn::MindowsFolder* folder);  // slot 10 0x80316034
    virtual void DamagedSub(AttackInfo& info);            // slot 14 0x80313FE8
    virtual float vfunc38();                              // slot 38 0x803161F0
    virtual void vfunc61();                               // slot 61 0x803140C0
    virtual void SetActionMode(int mode);                 // slot 62 0x80314130
    virtual void vfunc63();                               // slot 63 0x80314384
    virtual void vfunc64();                               // slot 64 0x80314BD8
    virtual bool vfunc65(AttackInfo& info);               // slot 65 0x80313FC8

    int mUnk14D4;                   // +0x14D4, 0x803136A0
    int mUnk14D8;                   // +0x14D8, 0x803136B0
    int mUnk14DC;                   // +0x14DC, 0x803136C0
    int mUnk14E0;                   // +0x14E0, 0x803136BC
    int mUnk14E4;                   // +0x14E4, 0x803136D0
    int mUnk14E8;                   // +0x14E8, 0x803136CC
    int mUnk14EC;                   // +0x14EC, 0x803136E0
    int mUnk14F0;                   // +0x14F0, 0x803136DC
    int mUnk14F4;                   // +0x14F4, 0x803136F0
    int mUnk14F8;                   // +0x14F8, 0x803136EC
    float mUnk14FC;                 // +0x14FC, 0x803136F8
    float mUnk1500;                 // +0x1500, 0x80313700
    float mUnk1504;                 // +0x1504, 0x80313708
    float mUnk1508;                 // +0x1508, 0x80313710
    float mUnk150C;                 // +0x150C, 0x80313718
    int mUnk1510;                   // +0x1510, 0x80313720
    int mUnk1514;                   // +0x1514, 0x80313728
    int mUnk1518;                   // +0x1518, 0x80313730
    int mUnk151C;                   // +0x151C, 0x80313738
    float mUnk1520;                 // +0x1520, 0x80313740
    float mUnk1524;                 // +0x1524, 0x80313748
    float mUnk1528;                 // +0x1528, 0x80313750
    float mUnk152C;                 // +0x152C, 0x80313758
    float mUnk1530;                 // +0x1530, 0x80313760
    float mUnk1534;                 // +0x1534, 0x80313768
    int mUnk1538;                   // +0x1538, 0x80313778
    int mUnk153C;                   // +0x153C, 0x80313774
    int mUnk1540;                   // +0x1540, 0x80313788
    int mUnk1544;                   // +0x1544, 0x80313784
    int mUnk1548;                   // +0x1548, 0x80313798
    int mUnk154C;                   // +0x154C, 0x80313794
    int mUnk1550;                   // +0x1550, 0x803137A8
    int mUnk1554;                   // +0x1554, 0x803137A4
    int mUnk1558;                   // +0x1558, 0x803137B0
    int mUnk155C;                   // +0x155C, 0x803137B8
    int mUnk1560;                   // +0x1560, 0x803137C4
    atn::EfpFile mUnk1564;          // +0x1564, constructed at 0x80313578
    atn::EffFile mUnk1570;          // +0x1570, constructed at 0x80313580
    atn::EfpFile mUnk157C;          // +0x157C, constructed at 0x80313588
    atn::Matrix3x4 mUnk1588;        // +0x1588, copied at 0x80315B80
    int mFrame;                     // +0x15B8, debug label "Frame"
    unsigned char mUnk15BC[0xC];    // +0x15BC, unknown
    Unk15C8 mUnk15C8[3];            // +0x15C8, debug labels "SkillId" (+0x00) and "CoolTime" (+0x08)
    atn::Vector3 mUnk15F8;          // +0x15F8, 0x8031425C
    atn::Vector3 mUnk1604;          // +0x1604, 0x803150A0
    unsigned char mUnk1610[0xC];    // +0x1610, unknown; +0x1610: address passed to fn_8000D124 at 0x80315120
    int mUnk161C;                   // +0x161C, 0x8031424C
    atn::EfpFile mUnk1620;          // +0x1620, constructed at 0x803135CC
    int mUnk162C;                   // +0x162C, 0x803135E0
    int mUnk1630;                   // +0x1630, 0x803135EC
    int mUnk1634;                   // +0x1634, 0x803135F0
    float mUnk1638;                 // +0x1638, 0x803135F4
    float mUnk163C;                 // +0x163C, 0x803135F8
    float mUnk1640;                 // +0x1640, 0x803135FC
    bool mUnk1644;                  // +0x1644, 0x80313600
    float mUnk1648;                 // +0x1648, 0x80313608
    float mUnk164C;                 // +0x164C, 0x80313610
    float mUnk1650;                 // +0x1650, 0x8031361C
    float mUnk1654;                 // +0x1654, 0x80313620
    Unk1658* mUnk1658;              // +0x1658, 0x80313D2C
    atn::MindowsScopePtr mUnk165C;  // +0x165C, destroyed at 0x80313890
};

#endif  // EM315COFFIN_H
