#pragma once
#ifndef EM303KRAKENFOOTMP_H
#define EM303KRAKENFOOTMP_H

#include "SpecialEnemyBase.h"
#include "atn/EfpFile.h"
#include "atn/LH_Binary.h"
#include "atn/MindowsScopePtr.h"

class Em302KrakenMp;

namespace gs {
struct NpcSetPoint;
}

// sizeof 0x1528 (operator new before 0x805A5B20). Constructor 0x802E59E0, destructor 0x802E84C8, vtable 0x80787290.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
class Em303KrakenFootMp : public SpecialEnemyBase {
public:
    Em303KrakenFootMp(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~Em303KrakenFootMp();                         // slot 0  0x802E84C8
    virtual bool Query();                                 // slot 1  0x802E5B38
    virtual void LoopExecute();                           // slot 2  0x802E5E94
    virtual void Draw();                                  // slot 3  0x802E61BC
    virtual void ControlMotion();                         // slot 7  0x802E82F0
    virtual void Damaged(AttackInfo& info, int a);        // slot 13 0x802E7120
    virtual void DamagedSub(AttackInfo& info);            // slot 14 0x802E71B0
    virtual void UpdateDamageSphere();                    // slot 19 0x802E7298
    virtual void StartAppear(const atn::Vector3& a, const atn::Vector3& b);  // slot 30 0x802E8354
    virtual void vfunc57();                               // slot 57 0x802E8250
    virtual void vfunc61();                               // slot 61 0x802E61D0
    virtual void SetActionMode(int mode);                 // slot 62 0x802E6228
    virtual void vfunc63();                               // slot 63 0x802E683C
    virtual void vfunc64();                               // slot 64 0x802E711C
    virtual void GetSyncState(SyncState* state);          // slot 66 0x802E8438
    virtual void SetSyncState(const SyncState* state);    // slot 67 0x802E8454

    void fn_802E5B30(Em302KrakenMp* kraken);  // 0x802E5B30, sets mUnk1504
    void fn_802E8084(int type);               // 0x802E8084, starts the death (0x802E177C)

    atn::LH_Binary mUnk14D4;        // +0x14D4, constructed at 0x802E5A1C
    int mUnk14DC;                   // +0x14DC, 0x802E5A3C
    int mUnk14E0;                   // +0x14E0, 0x802E5A40
    int mUnk14E4;                   // +0x14E4, 0x802E5A44
    int mUnk14E8;                   // +0x14E8, 0x802E7A54
    float mUnk14EC;                 // +0x14EC, 0x802E5A48
    int mUnk14F0;                   // +0x14F0, 0x802E5A4C
    CharaTask* mUnk14F4;            // +0x14F4, 0x802E5A50
    const db::Skill* mUnk14F8;      // +0x14F8, 0x802E5A54
    const db::Skill* mUnk14FC;      // +0x14FC, 0x802E5A58
    int mUnk1500;                   // +0x1500, 0x802E5A5C
    Em302KrakenMp* mUnk1504;        // +0x1504, set by 0x802E5B30
    bool mUnk1508;                  // +0x1508, 0x802E5A64
    int mUnk150C;                   // +0x150C, 0x802E5A68
    atn::EfpFile mUnk1510;          // +0x1510, constructed at 0x802E5A6C
    atn::MindowsScopePtr mUnk151C;  // +0x151C, destroyed at 0x802E8510
    int mDebugDisp;                 // +0x1520, debug label "DebugDisp"
    // +0x1524: tail padding or an unused member
};

#endif  // EM303KRAKENFOOTMP_H
