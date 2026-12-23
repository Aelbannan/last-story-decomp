#pragma once
#ifndef DB_TREASUREBOXPARAM_H
#define DB_TREASUREBOXPARAM_H

namespace db {

// Record that 0x8021ECD0 returns. Only the members read by 0x803CA604 are listed, their names are descriptive.
struct TreasureBoxParam {
    int mUnk00;      // +0x00, unknown
    int mGimmickNo;  // +0x04, added to 21000
    int mUnk08;      // +0x08, unknown
    int mFlagNo;     // +0x0C, global flag that is set when the box is empty
};

}  // namespace db

#endif  // DB_TREASUREBOXPARAM_H
