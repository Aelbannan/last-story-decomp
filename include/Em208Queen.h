#pragma once
#ifndef EM208QUEEN_H
#define EM208QUEEN_H

#include "EnemyTask.h"
#include "atn/Matrix3x4.h"
#include "atn/MindowsScopePtr.h"
#include "atn/Vector3.h"

namespace atn {
class D2A_Task;
}  // namespace atn

// sizeof 0x1558 (operator new before 0x805A5848). Constructor 0x802C7BE4, destructor 0x802C7CBC, vtable 0x80786860.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
class Em208Queen : public EnemyTask {
public:
    // Reached only through a pointer or stored in a list; real types unknown.
    struct Unk14D8;

    Em208Queen(atn::Task* parent, int charaId);

    virtual ~Em208Queen();                                // slot 0  0x802C7CBC
    virtual bool Query();                                 // slot 1  0x802C7D3C
    virtual void LoopExecute();                           // slot 2  0x802C7F10
    virtual void Draw();                                  // slot 3  0x802C85B0
    virtual void UpdateCollision();                       // slot 6  0x802C9388
    virtual void ControlMotion();                         // slot 7  0x802C9750
    virtual void Damaged(AttackInfo& info, int a);        // slot 13 0x802C881C
    virtual void DamagedSub(AttackInfo& info);            // slot 14 0x802C8930
    virtual void InitDamageSphere();                      // slot 18 0x802C8A68
    virtual void UpdateDamageSphere();                    // slot 19 0x802C92D4
    virtual atn::Vector3 GetTargetPosition(int a) const;  // slot 23 0x802CCAAC
    virtual void vfunc57();                               // slot 57 0x802CC0F4

    CharaTask* mUnk14B0;            // +0x14B0, 0x802C7F64
    int mUnk14B4;                   // +0x14B4, 0x802C7F60
    int mUnk14B8;                   // +0x14B8, 0x802C7C34
    int mUnk14BC;                   // +0x14BC, 0x802C7C3C
    int mUnk14C0;                   // +0x14C0, 0x802C7C40
    int mUnk14C4;                   // +0x14C4, 0x802C7C44
    int mUnk14C8;                   // +0x14C8, 0x802C7C48
    float mNowHungryRate;           // +0x14CC, debug label "NowHungryRate"
    CharaTask* mUnk14D0;            // +0x14D0, 0x802C7C50
    int mUnk14D4;                   // +0x14D4, 0x802C7C54
    Unk14D8* mUnk14D8;              // +0x14D8, 0x802C7C58
    atn::Matrix3x4 mUnk14DC;        // +0x14DC, copied at 0x802C8434
    int mUnk150C;                   // +0x150C, 0x802C7C5C
    int mUnk1510;                   // +0x1510, 0x802C7C60
    int mUnk1514;                   // +0x1514, 0x802C7C64
    int mUnk1518;                   // +0x1518, 0x802CC520
    atn::Vector3 mUnk151C;          // +0x151C, 0x802CC048
    int mUnk1528;                   // +0x1528, 0x802C7C68
    int mUnk152C;                   // +0x152C, 0x802C7C6C
    atn::Vector3 mUnk1530;          // +0x1530, 0x802CA594
    int mUnk153C;                   // +0x153C, 0x802C7C7C
    atn::D2A_Task* mUnk1540;        // +0x1540, 0x802C7C98
    int mUnk1544;                   // +0x1544, 0x802C87F0
    atn::MindowsScopePtr mUnk1548;  // +0x1548, destroyed at 0x802C7D00
    int mDebugDisp;                 // +0x154C, debug label "DebugDisp"
    float mHungryJump;              // +0x1550, debug label "Hungry_Jump"
    float mHungryTackle;            // +0x1554, debug label "Hungry_Tackle"
};

#endif  // EM208QUEEN_H
