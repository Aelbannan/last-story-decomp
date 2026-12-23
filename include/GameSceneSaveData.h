#pragma once
#ifndef GAMESCENESAVEDATA_H
#define GAMESCENESAVEDATA_H

// State of a scene that is kept while another one is loaded, GameScene +0x9B0. The names of the three types are from
// LastWorld_tools.rso, the names of the members are descriptive. Only the part that 0x803BA0CC reads is known.
struct GameSceneSaveData {
    // sizeof 8.
    struct CharaLoadInfo {
        int mId;                  // +0x00, number of the character in the scene
        unsigned char mType;      // +0x04, 1 npc, 2 enemy, 3 friend
        unsigned char mIsAlive;   // +0x05, 0: the character is made without being shown (0x803C08A8)
        unsigned char mUnk06[2];  // +0x06, unknown
    };

    struct MapInfo {
        const CharaLoadInfo* fn_803BA0CC(int type, int id) const;  // 0x803BA0CC: 0 if there is none

        unsigned char mUnk0000[0x4508];  // +0x0000, unknown
        CharaLoadInfo mCharas[0x100];    // +0x4508
        unsigned short mCharaNum;        // +0x4D08
    };

    int mUnk0000;   // +0x0000
    MapInfo mMap;   // +0x0004
};

#endif  // GAMESCENESAVEDATA_H
