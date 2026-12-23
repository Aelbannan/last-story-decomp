#ifndef BATTLE_RESULT_H
#define BATTLE_RESULT_H

#include "atn/Task.h"
#include "atn/static_vector.h"

class BattleResult : public atn::Task {
public:
    virtual ~BattleResult();   // slot 0 0x800F015C
    virtual bool Query();      // slot 1 0x800F01BC
    virtual void LoopExecute();  // slot 2 0x800F03C4
    virtual void Draw();       // slot 3 0x800F0BC0

    // Inlined in 0x800EE360, the name is descriptive.
    void AddChara(int id) {
        if (mTreasures.size() < 2) {
            mTreasures.push_back(id);
        }
    }

    unsigned char mUnk48[0x128];               // +0x48, unknown
    atn::static_vector<int, 2> mTreasures;     // +0x170, treasures that the script adds to the result (0x803A6C50)
};

#endif  // BATTLE_RESULT_H
