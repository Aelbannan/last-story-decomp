#pragma once
#ifndef ENEMYSEALIZERD_H
#define ENEMYSEALIZERD_H

#include "EnemyTask.h"
#include "atn/LH_Binary.h"
#include "atn/Vector3.h"

namespace gs {
struct NpcSetPoint;
}

// sizeof 0x14F8 (operator new before 0x805A6138). Constructor 0x803545E0, destructor 0x8035598C, vtable 0x807896B8.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
class EnemySeaLizerd : public EnemyTask {
public:
    EnemySeaLizerd(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~EnemySeaLizerd();                      // slot 0  0x8035598C
    virtual bool Query();                           // slot 1  0x80354874
    virtual void LoopExecute();                     // slot 2  0x80354AA4
    virtual void vfunc8();                          // slot 8  0x80355760
    virtual void Damaged(AttackInfo& info, int a);  // slot 13 0x8035586C
    virtual void DamagedSub(AttackInfo& info);      // slot 14 0x803558C8
    virtual bool IsEnableKyoro() const;             // slot 47 0x80355938
    virtual bool vfunc55();                         // slot 55 0x80355954

    atn::LH_Binary mUnk14B0;  // +0x14B0, constructed at 0x80354618
    int mUnk14B8;             // +0x14B8, 0x8035465C
    int mUnk14BC;             // +0x14BC, 0x80354644
    CharaTask* mUnk14C0;      // +0x14C0, 0x80354660
    int mUnk14C4;             // +0x14C4, 0x80354664
    int mUnk14C8;             // +0x14C8, 0x8035464C
    int mUnk14CC;             // +0x14CC, 0x80354668
    int mUnk14D0;             // +0x14D0, 0x8035466C
    int mUnk14D4;             // +0x14D4, 0x80354670
    atn::Vector3 mUnk14D8;    // +0x14D8, 0x803554B0
    atn::Vector3 mUnk14E4;    // +0x14E4, 0x80355428
    int mUnk14F0;             // +0x14F0, 0x80354674
    // +0x14F4: tail padding or an unused member
};

#endif  // ENEMYSEALIZERD_H
