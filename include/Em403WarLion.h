#pragma once
#ifndef EM403WARLION_H
#define EM403WARLION_H

#include "EnemyTask.h"
#include "atn/EfpFile.h"
#include "atn/MindowsScopePtr.h"
#include "atn/Vector3.h"
#include "std/vector.h"

// sizeof 0x1610 (operator new before 0x805A57E0). Constructor 0x80322C68, destructor 0x80322E10, vtable 0x80788BD0.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
class Em403WarLion : public EnemyTask {
public:
    // Reached only through a pointer or stored in a list; real types unknown.
    struct Unk1544;
    struct Unk1550;
    struct Unk155C;
    struct Unk1568;

    Em403WarLion(atn::Task* parent, int charaId);

    virtual ~Em403WarLion();                             // slot 0  0x80322E10
    virtual bool Query();                                // slot 1  0x80322F74
    virtual void LoopExecute();                          // slot 2  0x80323690
    virtual void Draw();                                 // slot 3  0x80323C6C
    virtual void UpdateCollision();                      // slot 6  0x80325BA0
    virtual void ControlMotion();                        // slot 7  0x803252E0
    virtual void Damaged(AttackInfo& info, int a);       // slot 13 0x80323CDC
    virtual void DamagedSub(AttackInfo& info);           // slot 14 0x80323E50
    virtual void InitDamageSphere();                     // slot 18 0x80325F2C
    virtual void UpdateDamageSphere();                   // slot 19 0x80326798
    virtual float GetConditionEffScale() const;          // slot 34 0x8032C524
    virtual atn::Vector3 GetConditionEffOffset() const;  // slot 35 0x8032418C
    virtual bool vfunc55();                              // slot 55 0x8032C4F8
    virtual void vfunc57();                              // slot 57 0x80329E34

    float mUnk14B0;                 // +0x14B0, 0x80322C90
    float mUnk14B4;                 // +0x14B4, 0x80322CA0
    float mUnk14B8;                 // +0x14B8, 0x80322CA4
    CharaTask* mUnk14BC;            // +0x14BC, 0x80322CA8
    int mUnk14C0;                   // +0x14C0, 0x80322CAC
    int mUnk14C4;                   // +0x14C4, 0x80322CB0
    int mUnk14C8;                   // +0x14C8, 0x80322CB4
    int mUnk14CC;                   // +0x14CC, 0x80322CB8
    int mUnk14D0;                   // +0x14D0, 0x80322CBC
    int mUnk14D4;                   // +0x14D4, 0x80322CC0
    unsigned char mUnk14D8[0x4];    // +0x14D8, unknown
    atn::Vector3 mUnk14DC;          // +0x14DC, 0x80328AE0
    atn::Vector3 mUnk14E8;          // +0x14E8, 0x80328B3C
    int mUnk14F4;                   // +0x14F4, 0x80322CDC
    int mUnk14F8;                   // +0x14F8, 0x8032384C
    int mUnk14FC;                   // +0x14FC, 0x803237D8
    atn::Vector3 mUnk1500;          // +0x1500, 0x80326A18
    atn::Vector3 mUnk150C;          // +0x150C, 0x80327988
    atn::Vector3 mUnk1518;          // +0x1518, 0x8032794C
    int mUnk1524;                   // +0x1524, 0x80322CE0
    float mUnk1528;                 // +0x1528, 0x80322CE4
    atn::Vector3 mUnk152C;          // +0x152C, 0x80322DC0
    atn::Vector3 mUnk1538;          // +0x1538, 0x80322DD0
    std::vector<Unk1544> mUnk1544;  // +0x1544, destroyed at 0x80322F34, element type unknown (stride 0x10)
    std::vector<Unk1550> mUnk1550;  // +0x1550, destroyed at 0x80322F08, element type unknown (stride 0x10)
    std::vector<Unk155C> mUnk155C;  // +0x155C, destroyed at 0x80322EDC, element type unknown (stride 0x10)
    std::vector<Unk1568> mUnk1568;  // +0x1568, destroyed at 0x80322EB0, element type unknown (stride 0x4)
    atn::Vector3 mUnk1574;          // +0x1574, 0x80327B18
    atn::Vector3 mUnk1580;          // +0x1580, 0x80327B34
    unsigned char mUnk158C[0xC];    // +0x158C, unknown
    CharaTask* mUnk1598;            // +0x1598, 0x80322D18
    unsigned char mUnk159C[0x30];   // +0x159C, unknown; +0x159C: address passed to fn_8008CD1C at 0x80323BC4
    int mUnk15CC;                   // +0x15CC, 0x80322D1C
    int mUnk15D0;                   // +0x15D0, 0x80322D20
    int mUnk15D4;                   // +0x15D4, 0x80322D24
    int mUnk15D8;                   // +0x15D8, 0x80322D28
    int mUnk15DC;                   // +0x15DC, 0x80322D2C
    int mUnk15E0;                   // +0x15E0, 0x80322D30
    int mUnk15E4;                   // +0x15E4, 0x80322D34
    int mUnk15E8;                   // +0x15E8, 0x80322D38
    int mUnk15EC;                   // +0x15EC, 0x80322D3C
    int mUnk15F0;                   // +0x15F0, 0x80322D40
    int mUnk15F4;                   // +0x15F4, 0x80322D44
    int mUnk15F8;                   // +0x15F8, 0x80323860
    atn::EfpFile mUnk15FC;          // +0x15FC, constructed at 0x80322D48
    atn::MindowsScopePtr mUnk1608;  // +0x1608, destroyed at 0x80322E58
    int mUnk160C;                   // +0x160C, 0x80322D84, possibly the folder returned by CreateFolder
};

#endif  // EM403WARLION_H
