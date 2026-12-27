#pragma once
#ifndef EM202SPIDERBASE_H
#define EM202SPIDERBASE_H

#include "EnemyTask.h"
#include "GameScene.h"
#include "atn/Color.h"
#include "atn/EfpFile.h"
#include "atn/LH_Binary.h"
#include "atn/MindowsScopePtr.h"
#include "atn/SoundHandle.h"
#include "atn/Vector3.h"
#include "std/vector.h"

namespace gs {
struct NpcSetPoint;
}

// sizeof 0x15E0 (operator new before 0x805A54D4). Constructor 0x80282AE8, destructor 0x80282EA4, vtable 0x80785670.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
class Em202SpiderBase : public EnemyTask {
public:
    Em202SpiderBase(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~Em202SpiderBase();                           // slot 0  0x80282EA4
    virtual bool Query();                                 // slot 1  0x80283004
    virtual void LoopExecute();                           // slot 2  0x802837F4
    virtual void Draw();                                  // slot 3  0x80283D60
    virtual void Damaged(AttackInfo& info, int a);        // slot 13 0x80283FD4
    virtual void DamagedSub(AttackInfo& info);            // slot 14 0x8028429C
    virtual void StartGuarded(int a);                     // slot 29 0x802846F8
    virtual void StartAppear(const atn::Vector3& a, const atn::Vector3& b);  // slot 30 0x802844E0
    virtual void vfunc57();                               // slot 57 0x80286B78

    void fn_802847CC();                             // moves the spider
    void fn_80284CC8();                             // chooses the next action
    void fn_80285064();                             // mode 8, needle
    void fn_802857B4();                             // mode 9, turn
    void fn_80285B7C();                             // mode 10, approach
    void fn_80285FA0();                             // mode 11, keeps the distance
    void fn_802868A0();                             // mode 12, escape
    void fn_80286CB0(CharaTask* target);            // starts mode 7
    void fn_8028702C(CharaTask* target);            // starts mode 8
    int fn_80287400(CharaTask* target, int mode);   // starts mode 9 unless the target is in front; returns whether
    void fn_80287788();                             // starts mode 2, dead
    void fn_802878EC(CharaTask* target);            // starts mode 12

    // Always inlined; the names are descriptive.
    int GetNeedleWaitFrame() const;
    int GetTackleWaitFrame() const;
    float GetTackleDistance() const;
    bool IsGuardDisabled() const;
    void ResetAction();
    void StartWait();
    void StartApproach();
    void StartKeepDistance();
    void UpdateJump();
    void StartStun();
    void StartJump(const atn::Vector3& a, const atn::Vector3& b);

    // The members with a label are read from the parameter file under that name.
    int mUnk14B0;                    // +0x14B0, frames in the current action
    int mUnk14B4;                    // +0x14B4, 0x80282B24
    char mMoveSE[0x20];              // +0x14B8, label "MoveSE"
    atn::SoundHandle mUnk14D8;       // +0x14D8, constructed at 0x80282B28
    atn::EfpFile mUnk14DC;           // +0x14DC, ef_uc007
    int mNeedleChargeTime;           // +0x14E8, label "NeedleChargeTime"
    int mNeedleChargeTime2;          // +0x14EC, label "NeedleChargeTime2"
    float mNeedleDist;               // +0x14F0, label "NeedleDist"
    const db::Skill* mNeedle;        // +0x14F4, label "NeedleID"
    float mNeedleTheta;              // +0x14F8, label "NeedleTheta"
    char mNeedleChargeSE[0x20];      // +0x14FC, label "NeedleChargeSE"
    atn::SoundHandle mUnk151C;       // +0x151C, sound of the needle charge
    atn::EfpFile mUnk1520;           // +0x1520, ef_sk002d, effect of the needle charge
    float mAttackDist;               // +0x152C, label "AttackDist"
    const db::Skill* mTackle;        // +0x1530, label "TackleID"
    float mGuardTheta;               // +0x1534, label "GuardTheta"
    int mUnk1538;                    // +0x1538, action after the turn
    int mUnk153C;                    // +0x153C, progress of the turn
    float mUnk1540;                  // +0x1540, rotation at the start of the turn
    float mUnk1544;                  // +0x1544, rotation at the end of the turn
    atn::Vector3 mUnk1548;           // +0x1548, speed of the jump of StartAppear
    int mUnk1554;                    // +0x1554, hits taken since the last escape
    int mEscapeCount;                // +0x1558, label "EscapeCount"
    float mEscapeSpeed;              // +0x155C, label "EscapeSpeed"
    const gs::WarpPoint* mUnk1560;               // +0x1560, point of the escape
    atn::Vector3 mUnk1564;                          // +0x1564, its position
    std::vector<const gs::WarpPoint*> mBasePoints;  // +0x1570, label "BasePoints"
    int mUnk157C;                    // +0x157C, allowed actions: 1 "Move", 2 "NormalAttack", 4 "Needle"
    CharaTask* mUnk1580;             // +0x1580, target of the current action
    CharaTask* mUnk1584;             // +0x1584, target when the last action started
    CharaTask* mUnk1588;             // +0x1588, target of the turn
    int mUnk158C;                    // +0x158C, state of the current action
    int mUnk1590;                    // +0x1590, timer
    int mUnk1594;                    // +0x1594, frames until the next needle
    int mUnk1598;                    // +0x1598, frames of the needle charge
    int mUnk159C;                    // +0x159C, frames of the jump of StartAppear
    float mUnk15A0;                  // +0x15A0, 0x80282BBC
    atn::EfpFile mUnk15A4;           // +0x15A4, ef_uc001, effect of the death
    atn::EfpFile mUnk15B0;           // +0x15B0, ef_sc003_01b
    atn::LH_Binary mUnk15BC;         // +0x15BC, parameter file
    atn::Color mUnk15C4;             // +0x15C4, color of the body
    atn::MindowsScopePtr mUnk15D4;   // +0x15D4, destroyed at 0x80282EEC
    int mDebugDisp;                  // +0x15D8, debug label "DebugDisp"
    // +0x15DC: tail padding or an unused member
};

// Color of the body while the guard is disabled; the original name is unknown.
extern const atn::Color lbl_807C8398;

#endif  // EM202SPIDERBASE_H
