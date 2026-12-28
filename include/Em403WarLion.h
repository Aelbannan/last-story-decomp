#pragma once
#ifndef EM403WARLION_H
#define EM403WARLION_H

#include "EnemyTask.h"
#include "atn/NaturalCubicCurve.h"
#include "atn/EfpFile.h"
#include "atn/Matrix3x4.h"
#include "atn/MindowsScopePtr.h"
#include "atn/Vector3.h"

// sizeof 0x1610 (operator new before 0x805A57E0). Constructor 0x80322C68, destructor 0x80322E10, vtable 0x80788BD0.
// A member typed int that is only ever cleared or tested may be a pointer or a flag; addresses name one access.
// Member names: a word of the csv file, the debug menu or the user data is real, every other name is descriptive. An
// effect has the name of its file.
class Em403WarLion : public EnemyTask {
public:
    Em403WarLion(atn::Task* parent, int charaId);

    virtual ~Em403WarLion();                             // slot 0  0x80322E10
    virtual bool Query();                                // slot 1  0x80322F74
    virtual void LoopExecute();                          // slot 2  0x80323690
    virtual void Draw();                                 // slot 3  0x80323C6C
    virtual void UpdateCollision();                      // slot 6  0x80325BA0
    virtual void ControlMotion();                        // slot 7  0x803252E0
    virtual void Damaged(AttackInfo& info, int unused);  // slot 13 0x80323CDC
    virtual void DamagedSub(AttackInfo& info);           // slot 14 0x80323E50
    virtual void InitDamageSphere();                     // slot 18 0x80325F2C
    virtual void UpdateDamageSphere();                   // slot 19 0x80326798
    virtual float GetConditionEffScale() const { return 3.6f; }  // slot 34 0x8032C524
    virtual atn::Vector3 GetConditionEffOffset() const;  // slot 35 0x8032418C
    virtual bool IsAboutToAttack();                      // slot 55 0x8032C4F8
    virtual void ControlDead();                          // slot 57 0x80329E34

private:
    // Inlined helpers; the names are descriptive.
    void ResetAction(int action);
    void SetMotion(int motionNo, float frame, int loop, int force);
    void PlayDiveEffect();
    void StartAction17();
    void StartAction18(float speed);

    // The names are descriptive. Functions of an action are called while mActionMode has that number.
    bool IsAngry() const { return mAngryTimer > 0; }  // 0x80323C18, name descriptive: weak: is it angry
    void InitMindows();  // not in the game; the name is descriptive
    void UpdateMove();  // 0x803241E8, name descriptive: moves in the normal mode
    void TurnAndMove(float speed, const atn::Vector3& targetRotation, float moveSpeed, int ignoreChara);  // 0x80324A38, name descriptive: turns and moves
    void MotionCallback(atn::MotionBuffer* buffers, int count);                           // 0x803256F8, name descriptive: motion callback
    void NodeCallback(atn::Matrix3x4* matrix, const atn::NodeChunk& node);                // 0x803258D4, name descriptive: node callback
    void SelectAction();  // 0x803267E8, name descriptive: starts the next action
    int FindGround(atn::ColliResult* entry, const atn::Vector3& position);  // inlined in 0x80328270 and 0x8032853C
    void StartAction8(int fast);  // 0x80326E60, name descriptive: starts action 8
    void StartAction9();      // 0x80326F0C, name descriptive: starts action 9
    void StartAction10();     // 0x80327018, name descriptive: starts action 10
    void StartAction21();     // 0x80327118, name descriptive: starts action 21
    void StartAction11();     // 0x803271A4, name descriptive: starts action 11
    void StartAction13();     // 0x803272A8, name descriptive: starts action 13
    void StartAction14();     // 0x803278B4, name descriptive: starts action 14
    void StartRush();         // 0x803279D4, name descriptive: starts action 15
    void StartLeap();         // 0x80327A64, name descriptive: starts action 16
    void UpdateAction6();     // 0x80327E1C, name descriptive: action 6
    void UpdateAction7();     // 0x80327E78, name descriptive: action 7
    void UpdateAction8();     // 0x80327EF0, name descriptive: action 8
    void UpdateAction9();     // 0x80328270, name descriptive: action 9
    void UpdateAction10();    // 0x8032853C, name descriptive: action 10
    void UpdateAction21();    // 0x803288C4, name descriptive: action 21
    void UpdateAction11();    // 0x803289EC, name descriptive: action 11
    void UpdateAction12();    // 0x80328B74, name descriptive: action 12
    void UpdateAction13();    // 0x80328C6C, name descriptive: action 13
    void UpdateAction14();    // 0x8032932C, name descriptive: action 14
    void UpdateRush();        // 0x8032943C, name descriptive: action 15, rushes to mMoveGoal
    void UpdateLeap();        // 0x80329744, name descriptive: action 16, leaps at the target and holds it
    void UpdateAction17();    // 0x80329A20, name descriptive: action 17
    void UpdateAction19();    // 0x80329C7C, name descriptive: action 19
    void UpdateAction18();    // 0x80329CFC, name descriptive: action 18
    void UpdateAction20();    // 0x80329D7C, name descriptive: action 20
    // Is it attacked; counts the calls. Writes a position and a rotation around y to escape to.
    bool FindEscapePosition(int* count, atn::Vector3* position, float* rotationY);  // 0x80329ED8, name descriptive
    void FindSidePosition(atn::Vector3* position, float* rotationY, const atn::Vector3& center, float angle, float length);  // 0x8032A3D4, name descriptive
    atn::Vector3 FindFarPoint(int* id, int isSecondSide, int isFirstSide);  // 0x8032A650, name descriptive: point with the greatest distance to the players
    atn::Vector3 GetNextPoint(int id, int* nextId);   // 0x8032A894, name descriptive: point after a point
    bool MakePath(atn::NaturalCubicCurve* path, int id, int* lastId);  // 0x8032A9F4, name descriptive: path from a point over the next one
    bool AdjustJumpCount(int* count, int id);  // 0x8032C3CC, name descriptive: counts up until the jumps end at a point of the other kind

