#pragma once
#ifndef EM002_01BLACKSKELTON_H
#define EM002_01BLACKSKELTON_H

#include "EnemyTask.h"
#include "atn/EfpFile.h"
#include "std/vector.h"

// sizeof 0x14E0 (operator new before 0x805A56DC). Constructor 0x802476D0, destructor 0x80247748, vtable 0x80783E48.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
class Em002_01BlackSkelton : public EnemyTask {
public:
    // Reached only through a pointer or stored in a list; real types unknown.
    struct Unk14B8;
    struct Unk14C8;

    Em002_01BlackSkelton(atn::Task* parent, int charaId);

    virtual ~Em002_01BlackSkelton();                // slot 0  0x80247748
    virtual bool Query();                           // slot 1  0x802477FC
    virtual void LoopExecute();                     // slot 2  0x802478C4
    virtual void Draw();                            // slot 3  0x80247C08
    virtual void Damaged(AttackInfo& info, int a);  // slot 13 0x80247C1C
    virtual void DamagedSub(AttackInfo& info);      // slot 14 0x80247C60

    int mUnk14B0;               // +0x14B0, 0x80247834
    int mUnk14B4;               // +0x14B4, 0x80247838
    Unk14B8* mUnk14B8;          // +0x14B8, 0x802476FC
    std::vector<int> mUnk14BC;  // +0x14BC, destroyed at 0x802477BC, 4-byte elements
    Unk14C8* mUnk14C8;          // +0x14C8, 0x802488B8
    int mUnk14CC;               // +0x14CC, 0x8024770C
    atn::EfpFile mUnk14D0;      // +0x14D0, constructed at 0x80247710
    // +0x14DC: tail padding or an unused member
};

#endif  // EM002_01BLACKSKELTON_H
