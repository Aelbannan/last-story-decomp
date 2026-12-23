#pragma once
#ifndef EM308PARMCRAB_H
#define EM308PARMCRAB_H

#include "EnemyTask.h"
#include "atn/EfpFile.h"
#include "atn/LH_Binary.h"
#include "atn/MindowsScopePtr.h"
#include "atn/SoundHandle.h"
#include "atn/Vector3.h"
#include "std/vector.h"

namespace gs {
struct NpcSetPoint;
}

// sizeof 0x1620 (operator new before 0x805A58E4). Constructor 0x802F6E64, destructor 0x802F726C, vtable 0x80787AA8.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
class Em308ParmCrab : public EnemyTask {
public:
    // Reached only through a pointer or stored in a list; real types unknown.
    struct Unk1558;
    struct Unk1564;
    struct Unk159C;
    struct Unk15AC;

    Em308ParmCrab(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~Em308ParmCrab();                             // slot 0  0x802F726C
    virtual bool Query();                                 // slot 1  0x802F73FC
    virtual void LoopExecute();                           // slot 2  0x802F7E0C
    virtual void Draw();                                  // slot 3  0x802F83E4
    virtual void UpdateCollision();                       // slot 6  0x802F8678
    virtual void Damaged(AttackInfo& info, int a);        // slot 13 0x802F87E0
    virtual void DamagedSub(AttackInfo& info);            // slot 14 0x802F8A60
    virtual float vfunc22();                              // slot 22 0x802FC848
    virtual void StartAppear(const atn::Vector3& a, const atn::Vector3& b);  // slot 30 0x802F8CA4
    virtual float GetConditionEffScale() const;           // slot 34 0x802FC840
    virtual void vfunc57();                               // slot 57 0x802FB39C

    int mUnk14B0;                    // +0x14B0, 0x802F6E9C
    int mUnk14B4;                    // +0x14B4, 0x802F6EA0
    unsigned char mUnk14B8[0x20];    // +0x14B8, unknown; +0x14B8: address passed to sprintf at 0x802F7CC0
    atn::SoundHandle mUnk14D8;       // +0x14D8, constructed at 0x802F6EA4
    atn::EfpFile mUnk14DC;           // +0x14DC, constructed at 0x802F6EAC
    int mUnk14E8;                    // +0x14E8, 0x802F6EC0
    int mUnk14EC;                    // +0x14EC, 0x802F6EC8
    float mUnk14F0;                  // +0x14F0, 0x802F6ECC
    const db::Skill* mUnk14F4;       // +0x14F4, 0x802F71CC
    float mUnk14F8;                  // +0x14F8, 0x802F6ED0
    unsigned char mUnk14FC[0x20];    // +0x14FC, unknown; +0x14FC: address passed to sprintf at 0x802F7C8C
    atn::SoundHandle mUnk151C;       // +0x151C, constructed at 0x802F6ED4
    atn::EfpFile mUnk1520;           // +0x1520, constructed at 0x802F6EDC
    float mUnk152C;                  // +0x152C, 0x802F6F10
    const db::Skill* mUnk1530;       // +0x1530, 0x802F71C0
    float mUnk1534;                  // +0x1534, 0x802F6F14
    int mUnk1538;                    // +0x1538, 0x802F6F18
    int mUnk153C;                    // +0x153C, 0x802FC0AC
    int mUnk1540;                    // +0x1540, 0x802F6F1C
    float mUnk1544;                  // +0x1544, 0x802F6F20
    float mUnk1548;                  // +0x1548, 0x802F6F24
    atn::Vector3 mUnk154C;           // +0x154C, 0x802F8E54
    std::vector<Unk1558> mUnk1558;   // +0x1558, destroyed at 0x802F7364, element type unknown
    Unk1564* mUnk1564;               // +0x1564, 0x802F81D0
    unsigned char mUnk1568[0xC];     // +0x1568, unknown
    int mUnk1574;                    // +0x1574, 0x802F6F34
    const db::Skill* mUnk1578;       // +0x1578, 0x802F71DC
    int mUnk157C;                    // +0x157C, 0x802F6F38
    int mUnk1580;                    // +0x1580, 0x802F6F3C
    float mUnk1584;                  // +0x1584, 0x802F6F40
    float mUnk1588;                  // +0x1588, 0x802F6F44
    float mUnk158C;                  // +0x158C, 0x802F6F48
    int mUnk1590;                    // +0x1590, 0x802F6F4C
    float mUnk1594;                  // +0x1594, 0x802F6F50
    float mUnk1598;                  // +0x1598, 0x802F7A98
    Unk159C* mUnk159C;               // +0x159C, 0x802FC428
    atn::Vector3 mUnk15A0;           // +0x15A0, 0x802FC70C
    std::vector<Unk15AC*> mUnk15AC;  // +0x15AC, destroyed at 0x802F7334
    unsigned int mUnk15B8;           // +0x15B8, 0x802F6F60, bit flags
    CharaTask* mUnk15BC;             // +0x15BC, 0x802F6F64
    unsigned char mUnk15C0[0x4];     // +0x15C0, unknown
    int mUnk15C4;                    // +0x15C4, 0x802FC0B0
    int mUnk15C8;                    // +0x15C8, 0x802F6F68
    int mUnk15CC;                    // +0x15CC, 0x802F6F6C
    int mUnk15D0;                    // +0x15D0, 0x802F6F70
    int mUnk15D4;                    // +0x15D4, 0x802F6F74
    int mUnk15D8;                    // +0x15D8, 0x802F9948
    int mUnk15DC;                    // +0x15DC, 0x802F6F78
    float mUnk15E0;                  // +0x15E0, 0x802F6F7C
    float mUnk15E4;                  // +0x15E4, 0x802F6F80
    float mUnk15E8;                  // +0x15E8, 0x802F6F84
    float mUnk15EC;                  // +0x15EC, 0x802F6F88
    float mUnk15F0;                  // +0x15F0, 0x802F6F8C
    atn::EfpFile mUnk15F4;           // +0x15F4, constructed at 0x802F6F90
    atn::EfpFile mUnk1600;           // +0x1600, constructed at 0x802F6F98
    atn::LH_Binary mUnk160C;         // +0x160C, constructed at 0x802F6FA4
    atn::MindowsScopePtr mUnk1614;   // +0x1614, destroyed at 0x802F72B4
    int mDebugDisp;                  // +0x1618, debug label "DebugDisp"
    // +0x161C: tail padding or an unused member
};

#endif  // EM308PARMCRAB_H
