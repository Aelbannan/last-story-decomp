#pragma once
#ifndef DB_TREASUREBOXPARAM_H
#define DB_TREASUREBOXPARAM_H

namespace db {

// One thing that a treasure box can hold. sizeof 0x0C. The name is in LastWorld_tools.rso,
// assigned by elimination.
struct TBItem {
    TBItem() : mItemId(0), mNum(0), mRate(0.0f) {}          // 0x8021E42C

    int mItemId;  // +0x00
    int mNum;     // +0x04
    float mRate;  // +0x08
};

// Contents of a treasure box (/boot/treasure_box_table.csv, parser 0x8021E0B0). sizeof 0x0C. The names of the class,
// of its lookup and of CalcPatternIndex are in LastWorld_tools.rso; the member names are descriptive.
struct TreasureBoxParam {
    // Flags of CalcPatternIndex. Names descriptive: what they do to the rates of the items.
    enum {
        FLAG_ALWAYS = 1,             // an item is drawn even if the rates are less than 100 together
        FLAG_MORE_MATERIAL = 2,      // 1.5 times
        FLAG_MORE_MONEY = 4,         // twice
        FLAG_NO_MONEY = 8,
        FLAG_NO_PRECIOUS = 0x10,     // db::Item::CATEGORY_PRECIOUS
        FLAG_NO_WEAPON = 0x20,
        FLAG_NO_GROWTH = 0x40        // db::Item::CATEGORY_GROWTH
    };
    TreasureBoxParam() : mId(0), mItemNum(0) {}  // 0x8021E41C

    // Draws an item and returns its index, -1 if there is none. The flags are those of
    // Inventory::GetTreasureBoxItemPatternFlag.
    int CalcPatternIndex(unsigned int flags) const;  // 0x8021E5A4

    const TBItem& GetItem(int index) const { return mItems[index]; }  // inlined in CalcPatternIndex, the name is descriptive

    int mId;               // +0x00
    TBItem* mItems;        // +0x04, up to 16
    int mItemNum;          // +0x08
};

const TreasureBoxParam* GetTreasureBoxParam(int id);  // 0x8021E444

}  // namespace db

// The next two do CalcPatternIndex for the record with the number.
int CalcTreasureBoxPatternIndex(int id, unsigned int flags);         // 0x8021E48C, name descriptive: -1 if there is no such record
int GetTreasureBoxItem(int* itemId, int* num, int id, unsigned int flags);  // 0x8021E4E4, name descriptive: stores what was drawn; 0 if nothing
void LoadTreasureBoxParam();                                         // 0x8021E0B0, name descriptive: reads /boot/treasure_box_table.csv

#endif  // DB_TREASUREBOXPARAM_H
