#pragma once
#ifndef GAMESAVEDATA_H
#define GAMESAVEDATA_H

#include "CharaStatus.h"
#include "Inventory.h"
#include "atn/Vector3.h"

// Save data that is loaded at the start. The name is from LastWorld_tools.rso, sizeof 0x134A8 (memcpy 0x80365D14). The
// inline destructor in 0x80365708 shows the two classes; their names are unknown.
struct GameSaveData {
    // The next two are named in LastWorld_tools.rso, their members have descriptive names. sizeof 8.
    struct CharaLoadInfo {
        int mId;                  // +0x00, number of the character in the scene
        unsigned char mType;      // +0x04, 1 npc, 2 enemy, 3 friend
        unsigned char mIsAlive;   // +0x05, 0: the character is made without being shown (0x803C08A8)
        unsigned char mUnk06[2];  // +0x06, unknown
    };
    struct MapInfo {
        const CharaLoadInfo* fn_803BA0CC(int type, int id) const;  // 0x803BA0CC: 0 if there is none

        int mSceneNo;                    // +0x0000
        unsigned char mUnk0004[0x4504];  // +0x0004, unknown
        CharaLoadInfo mCharas[0x100];    // +0x4508
        unsigned short mCharaNum;        // +0x4D08
    };
    // State of the party, sizeof 0xFC4, constructor 0x803BAA90. GameTask has another one.
    struct Unk539C {
        Unk539C();  // 0x803BAA90

        CharaStatusBase mStatus[7];  // +0x000, see CharaStatus.h
        int mUnkFC0;                 // +0xFC0
    };
    // sizeof is at least 0x6134, saved by 0x803BC2D4.
    struct Unk9E60 {
        unsigned char mUnk0000[0x11C4];     // +0x0000, unknown
        CostumeEditParamSet mUnk11C4[28];  // +0x11C4
    };
    int mUnk0000;                    // +0x0000
    MapInfo mMap;                    // +0x0004
    unsigned char mMapType;          // +0x4D10
    unsigned char mMapSubId;         // +0x4D11
    unsigned short mMapId;           // +0x4D12
    unsigned char mUnk4D14[0x250];   // +0x4D14, unknown
    atn::Vector3 mPosition;          // +0x4F64, player (0x8036FEA8)
    atn::Vector3 mRotation;          // +0x4F70
    unsigned char mUnk4F7C[0x420];   // +0x4F7C, unknown
    Unk539C mUnk539C;                // +0x539C
    unsigned char mUnk6360[0x3B00];  // +0x6360, unknown
    Unk9E60 mUnk9E60;                // +0x9E60
    unsigned char mUnkFF54[0x3554];  // +0xFF54, unknown
};

#endif  // GAMESAVEDATA_H