    atn::Vector3 mBodyTurn;             // +0x14B0, 0x80322C90: y is the turn of a node
    CharaTask* mTarget;                 // +0x14BC, 0x80322CA8
    int mUnk14C0;                       // +0x14C0, 0x80322CAC, only set by the constructor
    int mActionState;                   // +0x14C4, 0x80322CB0
    int mActionTimer;                   // +0x14C8, 0x80322CB4
    int mMoveState;                     // +0x14CC, 0x80322CB8: 0: usual, 1: jumps between points, 2: jumps end, 3: looks for a victim, 4: catches it
    int mEscapeCount;                   // +0x14D0, 0x80322CBC
    int mUnk14D4;                       // +0x14D4, 0x80322CC0, only set by the constructor
    unsigned char mUnk14D8[0x4];        // +0x14D8, never used
    atn::Vector3 mEscapePosition;       // +0x14DC, 0x80328AE0
    atn::Vector3 mEscapeRotation;       // +0x14E8, 0x80328B3C
    int mUnk14F4;                       // +0x14F4, 0x80322CDC, only set by the constructor
    int mJumpCount;                     // +0x14F8, 0x8032384C
    int mJumpPointId;                   // +0x14FC, 0x803237D8
    atn::Vector3 mMoveGoal;             // +0x1500, 0x80326A18
    atn::Vector3 mMoveVector;           // +0x150C, 0x80327988
    atn::Vector3 mGoalRotation;         // +0x1518, 0x8032794C
    atn::NaturalCubicCurve mJumpCurve;  // +0x1524, 0x8032A9F4: path of a jump
    atn::Vector3 mLeapStart;            // +0x1574, 0x80327B18
    atn::Vector3 mLeapEnd;              // +0x1580, 0x80327B34
    unsigned char mUnk158C[0xC];        // +0x158C, never used
    CharaTask* mHoldChara;              // +0x1598, 0x80322D18: character that is held
    atn::Matrix3x4 mHoldMatrix;         // +0x159C, 0x80323BC4: where it is held
    int mHoldHitCount;                  // +0x15CC, 0x80322D1C
    int mUnk15D0;                       // +0x15D0, 0x80322D20, only set by the constructor
    int mStartAction9;                  // +0x15D4, 0x80322D24: the anger is over
    int mStartAction10;                 // +0x15D8, 0x80322D28: never set
    int mStartAction21;                 // +0x15DC, 0x80322D2C
    int mAction11Notified;              // +0x15E0, 0x80322D30
    int mJumpNotified;                  // +0x15E4, 0x80322D34
    int mHoldNotified;                  // +0x15E8, 0x80322D38
    int mAngryTimer;                    // +0x15EC, 0x80322D3C
    int mAngryHitCount;                 // +0x15F0, 0x80322D40
    int mDizzyHitCount;                 // +0x15F4, 0x80322D44
    int mAttackHitId;                   // +0x15F8, 0x80323860
    atn::EfpFile mBs001aEfp;            // +0x15FC, constructed at 0x80322D48
    atn::MindowsScopePtr mMindows;      // +0x1608, destroyed at 0x80322E58
    int mDebugDisp;                     // +0x160C, 0x80322D84, "DebugDisp"
};

#endif  // EM403WARLION_H
