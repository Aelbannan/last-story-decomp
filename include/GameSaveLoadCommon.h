#pragma once
#ifndef GAMESAVELOADCOMMON_H
#define GAMESAVELOADCOMMON_H

#include "atn/Task.h"

// Header of one save slot, sizeof 0xB8. Constructor 0x803BE8B4. The name is from LastWorld_tools.rso.
class GameSaveDataHeader {
public:
    GameSaveDataHeader();

    int mUnk00;                  // +0x00, cleared by the constructor
    unsigned char mUnk04[0xB4];  // +0x04, unknown
};

// Base of GameLoadTask and GameSaveTask, own members end at 0xD68. Constructor 0x803B82C0, vtable 0x8078B588.
// The class name is from RTTI.
class GameSaveLoadCommon : public atn::Task {
public:
    explicit GameSaveLoadCommon(atn::Task* parent);
    virtual ~GameSaveLoadCommon();

    // 0x803B83A4: path of the save file and the offset of a slot in it. The name is from LastWorld_tools.rso.
    static void GetSaveFilename(char* name, int& offset, int slot);

    int mUnk48;                      // +0x48, cleared by the constructor
    GameSaveDataHeader mUnk4C[17];   // +0x4C, constructed at 0x803B8300
    int mUnkC84;                     // +0xC84, cleared by the constructor
    int mUnkC88;                     // +0xC88, cleared by the constructor
    int mUnkC8C;                     // +0xC8C, cleared by the constructor
    unsigned char mUnkC90[0xD0];     // +0xC90, unknown
    int mUnkD60;                     // +0xD60, cleared by the constructor
    int mUnkD64;                     // +0xD64, set to 1 by the constructor
};

#endif  // GAMESAVELOADCOMMON_H
