#pragma once
#ifndef EM101ELDERZESYA_H
#define EM101ELDERZESYA_H

#include "EnemyTask.h"
#include "GameScene.h"
#include "atn/ColliObject.h"
#include "atn/Color.h"
#include "atn/EfpFile.h"
#include "atn/LH_Binary.h"
#include "atn/MindowsScopePtr.h"
#include "atn/SimpleVector.h"
#include "atn/Vector3.h"

namespace gs {
struct NpcSetPoint;
}

class Em101LittleZesya;

// sizeof 0x1710 (operator new before 0x805A5DC4). Constructor 0x802558B0, destructor 0x80256014, vtable 0x807846A0.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
class Em101ElderZesya : public EnemyTask {
public:
    // Three walls around one place, sizeof 0x30. Its address is the owner given to the EffectManager.
    struct Barrier {
        Barrier() : mState(2), mElement(0) {
            for (int i = 0; i < 3; i++) {
                for (int j = 0; j < 3; j++) {
                    mObjects[i][j] = 0;
                }
            }
            mPoint = 0;
        }
        ~Barrier() {
            for (int i = 0; i < 3; i++) {
                for (int j = 0; j < 3; j++) {
                    if (mObjects[i][j] != 0) {
                        delete mObjects[i][j];
                        mObjects[i][j] = 0;
                    }
                }
            }
        }

        int mState;                        // +0x00, 0 and 1: there, 2: gone; index of the active row of mObjects
        int mElement;                      // +0x04, index in db::Skill::mAttributes and mBarrierColor
        atn::ColliObject* mObjects[3][3];  // +0x08, owned; one row for each state, left out for state 2
        const gs::WarpPoint* mPoint;    // +0x2C
    };

    // Place where the magic is chanted, sizeof 0x34. Constructor 0x80255F2C, destructor 0x80255F68.
    struct ChantPoint {
        const gs::WarpPoint* mPoint;  // +0x00
        Barrier mBarrier;                // +0x04
    };

