#pragma once
#ifndef EM303KRAKENFOOT_H
#define EM303KRAKENFOOT_H

#include "EnemyTask.h"
#include "atn/EfpFile.h"
#include "atn/LH_Binary.h"
#include "atn/MindowsScopePtr.h"

namespace gs {
struct NpcSetPoint;
}

// sizeof 0x1510 (operator new before 0x805A5AB8). Constructor 0x802E211C, destructor 0x802E2270, vtable 0x80787160.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
class Em303KrakenFoot : public EnemyTask {
public:
    // Reached only through a pointer or stored in a list; real types unknown.
    struct Unk14E8;

    Em303KrakenFoot(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~Em303KrakenFoot();                     // slot 0  0x802E2270
    virtual bool Query();                           // slot 1  0x802E2470
    virtual void LoopExecute();                     // slot 2  0x802E289C
    virtual void Draw();                            // slot 3  0x802E2E84
    virtual void ControlMotion();                   // slot 7  0x802E5970
    virtual void Damaged(AttackInfo& info, int a);  // slot 13 0x802E2E88
    virtual void DamagedSub(AttackInfo& info);      // slot 14 0x802E2F24
    virtual void UpdateDamageSphere();              // slot 19 0x802E315C
    virtual void vfunc57();                         // slot 57 0x802E58C8

    atn::LH_Binary mUnk14B0;        // +0x14B0, constructed at 0x802E215C
    int mUnk14B8;                   // +0x14B8, 0x802E2180
    int mUnk14BC;                   // +0x14BC, 0x802E2184
    int mUnk14C0;                   // +0x14C0, 0x802E2188
    int mUnk14C4;                   // +0x14C4, 0x802E3BA8
    float mUnk14C8;                 // +0x14C8, 0x802E218C
    CharaTask* mUnk14CC;            // +0x14CC, 0x802E2190
    CharaTask* mUnk14D0;            // +0x14D0, 0x802E2194
    int mUnk14D4;                   // +0x14D4, 0x802E25EC
    const db::Skill* mUnk14D8;      // +0x14D8, 0x802E2198
    const db::Skill* mUnk14DC;      // +0x14DC, 0x802E219C
    int mUnk14E0;                   // +0x14E0, 0x802E21A0
    float mUnk14E4;                 // +0x14E4, 0x802E21A4
    Unk14E8* mUnk14E8;              // +0x14E8, 0x802E21A8
    int mUnk14EC;                   // +0x14EC, 0x802E21AC
    int mUnk14F0;                   // +0x14F0, 0x802E21B0
    int mUnk14F4;                   // +0x14F4, 0x802E21B4
    atn::EfpFile mUnk14F8;          // +0x14F8, constructed at 0x802E21B8
    EnemyTask* mUnk1504;            // +0x1504, 0x802E21C4; a subclass: its +0x14B8 is used
    atn::MindowsScopePtr mUnk1508;  // +0x1508, destroyed at 0x802E22B8
    int mDebugDisp;                 // +0x150C, debug label "DebugDisp"
};

#endif  // EM303KRAKENFOOT_H
