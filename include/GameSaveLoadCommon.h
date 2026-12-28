#pragma once
#ifndef GAMESAVELOADCOMMON_H
#define GAMESAVELOADCOMMON_H

#include <revolution/os/OSTime.h>
#include <string.h>

#include "GameSaveData.h"
#include "atn/Task.h"

// Header of one save slot, sizeof 0xB8. Constructor 0x803BE8B4. The name is from LastWorld_tools.rso.
class GameSaveDataHeader {
public:
    enum { VERSION = 15, MEMBER_MAX = 7 };

    // The members of the party. The names of the types and of the functions with a real name are from LastWorld_tools.rso.
    struct Member {
        int mCharaId;  // +0x00
        int mLevel;    // +0x04
    };
    struct MemberList {
        void Clear() { memset(mMembers, 0, sizeof(mMembers)); }

        Member mMembers[MEMBER_MAX];  // +0x00
    };

    GameSaveDataHeader();

    void Create(const GameSaveData& data, const OSCalendarTime& time);  // 0x803BE8C0
    void SetMembers(GameSaveDataHeader& other);                         // 0x803BEA08
    void fn_803BEA7C();                                                 // 0x803BEA7C: sets the checksum
    int IsEnable() const;                                               // 0x803BEAB4
    int fn_803BEB54() const;  // 0x803BEB54: is the checksum wrong; 0 before version 13

    int mIsValid;                // +0x00, cleared by the constructor
    int mVersion;                // +0x04
    OSCalendarTime mTime;        // +0x08
    GameSaveData::MapNo mMapNo;  // +0x30
    MemberList mMembers;         // +0x38
    int mUnk70;                  // +0x70, GameTask::mUnk5744: time played in frames, 30 a second (0x8011A29C)
    int mSceneNo;                // +0x74, the act is this / 100000 (0x80119FD4)
    int mUnk78;                  // +0x78, global flag 283
    int mUnk7C;                  // +0x7C, global flag 285
    int mUnk80;                  // +0x80, Config::mUnk194 was set
    unsigned char mUnk84[0x30];  // +0x84, unknown
    unsigned int mCrc;           // +0xB4, checksum of everything before it
};

// Base of GameLoadTask and GameSaveTask, own members end at 0xD68. Constructor 0x803B82C0, vtable 0x8078B588.
// The class name is from RTTI.
class GameSaveLoadCommon : public atn::Task {
public:
    explicit GameSaveLoadCommon(atn::Task* parent);
    virtual ~GameSaveLoadCommon();

    // 0x803B83A4: path of the save file and the offset of a slot in it. The name is from LastWorld_tools.rso.
    static void GetSaveFilename(char* name, int& offset, int slot);
    static void GetSaveFilenameOld(char* name, int slot);  // removed by the linker, the name is from LastWorld_tools.rso
    static void fn_803B8454(char* name, int& offset);  // 0x803B8454: the same for the data of the system
    // The next two names are from LastWorld_tools.rso.
    static void GetSaveBannerFilename(char* name);             // 0x803B84DC
    static void GetWholeSaveFilename(char* name, int& size);  // 0x803B854C: path (may be 0) and size of the save file
    static void GetSlotSaveFilename(char* name, int slot);  // removed by the linker: path of a slot, or of the system with -1
    static int fn_803B8AC4(const char* name);                  // 0x803B8AC4: is there a file with the path
    void fn_803B85EC();          // 0x803B85EC: reads all slot headers synchronously
    void fn_803B8758(int slot);  // 0x803B8758: starts to read the header of a slot, or of all with -1
    int fn_803B87A8();           // 0x803B87A8: reads the headers, 0 when it is finished
    void fn_803B8B08(const GameSaveDataHeader* headers);  // 0x803B8B08: draws the slot list

    int mUnk48;                      // +0x48, cleared by the constructor
    // Inlined in CampSaveLoad.cpp; the name is descriptive.
    const GameSaveDataHeader& GetHeader(int slot) const { return mUnk4C[slot]; }

    GameSaveDataHeader mUnk4C[17];   // +0x4C, constructed at 0x803B8300
    int mUnkC84;                     // +0xC84, cleared by the constructor
    int mUnkC88;                     // +0xC88, cleared by the constructor
    int mUnkC8C;                     // +0xC8C, cleared by the constructor
    unsigned char mUnkC90[0x10];     // +0xC90, unknown
    char mUnkCA0[0xC0];              // +0xCA0, buffer for one header, cleared at 0x803B87F4
    int mUnkD60;                     // +0xD60, cleared by the constructor
    int mUnkD64;                     // +0xD64, set to 1 by the constructor
};

#endif  // GAMESAVELOADCOMMON_H
