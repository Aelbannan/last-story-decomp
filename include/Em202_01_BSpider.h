#pragma once
#ifndef EM202_01_BSPIDER_H
#define EM202_01_BSPIDER_H

#include "EnemyTask.h"
#include "atn/Color.h"
#include "atn/EffFile.h"
#include "atn/EfpFile.h"
#include "atn/SoundHandle.h"

// sizeof 0x1540 (operator new before 0x805A560C). Constructor 0x8026FC0C, destructor 0x8026FDD0, vtable 0x80784F48.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
class Em202_01_BSpider : public EnemyTask {
public:
    Em202_01_BSpider(atn::Task* parent, int charaId);

    virtual ~Em202_01_BSpider();                    // slot 0  0x8026FDD0
    virtual bool Query();                           // slot 1  0x8026FECC
    virtual void LoopExecute();                     // slot 2  0x8026FFE4
    virtual void Draw();                            // slot 3  0x80270500
    virtual void Damaged(AttackInfo& info, int a);  // slot 13 0x80270774
    virtual void DamagedSub(AttackInfo& info);      // slot 14 0x802709E0
    virtual void StartGuarded(int a);               // slot 29 0x80271074
    virtual void vfunc57();                         // slot 57 0x80271654

    void fn_80270B8C();                            // moves the spider
    void fn_80271104();                            // mode 10, needle
    static void GetPartyCenter(atn::Vector3& position);
    void fn_802714B0();                            // mode 11, turn
    void fn_8027179C(CharaTask* target);           // starts mode 6
    void fn_80271AA4(CharaTask* target);           // starts mode 8
    void fn_80271DAC(CharaTask* target);           // starts mode 10
    void fn_802721A0();                            // starts mode 12, moves to a point
    int fn_8027232C(CharaTask* target, int mode);  // starts mode 11 unless the target is in front; returns whether
    void fn_80272660();                            // starts mode 2, dead

    // Always inlined; the names are descriptive.
    bool IsGuardDisabled() const;
    float GetDistance(const CharaTask* target) const;
    void ResetAction();
    void StopEffects();
    void StartWait();
    void StartStun();

    CharaTask* mUnk14B0;          // +0x14B0, 0x8026FC44
    int mUnk14B4;                 // +0x14B4, frames in the current action
    int mUnk14B8;                 // +0x14B8, 0x8026FC4C
    int mUnk14BC;                 // +0x14BC, index of the point it moves to
    int mUnk14C0;                 // +0x14C0, 0x8026FC54
    int mUnk14C4;                 // +0x14C4, frames of the needle charge
    int mUnk14C8;                 // +0x14C8, attacks since the last move to a point
    unsigned char mUnk14CC[0x4];  // +0x14CC, unknown
    int mUnk14D0;                 // +0x14D0, state of the needle attack
    unsigned char mUnk14D4[0x4];  // +0x14D4, unknown
    int mUnk14D8;                 // +0x14D8, action after the turn
    int mUnk14DC;                 // +0x14DC, progress of the turn
    float mUnk14E0;               // +0x14E0, rotation at the start of the turn
    float mUnk14E4;               // +0x14E4, rotation at the end of the turn
    CharaTask* mUnk14E8;          // +0x14E8, target of the turn
    int mUnk14EC;                 // +0x14EC, 0x8026FC6C
    atn::Color mUnk14F0;          // +0x14F0, color of the body
    atn::EffFile mUnk1500;        // +0x1500, constructed at 0x8026FC80
    atn::EfpFile mUnk150C;        // +0x150C, constructed at 0x8026FC88
    atn::EfpFile mUnk1518;        // +0x1518, constructed at 0x8026FC90
    atn::EfpFile mUnk1524;        // +0x1524, constructed at 0x8026FC98
    atn::EfpFile mUnk1530;        // +0x1530, constructed at 0x8026FCA0
    atn::SoundHandle mUnk153C;    // +0x153C, constructed at 0x8026FCA8
};

#endif  // EM202_01_BSPIDER_H
