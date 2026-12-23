#pragma once
#ifndef EM308INVERTCRAB_H
#define EM308INVERTCRAB_H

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

// sizeof 0x15D8 (operator new before 0x805A5918). Constructor 0x802F1524, destructor 0x802F18E0, vtable 0x80787938.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
class Em308InvertCrab : public EnemyTask {
public:
    // Reached only through a pointer or stored in a list; real types unknown.
    struct Unk1560;
    struct Unk1570;

    Em308InvertCrab(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~Em308InvertCrab();                           // slot 0  0x802F18E0
    virtual bool Query();                                 // slot 1  0x802F1A2C
    virtual void LoopExecute();                           // slot 2  0x802F2294
    virtual void Draw();                                  // slot 3  0x802F2AF4
    virtual void UpdateCollision();                       // slot 6  0x802F2AF8
    virtual void Damaged(AttackInfo& info, int a);        // slot 13 0x802F2D1C
    virtual void DamagedSub(AttackInfo& info);            // slot 14 0x802F2FA4
    virtual float vfunc22();                              // slot 22 0x802F6E5C
    virtual int GetAttackedSpecialType(CharaTask* attacker);  // slot 24 0x802F3394
    virtual void StartAttackedSpecialType(int type, CharaTask* attacker);  // slot 25 0x802F339C
    virtual void StartAppear(const atn::Vector3& a, const atn::Vector3& b);  // slot 30 0x802F31D4
    virtual float GetConditionEffScale() const;           // slot 34 0x802F6E54
    virtual void vfunc57();                               // slot 57 0x802F59D8

    int mUnk14B0;                    // +0x14B0, 0x802F155C
    unsigned char mUnk14B4[0x20];    // +0x14B4, unknown; +0x14B4: address passed to sprintf at 0x802F2148
    atn::SoundHandle mUnk14D4;       // +0x14D4, constructed at 0x802F1560
    atn::EfpFile mUnk14D8;           // +0x14D8, constructed at 0x802F1568
    int mUnk14E4;                    // +0x14E4, 0x802F157C
    float mUnk14E8;                  // +0x14E8, 0x802F1580
    const db::Skill* mUnk14EC;       // +0x14EC, 0x802F1838
    float mUnk14F0;                  // +0x14F0, 0x802F1584
    unsigned char mUnk14F4[0x20];    // +0x14F4, unknown; +0x14F4: address passed to sprintf at 0x802F2114
    atn::SoundHandle mUnk1514;       // +0x1514, constructed at 0x802F1588
    atn::EfpFile mUnk1518;           // +0x1518, constructed at 0x802F1590
    float mUnk1524;                  // +0x1524, 0x802F15A8
    const db::Skill* mUnk1528;       // +0x1528, 0x802F182C
    float mUnk152C;                  // +0x152C, 0x802F15AC
    int mUnk1530;                    // +0x1530, 0x802F6548
    int mUnk1534;                    // +0x1534, 0x802F15B0
    float mUnk1538;                  // +0x1538, 0x802F15B4
    float mUnk153C;                  // +0x153C, 0x802F15B8
    atn::Vector3 mUnk1540;           // +0x1540, 0x802F332C
    unsigned char mUnk154C[0x4];     // +0x154C, unknown
    const db::Skill* mUnk1550;       // +0x1550, 0x802F1848
    int mUnk1554;                    // +0x1554, 0x802F15BC
    int mUnk1558;                    // +0x1558, 0x802F1FC4
    float mUnk155C;                  // +0x155C, 0x802F1FEC
    Unk1560* mUnk1560;               // +0x1560, 0x802F6A78
    atn::Vector3 mUnk1564;           // +0x1564, 0x802F6D48
    std::vector<Unk1570*> mUnk1570;  // +0x1570, destroyed at 0x802F1994
    unsigned int mUnk157C;           // +0x157C, 0x802F15CC, bit flags
    CharaTask* mUnk1580;             // +0x1580, 0x802F15D0
    int mUnk1584;                    // +0x1584, 0x802F15D4
    int mUnk1588;                    // +0x1588, 0x802F654C
    int mUnk158C;                    // +0x158C, 0x802F15D8
    int mUnk1590;                    // +0x1590, 0x802F15DC
    int mUnk1594;                    // +0x1594, 0x802F15E0
    int mUnk1598;                    // +0x1598, 0x802F15E4
    int mUnk159C;                    // +0x159C, 0x802F15E8
    int mUnk15A0;                    // +0x15A0, 0x802F15EC
    int mUnk15A4;                    // +0x15A4, 0x802F3D58
    int mUnk15A8;                    // +0x15A8, 0x802F1854
    atn::EfpFile mUnk15AC;           // +0x15AC, constructed at 0x802F15F0
    atn::EffFile mUnk15B8;           // +0x15B8, constructed at 0x802F15F8
    atn::LH_Binary mUnk15C4;         // +0x15C4, constructed at 0x802F1604
    atn::MindowsScopePtr mUnk15CC;   // +0x15CC, destroyed at 0x802F1928
    int mDebugDisp;                  // +0x15D0, debug label "DebugDisp"
    // +0x15D4: tail padding or an unused member
};

#endif  // EM308INVERTCRAB_H
