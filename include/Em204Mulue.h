#pragma once
#ifndef EM204MULUE_H
#define EM204MULUE_H

#include "EnemyTask.h"
#include "GameScene.h"
#include "atn/ColliCapsule.h"
#include "atn/Color.h"
#include "atn/EffFile.h"
#include "atn/EfpFile.h"
#include "atn/LH_Binary.h"
#include "atn/Matrix3x4.h"
#include "atn/MindowsScopePtr.h"
#include "atn/SoundHandle.h"
#include "atn/Vector3.h"
#include "atn/static_vector.h"

namespace gs {
struct NpcSetPoint;
}

// sizeof 0x1860 (operator new before 0x805A553C). Constructor 0x802A4BBC, destructor 0x802A5054, vtable 0x80785D28.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
class Em204Mulue : public EnemyTask {
public:
    Em204Mulue(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~Em204Mulue();                                // slot 0  0x802A5054
    virtual bool Query();                                 // slot 1  0x802A51F4
    virtual void LoopExecute();                           // slot 2  0x802A5A1C
    virtual void Draw();                                  // slot 3  0x802A6B90
    virtual void Damaged(AttackInfo& info, int a);        // slot 13 0x802A6D58
    virtual void DamagedSub(AttackInfo& info);            // slot 14 0x802A6E80
    virtual void UpdateDamageSphere();                    // slot 19 0x802A7F9C
    virtual atn::Vector3 GetTargetPosition(int a) const;  // slot 23 0x802A807C
    virtual int GetAttackedSpecialType(CharaTask* attacker);  // slot 24 0x802A8140
    virtual void StartAttackedSpecialType(int type, CharaTask* attacker);  // slot 25 0x802A8148
    virtual void StartGuarded(int a);                     // slot 29 0x802A7118
    virtual void vfunc57();                               // slot 57 0x802AA89C

    void fn_802A711C();                    // moves the character
    void fn_802A74A4();                    // chooses the next kind of attack
    void fn_802A7970();                    // moves the capsules to their nodes
    void fn_802A820C();                    // action mode 7, tackle
    void fn_802A8718();                    // action mode 8, tackle backwards
    void fn_802A8BBC();                    // action mode 10, catches a player
    void fn_802A91D0();                    // action mode 12, drains the caught player
    void fn_802A94C8();                    // action mode 13, throws the caught player
    void fn_802A97C8();                    // action mode 14, press
    void fn_802A9ADC(int aimed, int arg);  // stings, aimed at the players or in all directions
    void fn_802AA1B8();                    // action mode 18, spin tackle
    void fn_802AA534();                    // action mode 16, spins back to mUnk15C4
    void fn_802AABD8();                    // starts action mode 7
    void fn_802AAF2C();                    // starts action mode 8
    void fn_802AB280();                    // starts action mode 9, bite
    void fn_802AB354();                    // starts action mode 10
    void fn_802AB42C();                    // starts action mode 14
    void fn_802AB510(int next);            // starts action mode 15, before a spin
    void fn_802AB5E8();                    // starts action mode 17, spin on the spot
    void fn_802AB794(int arg);             // starts action mode 16
    void fn_802AB97C();                    // starts action mode 21, stagger
    void fn_802ABC50(int arg);             // starts action mode 26, turn
    void fn_802ABF6C();                    // starts action mode 27, dead
    void fn_802AC0E0();                    // starts the attack of mUnk14F4

    // Inlined, names descriptive.
    void SetCapsuleEnable(int enable);
    void StartMotion(int motionNo, int loop, float speed);
    void ClearEffects();
    void ResetAction();
    void ReleaseTarget();
    void UpdateRelease();
    void StartDrain();
    void StartSpinEnd();
    void StartSpinTackle();
    void StartStand();
    void StartThrust();
    void StartDamage();
    void Move();
    void Turn();
    void SelectTacklePoint();
    void NextTacklePoint();
    float GetTargetAngle(const atn::Vector3& target) const;
    const atn::Vector3& GetHomePosition() const { return mUnk15C4; }

    CharaTask* mUnk14B0;                     // +0x14B0, the target
    CharaTask* mUnk14B4;                     // +0x14B4, the player of action mode 24
    int mUnk14B8;                            // +0x14B8, step of the action
    int mMoveTime;                           // +0x14BC, "MoveTime"
    int mUnk14C0;                            // +0x14C0, frames since the start of the action
    int mUnk14C4;                            // +0x14C4, 1, 3 after half of the maximum HP
    int mUnk14C8;                            // +0x14C8, damage while a player is caught
    int mUnk14CC;                            // +0x14CC, number of bites, catches and presses
    int mUnk14D0;                            // +0x14D0, sum of the damage
    int mUnk14D4;                            // +0x14D4, first index in mTacklePoint
    int mUnk14D8;                            // +0x14D8, index in mTacklePoint, -1 for mUnk15C4
    float mSpinTackleHpRate;                 // +0x14DC, "SpinTackleHpRate"
    int mUnk14E0;                            // +0x14E0, number of spin tackles
    int mSpinTackleMax;                      // +0x14E4, "SpinTackleMax"
    int mUnk14E8;                            // +0x14E8, number of other spins since the last spin tackle
    int mSpinTackleInterval;                 // +0x14EC, "SpinTackleInterval"
    int mUnk14F0;                            // +0x14F0, rounds of the spin tackle
    int mUnk14F4;                            // +0x14F4, kind of attack, 1 to 7
    int mUnk14F8;                            // +0x14F8, what follows action mode 15
    atn::EfpFile mUnk14FC;                   // +0x14FC, ef_sk015a
    atn::EffFile mUnk1508;                   // +0x1508, ef_sk002b
    atn::EfpFile mUnk1514;                   // +0x1514, ef_sk008d
    atn::EfpFile mUnk1520;                   // +0x1520, ef_uc011
    atn::EfpFile mUnk152C;                   // +0x152C, ef_cm009
    atn::SoundHandle mUnk1538;               // +0x1538, sound of the spin
    atn::static_vector<const GameScene::Point*, 16> mTacklePoint;  // +0x153C, "TacklePoint"
    atn::static_vector<const GameScene::Point*, 16> mSpinPoint;    // +0x1580, "SpinPoint"
    atn::Vector3 mUnk15C4;                   // +0x15C4, position of the first spin point
    float mMoveDistMax;                      // +0x15D0, "MoveDistMax"
    atn::Vector3 mUnk15D4;                   // +0x15D4, destination
    int mUnk15E0;                            // +0x15E0, 0x802AB95C
    int mUnk15E4;                            // +0x15E4, frames since the last spin
    float mUnk15E8;                          // +0x15E8, frames left to turn, 2 degrees each
    int mUnk15EC;                            // +0x15EC, sign of the turn
    int mUnk15F0;                            // +0x15F0, does the camera watch the death
    atn::Color mUnk15F4;                     // +0x15F4, first color of the material em204_koura
    atn::Color mUnk1604;                     // +0x1604, color of the material em204_koura
    atn::Matrix3x4 mUnk1614;                 // +0x1614, node "catchpoint" without the scale
    CharaTask* mUnk1644;                     // +0x1644, the caught player
    int mUnk1648;                            // +0x1648, starts at 1, raised when a player hits the staggered enemy
    int mStaggTime;                          // +0x164C, "StaggTime"
    int mReleaseDamage;                      // +0x1650, "ReleaseDamage"
    atn::EfpFile mUnk1654;                   // +0x1654, ef_sc012
    int mDownTime;                           // +0x1660, "DownTime"
    const db::Skill* mTackleID;              // +0x1664, "TackleID"
    const db::Skill* mBackID;                // +0x1668, "BackID"
    const db::Skill* mBiteID;                // +0x166C, "BiteID"
    const db::Skill* mPressID;               // +0x1670, "PressID"
    const db::Skill* mWaveID;                // +0x1674, "WaveID"
    const db::Skill* mStingID;               // +0x1678, "StingID"
    const db::Skill* mSpinTackleID;          // +0x167C, "SpinTackleID"
    int mStunFlag;                           // +0x1680, "StunFlag", local flag
    int mThrustFlag;                         // +0x1684, "ThrustFlag", local flag
    int mHintFlag;                           // +0x1688, "HintFlag", local flag
    atn::ColliCapsule mUnk168C;              // +0x168C, left arm
    atn::ColliCapsule mUnk16E4;              // +0x16E4, right arm
    atn::ColliCapsule mUnk173C;              // +0x173C, left leg
    atn::ColliCapsule mUnk1794;              // +0x1794, right leg
    atn::ColliCapsule mUnk17EC;              // +0x17EC, tail
    atn::LH_Binary mUnk1844;                 // +0x1844, the text file
    atn::MindowsScopePtr mUnk184C;           // +0x184C, folder "em204"
    int mDebugDisp;                          // +0x1850, debug label "DebugDisp"
    int mCommentary;                         // +0x1854, "Commentary"; allows mStunFlag and mThrustFlag
    int mToStaggTime;                        // +0x1858, debug label "ToStaggTime"
    // +0x185C: tail padding or an unused member
};

#endif  // EM204MULUE_H
