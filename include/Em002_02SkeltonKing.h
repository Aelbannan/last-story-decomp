#pragma once
#ifndef EM002_02SKELTONKING_H
#define EM002_02SKELTONKING_H

#include "EnemyTask.h"
#include "atn/ColliSphere.h"

namespace gs {
struct NpcSetPoint;
}

// sizeof 0x1508 (operator new before 0x805A6104). Constructor 0x80248E88, destructor 0x80249F98, vtable 0x80783F78.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
class Em002_02SkeltonKing : public EnemyTask {
public:
    Em002_02SkeltonKing(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~Em002_02SkeltonKing();                 // slot 0  0x80249F98
    virtual bool Query();                           // slot 1  0x80248F08
    virtual void LoopExecute();                     // slot 2  0x80249004
    virtual void UpdateCollision();                 // slot 6  0x80249D40
    virtual void Damaged(AttackInfo& info, int a);  // slot 13 0x80249C14

    atn::ColliSphere mUnk14B0;  // +0x14B0, constructed at 0x80248EC0
    CharaTask* mUnk14FC;        // +0x14FC, 0x80248ED0
    int mUnk1500;               // +0x1500, 0x80248EE4
    int mUnk1504;               // +0x1504, 0x80248EE8
};

#endif  // EM002_02SKELTONKING_H
