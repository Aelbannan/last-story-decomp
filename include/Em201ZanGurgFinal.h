#pragma once
#ifndef EM201ZANGURGFINAL_H
#define EM201ZANGURGFINAL_H

#include "EnemyTask.h"
#include "atn/EffFile.h"
#include "atn/EfpFile.h"
#include "atn/LH_Binary.h"
#include "atn/MindowsScopePtr.h"
#include "atn/ModelBase.h"
#include "atn/Vector3.h"

namespace db {
struct Skill;
}

namespace gs {
struct NpcSetPoint;
}

class PlayerTask;
struct ArmsParam;

// sizeof 0x1698 (operator new before 0x805A6068). Constructor 0x80264DB4, destructor 0x802652F4, vtable 0x80784DD8.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
// Member names: a word of the csv file, the debug menu or the user data is real, every other name is descriptive. An
// effect has the name of its file.
class Em201ZanGurgFinal : public EnemyTask {
public:
    Em201ZanGurgFinal(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~Em201ZanGurgFinal();                         // slot 0  0x802652F4
    virtual bool Query();                                 // slot 1  0x802655A8
    virtual void LoopExecute();                           // slot 2  0x80265B00
    virtual void Draw();                                  // slot 3  0x8026618C
    virtual void Damaged(AttackInfo& info, int a);        // slot 13 0x80266254
    virtual void DamagedSub(AttackInfo& info);            // slot 14 0x80266A24
    virtual int GetMagicGuardType(CharaTask* attacker, const db::Skill* skill,
                                  const atn::Vector3& a, const atn::Vector3& b) const;  // slot 17 0x8026FBB8
    virtual void SetComboParam(CharaTask* attacker);      // slot 21 0x80267C0C
    virtual int GetAttackedSpecialType(CharaTask* attacker);  // slot 24 0x80267B60
    virtual void StartAttackedSpecialType(int type, CharaTask* attacker);  // slot 25 0x80267B88
    virtual void PlayModelEfp();                          // slot 36 0x80267CB4
    virtual void StopModelEfp(unsigned int a);            // slot 37 0x80267E7C
    virtual bool vfunc55();                               // slot 55 0x8026FBD4

    void fn_8026580C();                     // reads the parameter file
    void fn_80266FC4();                     // chooses the target
    void fn_80267134();                     // moves
    void fn_802676BC();                     // chooses the next attack
    void fn_80267F88();                     // default action: walks to the target
    void fn_802682C4();                     // action 7
    void fn_802684C0();                     // action 8
    void fn_8026860C();                     // action 9
    void fn_80268CB4();                     // action 10
    void fn_80269168();                     // action 11
    void fn_802692B4();                     // action 12
    void fn_802696F8();                     // action 13: catches a character
    void fn_80269CBC();                     // action 14: catches the leader
    void fn_8026A010();                     // action 15: rush
    void fn_8026A34C();                     // action 16
    void fn_8026A4FC();                     // action 17: warp
    void fn_8026A5BC();                     // action 18: starts the action after the warp
    void fn_8026A628();                     // action 19: counter
    void fn_8026A774();                     // action 20
    void fn_8026A7AC();                     // action 21: dead
    void fn_8026A828();                     // action 22
    void fn_8026A8E4();                     // action 23
    void fn_8026A9A0();                     // action 24: throws the sword
    void fn_8026AC8C();                     // action 25
    void ResetAction();                     // 0x8026AF24, name descriptive: resets the counters of an action
    void fn_8026AF78();                     // starts action 6, the default action
    void fn_8026B008();                     // starts action 8
    void fn_8026B118();                     // starts action 9
    void fn_8026B430();                     // starts action 10
    void fn_8026B748();                     // starts action 11
    void fn_8026B9F0();                     // starts action 12
    void fn_8026BB08();                     // starts action 13
    void fn_8026BE2C();                     // starts action 14
    void fn_8026C150();                     // starts action 15
    void fn_8026C2C0();                     // starts action 16
    void fn_8026C3E0(int place, int nextAction);  // starts action 17
    void fn_8026C4E8(CharaTask* attacker);  // starts action 19
    void fn_8026C7A4();                     // starts action 20
    void fn_8026C844(atn::Vector3 direction);  // starts action 21
    void fn_8026CB50();                     // starts action 22
    void fn_8026CC28();                     // starts action 23
    void fn_8026CDB4();                     // starts action 24
    void fn_8026D058();                     // starts action 25
    void fn_8026D0F8(int state);            // the sword leaves the hand
    void fn_8026DB8C();                     // moves the sword
    void fn_8026F38C(int place, atn::Vector3& position, float& rotationY);  // place where a warp ends
    void fn_8026F9BC(const char* nodeName);  // explosion in front of him; the argument is not used

    void ExchangeSword(PlayerTask* player);  // inlined in 0x8026DB8C, the name is descriptive
    // Inlined everywhere, the name is descriptive. fn_802682C4 is short enough to be inlined in LoopExecute with it.
    void StartMotion(int motionNo, int loop, float speed = 1.0f, float frame = 0.0f) {
        mModel.mActiveSetNum = 1;
        mModel.mMotionSets[0].mWeight = 1.0f;
        mModel.SetMotionSpeed(0, speed);
        mModel.SetMotion(0, motionNo, frame, loop, 0, 0.1f, 1);
    }

    atn::LH_Binary mParamFile;      // +0x14B0, constructed at 0x80264DEC
    CharaTask* mTarget;             // +0x14B8, 0x80264E14
    int mActionTimer;               // +0x14BC, 0x80264E18
    int mSequence;                  // +0x14C0, "Sequence" of the parameter file: 0 or 1, the part of the battle
    int mActionState;               // +0x14C4, 0x80264E20
    float mUnk14C8;                 // +0x14C8, 0x80264E24
    int mUnk14CC;                   // +0x14CC, 0x80264E28
    int mUnk14D0;                   // +0x14D0, 0x80264E2C
    int mComboOK[6];                // +0x14D4, "ComboOK" of the parameter file (0x80265A54)
    int mUnk14EC;                   // +0x14EC, frames until the effect of action 16 ends (0x80264E30)
    int mUnk14F0;                   // +0x14F0, 0x80264E34
    atn::Vector3 mCenterPoint;      // +0x14F4, "CenterPoint" of the parameter file (0x80265894)
    int mAtkInterval;               // +0x1500, "AtkInterval" of the parameter file (0x80264E44)
    int mUnk1504;                   // +0x1504, 0x80264E48
    int mUnk1508;                   // +0x1508, 0x80264E4C
    CharaTask* mUnk150C;            // +0x150C, 0x802697E0
    atn::Vector3 mShotDirection;    // +0x1510, 0x802687DC
    atn::Vector3 mWarpPosition;     // +0x151C, 0x8026A560
    float mWarpRotationY;           // +0x1528, 0x8026A570
    int mAfterWarpAction;           // +0x152C, 0x80264E5C
    atn::Vector3 mMoveDirection;    // +0x1530, 0x8026C218
    float mUnk153C;                 // +0x153C, 0x80264E6C
    float mMoveDistance;            // +0x1540, 0x80264E70
    int mUnk1544;                   // +0x1544, 0x80264E74
    unsigned char mUnk1548[0x10];   // +0x1548, unknown
    atn::Vector3 mUnk1558;          // +0x1558, 0x8026CB1C
    atn::EfpFile mBs007aEfp;        // +0x1564, constructed at 0x80264E84
    atn::EfpFile mBs065aEfp;        // +0x1570, constructed at 0x80264E8C
    atn::EfpFile mBs065cEfp;        // +0x157C, constructed at 0x80264E94
    atn::EfpFile mBu031aEfp;        // +0x1588, constructed at 0x80264E9C
    atn::EfpFile mBs064aEfp;        // +0x1594, constructed at 0x80264EA4
    atn::EfpFile mBu032aEfp;        // +0x15A0, constructed at 0x80264EAC
    atn::EfpFile mBu033aEfp;        // +0x15AC, constructed at 0x80264EB4
    atn::EfpFile mBs063aEfp;        // +0x15B8, constructed at 0x80264EBC
    atn::EfpFile mBu040aEfp;        // +0x15C4, constructed at 0x80264EC4
    atn::EfpFile mBu040dEfp;        // +0x15D0, constructed at 0x80264ECC
    atn::EfpFile mBu040eEfp;        // +0x15DC, constructed at 0x80264ED4
    atn::EfpFile mBu040fEfp;        // +0x15E8, constructed at 0x80264EDC
    atn::EfpFile mBu040hEfp;        // +0x15F4, constructed at 0x80264EE4
    atn::EffFile mBu040g01Eff;      // +0x1600, constructed at 0x80264EEC
    atn::EfpFile mWe006Efp;         // +0x160C, constructed at 0x80264EF4
    atn::EfpFile mBs073fEfp;        // +0x1618, constructed at 0x80264EFC
    Arms* mSword;                   // +0x1624, sword that was thrown; after an exchange that of the leader (0x80265294)
    Arms* mOwnSword;                // +0x1628, his own sword (0x80265298)
    int mUnk162C;                   // +0x162C, 0x80264F04
    int mSwordOut;                  // +0x1630, is the sword out of his hand (0x80264F10)
    int mShieldBroken;              // +0x1634, is the shield broken (0x80264F18)
    int mUnk1638;                   // +0x1638, 0x80264F1C
    int mUnk163C;                   // +0x163C, 0x80264F20
    int mUnk1640;                   // +0x1640, 0x80264F24
    int mUnk1644;                   // +0x1644, 0x80264F28
    int mUnk1648;                   // +0x1648, 0x80264F2C
    int mUnk164C;                   // +0x164C, 0x80264F30
    int mUnk1650;                   // +0x1650, 0x80264F34
    int mUnk1654;                   // +0x1654, 0x80264F38
    int mShieldHP;                  // +0x1658, strength of the shield (0x80265780)
    int mMaxShieldHP;               // +0x165C, "ShieldHP" of the parameter file (0x80265778)
    int mSwordState;                // +0x1660, state of the sword: 0 thrown, 1 falls, 2 on the ground, 3 with the leader
    float mSwordAngle;              // +0x1664, angle of the falling sword (0x8026D8FC)
    float mSwordRate;               // +0x1668, how far the sword has come, 0 to 1 (0x8026D2CC)
    atn::Vector3 mSwordStart;       // +0x166C, where the sword starts (0x8026D2FC)
    atn::Vector3 mSwordEnd;         // +0x1678, where the sword ends (0x8026D3A8)
    int mSwordHitId;                // +0x1684, hit id of the sword (0x8026D438)
    int mUnk1688;                   // +0x1688, 0x80264F3C
    atn::MindowsScopePtr mMindows;  // +0x168C, destroyed at 0x8026536C
    int mDebugDisp;                 // +0x1690, debug label "DebugDisp"
    // +0x1694: tail padding or an unused member
};

#endif  // EM201ZANGURGFINAL_H
