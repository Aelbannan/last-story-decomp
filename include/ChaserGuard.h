#pragma once
#ifndef CHASERGUARD_H
#define CHASERGUARD_H

#include "CharaManager.h"
#include "atn/Vector3.h"
#include "std/vector.h"

// Guard of the chase game (table record 0x35, see ChaseManager). sizeof 0x1520 (operator new(0x1520)
// at 0x805A5BFC). Constructor 0x8017CB9C, destructor 0x8017D000, vtable 0x8077C970 (60 slots, none
// added). Base list: EnemyTask.
// The method names are descriptive.
class ChaserGuard : public EnemyTask {
public:
    // The constructor takes (parent, scene record); the class of the record is not declared yet. It
    // reads +0x04 position, +0x14 rotation y, +0x20 character id and +0x2C point list as text.
    virtual ~ChaserGuard();      // slot 0, 0x8017D000
    virtual void LoopExecute();  // slot 2, 0x8017D0B0
    virtual void Draw();         // slot 3, 0x8017D138

    void SetState(int state);    // 0x8017F4A0
    bool CheckPlayer();          // 0x8017FBEC, true while a player is seen; keeps his position

    int mState;                  // +0x14B0; ChaseManager counts the guards in states 1 to 4
    PlayerTask* mTarget;         // +0x14B4, result of ChaseManager::GetTargetPlayer (0x8017E650)
    atn::Vector3 mUnk14B8;       // +0x14B8, where the player was last seen
    atn::Vector3 mUnk14C4;       // +0x14C4, mPosition - mUnk14B8 at that time; not set by the constructor
    int mUnk14D0;                // +0x14D0, frames the player was seen in a row (0x8017F118)
    int mUnk14D4;                // +0x14D4, frames the player was not seen in a row (0x8017F118)
    int mUnk14D8;                // +0x14D8
    atn::Vector3 mStartPosition;  // +0x14DC, from the scene record
    float mStartRotation;        // +0x14E8, from the scene record
    std::vector<int> mPoints;    // +0x14EC, one-based numbers of the points of the patrol (0x803C17FC)
    unsigned int mPointIndex;    // +0x14F8, index into mPoints, wraps around (0x8017F348)
    int mUnk14FC;                // +0x14FC, 1 on the way back, 0 at the next point
    float mUnk1500;              // +0x1500, 1 or -1, side to which the head turns
    int mUnk1504;                // +0x1504, 1 while the player is seen (0x8017E650)
    int mUnk1508;                // +0x1508, frames in state 1
    int mUnk150C;                // +0x150C, not set by the constructor
    atn::Vector3 mUnk1510;       // +0x1510, position when state 3 starts (0x8017F4A0)
};

#endif  // CHASERGUARD_H
