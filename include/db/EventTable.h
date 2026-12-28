#pragma once
#ifndef DB_EVENTTABLE_H
#define DB_EVENTTABLE_H

#include "atn/SimpleArray.h"
#include "atn/static_string.h"
#include "std/basic_string.h"

namespace db {
namespace Event {

// Record of /boot/event_id_table.csv, sizeof 0x60. Constructor 0x8020F710.
// db::Event::Table::Entry is a name from LastWorld_tools.rso.
class Table {
public:
    struct Entry {
        // Bits of mFlags: who is frozen during the event. The names are the titles of the columns of
        // event_id_table.csv, FLAG_PLAYER_STOP is a translation.
        enum {
            FLAG_PLAYER_FRIEND_OFF = 1,  // column 「Player&Friend OFF」
            FLAG_ENEMY_OFF = 2,          // column 「Enemy OFF」
            FLAG_TPC_OFF = 4,            // column 「TPC OFF」
            FLAG_CROWD_OFF = 8,          // column 「Crowd OFF」
            FLAG_PLAYER_STOP = 0x10      // column 「プレイヤー停止」: locked until the event begins
        };
        int mId;                              // +0x00, column 1
        atn::static_string<64, char> mName;   // +0x04, column 「#データベース」, column 3
        // The names below are descriptive. 1 "CAPTURE" and 3 "TV" wait until the picture is dark, 2 "CAMERA" starts
        // from the current camera, 0 all others.
        int mStartType;                       // +0x44, column 「#Startフェード」 of event_id_table.csv
        int mEndType;  // +0x48, column 「#Endフェード」, the same words: 1 cuts back to the player, 2 moves the camera
        unsigned int mFlags;                  // +0x4C, bit flags of columns 6 to 9 and 13
        // For Event::Manager::mAutoLightFix (0x803A11D8).
        int mAutoLightFixType;                // +0x50, column 「#自動ライト タイプ」, 1 "CAMERA", 2 "ADD", 0 all others
        float mAutoLightFixRatio;             // +0x54, column 「#自動ライトparam」 of event_id_table.csv
        float mKeyIntensity;                  // +0x58, column 「keyライト強度」, 1.0 for an empty cell
        float mAmbientIntensity;              // +0x5C, column 「amb強度」, the same
    };

    static Table* Instance();                     // 0x8020F130, destructor 0x8020F1D0
    void Load();                                  // 0x8020F248, the name is descriptive
    int GetEntryNum() const { return mEntries.size(); }        // inlined in 0x8020F75C, the name is descriptive
    Entry* GetEntry(int index) { return &mEntries[index]; }    // the same
    Entry* GetEntryById(int id);                  // 0x8020F71C
    int GetIdByFilename(const char* filename);    // 0x8020F75C, -1 if there is none; the name is descriptive
    // Removed by the linker, the name is in LastWorld_tools.rso. 0 if there is none.
    Entry* GetEntryByFilename(const std::string& filename);

private:
    atn::SimpleArray<Entry> mEntries;  // +0x00
};

}  // namespace Event
}  // namespace db

#endif  // DB_EVENTTABLE_H
