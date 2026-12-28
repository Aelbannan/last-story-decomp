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
    virtual void Damaged(AttackInfo& info, int a);       // slot 13 0x80323CDC
    virtual void DamagedSub(AttackInfo& info);           // slot 14 0x80323E50
    virtual void InitDamageSphere();                     // slot 18 0x80325F2C
    virtual void UpdateDamageSphere();                   // slot 19 0x80326798
    virtual float GetConditionEffScale() const { return 3.6f; }  // slot 34 0x8032C524
    virtual atn::Vector3 GetConditionEffOffset() const;  // slot 35 0x8032418C
    virtual bool vfunc55();                              // slot 55 0x8032C4F8
    virtual void vfunc57();                              // slot 57 0x80329E34

private:
    // Inlined helpers; the names are descriptive.
    void ResetAction(int action);
    void SetMotion(int motionNo, float frame, int loop, int a);
    void PlayDiveEffect();
    void StartAction17();
    void StartAction18(float speed);

    // The names are unknown. Functions of an action are called while mActionMode has that number.
    bool fn_80323C18() const { return mAngryTimer > 0; }  // weak: is it angry
    void InitMindows();  // not in the game; the name is descriptive
    void fn_803241E8();                                // moves in the normal mode
    void fn_80324A38(float speed, const atn::Vector3& rotation, float moveSpeed, int a);  // turns and moves
    void fn_803256F8(atn::MotionBuffer* buffers, int count);                              // motion callback
    void fn_803258D4(atn::Matrix3x4* matrix, const atn::NodeChunk& node);                 // node callback
    void fn_803267E8();       // starts the next action
    int FindGround(atn::ColliEntry* entry, const atn::Vector3& position);  // inlined in 0x80328270 and 0x8032853C
    void fn_80326E60(int a);  // starts action 8
    void fn_80326F0C();       // starts action 9
    void fn_80327018();       // starts action 10
    void fn_80327118();       // starts action 21
    void fn_803271A4();       // starts action 11
    void fn_803272A8();       // starts action 13
    void fn_803278B4();       // starts action 14
    void fn_803279D4();       // starts action 15
    void fn_80327A64();       // starts action 16
    void fn_80327E1C();       // action 6
    void fn_80327E78();       // action 7
    void fn_80327EF0();       // action 8
    void fn_80328270();       // action 9
    void fn_8032853C();       // action 10
    void fn_803288C4();       // action 21
    void fn_803289EC();       // action 11
    void fn_80328B74();       // action 12
    void fn_80328C6C();       // action 13
    void fn_8032932C();       // action 14
    void fn_8032943C();       // action 15
    void fn_80329744();       // action 16
    void fn_80329A20();       // action 17
    void fn_80329C7C();       // action 19
    void fn_80329CFC();       // action 18
    void fn_80329D7C();       // action 20
    // Is it attacked; counts the calls. Writes a position and a rotation around y to escape to.
    bool fn_80329ED8(int* count, atn::Vector3* position, float* rotationY);
    void fn_8032A3D4(atn::Vector3* position, float* rotationY, const atn::Vector3& center, float angle, float length);
    atn::Vector3 fn_8032A650(int* id, int a, int b);  // point with the greatest distance to the players
    atn::Vector3 fn_8032A894(int id, int* nextId);    // point after a point
    bool fn_8032A9F4(atn::NaturalCubicCurve* path, int id, int* lastId);  // path from a point over the next one
    bool fn_8032C3CC(int* count, int id);  // counts up until the jumps end at a point of the other kind

    atn::Vector3 mBodyTurn;             // +0x14B0, 0x80322C90: y is the turn of a node
    CharaTask* mTarget;                 // +0x14BC, 0x80322CA8
    int mUnk14C0;                       // +0x14C0, 0x80322CAC
    int mActionState;                   // +0x14C4, 0x80322CB0
    int mActionTimer;                   // +0x14C8, 0x80322CB4
    int mUnk14CC;                       // +0x14CC, 0x80322CB8
    int mUnk14D0;                       // +0x14D0, 0x80322CBC
    int mUnk14D4;                       // +0x14D4, 0x80322CC0
    unsigned char mUnk14D8[0x4];        // +0x14D8, unknown
    atn::Vector3 mEscapePosition;       // +0x14DC, 0x80328AE0
    atn::Vector3 mEscapeRotation;       // +0x14E8, 0x80328B3C
    int mUnk14F4;                       // +0x14F4, 0x80322CDC
    int mJumpCount;                     // +0x14F8, 0x8032384C
    int mJumpPointId;                   // +0x14FC, 0x803237D8
    atn::Vector3 mMoveGoal;             // +0x1500, 0x80326A18
    atn::Vector3 mMoveVector;           // +0x150C, 0x80327988
    atn::Vector3 mGoalRotation;         // +0x1518, 0x8032794C
    atn::NaturalCubicCurve mJumpCurve;  // +0x1524, 0x8032A9F4: path of a jump
    atn::Vector3 mLeapStart;            // +0x1574, 0x80327B18
    atn::Vector3 mLeapEnd;              // +0x1580, 0x80327B34
    unsigned char mUnk158C[0xC];        // +0x158C, unknown
    CharaTask* mHoldChara;              // +0x1598, 0x80322D18: character that is held
    atn::Matrix3x4 mHoldMatrix;         // +0x159C, 0x80323BC4: where it is held
    int mUnk15CC;                       // +0x15CC, 0x80322D1C
    int mUnk15D0;                       // +0x15D0, 0x80322D20
    int mUnk15D4;                       // +0x15D4, 0x80322D24
    int mUnk15D8;                       // +0x15D8, 0x80322D28
    int mUnk15DC;                       // +0x15DC, 0x80322D2C
    int mUnk15E0;                       // +0x15E0, 0x80322D30
    int mUnk15E4;                       // +0x15E4, 0x80322D34
    int mUnk15E8;                       // +0x15E8, 0x80322D38
    int mAngryTimer;                    // +0x15EC, 0x80322D3C
    int mUnk15F0;                       // +0x15F0, 0x80322D40
    int mUnk15F4;                       // +0x15F4, 0x80322D44
    int mAttackHitId;                   // +0x15F8, 0x80323860
    atn::EfpFile mBs001aEfp;            // +0x15FC, constructed at 0x80322D48
    atn::MindowsScopePtr mMindows;      // +0x1608, destroyed at 0x80322E58
    int mDebugDisp;                     // +0x160C, 0x80322D84, "DebugDisp"
};

#endif  // EM403WARLION_H
