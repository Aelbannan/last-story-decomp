#pragma once
#ifndef EM305VAMPIREMP_H
#define EM305VAMPIREMP_H

#include "Em305Vampire.h"

namespace gs {
struct NpcSetPoint;
}

// sizeof 0x1630 (operator new before 0x805A61A0). Constructor 0x802EC670, destructor 0x802EC950, vtable 0x80787568.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
class Em305VampireMp : public Em305Vampire {
public:
    Em305VampireMp(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~Em305VampireMp();                          // slot 0  0x802EC950
    virtual bool Query();                               // slot 1  0x802EC9A8
    virtual void LoopExecute();                         // slot 2  0x802ED3F0
    virtual void Draw();                                // slot 3  0x802EDB34
    virtual void Damaged(AttackInfo& info, int a);      // slot 13 0x802EDDA0
    virtual void DamagedSub(AttackInfo& info);          // slot 14 0x802EDED0
    virtual void vfunc61();                             // slot 61 0x802ED82C
    virtual void SetActionMode(int mode);               // slot 62 0x802EDA18
    virtual void vfunc63();                             // slot 63 0x802ED830
    virtual void vfunc64();                             // slot 64 0x802EE600
    virtual void GetSyncState(SyncState* state);        // slot 66 0x802EDFB0
    virtual void SetSyncState(const SyncState* state);  // slot 67 0x802EDFE4
    virtual void vfunc69();                             // slot 69 0x802EE20C

    const db::Skill* mUnk1608;  // +0x1608, 0x802ED2E0
    int mUnk160C;               // +0x160C, 0x802ED5DC
    int mUnk1610;               // +0x1610, 0x802ED5AC
    const db::Skill* mUnk1614;  // +0x1614, 0x802ED324
    int mUnk1618;               // +0x1618, 0x802ED5E0
    int mUnk161C;               // +0x161C, 0x802ED5B0
    const db::Skill* mUnk1620;  // +0x1620, 0x802ED368
    int mUnk1624;               // +0x1624, 0x802ED5E4
    int mUnk1628;               // +0x1628, 0x802ED5B4
    int mUnk162C;               // +0x162C, 0x802EC6DC
};

#endif  // EM305VAMPIREMP_H
