#pragma once
#ifndef MP_ARMORINFO_H
#define MP_ARMORINFO_H

#include "CostumeEditParam.h"
#include "Inventory.h"

class CharaTask;

namespace MP {

class Manager2;

// Piece of armor of a player, sizeof 0x314 (0x804EB654). The name is descriptive.
struct ArmorInfo {
    int mNumber;                      // +0x000, EquipParam::mNumber, or -1
    unsigned short mUnk004_8000 : 1;  // +0x004, has it colours
    unsigned short mUnk004_4000 : 1;
    unsigned short mUnk004_Rest : 14;
    unsigned int mOptions;            // +0x008, for CostumeEditParam::mOptions (0x80564FA8)
    Inventory::UnkD380 mUnk00C;       // +0x00C
    CostumeEditParam mParam;          // +0x04C, colours
};

}  // namespace MP

// 0x804EB654, 0 if there is none
extern "C" MP::ArmorInfo* fn_804EB654(MP::Manager2* manager, const CharaTask* chara, int kind);

#endif  // MP_ARMORINFO_H
