#pragma once
#ifndef LASTCOCOONQUADRUPED_H
#define LASTCOCOONQUADRUPED_H

#include "EnemyTask.h"
#include "atn/NaturalCubicCurve.h"
#include "atn/ColliCapsule.h"
#include "atn/EffFile.h"
#include "atn/EfpFile.h"
#include "atn/LH_Binary.h"
#include "atn/MindowsScopePtr.h"
#include "atn/NodeChunk.h"
#include "atn/Vector3.h"

namespace gs {
struct NpcSetPoint;
}

// Four-legged form of the last cocoon. sizeof 0x18F8 (operator new in 0x805A5378), constructor 0x8045FAB0, primary vtable
// 0x8078F980. Numbers behind the offsets are the values set by the constructor.
// Member names: a word of the csv file, the debug menu or the user data is real, every other name is descriptive. An
// effect has the name of its file.
class LastCocoonQuadruped : public EnemyTask {
public:
    LastCocoonQuadruped(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~LastCocoonQuadruped() {}                     // slot 0, 0x80468D48
    virtual bool Query();                                 // slot 1, 0x8045FE70
    virtual void LoopExecute();                           // slot 2, 0x80460458
    virtual void Draw();                                  // slot 3, 0x80460A90
    virtual void UpdateCollision();                       // slot 6, 0x80461520
    virtual void ControlMotion();                         // slot 7, 0x804628B4
    virtual void Damaged(AttackInfo& info, int a);        // slot 13, 0x80460A94
    virtual void DamagedSub(AttackInfo& info);            // slot 14, 0x80460B48
    virtual void InitDamageSphere();                      // slot 18, 0x80460F18
    virtual void UpdateDamageSphere();                    // slot 19, 0x80461398
    virtual atn::Vector3 GetTargetPosition(int a) const;  // slot 23, 0x80460EF0
    virtual float GetConditionEffScale() const { return 3.0f; }  // slot 34, 0x80468D40
    virtual bool vfunc55();                               // slot 55, 0x80468D18

private:
    // Inlined helpers; the names are descriptive.
    void ResetAction(int action);
    void SetMotion(int motionNo, float frame, int loop);
    void StartAction9();
    void StartAction13();
    void StartAction14();
    void StartAction16();
    void StartAction17(CharaTask* target);
    void StartAction18();

    // The names are unknown. Functions of an action are called while mActionMode has that number.
    void fn_804617A4();                             // chooses the target
    void fn_80461838();                             // moves in the normal mode
    void fn_80462038(float speed, const atn::Vector3& rotation, float moveSpeed, int a);  // turns and moves
    void fn_80462CCC(atn::Matrix3x4* matrix, const atn::NodeChunk& node);  // callback for the nodes of the model
    void fn_80463174();                             // starts the next action
    void fn_804635B4();                             // action 0
    void fn_80463610();                             // action 6, dies
    void ControlThrust();                           // removed by the linker, the name is descriptive
    void fn_804638A4();                             // action 7
    void fn_80463C58();                             // action 8
    void fn_80463DCC();                             // action 9
    void fn_80463F20();                             // action 10
    void fn_80464608();                             // action 11
    void fn_80464CF0();                             // action 12
    void fn_80465294();                             // action 13
    void fn_804654F0();                             // action 14
    void fn_804655AC();                             // action 15
    void fn_80465B88();                             // action 16
    void fn_80466370();                             // action 17
    void fn_804666D8();                             // action 18
    void fn_80466868();                             // action 19
    void fn_80466974();                             // starts action 0
    void fn_80466A04();                             // starts action 6
    void fn_80466AE4();                             // starts action 7
    void fn_80466B8C();                             // starts action 8
    void fn_80466CA4();                             // starts action 10
    void fn_804672CC();                             // starts action 11
    void fn_804678F4();                             // starts action 12
    void fn_80467C18(int no, atn::Vector3 position);  // starts action 15
    void fn_80467F50();                             // starts action 19
    // Is it attacked; counts the calls. Writes a position and a rotation around y to escape to.
    bool fn_80468038(int* count, atn::Vector3* position, float* rotationY);
    void fn_80468534(atn::Vector3* position, float* rotationY, const atn::Vector3& center, float angle, float length);
    atn::Vector3 fn_804687B0(int* id, int a, int b);  // point with the greatest distance to the players
    atn::Vector3 fn_80468A08(int id, int* nextId);    // point after a point
    bool fn_80468B68(atn::NaturalCubicCurve* path, int id, int* lastId, int a);  // path from a point over the next one

    atn::LH_Binary mParamFile;          // +0x14B0: a file of database/chara/special/
    CharaTask* mTarget;                 // +0x14B8: 0, target
    int mActionState;                   // +0x14BC: 0, state of the current action
    int mActionTimer;                   // +0x14C0: 0, counter of the current action
    int mUnk14C4;                       // +0x14C4: 0, what 0x80463174 does next
    int mEscapeCount;                   // +0x14C8: 0, number of escapes
    int mUnk14CC;                       // +0x14CC: 0
    int mUnk14D0;                       // +0x14D0
    atn::Vector3 mEscapePosition;       // +0x14D4: 0, position after action 8
    atn::Vector3 mEscapeRotation;       // +0x14E0: 0, rotation after action 8
    int mUnk14EC;                       // +0x14EC: 0
    int mJumpCount;                     // +0x14F0: number of jumps
    int mJumpPointId;                   // +0x14F4: id of a point of the scene
    atn::Vector3 mUnk14F8;              // +0x14F8
    atn::NaturalCubicCurve mJumpCurve;  // +0x1504: path of a jump
    CharaTask* mUnk1554;                // +0x1554: 0, target of the actions 11 and 12
    int mUnk1558;                       // +0x1558: 1
    atn::Vector3 mMoveGoal;             // +0x155C
    atn::Vector3 mMoveVector;           // +0x1568
    CharaTask* mHoldChara;              // +0x1574: 0, character that action 13 holds
    atn::Matrix3x4 mHoldMatrix;         // +0x1578
    int mUnk15A8;                       // +0x15A8: 0
    int mGimmickNo;                     // +0x15AC: number of a gimmick 1109
    atn::Vector3 mGimmickPosition;      // +0x15B0: 0
    atn::Vector3 mFrameMove;            // +0x15BC: 0, movement in a frame
    CharaTask* mUnk15C8;                // +0x15C8: 0, target of action 17
    atn::Vector3 mBodyTurn;             // +0x15CC: 0, y turns the waist and the spine
    atn::ColliCapsule mCapsules[5];     // +0x15D8
    atn::EfpFile mBs042aEfp;            // +0x1790: ef_bs042a.efp
    atn::EfpFile mBs043aEfp;            // +0x179C: ef_bs043a.efp
    atn::ColliCapsule mUnk17A8;         // +0x17A8
    int mBattleEffectOn;                // +0x1800: 0, is an effect of BattleTask on the model
    atn::Vector3 mUnk1804;              // +0x1804
    atn::Vector3 mUnk1810;              // +0x1810
    int mUnk181C;                       // +0x181C
    int mUnk1820;                       // +0x1820
    atn::EffFile mSk043c01Eff;          // +0x1824: ef_sk043c_01.eff
    atn::EfpFile mSk043aEfp;            // +0x1830: ef_sk043a.efp
    atn::EffFile mSk043g01Eff;          // +0x183C: ef_sk043g_01.eff
    atn::EffFile mSk043g02Eff;          // +0x1848: ef_sk043g_02.eff
    int mUnk1854;                       // +0x1854
    atn::Matrix3x4 mUnk1858;            // +0x1858
    atn::Matrix3x4 mUnk1888;            // +0x1888
    atn::Matrix3x4 mUnk18B8;            // +0x18B8
    int mHitBySkill5BA;                 // +0x18E8: hit by the skill 0x5BA
    int mCameraActive;                  // +0x18EC: 0, does the camera look at the model
    atn::MindowsScopePtr mMindows;      // +0x18F0
    int mDebugDisp;                     // +0x18F4: 0
};

#endif  // LASTCOCOONQUADRUPED_H
