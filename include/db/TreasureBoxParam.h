#pragma once
#ifndef DB_TREASUREBOXPARAM_H
#define DB_TREASUREBOXPARAM_H

// One thing that a treasure box can hold. sizeof 0x0C.
struct TreasureItem {
    TreasureItem() : mItemId(0), mUnk04(0), mRate(0.0f) {}  // 0x8021E42C

    int mItemId;  // +0x00
    int mUnk04;   // +0x04
    float mRate;  // +0x08
};

namespace db {

// Contents of a treasure box (/boot/treasure_box_table.csv, parser 0x8021E0B0). sizeof 0x0C. The names of the class,
// of its lookup and of CalcPatternIndex are in LastWorld_tools.rso; the member names are descriptive.
struct TreasureBoxParam {
    TreasureBoxParam() : mId(0), mItemNum(0) {}  // 0x8021E41C

    // Draws an item and returns its index, -1 if there is none. The flags are those of
    // Inventory::GetTreasureBoxItemPatternFlag.
    int CalcPatternIndex(unsigned int flags) const;  // 0x8021E5A4

    int mId;               // +0x00
    TreasureItem* mItems;  // +0x04, up to 16
    int mItemNum;          // +0x08
};

const TreasureBoxParam* GetTreasureBoxParam(int id);  // 0x8021E444

}  // namespace db

extern "C" {
// The next two do CalcPatternIndex for the record with the number.
int fn_8021E48C(int id, unsigned int flags);                         // -1 if there is no such record
int fn_8021E4E4(int* itemId, int* num, int id, unsigned int flags);  // stores what was drawn; 0 if nothing
void fn_8021E0B0();                                                  // reads /boot/treasure_box_table.csv
}

#endif  // DB_TREASUREBOXPARAM_H
