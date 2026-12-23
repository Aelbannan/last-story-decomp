#pragma once
#ifndef DB_MAPENVSE_H
#define DB_MAPENVSE_H

#include "atn/SimpleVector.h"
#include "atn/static_string.h"

namespace db {

// Record of /boot/map_envse_table.csv, sizeof 0x18. Constructor 0x80214BF4, destructor 0x80214E24. The names MapEnvSe
// and Sound are descriptive.
struct MapEnvSe {
    struct Sound {
        Sound() : mNo(0), mSoundId(0) {}

        int mNo;                // +0x00
        unsigned int mSoundId;  // +0x04
    };

    MapEnvSe() : mMapType(-1), mMapNo(0), mSubNo(0), mSounds(2) {}

    int mMapType;                      // +0x00
    int mMapNo;                        // +0x04
    int mSubNo;                        // +0x08
    atn::SimpleVector<Sound> mSounds;  // +0x0C
};

// Record of /boot/loading_envse_table.csv, sizeof 0x14. Constructor 0x80214E14, destructor 0x80214E94. The name comes
// from LastWorld_tools.rso.
struct LoadingEnvSe {
    LoadingEnvSe() : mSoundId(0) {}

    unsigned int mSoundId;               // +0x00
    atn::static_string<16, char> mName;  // +0x04, name of the sound without its first nine letters
};

}  // namespace db

extern "C" {
void fn_802144A8();  // reads both files
const db::LoadingEnvSe* fn_80214ED4(int mapType, int mapNo, int subNo, int no);
const db::LoadingEnvSe* fn_80214F38(unsigned int soundId);                // 0 if there is none
unsigned int fn_80214F80(int mapType, int mapNo, int subNo, int no);      // sound of the map, the first one by default
int fn_80215018(const db::LoadingEnvSe* se, char* dest);                  // name of the group; 0 without a name
int fn_80215084(const db::LoadingEnvSe* se, char* dest);                  // name of the sound; 0 without a name
}

#endif  // DB_MAPENVSE_H
