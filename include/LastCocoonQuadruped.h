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
    virtual void Damaged(AttackInfo& info, int unused);   // slot 13, 0x80460A94
    virtual void DamagedSub(AttackInfo& info);            // slot 14, 0x80460B48
    virtual void InitDamageSphere();                      // slot 18, 0x80460F18
    virtual void UpdateDamageSphere();                    // slot 19, 0x80461398
    virtual atn::Vector3 GetTargetPosition(int kind) const;  // slot 23, 0x80460EF0
    virtual float GetConditionEffScale() const { return 3.0f; }  // slot 34, 0x80468D40
    virtual bool IsAboutToAttack();                       // slot 55, 0x80468D18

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

    // The names are descriptive. Functions of an action are called while mActionMode has that number.
    void SelectTarget();                            // 0x804617A4, name descriptive: chooses the target
    void UpdateMove();                              // 0x80461838, name descriptive: moves in the normal mode
    void TurnAndMove(float speed, const atn::Vector3& rotation, float moveSpeed, int ignoreChara);  // 0x80462038, name descriptive: turns and moves
    void NodeCallback(atn::Matrix3x4* matrix, const atn::NodeChunk& node);  // 0x80462CCC, name descriptive: callback for the nodes of the model
    void SelectAction();                            // 0x80463174, name descriptive: starts the next action
    void UpdateNormal();                            // 0x804635B4, name descriptive: action 0
    void UpdateDeath();                             // 0x80463610, name descriptive: action 6, dies
    void ControlThrust();                           // removed by the linker, the name is descriptive
    void UpdateAction7();                           // 0x804638A4, name descriptive: action 7
    void UpdateAction8();                           // 0x80463C58, name descriptive: action 8
    void UpdateAction9();                           // 0x80463DCC, name descriptive: action 9
    void UpdateAction10();                          // 0x80463F20, name descriptive: action 10
    void UpdateAction11();                          // 0x80464608, name descriptive: action 11
    void UpdateAction12();                          // 0x80464CF0, name descriptive: action 12
    void UpdateAction13();                          // 0x80465294, name descriptive: action 13
    void UpdateAction14();                          // 0x804654F0, name descriptive: action 14
    void UpdateAction15();                          // 0x804655AC, name descriptive: action 15
    void UpdateAction16();                          // 0x80465B88, name descriptive: action 16
    void UpdateAction17();                          // 0x80466370, name descriptive: action 17
    void UpdateAction18();                          // 0x804666D8, name descriptive: action 18
    void UpdateAction19();                          // 0x80466868, name descriptive: action 19
    void StartNormal();                             // 0x80466974, name descriptive: starts action 0
    void StartDeath();                              // 0x80466A04, name descriptive: starts action 6
    void StartAction7();                            // 0x80466AE4, name descriptive: starts action 7
    void StartAction8();                            // 0x80466B8C, name descriptive: starts action 8
    void StartAction10();                           // 0x80466CA4, name descriptive: starts action 10
    void StartAction11();                           // 0x804672CC, name descriptive: starts action 11
    void StartAction12();                           // 0x804678F4, name descriptive: starts action 12
    void StartAction15(int no, atn::Vector3 position);  // 0x80467C18, name descriptive: starts action 15
    void StartAction19();  // 0x80467F50, name descriptive: starts action 19
    // Is it attacked; counts the calls. Writes a position and a rotation around y to escape to.
    bool FindEscapePosition(int* count, atn::Vector3* position, float* rotationY);  // 0x80468038, name descriptive
    void FindSidePosition(atn::Vector3* position, float* rotationY, const atn::Vector3& center, float angle, float length);  // 0x80468534, name descriptive
    atn::Vector3 FindFarPoint(int* id, int isSecondSide, int isFirstSide);  // 0x804687B0, name descriptive: point with the greatest distance to the players
    atn::Vector3 GetNextPoint(int id, int* nextId);   // 0x80468A08, name descriptive: point after a point
    bool MakePath(atn::NaturalCubicCurve* path, int id, int* lastId, int toFirstPoint);  // 0x80468B68, name descriptive: path from a point over the next one

    atn::LH_Binary mParamFile;          // +0x14B0: a file of database/chara/special/
    CharaTask* mTarget;                 // +0x14B8: 0, target
    int mActionState;                   // +0x14BC: 0, state of the current action
    int mActionTimer;                   // +0x14C0: 0, counter of the current action
    int mMoveState;                     // +0x14C4: 0, what 0x80463174 does next
    int mEscapeCount;                   // +0x14C8: 0, number of escapes
    int mUnk14CC;                       // +0x14CC: 0, only set by the constructor
    int mUnk14D0;                       // +0x14D0, never used
    atn::Vector3 mEscapePosition;       // +0x14D4: 0, position after action 8
    atn::Vector3 mEscapeRotation;       // +0x14E0: 0, rotation after action 8
    int mAction19Done;                  // +0x14EC: 0
    int mJumpCount;                     // +0x14F0: number of jumps
    int mJumpPointId;                   // +0x14F4: id of a point of the scene
    atn::Vector3 mUnk14F8;              // +0x14F8, never used
    atn::NaturalCubicCurve mJumpCurve;  // +0x1504: path of a jump
    CharaTask* mVictim;                 // +0x1554: 0, target of the actions 11 and 12
    int mCatchCount;                    // +0x1558: catches since the last fallen gimmick
    atn::Vector3 mMoveGoal;             // +0x155C
    atn::Vector3 mMoveVector;           // +0x1568
    CharaTask* mHoldChara;              // +0x1574: 0, character that action 13 holds
    atn::Matrix3x4 mHoldMatrix;         // +0x1578
    int mHoldHitCount;                  // +0x15A8: 0
    int mGimmickNo;                     // +0x15AC: number of a gimmick 1109
    atn::Vector3 mGimmickPosition;      // +0x15B0: 0
    atn::Vector3 mFrameMove;            // +0x15BC: 0, movement in a frame
    CharaTask* mAction17Target;         // +0x15C8: 0, target of action 17
    atn::Vector3 mBodyTurn;             // +0x15CC: 0, y turns the waist and the spine
    atn::ColliCapsule mCapsules[5];     // +0x15D8
    atn::EfpFile mBs042aEfp;            // +0x1790: ef_bs042a.efp
    atn::EfpFile mBs043aEfp;            // +0x179C: ef_bs043a.efp
    atn::ColliCapsule mDeathCapsule;    // +0x17A8, collision while it dies
    int mBattleEffectOn;                // +0x1800: 0, is an effect of BattleTask on the model
    atn::Vector3 mUnk1804;              // +0x1804, never used
    atn::Vector3 mUnk1810;              // +0x1810, never used
    int mUnk181C;                       // +0x181C, never used
    int mUnk1820;                       // +0x1820, never used
    atn::EffFile mSk043c01Eff;          // +0x1824: ef_sk043c_01.eff
    atn::EfpFile mSk043aEfp;            // +0x1830: ef_sk043a.efp
    atn::EffFile mSk043g01Eff;          // +0x183C: ef_sk043g_01.eff
    atn::EffFile mSk043g02Eff;          // +0x1848: ef_sk043g_02.eff
    int mUnk1854;                       // +0x1854, never used
    atn::Matrix3x4 mUnk1858;            // +0x1858, never used
    atn::Matrix3x4 mUnk1888;            // +0x1888, never used
    atn::Matrix3x4 mUnk18B8;            // +0x18B8, never used
    int mHitBySkill5BA;                 // +0x18E8: hit by the skill 0x5BA
    int mCameraActive;                  // +0x18EC: 0, does the camera look at the model
    atn::MindowsScopePtr mMindows;      // +0x18F0
    int mDebugDisp;                     // +0x18F4: 0
};

#endif  // LASTCOCOONQUADRUPED_H