    Em101ElderZesya(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~Em101ElderZesya();                           // slot 0  0x80256014
    virtual bool Query();                                 // slot 1  0x802561C4
    virtual void LoopExecute();                           // slot 2  0x80256C04
    virtual void Damaged(AttackInfo& info, int a);        // slot 13 0x80259604
    virtual int GetMagicGuardType(CharaTask* attacker, const db::Skill* skill,
                                  const atn::Vector3& a, const atn::Vector3& b) const;  // slot 17 0x80257A94
    virtual void InitDamageSphere();                      // slot 18 0x80257B50
    virtual void UpdateDamageSphere();                    // slot 19 0x80258368
    virtual atn::Vector3 GetTargetPosition(int a) const;  // slot 23 0x80257A14

    // Methods, by address. Real names are not known.
    void fn_80256384();                      // reads the parameter file
    void fn_80258574();                      // selects the next action
    void fn_80258A50();                      // action modes 7, 8 and 15: light swords
    void fn_80258F1C();                      // action mode 11: thunder
    void fn_8025922C();                      // action mode 9: high jump attack
    void fn_8025941C();                      // starts action mode 13: appears at the next point
    void fn_802598DC();                      // looks for the destination of the high jump attack
    void fn_80259AB4(int index, int state);  // changes the state of a barrier

    // Inlined at 0x8025DA0C; the name is unknown.
    bool IsUnk16AC() const { return mUnk16AC == 0; }

    int mUnk14B0;                                          // +0x14B0, step of Query
    atn::LH_Binary mUnk14B4;                               // +0x14B4, constructed at 0x802558F0
    atn::SimpleVector<atn::Vector3> mHighJumpAttackPoint;  // +0x14BC, "HighJumpAttackPointID"
    int mUnk14C8;                                          // +0x14C8, frames since the start of the action
    int mBossActPhase;                                     // +0x14CC, debug label "bossActPhase_"
    int mUnk14D0;                                          // +0x14D0, 0x80255934
    int mUnk14D4;                                          // +0x14D4, 1 while the actions are stopped
    atn::Vector3 mUnk14D8;                                 // +0x14D8, position when they were stopped
    atn::Vector3 mUnk14E4;                                 // +0x14E4, rotation when they were stopped
    int mUnk14F0;                                          // +0x14F0, damage since the last change of the phase
    int mUnk14F4;                                          // +0x14F4, 1: go to the next chant point
    int mUnk14F8;                                          // +0x14F8, 1: much damage, start phase 2
    int mComboWaitTime;                                    // +0x14FC, debug label "ComboWaitTime"
    const db::Skill* mNormalAttack;                        // +0x1500, "NormalAttackID"
    const db::Skill* mFlare;                               // +0x1504, "FlareID"
    const db::Skill* mFlarelus;                            // +0x1508, "FlarelusID"
    const db::Skill* mLightSword;                          // +0x150C, "LightSwordID"
    const db::Skill* mHighJumpAttack;                      // +0x1510, "HighJumpAttackID"
    const db::Skill* mHeal;                                // +0x1514, "HealID"
    const db::Skill* mThunder;                             // +0x1518, "ThunderID"
    ChantPoint mChantPoint[4];                             // +0x151C, "ChantPoint"
    int mUnk15EC;                                          // +0x15EC, frames since the start of mUnk15F0 or mUnk15F4
    int mUnk15F0;                                          // +0x15F0, 1 while a barrier appears
    int mUnk15F4;                                          // +0x15F4, 1 while a barrier breaks
    atn::EfpFile mUnk15F8;                                 // +0x15F8, ef_bs007a
    atn::EfpFile mUnk1604;                                 // +0x1604, ef_bs066e
    atn::EfpFile mUnk1610;                                 // +0x1610, ef_bs066c
    atn::EfpFile mUnk161C;                                 // +0x161C, ef_sk053a
    atn::EfpFile mUnk1628;                                 // +0x1628, ef_sk053b
    atn::EfpFile mUnk1634;                                 // +0x1634, ef_sk053c
    atn::EfpFile mUnk1640;                                 // +0x1640, ef_sk054d
    int mUnk164C;                                          // +0x164C, 1 while the camera looks at mUnk1654
    int mUnk1650;                                          // +0x1650, 1: the camera shall look at mUnk1654
    atn::Vector3 mUnk1654;                                 // +0x1654, 0x80256E58
    int mUnk1660;                                          // +0x1660, 0x80255AA4
    unsigned char mUnk1664[0x4];                           // +0x1664, unknown
    atn::Vector3 mUnk1668;                                 // +0x1668, position at the start of the chant
    atn::Vector3 mUnk1674;                                 // +0x1674, position of the thunder
    int mUnk1680;                                          // +0x1680, index in mChantPoint
    atn::Vector3 mUnk1684;                                 // +0x1684, position after the warp
    float mUnk1690;                                        // +0x1690, rotation after the warp
    atn::Vector3 mUnk1694;                                 // +0x1694, destination of the high jump attack
    Em101LittleZesya* mLittle;                             // +0x16A0, "LittleID"
    int mUnk16A4;                                          // +0x16A4, frames since the start
    int mUnk16A8;                                          // +0x16A8, frames until the actions are stopped
    int mUnk16AC;                                          // +0x16AC, 0x80255A38
    int mWaitFrame;                                        // +0x16B0, debug label "WaitFrame"
    float mAttackChanceFrame;                              // +0x16B4, debug label "AttackChanceFrame"
    atn::MindowsScopePtr mUnk16B8;                         // +0x16B8, destroyed at 0x8025605C
    int mDebugDisp;                                        // +0x16BC, debug label "DebugDisp"
    atn::Color mBarrierColor[5];                           // +0x16C0, debug labels "FireBarrier", "IceBarrier", none,
                                                           //          "ForestBarrier" and "HolyBarrier"

private:
    // Inlined at every use; the names are descriptive.
    void ResetAction();
    void EndCamera(GameCamera* camera);
    void StartWarp();     // action mode 12
    void StartBarrier();   // action mode 14
    void StartHighJump();  // action mode 9
    void StartChant();    // action mode 10
    const gs::WarpPoint* GetChantPoint() const;
    void GetWarpPosition(atn::Vector3& position, float& angle) const;
};

#endif  // EM101ELDERZESYA_H
