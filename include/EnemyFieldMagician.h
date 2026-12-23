#pragma once
#ifndef ENEMYFIELDMAGICIAN_H
#define ENEMYFIELDMAGICIAN_H

#include "EnemyTask.h"
#include "atn/ColliObject.h"
#include "atn/EffFile.h"
#include "atn/EfpFile.h"
#include "atn/LH_Binary.h"
#include "atn/static_vector.h"

namespace gs {
struct NpcSetPoint;
}

// sizeof 0x1668 (operator new before 0x805A60D0). Constructor 0x8032C52C, destructor 0x8032DDD0, vtable 0x80788D20.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
class EnemyFieldMagician : public EnemyTask {
public:
    // Reached only through a pointer or stored in a list; real types unknown.
    struct Unk1624;
    struct Unk1630;

    EnemyFieldMagician(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~EnemyFieldMagician();                  // slot 0  0x8032DDD0
    virtual bool Query();                           // slot 1  0x8032C850
    virtual void LoopExecute();                     // slot 2  0x8032CBFC
    virtual void Damaged(AttackInfo& info, int a);  // slot 13 0x8032D5EC
    virtual void DamagedSub(AttackInfo& info);      // slot 14 0x8032DAA0
    virtual bool IsEnableKyoro() const;             // slot 47 0x8032DDC8

    atn::ColliObject mUnk14B0[2];              // +0x14B0, array built at 0x8032C574
    atn::EfpFile mUnk15C0[4];                  // +0x15C0, array built at 0x8032C594
    atn::EfpFile mUnk15F0;                     // +0x15F0, constructed at 0x8032C59C
    atn::EffFile mUnk15FC;                     // +0x15FC, constructed at 0x8032C5A4
    int mUnk1608;                              // +0x1608, 0x8032C5B0
    int mUnk160C;                              // +0x160C, 0x8032C5B8
    int mUnk1610;                              // +0x1610, 0x8032C5BC
    int mUnk1614;                              // +0x1614, 0x8032C5C0
    int mUnk1618;                              // +0x1618, 0x8032C5C4
    atn::LH_Binary mUnk161C;                   // +0x161C, constructed at 0x8032C5C8
    Unk1624* mUnk1624;                         // +0x1624, 0x8032C5F0
    int mUnk1628;                              // +0x1628, 0x8032C5F8
    atn::static_vector<Unk1630*, 8> mUnk162C;  // +0x162C, count and items, 0x8032C5FC; capacity up to the next known member
    int mUnk1650;                              // +0x1650, 0x8032C600
    int mUnk1654;                              // +0x1654, 0x8032C604
    int mUnk1658;                              // +0x1658, 0x8032C608
    int mUnk165C;                              // +0x165C, 0x8032C60C
    int mUnk1660;                              // +0x1660, 0x8032C610
    // +0x1664: tail padding or an unused member
};

#endif  // ENEMYFIELDMAGICIAN_H
