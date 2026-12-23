#pragma once
#ifndef DB_BGMIDTABLE_H
#define DB_BGMIDTABLE_H

// Record of bgm_id_table.csv, sizeof 0x28. Parser 0x80207CC0. The name is descriptive.
struct BgmIdTable {
    int mId;           // +0x00
    char mName[0x20];  // +0x04
    int mUnk24;        // +0x24, not 0: the position is kept when the music stops (GameBgm)
};

extern "C" {
void fn_80207CC0();                  // reads /boot/bgm_id_table.csv
const char* fn_80207EE8(int id);     // name, "" if there is none
int fn_80207F34(int id);             // BgmIdTable::mUnk24, 0 if there is none
}

#endif  // DB_BGMIDTABLE_H
