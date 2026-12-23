#pragma once
#ifndef CHASERNPC_H
#define CHASERNPC_H

#include "CharaManager.h"
#include "atn/Matrix3x4.h"
#include "std/vector.h"

// Character that the player follows in the chase game. sizeof 0x1508 (operator new(0x1508) at
// 0x805A5C30). Constructor 0x801805A4, destructor 0x80180960, vtable 0x8077CAE8 (60 slots, none
// added). Base list: EnemyTask, not NpcTask. There is one at a time.
// The method names are descriptive.
class ChaserNpc : public EnemyTask {
public:
    // The constructor takes the same arguments as the one of ChaserGuard and sets sInstance last.
    virtual ~ChaserNpc();        // slot 0, 0x80180960
    virtual void LoopExecute();  // slot 2, 0x801809F4
    virtual void Draw();         // slot 3, 0x80180ADC

    static ChaserNpc* GetInstance();  // 0x8018059C

    void SetState(int state);    // 0x8018161C
    void Start();                // 0x8018120C, state 1
    void Move();                 // 0x80181284, state 3

private:
    static ChaserNpc* sInstance;  // 0x8087F090

    int mState;                  // +0x14B0, 0 to 5
    std::vector<int> mPoints;    // +0x14B4, numbers of the points of the route
    int mPointIndex;             // +0x14C0, index into mPoints, -1 if none
    float mUnk14C4;              // +0x14C4, speed; the debug text prints it after "V"
    int mUnk14C8;                // +0x14C8, frames in state 3, counted down in state 1
    int mUnk14CC;                // +0x14CC, frames without a clear line to the player (0x8018128C)
    int mUnk14D0;                // +0x14D0, frames until the next catch is possible, counts down
    atn::Matrix3x4 mUnk14D4;     // +0x14D4, transformation in front of the player in state 4 (0x8018161C);
                                 //          not set by the constructor
};

#endif  // CHASERNPC_H
