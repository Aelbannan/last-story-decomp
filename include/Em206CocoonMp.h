#pragma once
#ifndef EM206COCOONMP_H
#define EM206COCOONMP_H

#include "SpecialEnemyBase.h"
#include "atn/ColliCapsule.h"
#include "atn/EfpFile.h"
#include "atn/LH_Binary.h"
#include "atn/MindowsScopePtr.h"
#include "atn/Vector3.h"

namespace gs {
struct NpcSetPoint;
}

// sizeof 0x1938 (operator new before 0x805A609C). Constructor 0x802BA92C, destructor 0x802C0B68, vtable 0x80786568.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
// Member names: a word of the csv file, the debug menu or the user data is real, every other name is descriptive. An
// effect has the name of its file.
class Em206CocoonMp : public SpecialEnemyBase {
public:
    Em206CocoonMp(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~Em206CocoonMp() {}                           // slot 0  0x802C0B68
    virtual bool Query();                                 // slot 1  0x802BABCC
    virtual void LoopExecute();                           // slot 2  0x802BADB0
    virtual void UpdateCollision();                       // slot 6  0x802BCE84
    virtual void ControlMotion();                         // slot 7  0x802BCD3C
    virtual void SetEnableExtraColli(int enable);         // slot 12 0x802BDF68
    virtual void Damaged(AttackInfo& info, int a);        // slot 13 0x802BAFAC
    virtual void DamagedSub(AttackInfo& info);            // slot 14 0x802BB104
    virtual void InitDamageSphere();                      // slot 18 0x802BBCDC
    virtual void UpdateDamageSphere();                    // slot 19 0x802BC240
    virtual atn::Vector3 GetTargetPosition(int kind) const;  // slot 23 0x802BB368
    virtual float GetConditionEffScale() const { return 5.0f; }  // slot 34 0x802C0B60
    virtual bool IsAboutToAttack();                       // slot 55 0x802C0B20
    virtual void ControlDead();                           // slot 57 0x802BDFF8
    virtual void StartIdle();                             // slot 61 0x802BB3B8
    virtual void SetActionMode(int mode);                 // slot 62 0x802BB410
    virtual void UpdateActionMode();                      // slot 63 0x802BB92C
    virtual void UpdateAction();                          // slot 64 0x802BBCD8
    virtual void GetSyncState(SyncState* state);          // slot 66 0x802C07BC
    virtual void SetSyncState(const SyncState* state);    // slot 67 0x802C07F8

    // Written by GetSyncState and read by SetSyncState, sizeof 0x10. The name is descriptive.
    struct CocoonSyncState : public SyncState {
        short mUnk08;  // +0x08, mUnk1900
        short mUnk0A;  // +0x0A, mUnk1904
        char mUnk0C;   // +0x0C, mUnk14F0
        char mUnk0D;   // +0x0D, mUnk1908
        short mUnk0E;  // +0x0E, mUnk1520
    };

    void TurnAndMove(float power, const atn::Vector3& rotation, float speed);  // 0x802BC4EC, name descriptive: turns and moves
    void MoveToTarget();                                                       // 0x802BD118, name descriptive: moves to the target
    void SelectAction();                                                       // 0x802BD480, name descriptive: starts the next action
    void UpdateMaterialColor();                                                // 0x802BDA04, name descriptive: colours of the materials
    void UpdateApproach();  // 0x802BDFA0, name descriptive
    // One function for each value of mActionMode.
    void UpdateAction6();  // 0x802BE0FC, name descriptive: 6
    void UpdateAction8();  // 0x802BE180, name descriptive: 8
    void UpdateAction9();  // 0x802BE2A0, name descriptive: 9
    void UpdateAction10();  // 0x802BE7EC, name descriptive: 10
    void UpdateAction11();  // 0x802BE9C8, name descriptive: 11
    void UpdateAction12();  // 0x802BEAEC, name descriptive: 12
    void UpdateDash();  // 0x802BEE44, name descriptive: action 13, dash
    void UpdateTurn();  // 0x802BF5C0, name descriptive: action 14, turns to the target
    void UpdateAction15();  // 0x802C0058, name descriptive: 15
    void UpdateAction16();  // 0x802C0458, name descriptive: 16
    void UpdateAction17();  // 0x802C06B4, name descriptive: 17
    void UpdateAction18();  // 0x802C0738, name descriptive: 18

    // Inlined at every use; the names are descriptive.
    void ResetAction(int action);
    void EndAction();
    void StartDead();
    void StartAction6();
    void StartAction7();
    void StartAction8(atn::Vector3 direction);
    void StartAction9(atn::Vector3 direction);
    void StartThrow();
    void StartCall();
    void StartRage();
    void ApplyRage();
    void StartRoll();
    void StartDash();
    void StartTurn();
    void StartJump();
    void StartDown();
    void StartRollEnd();

    atn::LH_Binary mParamFile;        // +0x14D4, constructed at 0x802BA964
    int mActionState;                 // +0x14DC, 0x802BA96C
    int mActionTimer;                 // +0x14E0, 0x802BA974
    int mUnk14E4;                     // +0x14E4, 0x802BA978
    int mUnk14E8;                     // +0x14E8, 0x802BC56C
    int mGlowTimer;                   // +0x14EC, 0x802BA97C
    int mUnk14F0;                     // +0x14F0, 0x802BA980
    int mUnk14F4;                     // +0x14F4, 0x802BA984
    atn::Vector3 mUnk14F8;            // +0x14F8, constructed at 0x802BA988
    int mUnk1504;                     // +0x1504, 0x802BEB78
    atn::Vector3 mMoveStart;          // +0x1508, constructed at 0x802BA990
    atn::Vector3 mMoveEnd;            // +0x1514, constructed at 0x802BA998
    int mUnk1520;                     // +0x1520, 0x802BA9A0
    int mUnk1524;                     // +0x1524, 0x802BA9A8
    int mUnk1528;                     // +0x1528, 0x802BA9AC
    atn::Vector3 mUnk152C;            // +0x152C, constructed at 0x802BA9B0
    atn::ColliCapsule mCapsules[11];  // +0x1538, array built at 0x802BA9D0
    int mUnk1900;                     // +0x1900, 0x802BA9E0
    int mUnk1904;                     // +0x1904, 0x802BA9E8
    int mUnk1908;                     // +0x1908, 0x802BA9EC
    float mUnk190C;                   // +0x190C, 0x802BA9F0
    int mUnk1910;                     // +0x1910, 0x802BA9F4
    int mDeathStarted;                // +0x1914, 0x802BA9F8
    int mUnk1918;                     // +0x1918, 0x802BA9FC
    atn::EfpFile mUc015Efp;           // +0x191C, constructed at 0x802BAA00
    atn::MindowsScopePtr mMindows;    // +0x1928, constructed at 0x802BAA08
    int mDebugDisp;                   // +0x192C, debug label "DebugDisp"
    float mUnk1930;                   // +0x1930, 0x802BAA28
    // +0x1934: tail padding or an unused member
};

#endif  // EM206COCOONMP_H
