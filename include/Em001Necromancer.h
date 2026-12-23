#pragma once
#ifndef EM001NECROMANCER_H
#define EM001NECROMANCER_H

#include "EnemyTask.h"
#include "atn/EfpFile.h"
#include "atn/LH_Binary.h"
#include "atn/MindowsScopePtr.h"
#include "atn/Vector3.h"
#include "atn/static_vector.h"
#include "std/vector.h"

namespace gs {
struct NpcSetPoint;
}

namespace atn {
class D2A_Task;
}  // namespace atn

// sizeof 0x15C8 (operator new before 0x805A5404). Constructor 0x80244228, destructor 0x802446F0, vtable 0x80783D08.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
class Em001Necromancer : public EnemyTask {
public:
    // Reached only through a pointer or stored in a list; real types unknown.
    struct Unk14C4;
    struct Unk14D0;

    Em001Necromancer(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~Em001Necromancer();                          // slot 0  0x802446F0
    virtual bool Query();                                 // slot 1  0x80244898
    virtual void LoopExecute();                           // slot 2  0x80245340
    virtual void Draw();                                  // slot 3  0x802458BC
    virtual void Damaged(AttackInfo& info, int a);        // slot 13 0x80245ADC
    virtual void DamagedSub(AttackInfo& info);            // slot 14 0x80245BBC
    virtual int GetAttackedSpecialType(CharaTask* attacker);  // slot 24 0x80246450
    virtual void StartAttackedSpecialType(int type, CharaTask* attacker);  // slot 25 0x80246478
    virtual void vfunc57();                               // slot 57 0x80246508

    atn::LH_Binary mUnk14B0;                     // +0x14B0, constructed at 0x80244260
    int mUnk14B8;                                // +0x14B8, 0x8024427C
    int mUnk14BC;                                // +0x14BC, 0x80244360
    float mUnk14C0;                              // +0x14C0, 0x80244344
    std::vector<Unk14C4> mUnk14C4;               // +0x14C4, destroyed at 0x80244848, element type unknown (stride 0x4)
    std::vector<Unk14D0> mUnk14D0;               // +0x14D0, destroyed at 0x80244818, element type unknown
    std::vector<CharaTask*> mUnk14DC;            // +0x14DC, destroyed at 0x802447E8
    atn::static_vector<EnemyTask*, 8> mUnk14E8;  // +0x14E8, count and items, 0x802442A4; capacity up to the next known member
    int mUnk150C;                                // +0x150C, 0x802442A8
    CharaTask* mUnk1510;                         // +0x1510, 0x802442AC
    int mUnk1514;                                // +0x1514, 0x802442B0
    int mUnk1518;                                // +0x1518, 0x802442B4
    int mUnk151C;                                // +0x151C, 0x802442B8
    const db::Skill* mUnk1520;                   // +0x1520, 0x80244600
    const db::Skill* mUnk1524;                   // +0x1524, 0x8024460C
    const db::Skill* mUnk1528;                   // +0x1528, 0x80244618
    int mUnk152C;                                // +0x152C, 0x802442BC
    int mUnk1530;                                // +0x1530, 0x802442C0
    unsigned char mUnk1534[0xC];                 // +0x1534, unknown; +0x1534: address passed to fn_8059B670 at 0x802455E0
    atn::Vector3 mUnk1540;                       // +0x1540, 0x802467EC
    int mUnk154C;                                // +0x154C, 0x802442C4
    int mUnk1550;                                // +0x1550, 0x802442C8
    int mUnk1554;                                // +0x1554, 0x802442CC
    int mUnk1558;                                // +0x1558, 0x80246E6C
    atn::Vector3 mUnk155C;                       // +0x155C, 0x80246FE8
    float mUnk1568;                              // +0x1568, 0x8024703C
    float mUnk156C;                              // +0x156C, 0x802457C4
    int mUnk1570;                                // +0x1570, 0x802442D0
    int mUnk1574;                                // +0x1574, 0x802456F0
    atn::EfpFile mUnk1578;                       // +0x1578, constructed at 0x802442D4
    atn::EfpFile mUnk1584;                       // +0x1584, constructed at 0x802442DC
    atn::EfpFile mUnk1590;                       // +0x1590, constructed at 0x802442E4
    atn::EfpFile mUnk159C;                       // +0x159C, constructed at 0x802442EC
    int mUnk15A8;                                // +0x15A8, 0x80244350
    int mUnk15AC;                                // +0x15AC, 0x80244354
    atn::Vector3 mUnk15B0;                       // +0x15B0, 0x80246BFC
    atn::D2A_Task* mUnk15BC;                     // +0x15BC, 0x802445EC
    atn::MindowsScopePtr mUnk15C0;               // +0x15C0, destroyed at 0x80244738
    int mUnk15C4;                                // +0x15C4, 0x8024435C, possibly the folder returned by CreateFolder
};

#endif  // EM001NECROMANCER_H
