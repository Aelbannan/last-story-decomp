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
        int mUnk00;    // +0x00, local flag, set when the event starts
        int mUnk04;    // +0x04, local flag, set when the player missed the event (0x8035C540)
        float mUnk08;  // +0x08, rate of the HP at which the event starts
    };

    EnemyTrista(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~EnemyTrista();                               // slot 0  0x8035DE10
    virtual bool Query();                                 // slot 1  0x8035C0E4
    virtual void LoopExecute();                           // slot 2  0x8035C47C
    virtual void Damaged(AttackInfo& info, int a);        // slot 13 0x8035D7D4
    virtual void SetDead();                               // slot 15 0x8035DA0C
    virtual int GetOverrideAttackBonus(int a, const CharaTask* b) const;  // slot 40 0x8035D6B8

    void fn_8035C1B4();                       // reads mUnk14B0
    void fn_8035C8CC();                       // waits and chooses the next action
    void fn_8035CE58();                       // starts the normal attack
    void fn_8035CF78();                       // action 7, attack
    void fn_8035D294();                       // action 8, high jump attack
    bool fn_8035D4E0(const AttackInfo& info);  // calculates mUnk14C4, the position after a knock back
    bool fn_8035DA94();                       // does the attack of the target start an event
    void fn_8035DC58(int enable, float time);  // changes mUnk14E0 with its effects

    // Inlined; the names are descriptive.
    void SetAction(int mode, int timer);
    void EndCamera(GameCamera* camera);
    void StartEvent();
    // The order of the temporaries in 0x8035DC58 shows this inline function; the name is descriptive.
    void PlayEfpOnModel(const atn::EfpFile& efp);
    bool IsHighJumpAttack() const;
    bool IsInvalidSkill(const db::Skill* skill);
    void KeepEventHp();

    atn::LH_Binary mUnk14B0;                  // +0x14B0, constructed at 0x8035BEE0
    int mUnk14B8;                             // +0x14B8, frames in the action
    int mUnk14BC;                             // +0x14BC, step to the side or forwards; never set in this file
    int mUnk14C0;                             // +0x14C0, use ControlShingan next
    atn::Vector3 mUnk14C4;                    // +0x14C4, 0x8035D5F0
    int mUnk14D0;                             // +0x14D0, index of the running event, or -1
    int mUnk14D4;                             // +0x14D4, index of the last finished event, or -1
    int mUnk14D8;                             // +0x14D8, the camera follows the high jump attack
    int mUnk14DC;                             // +0x14DC, 0x8035BF18
    int mUnk14E0;                             // +0x14E0, attacks are avoided while it is set (ControlShingan)
    float mUnk14E4;                           // +0x14E4, frames left of mUnk14E0
    const db::Skill* mUnk14E8;                // +0x14E8, "NormalAttackID"
    const db::Skill* mUnk14EC;                // +0x14EC, "GuardCounterID"
    const db::Skill* mUnk14F0;                // +0x14F0, "HighJumpAttackID"
    const db::Skill* mUnk14F4;                // +0x14F4, "EventDamageSkillID"
    atn::EfpFile mUnk14F8;                    // +0x14F8, constructed at 0x8035BF34
    atn::EfpFile mUnk1504;                    // +0x1504, constructed at 0x8035BF3C
    atn::EfpFile mUnk1510;                    // +0x1510, constructed at 0x8035BF44
    atn::static_vector<const db::Skill*, 8> mUnk151C;  // +0x151C, skills that cannot hit while mUnk14E0 is set
    atn::static_vector<Unk1544, 8> mUnk1540;  // +0x1540, count and items, 0x8035BF6C
    int mWaitFrame;                           // +0x15A4, debug label "WaitFrame"
    int mDamageSubtractWait;                  // +0x15A8, debug label "DamageSubtractWait"
    float mAttackChanceFrame;                 // +0x15AC, debug label "AttackChanceFrame"
    int mChaseCancelFrame;                    // +0x15B0, debug label "ChaseCancelFrame"
    atn::MindowsScopePtr mUnk15B4;            // +0x15B4, destroyed at 0x8035DE58
};

#endif  // ENEMYTRISTA_H
