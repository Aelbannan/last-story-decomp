#pragma once
#ifndef EM316LASTLASER_H
#define EM316LASTLASER_H

#include "EnemyTask.h"
#include "atn/EffFile.h"
#include "atn/EfpFile.h"
#include "atn/LH_Binary.h"
#include "atn/MindowsScopePtr.h"
#include "atn/SoundHandle.h"
#include "atn/Vector3.h"
#include "std/vector.h"

namespace gs {
struct NpcSetPoint;
}

// sizeof 0x15D0 (operator new before 0x805A5E94). Constructor 0x8031B0A8, destructor 0x8031B3CC, vtable 0x80788890.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
class Em316LastLaser : public EnemyTask {
public:
    // Reached only through a pointer or stored in a list; real types unknown.
    struct Unk1560;

    Em316LastLaser(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~Em316LastLaser();                            // slot 0  0x8031B3CC
    virtual bool Query();                                 // slot 1  0x8031B6E0
    virtual void LoopExecute();                           // slot 2  0x8031B9B4
    virtual void Draw();                                  // slot 3  0x8031C530
    virtual void Damaged(AttackInfo& info, int a);        // slot 13 0x8031C534
    virtual void DamagedSub(AttackInfo& info);            // slot 14 0x8031C584
    virtual void StartAppear(const atn::Vector3& a, const atn::Vector3& b);  // slot 30 0x8031C754
    virtual void vfunc57();                               // slot 57 0x8031C894

    atn::LH_Binary mUnk14B0;        // +0x14B0, constructed at 0x8031B0E0
    CharaTask* mUnk14B8;            // +0x14B8, 0x8031B0E8
    int mUnk14BC;                   // +0x14BC, 0x8031B0F0
    int mUnk14C0;                   // +0x14C0, 0x8031B0F4
    int mUnk14C4;                   // +0x14C4, 0x8031B0F8
    atn::Vector3 mUnk14C8;          // +0x14C8, constructed at 0x8031B0FC
    atn::Vector3 mUnk14D4;          // +0x14D4, constructed at 0x8031B110
    atn::Vector3 mUnk14E0;          // +0x14E0, constructed at 0x8031B124
    float mAppearMoveRate;          // +0x14EC, debug label "AppearMoveRate"
    atn::Vector3 mUnk14F0;          // +0x14F0, constructed at 0x8031B134
    float mUnk14FC;                 // +0x14FC, 0x8031C6AC
    atn::Vector3 mUnk1500;          // +0x1500, constructed at 0x8031B148
    atn::Vector3 mUnk150C;          // +0x150C, constructed at 0x8031B15C
    atn::Vector3 mUnk1518;          // +0x1518, constructed at 0x8031B170
    atn::Vector3 mUnk1524;          // +0x1524, constructed at 0x8031B178
    int mUnk1530;                   // +0x1530, 0x8031B180
    const db::Skill* mUnk1534;      // +0x1534, 0x8031B920
    int mUnk1538;                   // +0x1538, 0x8031B59C
    int mUnk153C;                   // +0x153C, 0x8031B408
    int mUnk1540;                   // +0x1540, 0x8031B97C
    int mUnk1544;                   // +0x1544, 0x8031B980
    unsigned char mUnk1548[0x18];   // +0x1548, unknown
    std::vector<Unk1560> mUnk1560;  // +0x1560, destroyed at 0x8031B68C, element type unknown
    int mUnk156C;                   // +0x156C, 0x8031B410
    atn::SoundHandle mUnk1570;      // +0x1570, destroyed at 0x8031B65C
    atn::EffFile mUnk1574;          // +0x1574, constructed at 0x8031B190
    atn::EffFile mUnk1580;          // +0x1580, constructed at 0x8031B198
    atn::EfpFile mUnk158C;          // +0x158C, constructed at 0x8031B1A0
    atn::EfpFile mUnk1598;          // +0x1598, constructed at 0x8031B1A8
    atn::EfpFile mUnk15A4;          // +0x15A4, constructed at 0x8031B1B0
    atn::EfpFile mUnk15B0;          // +0x15B0, constructed at 0x8031B1B8
    atn::MindowsScopePtr mUnk15BC;  // +0x15BC, constructed at 0x8031B1C0
    int mDebugDisp;                 // +0x15C0, debug label "DebugDisp"
    int mDebugLog;                  // +0x15C4, debug label "DebugLog"
    int mUnk15C8;                   // +0x15C8, 0x8031B1DC
    int mUnk15CC;                   // +0x15CC, 0x8031B1E0
};

#endif  // EM316LASTLASER_H
