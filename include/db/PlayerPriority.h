#pragma once
#ifndef DB_PLAYERPRIORITY_H
#define DB_PLAYERPRIORITY_H

// Order in which the equipment of a player type is chosen, sizeof 0xF4. The first entry
// with a difference decides. The names are descriptive.
struct PlayerPriority {
    // sizeof 8
    struct Entry {
        int mType;    // +0x00, 1 "ATK", 2 "DEF", 3 "MATK", 4 "MDEF", 5 "AGI", 6 a special effect, 0 end
        int mNumber;  // +0x04, only for type 6, db::wp::SP::mUnk00
    };

    int mPlayerType;     // +0x00
    Entry mEntries[30];  // +0x04
};

extern "C" {
void fn_802189EC();  // reads /boot/player_weapon_priority.csv and player_protector_priority.csv
const PlayerPriority* fn_80218BB4(int playerType);  // for the armor
const PlayerPriority* fn_80218BC4(int playerType);  // for the weapons
}

#endif  // DB_PLAYERPRIORITY_H
