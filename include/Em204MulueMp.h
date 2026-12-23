#pragma once
#ifndef EM204MULUEMP_H
#define EM204MULUEMP_H

#include "GameScene.h"
#include "SpecialEnemyBase.h"
#include "atn/ColliCapsule.h"
#include "atn/Color.h"
#include "atn/EffFile.h"
#include "atn/EfpFile.h"
#include "atn/LH_Binary.h"
#include "atn/MindowsScopePtr.h"
#include "atn/SoundHandle.h"
#include "atn/Vector3.h"
#include "atn/static_vector.h"

namespace gs {
struct NpcSetPoint;
}

// sizeof 0x1860 (operator new before 0x805A55A4). Constructor 0x802B23E8, destructor 0x802B73FC, vtable 0x80786204.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
class Em204MulueMp : public SpecialEnemyBase {
public:
    // Written by slot 66 and read by slot 67, sizeof 0x10. The name is descriptive.
    struct MulueSyncState : public SyncState {
        short mUnk08;  // +0x08, mUnk1518
        short mUnk0A;  // +0x0A, mUnk151C
        short mUnk0C;  // +0x0C, mUnk1608
    };

    Em204MulueMp(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~Em204MulueMp();                              // slot 0  0x802B73FC
    virtual bool Query();                                 // slot 1  0x802B28BC
    virtual void LoopExecute();                           // slot 2  0x802B2F64
    virtual void Draw();                                  // slot 3  0x802B3248
    virtual void Damaged(AttackInfo& info, int a);        // slot 13 0x802B3498
    virtual void DamagedSub(AttackInfo& info);            // slot 14 0x802B3534
    virtual void UpdateDamageSphere();                    // slot 19 0x802B5134
    virtual atn::Vector3 GetTargetPosition(int a) const;  // slot 23 0x802B5214
    virtual void vfunc57();                               // slot 57 0x802B6758
    virtual void vfunc61();                               // slot 61 0x802B3684
    virtual void SetActionMode(int mode);                 // slot 62 0x802B43C0
    virtual void vfunc63();                               // slot 63 0x802B3764
    virtual void vfunc64();                               // slot 64 0x802B43C4
    virtual void GetSyncState(SyncState* state);          // slot 66 0x802B7230
    virtual void SetSyncState(const SyncState* state);    // slot 67 0x802B725C

    void fn_802B43C8();                      // moves the character
    void fn_802B475C();                      // chooses the next kind of attack
    void fn_802B4B08();                      // moves the capsules to their nodes
    void fn_802B52D8();                      // action mode 8, press
    void fn_802B55B0(int fire, int arg);     // stings at every player
    void fn_802B596C();                      // action mode 12, spin with ice
    void fn_802B5DA4();                      // action mode 13, spin tackle
    void fn_802B6104();                      // action mode 14, spin tackle and then ice or fire
    void fn_802B6928();                      // starts action mode 7, bite
    void fn_802B69C0();                      // starts action mode 8
    void fn_802B6A5C(int next);              // starts action mode 9, before a spin
    void fn_802B6AF8(int arg);               // starts action mode 10
    void fn_802B6C64();                      // starts action mode 16, turn
    void fn_802B6F80();                      // starts the attack of mUnk1510

    // Inlined, names descriptive.
    void SetCapsuleEnable(int enable);
    void StartMotion(int motionNo, int loop, float speed);
    void ClearEffects();
    void ResetAction();
    void StartDead();
    void StartColorSpin(int mode, int color);
    void ReturnHome();
    void StartSpinEnd();
    void SelectTacklePoint();
    const atn::Vector3& GetHomePosition() const { return mUnk15D4; }
    void UpdateSpin();
    float GetTargetAngle(const atn::Vector3& target) const;
    void Move();
    void NextTacklePoint();

    CharaTask* mUnk14D4;                     // +0x14D4, the target
    unsigned char mUnk14D8[0x4];             // +0x14D8, unknown
    int mUnk14DC;                            // +0x14DC, step of the action
    int mUnk14E0;                            // +0x14E0, frames since the start of the action
    int mUnk14E4;                            // +0x14E4, 1, 3 after half of the maximum HP
    int mUnk14E8;                            // +0x14E8, number of bites and presses
    int mUnk14EC;                            // +0x14EC, sum of the damage
    int mUnk14F0;                            // +0x14F0, first index in mTacklePoint
    int mUnk14F4;                            // +0x14F4, index in mTacklePoint, -1 for mUnk15D4
    float mSpinTackleHpRate;                 // +0x14F8, "SpinTackleHpRate"
    int mUnk14FC;                            // +0x14FC, number of spins of the same kind
    int mSpinTackleMax;                      // +0x1500, "SpinTackleMax"
    int mUnk1504;                            // +0x1504, number of spins
    int mSpinTackleInterval;                 // +0x1508, "SpinTackleInterval"
    int mUnk150C;                            // +0x150C, rounds of the spin tackle
    int mUnk1510;                            // +0x1510, kind of attack, 1 to 4
    int mUnk1514;                            // +0x1514, what follows action mode 9
    int mUnk1518;                            // +0x1518, color: 0 normal, 1 red, 2 blue
    int mUnk151C;                            // +0x151C, are the capsules active
    int mMoveTime;                           // +0x1520, "MoveTime"
    atn::EffFile mUnk1524;                   // +0x1524, ef_sk002b
    atn::EfpFile mUnk1530;                   // +0x1530, ef_sk008d
    atn::EfpFile mUnk153C;                   // +0x153C, ef_uc011
    atn::SoundHandle mUnk1548;               // +0x1548, sound of the spin
    atn::static_vector<const GameScene::Point*, 16> mTacklePoint;  // +0x154C, "TacklePoint"
    atn::static_vector<const GameScene::Point*, 16> mSpinPoint;    // +0x1590, "SpinPoint"
    atn::Vector3 mUnk15D4;                   // +0x15D4, position of the first spin point
    float mMoveDistMax;                      // +0x15E0, "MoveDistMax"
    atn::Vector3 mUnk15E4;                   // +0x15E4, destination
    int mUnk15F0;                            // +0x15F0, argument of 0x802B6AF8
    int mUnk15F4;                            // +0x15F4, 0x802B6C38
    int mUnk15F8;                            // +0x15F8, frames since the last spin
    float mUnk15FC;                          // +0x15FC, frames left to turn, 2 degrees each
    int mUnk1600;                            // +0x1600, sign of the turn
    int mUnk1604;                            // +0x1604, 0x802B24B4
    int mUnk1608;                            // +0x1608, is the music of the second half playing
    atn::Color mColor[6];                    // +0x160C, colors of the materials
    const db::Skill* mTackleID;              // +0x166C, "TackleID"
    const db::Skill* mBackID;                // +0x1670, "BackID"
    const db::Skill* mBiteID;                // +0x1674, "BiteID"
    const db::Skill* mPressID;               // +0x1678, "PressID"
    const db::Skill* mWaveID;                // +0x167C, "WaveID"
    const db::Skill* mStingID;               // +0x1680, "StingID"
    const db::Skill* mSpinTackleID;          // +0x1684, "SpinTackleID"
    const db::Skill* mSpinIceID;             // +0x1688, "SpinIceID"
    const db::Skill* mSpinIceWeakID;         // +0x168C, "SpinIceWeakID"
    const db::Skill* mSpinFrareID;           // +0x1690, "SpinFrareID"
    const db::Skill* mSpinFrareWeakID;       // +0x1694, "SpinFrareWeakID"
    atn::ColliCapsule mUnk1698;              // +0x1698, left arm
    atn::ColliCapsule mUnk16F0;              // +0x16F0, right arm
    atn::ColliCapsule mUnk1748;              // +0x1748, left leg
    atn::ColliCapsule mUnk17A0;              // +0x17A0, right leg
    atn::ColliCapsule mUnk17F8;              // +0x17F8, tail
    atn::LH_Binary mUnk1850;                 // +0x1850, the text file
    atn::MindowsScopePtr mUnk1858;           // +0x1858, folder "em204"
    int mDebugDisp;                          // +0x185C, debug label "DebugDisp"
};

#endif  // EM204MULUEMP_H
