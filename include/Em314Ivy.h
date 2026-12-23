#pragma once
#ifndef EM314IVY_H
#define EM314IVY_H

#include "SpecialEnemyBase.h"
#include "atn/Vector3.h"
#include "atn/static_vector.h"

namespace gs {
struct NpcSetPoint;
}

// sizeof 0x15C0 (operator new before 0x805A58B0). Constructor 0x80310330, destructor 0x80310458, vtable 0x807883D0.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
class Em314Ivy : public SpecialEnemyBase {
public:
    // Reached only through a pointer or stored in a list; real types unknown.
    struct Unk1520;

    Em314Ivy(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~Em314Ivy();                                  // slot 0  0x80310458
    virtual bool Query();                                 // slot 1  0x803104D4
    virtual void LoopExecute();                           // slot 2  0x80310EF8
    virtual void Draw();                                  // slot 3  0x80311090
    virtual void SetMindows(atn::MindowsFolder* folder);  // slot 10 0x8031348C
    virtual void DamagedSub(AttackInfo& info);            // slot 14 0x803111AC
    virtual bool vfunc60();                               // slot 60 0x803130DC
    virtual void vfunc61();                               // slot 61 0x8031131C
    virtual void SetActionMode(int mode);                 // slot 62 0x80311364
    virtual void vfunc63();                               // slot 63 0x80311BB8
    virtual void vfunc64();                               // slot 64 0x803123D0
    virtual bool vfunc65(AttackInfo& info);               // slot 65 0x80311130

    atn::Vector3 mUnk14D4;                      // +0x14D4, 0x803129D4
    float mUnk14E0;                             // +0x14E0, 0x8031038C
    CharaTask* mUnk14E4;                        // +0x14E4, 0x80310390
    int mUnk14E8;                               // +0x14E8, 0x803131F4
    int mUnk14EC;                               // +0x14EC, 0x80310394
    int mUnk14F0;                               // +0x14F0, 0x80310398
    int mUnk14F4;                               // +0x14F4, 0x8031039C
    int mUnk14F8;                               // +0x14F8, 0x803103A0
    float mUnk14FC;                             // +0x14FC, 0x803103A4
    float mUnk1500;                             // +0x1500, 0x803103A8
    float mUnk1504;                             // +0x1504, 0x803103AC
    float mUnk1508;                             // +0x1508, 0x803103B0
    int mUnk150C;                               // +0x150C, 0x803103B4
    int mUnk1510;                               // +0x1510, 0x803103B8
    int mUnk1514;                               // +0x1514, 0x803103BC
    int mUnk1518;                               // +0x1518, 0x803103C0
    atn::static_vector<Unk1520*, 32> mUnk151C;  // +0x151C, count and items, 0x803103C4; capacity up to the next known member
    int mUnk15A0;                               // +0x15A0, 0x803103C8
    int mUnk15A4;                               // +0x15A4, 0x803103CC
    int mUnk15A8;                               // +0x15A8, 0x803103D0
    int mUnk15AC;                               // +0x15AC, 0x803103D4
    int mUnk15B0;                               // +0x15B0, 0x803103D8
    int mUnk15B4;                               // +0x15B4, 0x803103DC
    int mDebugDisp;                             // +0x15B8, debug label "DebugDisp"
    // +0x15BC: tail padding or an unused member
};

#endif  // EM314IVY_H
