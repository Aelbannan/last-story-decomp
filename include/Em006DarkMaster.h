#pragma once
#ifndef EM006DARKMASTER_H
#define EM006DARKMASTER_H

#include "SpecialEnemyBase.h"
#include "atn/EfpFile.h"
#include "atn/Vector3.h"
#include "atn/static_vector.h"

namespace gs {
struct NpcSetPoint;
}

// sizeof 0x1518 (operator new before 0x805A5BBC). Constructor 0x8025457C, destructor 0x80254648, vtable 0x807844E8.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
class Em006DarkMaster : public SpecialEnemyBase {
public:
    Em006DarkMaster(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~Em006DarkMaster();                 // slot 0  0x80254648
    virtual bool Query();                       // slot 1  0x802546CC
    virtual void LoopExecute();                 // slot 2  0x802548C8
    virtual void Draw();                        // slot 3  0x80254B94
    virtual void DamagedSub(AttackInfo& info);  // slot 14 0x80254C9C
    virtual void vfunc61();                     // slot 61 0x80254F24
    virtual void SetActionMode(int mode);       // slot 62 0x80254F6C
    virtual void vfunc63();                     // slot 63 0x80255224
    virtual void vfunc64();                     // slot 64 0x80255458
    virtual bool vfunc65(AttackInfo& info);     // slot 65 0x80254B98

    int mUnk14D4;                                // +0x14D4, 0x802545B0
    atn::static_vector<EnemyTask*, 8> mUnk14D8;  // +0x14D8, count and items, 0x802545B4; capacity up to the next known member
    atn::Vector3 mUnk14FC;                       // +0x14FC, 0x8025517C
    atn::EfpFile mUnk1508;                       // +0x1508, constructed at 0x802545B8
    // +0x1514: tail padding or an unused member
};

#endif  // EM006DARKMASTER_H
