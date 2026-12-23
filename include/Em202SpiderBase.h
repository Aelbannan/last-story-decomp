#pragma once
#ifndef EM202SPIDERBASE_H
#define EM202SPIDERBASE_H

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

// sizeof 0x15E0 (operator new before 0x805A54D4). Constructor 0x80282AE8, destructor 0x80282EA4, vtable 0x80785670.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
class Em202SpiderBase : public EnemyTask {
public:
    // Reached only through a pointer or stored in a list; real types unknown.
    struct Unk1560;
    struct Unk1570;

    Em202SpiderBase(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~Em202SpiderBase();                           // slot 0  0x80282EA4
    virtual bool Query();                                 // slot 1  0x80283004
    virtual void LoopExecute();                           // slot 2  0x802837F4
    virtual void Draw();                                  // slot 3  0x80283D60
    virtual void Damaged(AttackInfo& info, int a);        // slot 13 0x80283FD4
    virtual void DamagedSub(AttackInfo& info);            // slot 14 0x8028429C
    virtual void StartGuarded(int a);                     // slot 29 0x802846F8
    virtual void StartAppear(const atn::Vector3& a, const atn::Vector3& b);  // slot 30 0x802844E0
    virtual void vfunc57();                               // slot 57 0x80286B78

    int mUnk14B0;                    // +0x14B0, 0x80282B20
    int mUnk14B4;                    // +0x14B4, 0x80282B24
    unsigned char mUnk14B8[0x20];    // +0x14B8, unknown; +0x14B8: address passed to sprintf at 0x8028370C
    atn::SoundHandle mUnk14D8;       // +0x14D8, constructed at 0x80282B28
    atn::EfpFile mUnk14DC;           // +0x14DC, constructed at 0x80282B30
    int mUnk14E8;                    // +0x14E8, 0x80282B44
    int mUnk14EC;                    // +0x14EC, 0x80282B4C
    float mUnk14F0;                  // +0x14F0, 0x80282B50
    const db::Skill* mUnk14F4;       // +0x14F4, 0x80282E14
    float mUnk14F8;                  // +0x14F8, 0x80282B54
    unsigned char mUnk14FC[0x20];    // +0x14FC, unknown; +0x14FC: address passed to sprintf at 0x802836D8
    atn::SoundHandle mUnk151C;       // +0x151C, constructed at 0x80282B58
    atn::EfpFile mUnk1520;           // +0x1520, constructed at 0x80282B60
    float mUnk152C;                  // +0x152C, 0x80282B7C
    const db::Skill* mUnk1530;       // +0x1530, 0x80282E04
    float mUnk1534;                  // +0x1534, 0x80282B80
    int mUnk1538;                    // +0x1538, 0x802876AC
    int mUnk153C;                    // +0x153C, 0x80282B84
    float mUnk1540;                  // +0x1540, 0x80282B88
    float mUnk1544;                  // +0x1544, 0x80282B8C
    atn::Vector3 mUnk1548;           // +0x1548, 0x80284690
    int mUnk1554;                    // +0x1554, 0x80282B90
    int mUnk1558;                    // +0x1558, 0x802835B4
    float mUnk155C;                  // +0x155C, 0x802835DC
    Unk1560* mUnk1560;               // +0x1560, 0x80287A50
    atn::Vector3 mUnk1564;           // +0x1564, 0x80287D20
    std::vector<Unk1570*> mUnk1570;  // +0x1570, destroyed at 0x80282F6C
    unsigned int mUnk157C;           // +0x157C, 0x80282BA0, bit flags
    CharaTask* mUnk1580;             // +0x1580, 0x80282BA4
    int mUnk1584;                    // +0x1584, 0x80282BA8
    int mUnk1588;                    // +0x1588, 0x802876B0
    int mUnk158C;                    // +0x158C, 0x80282BAC
    int mUnk1590;                    // +0x1590, 0x80282BB0
    int mUnk1594;                    // +0x1594, 0x80282BB4
    int mUnk1598;                    // +0x1598, 0x802851D4
    int mUnk159C;                    // +0x159C, 0x80282BB8
    float mUnk15A0;                  // +0x15A0, 0x80282BBC
    atn::EfpFile mUnk15A4;           // +0x15A4, constructed at 0x80282BC0
    atn::EfpFile mUnk15B0;           // +0x15B0, constructed at 0x80282BC8
    atn::LH_Binary mUnk15BC;         // +0x15BC, constructed at 0x80282BD4
    float mUnk15C4;                  // +0x15C4, 0x80282BF4
    float mUnk15C8;                  // +0x15C8, 0x80282BFC
    float mUnk15CC;                  // +0x15CC, 0x80282C00
    float mUnk15D0;                  // +0x15D0, 0x80282C04
    atn::MindowsScopePtr mUnk15D4;   // +0x15D4, destroyed at 0x80282EEC
    int mDebugDisp;                  // +0x15D8, debug label "DebugDisp"
    // +0x15DC: tail padding or an unused member
};

#endif  // EM202SPIDERBASE_H
