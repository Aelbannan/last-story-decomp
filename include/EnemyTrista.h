#pragma once
#ifndef ENEMYTRISTA_H
#define ENEMYTRISTA_H

#include "EnemyTask.h"
#include "atn/EfpFile.h"
#include "atn/LH_Binary.h"
#include "atn/MindowsScopePtr.h"
#include "atn/Vector3.h"
#include "atn/static_vector.h"

namespace gs {
struct NpcSetPoint;
}

// sizeof 0x15B8 (operator new before 0x805A5C8C). Constructor 0x8035BEA4, destructor 0x8035DE10, vtable 0x80789B88.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
class EnemyTrista : public EnemyTask {
public:
    // sizeof 0x0C, filled from a text file at 0x8035C424.
    struct Unk1544 {
        int mUnk00;    // +0x00, local flag number
        int mUnk04;    // +0x04, local flag number
        float mUnk08;  // +0x08
    };

    EnemyTrista(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~EnemyTrista();                               // slot 0  0x8035DE10
    virtual bool Query();                                 // slot 1  0x8035C0E4
    virtual void LoopExecute();                           // slot 2  0x8035C47C
    virtual void Damaged(AttackInfo& info, int a);        // slot 13 0x8035D7D4
    virtual void SetDead();                               // slot 15 0x8035DA0C
    virtual int GetOverrideAttackBonus(int a, const CharaTask* b) const;  // slot 40 0x8035D6B8

    atn::LH_Binary mUnk14B0;                  // +0x14B0, constructed at 0x8035BEE0
    int mUnk14B8;                             // +0x14B8, 0x8035BF00
    int mUnk14BC;                             // +0x14BC, 0x8035BF04
    int mUnk14C0;                             // +0x14C0, 0x8035BF08
    atn::Vector3 mUnk14C4;                    // +0x14C4, 0x8035D5F0
    int mUnk14D0;                             // +0x14D0, 0x8035BF0C
    int mUnk14D4;                             // +0x14D4, 0x8035BF10
    int mUnk14D8;                             // +0x14D8, 0x8035BF14
    int mUnk14DC;                             // +0x14DC, 0x8035BF18
    int mUnk14E0;                             // +0x14E0, 0x8035BF1C
    float mUnk14E4;                           // +0x14E4, 0x8035BF20
    const db::Skill* mUnk14E8;                // +0x14E8, 0x8035BF24
    const db::Skill* mUnk14EC;                // +0x14EC, 0x8035BF28
    const db::Skill* mUnk14F0;                // +0x14F0, 0x8035BF2C
    const db::Skill* mUnk14F4;                // +0x14F4, 0x8035BF30
    atn::EfpFile mUnk14F8;                    // +0x14F8, constructed at 0x8035BF34
    atn::EfpFile mUnk1504;                    // +0x1504, constructed at 0x8035BF3C
    atn::EfpFile mUnk1510;                    // +0x1510, constructed at 0x8035BF44
    int mUnk151C;                             // +0x151C, 0x8035BF64
    const db::Skill* mUnk1520[8];             // +0x1520, indexed at 0x8035C0B0; length up to the next known member
    atn::static_vector<Unk1544, 8> mUnk1540;  // +0x1540, count and items, 0x8035BF6C
    int mWaitFrame;                           // +0x15A4, debug label "WaitFrame"
    int mDamageSubtractWait;                  // +0x15A8, debug label "DamageSubtractWait"
    float mAttackChanceFrame;                 // +0x15AC, debug label "AttackChanceFrame"
    int mChaseCancelFrame;                    // +0x15B0, debug label "ChaseCancelFrame"
    atn::MindowsScopePtr mUnk15B4;            // +0x15B4, destroyed at 0x8035DE58
};

#endif  // ENEMYTRISTA_H
