#pragma once
#ifndef EM303KRAKENFOOT_H
#define EM303KRAKENFOOT_H

#include "EnemyTask.h"
#include "GameScene.h"
#include "atn/EfpFile.h"
#include "atn/LH_Binary.h"
#include "atn/MindowsScopePtr.h"

class Em302Kraken;
class PlayerTask;

namespace gs {
struct NpcSetPoint;
}

// One foot of the kraken. sizeof 0x1510 (operator new before 0x805A5AB8). Constructor 0x802E211C, destructor 0x802E2270, vtable 0x80787160.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
// Member names: a word of the csv file, the debug menu or the user data is real, every other name is descriptive. An
// effect has the name of its file.
class Em303KrakenFoot : public EnemyTask {
public:
    Em303KrakenFoot(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~Em303KrakenFoot();                     // slot 0  0x802E2270
    virtual bool Query();                           // slot 1  0x802E2470
    virtual void LoopExecute();                     // slot 2  0x802E289C
    virtual void Draw();                            // slot 3  0x802E2E84
    virtual void ControlMotion();                   // slot 7  0x802E5970
    virtual void Damaged(AttackInfo& info, int a);  // slot 13 0x802E2E88
    virtual void DamagedSub(AttackInfo& info);      // slot 14 0x802E2F24
    virtual void UpdateDamageSphere();              // slot 19 0x802E315C
    virtual void vfunc57();                         // slot 57 0x802E58C8

    // Names unknown.
    bool fn_802E2328() const;               // is it dead or not taking part in an attack of the kraken
    float fn_802E2360();                    // shake of the camera, by the distance to the player
    void fn_802E2468(Em302Kraken* kraken);  // stores mKraken
    void fn_802E2640(const char* str, unsigned int len);  // reads the csv file
    void fn_802E3604();                     // selects the target
    void fn_802E37DC();                     // moves
    void fn_802E3B24();                     // selects the next action
    void fn_802E3D60();                     // appears at the base point
    void fn_802E3E38(CharaTask* target);    // starts to catch the target
    void fn_802E3EE8();                     // catches the target
    void fn_802E470C();                     // brings the target to the kraken
    void fn_802E4D6C();                     // starts mode 12
    void fn_802E500C();                     // starts mode 13
    void fn_802E52AC();                     // starts mode 14
    void fn_802E554C(int time);             // waits
    void fn_802E55B0(int type);             // dies

    // Inlined in the game; the names are descriptive.
    void ResetAction();
    void ChangeActionMode(int mode);
    void StartMotion(int motionNo, float frame, int loop, int force);
    void StartStagger();
    void StartHoldEnd();
    void ReleaseTarget();
    void MoveCollision();
    PlayerTask* GetNearestPlayer();
    bool CanCatch(CharaTask* target);

    atn::LH_Binary mParamFile;          // +0x14B0, constructed at 0x802E215C
    int mUnk14B8;                       // +0x14B8, 0x802E2180
    int mActionTimer;                   // +0x14BC, 0x802E2184, frames in this mode
    int mActionState;                   // +0x14C0, 0x802E2188, step of an attack that the kraken orders (0x802E3B24)
    int mOrderedActionMode;             // +0x14C4, 0x802E3BA8, mode that the kraken orders
    float mYOffset;                     // +0x14C8, "YOffset" in the csv file
    CharaTask* mTarget;                 // +0x14CC, 0x802E2190
    CharaTask* mCaughtChara;            // +0x14D0, 0x802E2194, caught character
    atn::Matrix3x4* mCatchPointMatrix;  // +0x14D4, 0x802E25EC, matrix of "catch_point"
    const db::Skill* mSwingSkill;       // +0x14D8, "SwingSkillId"
    const db::Skill* mPoundSkill;       // +0x14DC, "PoundSkillId"
    int mHoldDamageInterval;            // +0x14E0, "HoldDamageInterval"
    float mCatchDistance;               // +0x14E4, "CatchDistance"
    const gs::WarpPoint* mBasePoint;  // +0x14E8, "BasePoint"
    int mUnk14EC;                   // +0x14EC, 0x802E21AC, frames of mode 15
    int mCatchNotifyFlagKind;       // +0x14F0, "CatchNotifyFlag": 1 for a global flag, 0 for a local flag
    int mCatchNotifyFlag;           // +0x14F4, number of the flag
    atn::EfpFile mBd006Efp;         // +0x14F8, constructed at 0x802E21B8
    Em302Kraken* mKraken;           // +0x1504, stored by 0x802E2468
    atn::MindowsScopePtr mMindows;  // +0x1508, destroyed at 0x802E22B8
    int mDebugDisp;                 // +0x150C, debug label "DebugDisp"
};

#endif  // EM303KRAKENFOOT_H
