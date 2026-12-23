#pragma once
#ifndef ENEMYLIZERDBLADE_H
#define ENEMYLIZERDBLADE_H

#include "EnemyTask.h"
#include "atn/LH_Binary.h"
#include "atn/Vector3.h"

namespace gs {
struct NpcSetPoint;
}

// sizeof 0x14F8 (operator new before 0x805A61D4). Constructor 0x803335C4, destructor 0x80334ACC, vtable 0x80788FC0.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
class EnemyLizerdBlade : public EnemyTask {
public:
    EnemyLizerdBlade(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~EnemyLizerdBlade();                    // slot 0  0x80334ACC
    virtual bool Query();                           // slot 1  0x8033385C
    virtual void LoopExecute();                     // slot 2  0x80333A6C
    virtual void ControlMotion();                   // slot 7  0x803349D8
    virtual void Damaged(AttackInfo& info, int a);  // slot 13 0x803349EC
    virtual void DamagedSub(AttackInfo& info);      // slot 14 0x80334A64
    virtual bool IsEnableKyoro() const;             // slot 47 0x80334AB0

    atn::LH_Binary mUnk14B0;  // +0x14B0, constructed at 0x803335FC
    int mUnk14B8;             // +0x14B8, 0x8033363C
    int mUnk14BC;             // +0x14BC, 0x80333640
    int mUnk14C0;             // +0x14C0, 0x80333628
    int mUnk14C4;             // +0x14C4, 0x80333630
    int mUnk14C8;             // +0x14C8, 0x80333644
    int mUnk14CC;             // +0x14CC, 0x80333634
    int mUnk14D0;             // +0x14D0, 0x80333648
    float mUnk14D4;           // +0x14D4, 0x80334060
    CharaTask* mUnk14D8;      // +0x14D8, 0x8033364C
    atn::Vector3 mUnk14DC;    // +0x14DC, 0x80334774
    atn::Vector3 mUnk14E8;    // +0x14E8, 0x803347D8
    // +0x14F4: tail padding or an unused member
};

#endif  // ENEMYLIZERDBLADE_H
