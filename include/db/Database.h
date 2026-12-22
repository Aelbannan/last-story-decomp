#pragma once
#ifndef DB_DATABASE_H
#define DB_DATABASE_H

// Lookups in the parameter tables. The function and type names are in LastWorld_tools.rso
// (AddItem__9InventoryFPCQ22db4Itemi names db::Item); the name of the original header is unknown.
namespace db {

struct Item;  // record of item_param.csv, sizeof 0x138

// Record of skill_param.csv, sizeof 0xD0. Only the members that are used so far are named.
struct Skill {
    int mUnk00;                 // +0x00
    int mUnk04;                 // +0x04, compared with 0x148..0x14A by chr::ControlShoot
    unsigned char mUnk08[0x40]; // +0x08, unknown
    int mUnk48;                 // +0x48, added to CharaTask +0xFB4 for every shot
    unsigned char mUnk4C[0x1C]; // +0x4C, unknown
    int mUnk68;                 // +0x68, read by chr::ControlShoot
    unsigned char mUnk6C[0x40]; // +0x6C, unknown
    unsigned int mUnkAC_C0 : 26;  // +0xAC, unknown
    unsigned int mUnkAF_20 : 1;   // +0xAF, shakes the screen when chr::ControlShoot starts
    unsigned int mUnkAF_1F : 5;   //        unknown
    unsigned char mUnkB0[0x20]; // +0xB0, unknown
};

const Item* GetItem(int id);    // 0x80211480, 0 if there is none
const Skill* GetSkill(int id);  // 0x80219E6C, 0 if there is none

}  // namespace db

#endif  // DB_DATABASE_H
