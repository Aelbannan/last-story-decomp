#ifndef BATTLE_RESULT_H
#define BATTLE_RESULT_H

#include "atn/Task.h"

class BattleResult : public atn::Task {
public:
    virtual ~BattleResult();   // slot 0 0x800F015C
    virtual bool Query();      // slot 1 0x800F01BC
    virtual void LoopExecute();  // slot 2 0x800F03C4
    virtual void Draw();       // slot 3 0x800F0BC0
};

#endif  // BATTLE_RESULT_H
