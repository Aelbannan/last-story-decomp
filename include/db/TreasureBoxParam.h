#pragma once
#ifndef DB_TREASUREBOXPARAM_H
#define DB_TREASUREBOXPARAM_H

namespace db {

// One treasure box of /boot/treasure_list.csv (parser 0x8021EB04). The member names are descriptive.
struct TreasureBoxParam {
    int mUnk00;      // +0x00, number that GetTreasureBoxParam looks for
    int mGimmickNo;  // +0x04, added to 21000 (0x803A9FE4, 0x803CA604)
    int mUnk08;      // +0x08, number for GetTreasureTable (0x8040E854)
    int mFlagNo;     // +0x0C, global flag that is set when the box has been opened (0x803AA4E8)
};

// Record with the number, or 0. Named in LastWorld_tools.rso.
const TreasureBoxParam* GetTreasureBoxParam(int id);  // 0x8021ECD0

}  // namespace db

extern "C" void fn_8021EB04();  // reads /boot/treasure_list.csv

#endif  // DB_TREASUREBOXPARAM_H
