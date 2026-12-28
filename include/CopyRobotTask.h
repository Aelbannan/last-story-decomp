#pragma once
#ifndef COPYROBOTTASK_H
#define COPYROBOTTASK_H

#include "EnemyTask.h"
#include "atn/EfpFile.h"
#include "atn/LH_MotionSet.h"

namespace gs {
struct NpcSetPoint;
}  // namespace gs

// sizeof 0x14E0. Constructor 0x801CC0AC, destructor 0x801CC3AC, vtable 0x807824D8.
// A member typed int that is only cleared or tested may be a pointer or a flag; addresses name one access.
// The names of the members are descriptive, unless a comment says something else.
class CopyRobotTask : public EnemyTask {
public:
    CopyRobotTask(atn::Task* parent, const gs::NpcSetPoint* point);
    virtual ~CopyRobotTask();                       // slot 0, 0x801CC3AC
    virtual bool Query();                           // slot 1, 0x801CC460
    virtual void LoopExecute();                     // slot 2, 0x801CC4F4
    virtual void Draw();                            // slot 3, 0x801CCC8C
    virtual void Damaged(AttackInfo& info, int a);  // slot 13, 0x801CCCFC

    void SetCopyMode(int mode);  // 0x801CCD00, name descriptive: stores mCopyMode and starts its effect

    int mCopyMode;                      // +0x14B0, 0x801CC1C4: what it copies: mCopyChara or mDoppelGanger
    CharaTask* mCopyChara;              // +0x14B4, the character it copies (0x802511C4)
    EnemyTask* mDoppelGanger;           // +0x14B8, the Em005DoppelGanger (0x80251734)
    atn::EfpFile mUnk14BC;              // +0x14BC, constructed at 0x801CC1D0
    atn::EfpFile mUnk14C8;              // +0x14C8, constructed at 0x801CC1D8
    atn::LH_MotionSet mExtraMotionSet;  // +0x14D4, constructed at 0x801CC1E4
};

#endif  // COPYROBOTTASK_H
