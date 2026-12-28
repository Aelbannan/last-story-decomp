#pragma once
#ifndef DB_ITEM_H
#define DB_ITEM_H

#include "CharaStatus.h"
#include "atn/static_string.h"
#include "db/Skill.h"

// Numbers of items that stand for something else. The names are descriptive.
enum { ITEM_MONEY = 10004, ITEM_MONEY_2 = 10009 };

namespace db {

// Record of item_param.csv, sizeof 0x138. The type name is in LastWorld_tools.rso.
// Offsets and types come from the constructor 0x8021154C and the parser 0x80210ACC.
struct Item : public SkillBase {
    Item();  // 0x8021154C

    short mItemType;                             // +0xBC, 1 by default; 0 and 8 are refused by 0x80211648
    short mIconNo;                               // +0xBE, last column
    signed char mUseType;                        // +0xC0, index of "menu", "batt", "bowg", "inst", "scri", "trap"
    signed char mUser;                           // +0xC1, index of "all", "elza"
    signed char mRare;                           // +0xC2
    signed char mDropNum;                        // +0xC3, 1 by default
    int mSkillId;                                // +0xC4
    int mPrice;                                  // +0xC8
    atn::static_string<16, char> mDropMapFirst;  // +0xCC, cleared by the parser when it has one of two values
    atn::static_string<16, char> mDropMapLast;   // +0xDC, the same
    wp::SP mSPs[2];                              // +0xEC
    atn::static_string<8, char> mIconName;       // +0x114
    int mMaterialIds[4];                         // +0x11C, number of an item, four pairs with mMaterialNums
    signed char mMaterialNums[4];                // +0x12C
    int mUpgradePrice;                           // +0x130
    int mUpgradeId;                              // +0x134
};

Item* GetItem(int id);            // 0x80211480, 0 if there is none
int GetItemNum();                       // 0x802114D8
Item* GetItemByIndex(int index);  // 0x802114E0

}  // namespace db

struct ArmsParam;
struct EquipParam;

void LoadItemParam();                               // 0x80210ACC, name descriptive: reads item_param.csv and its texts
void LoadItemParamText();                           // 0x80211244, name descriptive: reads the texts alone
int CanSell(const db::Item* item);  // 0x80211648, name descriptive
int IsUnlimitedItem(const db::Item* item);          // 0x80211734, name descriptive: the id is 101 or mItemType is 0
int fn_8021175C(const db::Item* item);              // the id is 101
const wchar_t* MakeUpgradeItemName(int id, int index);  // 0x80211770, name descriptive: makes the name of an upgraded item; index -1: only for a moment
namespace db {
int CreateUpgradeItem(const Item* item, int num);  // 0x80211940, name in LastWorld_tools.rso: makes the record of an upgraded item, returns its id or 0
}  // namespace db
int CanMakeUpgradeItem(const db::Item* item, int num);  // 0x802124B4, name descriptive: is there such a record or room for one
void ReleaseUpgradeItem(db::Item* item);            // 0x80212714, name descriptive: gives the record of an upgraded item back
void ReleaseUpgradeItemAll();                       // 0x80212790, name descriptive: gives all of them back
void MakeUpgradeWeapon(ArmsParam* result, const ArmsParam* weapon, int num);  // 0x80212840, name descriptive: makes a weapon with num more upgrades
void MakeUpgradeArmor(EquipParam* result, const EquipParam* armor, int num);  // 0x80212C34, name descriptive: the same for armor

#endif  // DB_ITEM_H
