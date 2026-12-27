#pragma once
#ifndef DB_STRATEGYAITABLE_H
#define DB_STRATEGYAITABLE_H

// Record of /boot/strategy_ai_table.csv, sizeof 0x20: an AiParam::mNumber for every kind of character (0x801546F4). The
// name is descriptive.
struct StrategyAi {
    int mUnk00;      // +0x00, column 2, compared with GameTask::mUnk5644
    int mType;       // +0x04, 0 "ATTACK", 1 "GUARD", 2 all others
    int mUnk08[6];   // +0x08, index is CharaTask::fn_8015487C
};

extern "C" {
void fn_8021CCC4();                               // reads the file
const StrategyAi* fn_8021CF08(int no, int type);  // 0 if there is none
}

#endif  // DB_STRATEGYAITABLE_H
