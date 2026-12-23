#pragma once
#ifndef GAMETIMER_H
#define GAMETIMER_H

#include "atn/Task.h"

// Event timer, sizeof 0x58. Creator 0x803CE4B0 with the constructor inlined in it, destructor 0x803CE550,
// vtable 0x8078BE08.
class GameTimer : public atn::Task {
public:
    explicit GameTimer(atn::Task* parent) : atn::Task(parent), mUnk48(0), mUnk4C(0), mUnk50(0), mUnk54(1) {}
    virtual ~GameTimer();        // slot 0, 0x803CE550
    virtual bool Query();        // slot 1, 0x803CE5B0
    virtual void LoopExecute();  // slot 2, 0x803CE5DC
    virtual void Draw();         // slot 3, 0x803CE684

    // 0x803CE4B0. Named like the creators in LastWorld_tools.rso.
    static GameTimer* SetTask(atn::Task* parent);

    void fn_803CE688(int time, int countDown);  // starts the timer
    void fn_803CE6BC(int pause);                // pauses or resumes it
    void fn_803CE6FC();                         // stops it
    void fn_803CE708(int time);                 // adds time
    void fn_803CE738(int time);                 // subtracts time
    void fn_803CE768();                         // reads the state back from GameTask
    void fn_803CE7E0();                         // keeps the state in GameTask

    static GameTimer* instance_;  // 0x8087F488, name as in the other task singletons

    int mUnk48;  // +0x48, 0 = stopped, 1 = running, 2 = paused
    int mUnk4C;  // +0x4C, current time
    int mUnk50;  // +0x50, time at which it stops
    int mUnk54;  // +0x54, counts down if set
};

#endif  // GAMETIMER_H
