#pragma once
#ifndef EM201ZANGURG_H
#define EM201ZANGURG_H

#include "EnemyTask.h"
#include "atn/EfpFile.h"
#include "atn/LH_Binary.h"
#include "atn/MindowsScopePtr.h"
#include "atn/Vector3.h"

namespace gs {
struct NpcSetPoint;
}

// sizeof 0x1710 (operator new before 0x805A5640). Constructor 0x80262938, destructor 0x80262C40, vtable 0x80784BF8.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
class Em201ZanGurg : public EnemyTask {
public:
    Em201ZanGurg(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~Em201ZanGurg();                        // slot 0  0x80262C40
    virtual bool Query();                           // slot 1  0x80262CF8
    virtual void LoopExecute();                     // slot 2  0x80262FB4
    virtual void Draw();                            // slot 3  0x8026357C
    virtual void Damaged(AttackInfo& info, int a);  // slot 13 0x80263580
    virtual void DamagedSub(AttackInfo& info);      // slot 14 0x802639C8

    atn::LH_Binary mUnk14B0;        // +0x14B0, constructed at 0x8026296C
    CharaTask* mUnk14B8;            // +0x14B8, 0x8026298C
    int mUnk14BC;                   // +0x14BC, 0x80262990
    int mUnk14C0;                   // +0x14C0, 0x80262994
    int mUnk14C4;                   // +0x14C4, 0x80262998
    int mUnk14C8;                   // +0x14C8, 0x8026299C
    unsigned char mUnk14CC[0x200];  // +0x14CC, unknown
    int mUnk16CC;                   // +0x16CC, 0x802629A0
    int mUnk16D0;                   // +0x16D0, 0x802629A4
    int mUnk16D4;                   // +0x16D4, 0x802629A8
    int mUnk16D8;                   // +0x16D8, 0x802629AC
    int mUnk16DC;                   // +0x16DC, 0x80262BE0
    int mUnk16E0;                   // +0x16E0, 0x80262E14
    int mUnk16E4;                   // +0x16E4, 0x80262BE4
    int mUnk16E8;                   // +0x16E8, 0x80263050
    atn::Vector3 mUnk16EC;          // +0x16EC, 0x80264880
    atn::EfpFile mUnk16F8;          // +0x16F8, constructed at 0x802629B0
    atn::MindowsScopePtr mUnk1704;  // +0x1704, destroyed at 0x80262C88
    int mUnk1708;                   // +0x1708, 0x802629C4, possibly the folder returned by CreateFolder
    // +0x170C: tail padding or an unused member
};

#endif  // EM201ZANGURG_H
