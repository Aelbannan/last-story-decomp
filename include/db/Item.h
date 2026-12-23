#pragma once
#ifndef DB_ITEM_H
#define DB_ITEM_H

#include "CharaStatus.h"
#include "atn/static_string.h"
#include "db/Skill.h"

namespace db {

// Record of item_param.csv, sizeof 0x138. The type name is in LastWorld_tools.rso.
// Offsets and types come from the constructor 0x8021154C and the parser 0x80210ACC.
struct Item : public SkillBase {
    Item();  // 0x8021154C

    short mUnkBC;             // +0xBC, 1 by default; 0 and 8 are refused by 0x80211648
    short mUnkBE;             // +0xBE, last column
    signed char mUnkC0;       // +0xC0, index of "menu", "batt", "bowg", "inst", "scri", "trap"
    signed char mUnkC1;       // +0xC1, index of "all", "elza"
    signed char mUnkC2;       // +0xC2
    signed char mUnkC3;       // +0xC3, 1 by default
    int mUnkC4;               // +0xC4
    int mUnkC8;               // +0xC8
    atn::static_string<16, char> mUnkCC;  // +0xCC, cleared by the parser when it has one of two values
    atn::static_string<16, char> mUnkDC;  // +0xDC, the same
    wp::SP mUnkEC[2];         // +0xEC
    atn::static_string<8, char> mUnk114;  // +0x114
    int mUnk11C[4];           // +0x11C, number of an item, four pairs with mUnk12C
    signed char mUnk12C[4];   // +0x12C
    int mUnk130;              // +0x130
    int mUnk134;              // +0x134
};

const Item* GetItem(int id);            // 0x80211480, 0 if there is none
int GetItemNum();                       // 0x802114D8
const Item* GetItemByIndex(int index);  // 0x802114E0

}  // namespace db

struct ArmsParam;
struct EquipParam;

extern "C" {
void fn_80210ACC();                                 // reads item_param.csv and its texts
void fn_80211244();                                 // reads the texts alone
int fn_80211648(const db::Item* item);
int fn_80211734(const db::Item* item);              // the id is 101 or mUnkBC is 0
int fn_8021175C(const db::Item* item);              // the id is 101
const wchar_t* fn_80211770(int id, int index);      // makes the name of an upgraded item; index -1: only for a moment
int fn_80211940(const db::Item* item, int num);     // makes the record of an upgraded item, returns its id or 0
int fn_802124B4(const db::Item* item, int num);     // is there such a record or room for one
void fn_80212714(db::Item* item);                   // gives the record of an upgraded item back
void fn_80212790();                                 // gives all of them back
void fn_80212840(ArmsParam* result, const ArmsParam* weapon, int num);     // makes a weapon with num more upgrades
void fn_80212C34(EquipParam* result, const EquipParam* armor, int num);    // the same for armor
}

#endif  // DB_ITEM_H
