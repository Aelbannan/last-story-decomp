#pragma once
#ifndef DB_TREASURETABLE_H
#define DB_TREASURETABLE_H

// One thing that a treasure box can hold. sizeof 0x0C.
struct TreasureItem {
    TreasureItem() : mItemId(0), mUnk04(0), mRate(0.0f) {}  // 0x8021E42C

    int mItemId;  // +0x00
    int mUnk04;   // +0x04
    float mRate;  // +0x08
};

// Contents of a treasure box (/boot/treasure_box_table.csv, parser 0x8021E0B0). sizeof 0x0C. The member names
// are descriptive.
struct TreasureTable {
    TreasureTable() : mId(0), mItemNum(0) {}  // 0x8021E41C

    int mId;               // +0x00
    TreasureItem* mItems;  // +0x04, up to 16
    int mItemNum;          // +0x08
};

namespace db {

const TreasureTable* GetTreasureTable(int id);  // 0x8021E444

}  // namespace db

extern "C" {
int fn_8021E5A4(const TreasureTable* table, unsigned int flags);  // draws an item
int fn_8021E48C(int id, unsigned int flags);                      // the same by number, -1 if there is no such table
int fn_8021E4E4(int* itemId, int* num, int id, unsigned int flags);  // the same, stores what was drawn; 0 if nothing
void fn_8021E0B0();                                               // reads /boot/treasure_box_table.csv
}

#endif  // DB_TREASURETABLE_H
