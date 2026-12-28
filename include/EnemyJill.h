#pragma once
#ifndef ENEMYJILL_H
#define ENEMYJILL_H

#include "EnemyTask.h"
#include "Event/CommonData.h"
#include "atn/EffFile.h"
#include "atn/EfpFile.h"
#include "atn/LH_Binary.h"
#include "atn/MindowsScopePtr.h"
#include "atn/SoundHandle.h"
#include "atn/RenderConfig.h"
#include "atn/Vector3.h"
#include "atn/static_deque.h"
#include "atn/static_vector.h"

class GameCamera;

namespace gs {
struct NpcSetPoint;
}

// sizeof 0x17C8 (operator new before 0x805A5E2C). Constructor 0x8032DEA0, destructor 0x803334D0, vtable 0x80788E90.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
// Member names: a word of the csv file, the debug menu or the user data is real, every other name is descriptive. An
// effect has the name of its file.
class EnemyJill : public EnemyTask {
public:
    // An event during the battle (the name is descriptive), sizeof 0x10, filled from a text file at 0x8032E6E0.
    struct EventParam {
        int mStartFlag;    // +0x00, local flag number
        int mMissFlag;     // +0x04, local flag number, set when the player missed the event
        float mHpRate;     // +0x08, rate of the HP at which the event starts
        int mColMatIndex;  // +0x0C, index for mColMat
    };

    EnemyJill(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~EnemyJill() {}                               // slot 0  0x803334D0
    virtual bool Query();                                 // slot 1  0x8032E2D4
    virtual void LoopExecute();                           // slot 2  0x8032E938
    virtual void Draw();                                  // slot 3  0x8032ECB8
    virtual void Damaged(AttackInfo& info, int a);        // slot 13 0x8032EDC4
    virtual void SetDead();                               // slot 15 0x8032EF2C
    virtual int GetOverrideAttackBonus(int a, const CharaTask* b) const;  // slot 40 0x8032ECBC

    void fn_8032E3DC();                // reads mParamFile
    void fn_8032EF38();                // chooses the next action
    bool fn_8032F0EC();                // starts an attack that fits the distance; true if the action is not 6
    bool fn_8032F204();                // is the target far away, with nothing between
    bool fn_8032F314();                // looks for a place to go to (mBackStepPosition)
    bool fn_8032F608();                // has the target been defeated
    void fn_8032F6A8();                // plays the next voice
    void fn_8032F828();                // chooses the next voice
    bool fn_8032FBF4();                // does the attack of the target start an event
    void fn_8032FD30();                // starts the next event
    void fn_8032FDE8();                // action 6, wait
    void fn_8032FFF8();                // action 7, approach
    void fn_80330218();                // action 8, attack
    void fn_80330D74();                // action 9, high jump attack
    void fn_80331094();                // action 11, move away
    void fn_8033135C();                // action 12, special attack
    void fn_803317F4();                // action 14
    void fn_80331898();                // action 18, changes the colors
    void fn_80331DAC();                // action 15, catches the target
    void fn_803323A0();                // action 16
    void fn_8033250C();                // action 17
    void fn_80332628();                // starts action 6
    void fn_803326C0();                // starts action 8
    void fn_80332B44();                // starts action 9
    void fn_80332BE0();                // starts action 12
    void fn_80332F78();                // starts action 14
    void fn_80333024();                // starts action 15
    void fn_803333BC();                // starts action 18

    // Inlined; the names are descriptive.
    void SetAction(int mode);
    void EndCamera(GameCamera* camera);
    void AddVoice(int voice);
    void SetAttackHit();
    float LerpAngle(float from, float to, float rate);
    void TurnToTarget(float rate);
    void StartNormalAttack();
    void StartAbsorb();
    void EndAbsorb();

    atn::LH_Binary mParamFile;                 // +0x14B0, constructed at 0x8032DED8
    int mUnk14B8;                              // +0x14B8, cleared when an action starts
    int mActionTimer;                          // +0x14BC, frames in the action
    atn::Vector3 mBackStepPosition;            // +0x14C0, place to move away to (0x8032F580)
    int mCameraActive;                         // +0x14CC, the camera follows the high jump attack
    const db::Skill* mNormalAttack;            // +0x14D0, "NormalAttack"
    const db::Skill* mGuardCounter;            // +0x14D4, "GuardCounter"
    const db::Skill* mHighJumpAttack;          // +0x14D8, "HighJumpAttack"
    const db::Skill* mSonicBoom;               // +0x14DC, "SonicBoom"
    const db::Skill* mChaosAttackSkill;        // +0x14E0, "ChaosAttackSkill"
    const db::Skill* mAbsorbHPSkill;           // +0x14E4, "AbsorbHPSkill"
    const db::Skill* mEventDamageSkill;        // +0x14E8, "EventDamageSkillID"
    atn::static_vector<EventParam, 8> mEvent;  // +0x14EC, count and items, 0x8032DF28
    int mEventPlayIndex;                       // +0x1570, debug label "EventPlayIndex"
    int mColMatIndex;                          // +0x1574, index for mColMat, from the last event
    int mLastEventStarted;                     // +0x1578, the last event was started
    int mWaitFrame;                            // +0x157C, debug label "WaitFrame"
    float mAttackChanceFrame;                  // +0x1580, debug label "AttackChanceFrame"
    float mAttackBonusRate;                    // +0x1584, debug label "AttackBonusRate"
    float mGuardBonusRate;                     // +0x1588, debug label "GuardBonusRate"
    atn::MindowsScopePtr mMindows;             // +0x158C, destroyed at 0x80333574
    int mAttackHit;                            // +0x1590, an attack has hit; cleared after mAttackHitTimer frames
    int mAttackHitTimer;                       // +0x1594, 0x8032DF4C
    int mUnk1598;                              // +0x1598, the next attack is fn_80333024
    int mUnk159C;                              // +0x159C, 0x8032DF54
    int mAttackWaitTimer;                      // +0x15A0, frames since the last attack
    int mUnk15A4;                              // +0x15A4, 0x8032DF5C
    int mLastAttackMode;                       // +0x15A8, last action that was an attack
    int mStopTalking;                          // +0x15AC, debug label "StopTalking"
    atn::SoundHandle mVoiceHandle;             // +0x15B0, constructed at 0x8032DF68
    atn::static_deque<int, 10> mVoiceQueue;    // +0x15B4, voices to play (indexes for mVoice)
    atn::static_deque<int, 10> mRecentVoices;  // +0x15E4, voices chosen lately
    atn::static_vector<Event::String, 5> mVoice;    // +0x1614, "Voice"
    int mDebugDisp;                           // +0x1654, debug label "DebugDisp"
    int mDebugLog;                            // +0x1658, debug label "DebugLog"
    int mAttackTest;                          // +0x165C, debug label "AttackTest"
    atn::RenderConfig::ColorMatrix mColMat[4];         // +0x1660, "ColMat"
    atn::RenderConfig::ColorMatrix* mCurrentColMat;    // +0x17A0, 0x8032E380
    atn::EfpFile mEv114Efp;                   // +0x17A4, constructed at 0x8032E074
    atn::EffFile mEv107a01Eff;                // +0x17B0, constructed at 0x8032E07C
    int mDamagedCount;                        // +0x17BC, hits taken since the last move away
    int mUnk17C0;                             // +0x17C0, use fn_8015802C for the next attack if possible
    int mStartWithHighJump;                   // +0x17C4, begin with the high jump attack
};

#endif  // ENEMYJILL_H
