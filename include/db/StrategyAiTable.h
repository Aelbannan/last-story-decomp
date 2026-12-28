#pragma once
#ifndef DB_STRATEGYAITABLE_H
#define DB_STRATEGYAITABLE_H

// Record of /boot/strategy_ai_table.csv, sizeof 0x20: an db::AITable::mNumber for every kind of character (0x801546F4).
// The name is descriptive.
struct StrategyAi {
    int mNo;            // +0x00, column 2, compared with GameTask::mStrategyAiId
    int mType;          // +0x04, column 「作戦タイプ」, 0 "ATTACK", 1 "GUARD", 2 all others
    int mAiNumbers[6];  // +0x08, index is CharaTask::GetAiKind
};

void LoadStrategyAiTable();                       // 0x8021CCC4, name descriptive: reads the file
const StrategyAi* FindStrategyAi(int no, int type);  // 0x8021CF08, name descriptive: 0 if there is none

#endif  // DB_STRATEGYAITABLE_H
