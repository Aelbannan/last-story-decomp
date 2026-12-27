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
class EnemyJill : public EnemyTask {
public:
    // sizeof 0x10, filled from a text file at 0x8032E6E0.
    struct Unk14F0 {
        int mUnk00;    // +0x00, local flag number
        int mUnk04;    // +0x04, local flag number, set when the player missed the event
        float mUnk08;  // +0x08, rate of the HP at which the event starts
        int mUnk0C;    // +0x0C, index for mUnk1660
    };

    EnemyJill(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~EnemyJill() {}                               // slot 0  0x803334D0
    virtual bool Query();                                 // slot 1  0x8032E2D4
    virtual void LoopExecute();                           // slot 2  0x8032E938
    virtual void Draw();                                  // slot 3  0x8032ECB8
    virtual void Damaged(AttackInfo& info, int a);        // slot 13 0x8032EDC4
    virtual void SetDead();                               // slot 15 0x8032EF2C
    virtual int GetOverrideAttackBonus(int a, const CharaTask* b) const;  // slot 40 0x8032ECBC

    void fn_8032E3DC();                // reads mUnk14B0
    void fn_8032EF38();                // chooses the next action
    bool fn_8032F0EC();                // starts an attack that fits the distance; true if the action is not 6
    bool fn_8032F204();                // is the target far away, with nothing between
    bool fn_8032F314();                // looks for a place to go to (mUnk14C0)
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

    atn::LH_Binary mUnk14B0;                  // +0x14B0, constructed at 0x8032DED8
    int mUnk14B8;                             // +0x14B8, cleared when an action starts
    int mUnk14BC;                             // +0x14BC, frames in the action
    atn::Vector3 mUnk14C0;                    // +0x14C0, place to move away to (0x8032F580)
    int mUnk14CC;                             // +0x14CC, the camera follows the high jump attack
    const db::Skill* mUnk14D0;                // +0x14D0, "NormalAttack"
    const db::Skill* mUnk14D4;                // +0x14D4, "GuardCounter"
    const db::Skill* mUnk14D8;                // +0x14D8, "HighJumpAttack"
    const db::Skill* mUnk14DC;                // +0x14DC, "SonicBoom"
    const db::Skill* mUnk14E0;                // +0x14E0, "ChaosAttackSkill"
    const db::Skill* mUnk14E4;                // +0x14E4, "AbsorbHPSkill"
    const db::Skill* mUnk14E8;                // +0x14E8, "EventDamageSkillID"
    atn::static_vector<Unk14F0, 8> mUnk14EC;  // +0x14EC, count and items, 0x8032DF28
    int mEventPlayIndex;                      // +0x1570, debug label "EventPlayIndex"
    int mUnk1574;                             // +0x1574, index for mUnk1660, from the last event
    int mUnk1578;                             // +0x1578, the last event was started
    int mWaitFrame;                           // +0x157C, debug label "WaitFrame"
    float mAttackChanceFrame;                 // +0x1580, debug label "AttackChanceFrame"
    float mAttackBonusRate;                   // +0x1584, debug label "AttackBonusRate"
    float mGuardBonusRate;                    // +0x1588, debug label "GuardBonusRate"
    atn::MindowsScopePtr mUnk158C;            // +0x158C, destroyed at 0x80333574
    int mUnk1590;                             // +0x1590, an attack has hit; cleared after mUnk1594 frames
    int mUnk1594;                             // +0x1594, 0x8032DF4C
    int mUnk1598;                             // +0x1598, the next attack is fn_80333024
    int mUnk159C;                             // +0x159C, 0x8032DF54
    int mUnk15A0;                             // +0x15A0, frames since the last attack
    int mUnk15A4;                             // +0x15A4, 0x8032DF5C
    int mUnk15A8;                             // +0x15A8, last action that was an attack
    int mStopTalking;                         // +0x15AC, debug label "StopTalking"
    atn::SoundHandle mUnk15B0;                // +0x15B0, constructed at 0x8032DF68
    atn::static_deque<int, 10> mUnk15B4;      // +0x15B4, voices to play (indexes for mUnk1614)
    atn::static_deque<int, 10> mUnk15E4;      // +0x15E4, voices chosen lately
    atn::static_vector<Event::String, 5> mUnk1614;  // +0x1614, "Voice"
    int mDebugDisp;                           // +0x1654, debug label "DebugDisp"
    int mDebugLog;                            // +0x1658, debug label "DebugLog"
    int mAttackTest;                          // +0x165C, debug label "AttackTest"
    atn::RenderConfig::ColorMatrix mUnk1660[4];        // +0x1660, "ColMat"
    atn::RenderConfig::ColorMatrix* mUnk17A0;          // +0x17A0, 0x8032E380
    atn::EfpFile mUnk17A4;                    // +0x17A4, constructed at 0x8032E074
    atn::EffFile mUnk17B0;                    // +0x17B0, constructed at 0x8032E07C
    int mUnk17BC;                             // +0x17BC, hits taken since the last move away
    int mUnk17C0;                             // +0x17C0, use fn_8015802C for the next attack if possible
    int mUnk17C4;                             // +0x17C4, begin with the high jump attack
};

#endif  // ENEMYJILL_H
