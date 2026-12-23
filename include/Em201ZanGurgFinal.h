#pragma once
#ifndef EM201ZANGURGFINAL_H
#define EM201ZANGURGFINAL_H

#include "EnemyTask.h"
#include "atn/EffFile.h"
#include "atn/EfpFile.h"
#include "atn/LH_Binary.h"
#include "atn/MindowsScopePtr.h"
#include "atn/Vector3.h"

namespace gs {
struct NpcSetPoint;
}

// sizeof 0x1698 (operator new before 0x805A6068). Constructor 0x80264DB4, destructor 0x802652F4, vtable 0x80784DD8.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
class Em201ZanGurgFinal : public EnemyTask {
public:
    // Reached only through a pointer or stored in a list; real types unknown.
    struct Unk1624;

    Em201ZanGurgFinal(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~Em201ZanGurgFinal();                         // slot 0  0x802652F4
    virtual bool Query();                                 // slot 1  0x802655A8
    virtual void LoopExecute();                           // slot 2  0x80265B00
    virtual void Draw();                                  // slot 3  0x8026618C
    virtual void Damaged(AttackInfo& info, int a);        // slot 13 0x80266254
    virtual void DamagedSub(AttackInfo& info);            // slot 14 0x80266A24
    virtual int GetMagicGuardType(CharaTask* attacker, const db::Skill* skill,
                                  const atn::Vector3& a, const atn::Vector3& b) const;  // slot 17 0x8026FBB8
    virtual void SetComboParam(CharaTask* attacker);      // slot 21 0x80267C0C
    virtual int GetAttackedSpecialType(CharaTask* attacker);  // slot 24 0x80267B60
    virtual void StartAttackedSpecialType(int type, CharaTask* attacker);  // slot 25 0x80267B88
    virtual void PlayModelEfp();                          // slot 36 0x80267CB4
    virtual void StopModelEfp(unsigned int a);            // slot 37 0x80267E7C
    virtual bool vfunc55();                               // slot 55 0x8026FBD4

    atn::LH_Binary mUnk14B0;        // +0x14B0, constructed at 0x80264DEC
    CharaTask* mUnk14B8;            // +0x14B8, 0x80264E14
    int mUnk14BC;                   // +0x14BC, 0x80264E18
    int mUnk14C0;                   // +0x14C0, 0x80264E1C
    int mUnk14C4;                   // +0x14C4, 0x80264E20
    float mUnk14C8;                 // +0x14C8, 0x80264E24
    int mUnk14CC;                   // +0x14CC, 0x80264E28
    int mUnk14D0;                   // +0x14D0, 0x80264E2C
    int mUnk14D4;                   // +0x14D4, 0x80265A54
    int mUnk14D8;                   // +0x14D8, 0x80265A64
    int mUnk14DC;                   // +0x14DC, 0x80265A74
    int mUnk14E0;                   // +0x14E0, 0x80265A84
    int mUnk14E4;                   // +0x14E4, 0x80265A94
    int mUnk14E8;                   // +0x14E8, 0x80265AA4
    int mUnk14EC;                   // +0x14EC, 0x80264E30
    int mUnk14F0;                   // +0x14F0, 0x80264E34
    atn::Vector3 mUnk14F4;          // +0x14F4, 0x80265894
    int mUnk1500;                   // +0x1500, 0x80264E44
    int mUnk1504;                   // +0x1504, 0x80264E48
    int mUnk1508;                   // +0x1508, 0x80264E4C
    CharaTask* mUnk150C;            // +0x150C, 0x802697E0
    atn::Vector3 mUnk1510;          // +0x1510, 0x802687DC
    atn::Vector3 mUnk151C;          // +0x151C, 0x8026A560
    float mUnk1528;                 // +0x1528, 0x8026A570
    int mUnk152C;                   // +0x152C, 0x80264E5C
    atn::Vector3 mUnk1530;          // +0x1530, 0x8026C218
    float mUnk153C;                 // +0x153C, 0x80264E6C
    float mUnk1540;                 // +0x1540, 0x80264E70
    int mUnk1544;                   // +0x1544, 0x80264E74
    unsigned char mUnk1548[0x10];   // +0x1548, unknown
    atn::Vector3 mUnk1558;          // +0x1558, 0x8026CB1C
    atn::EfpFile mUnk1564;          // +0x1564, constructed at 0x80264E84
    atn::EfpFile mUnk1570;          // +0x1570, constructed at 0x80264E8C
    atn::EfpFile mUnk157C;          // +0x157C, constructed at 0x80264E94
    atn::EfpFile mUnk1588;          // +0x1588, constructed at 0x80264E9C
    atn::EfpFile mUnk1594;          // +0x1594, constructed at 0x80264EA4
    atn::EfpFile mUnk15A0;          // +0x15A0, constructed at 0x80264EAC
    atn::EfpFile mUnk15AC;          // +0x15AC, constructed at 0x80264EB4
    atn::EfpFile mUnk15B8;          // +0x15B8, constructed at 0x80264EBC
    atn::EfpFile mUnk15C4;          // +0x15C4, constructed at 0x80264EC4
    atn::EfpFile mUnk15D0;          // +0x15D0, constructed at 0x80264ECC
    atn::EfpFile mUnk15DC;          // +0x15DC, constructed at 0x80264ED4
    atn::EfpFile mUnk15E8;          // +0x15E8, constructed at 0x80264EDC
    atn::EfpFile mUnk15F4;          // +0x15F4, constructed at 0x80264EE4
    atn::EffFile mUnk1600;          // +0x1600, constructed at 0x80264EEC
    atn::EfpFile mUnk160C;          // +0x160C, constructed at 0x80264EF4
    atn::EfpFile mUnk1618;          // +0x1618, constructed at 0x80264EFC
    Unk1624* mUnk1624;              // +0x1624, 0x80265294
    int mUnk1628;                   // +0x1628, 0x80265298
    int mUnk162C;                   // +0x162C, 0x80264F04
    int mUnk1630;                   // +0x1630, 0x80264F10
    int mUnk1634;                   // +0x1634, 0x80264F18
    int mUnk1638;                   // +0x1638, 0x80264F1C
    int mUnk163C;                   // +0x163C, 0x80264F20
    int mUnk1640;                   // +0x1640, 0x80264F24
    int mUnk1644;                   // +0x1644, 0x80264F28
    int mUnk1648;                   // +0x1648, 0x80264F2C
    int mUnk164C;                   // +0x164C, 0x80264F30
    int mUnk1650;                   // +0x1650, 0x80264F34
    int mUnk1654;                   // +0x1654, 0x80264F38
    int mUnk1658;                   // +0x1658, 0x80265780
    int mUnk165C;                   // +0x165C, 0x80265778
    int mUnk1660;                   // +0x1660, 0x8026D180
    float mUnk1664;                 // +0x1664, 0x8026D8FC
    float mUnk1668;                 // +0x1668, 0x8026D2CC
    atn::Vector3 mUnk166C;          // +0x166C, 0x8026D2FC
    atn::Vector3 mUnk1678;          // +0x1678, 0x8026D3A8
    int mUnk1684;                   // +0x1684, 0x8026D438
    int mUnk1688;                   // +0x1688, 0x80264F3C
    atn::MindowsScopePtr mUnk168C;  // +0x168C, destroyed at 0x8026536C
    int mDebugDisp;                 // +0x1690, debug label "DebugDisp"
    // +0x1694: tail padding or an unused member
};

#endif  // EM201ZANGURGFINAL_H
