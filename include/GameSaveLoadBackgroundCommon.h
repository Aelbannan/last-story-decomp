#pragma once
#ifndef GAMESAVELOADBACKGROUNDCOMMON_H
#define GAMESAVELOADBACKGROUNDCOMMON_H

#include "atn/Task.h"

// Base of GameLoadBackground and GameSaveBackground, own members end at 0x155. Constructor 0x803B80F4,
// vtable 0x8078B548. The class name is from RTTI.
class GameSaveLoadBackgroundCommon : public atn::Task {
public:
    explicit GameSaveLoadBackgroundCommon(atn::Task* parent);
    // Inlined in the destructor of GameLoadBackground, with a copy at 0x803B3480.
    virtual ~GameSaveLoadBackgroundCommon() {}

    int GetLastError() const;        // 0x803B8144, name from LastWorld_tools.rso, inferred from its body
    void fn_803B8160(int slot);      // 0x803B8160: overwrites a save slot with zeroes
    void fn_803B8200(int allocate);  // marks the transfer as running, allocates +0x150 if asked to
    void fn_803B8270();              // marks it as finished, frees +0x150

    char mName[0x100];       // +0x48, file name
    bool mUnk148;            // +0x148, set by the GameSaveBackground constructor
    unsigned int mSize;      // +0x14C, bytes to transfer
    unsigned char* mUnk150;  // +0x150, 0x13560 bytes allocated by 0x803B8200
    bool mUnk154;            // +0x154, true while the transfer is running
};

#endif  // GAMESAVELOADBACKGROUNDCOMMON_H
