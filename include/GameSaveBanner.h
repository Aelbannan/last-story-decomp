#pragma once
#ifndef GAMESAVEBANNER_H
#define GAMESAVEBANNER_H

#include "atn/LH_Binary.h"
#include "atn/Task.h"

class GameSaveBackground;

// sizeof 0x1E2A0. Creator 0x803B9044 with the constructor inlined in it, destructor 0x803B9140, vtable 0x8078B620.
// A member typed int that is only cleared or tested may be a pointer or a flag; addresses name one access.
class GameSaveBanner : public atn::Task {
public:
    GameSaveBanner(atn::Task* parent, GameSaveBackground* background);
    virtual ~GameSaveBanner();   // slot 0, 0x803B9140
    virtual bool Query();        // slot 1, 0x803B91DC
    virtual void LoopExecute();  // slot 2, 0x803B97C4

    // 0x803B9044. Named like the creators in LastWorld_tools.rso.
    static GameSaveBanner* SetTask(atn::Task* parent, GameSaveBackground* background);

    GameSaveBackground* mUnk48;      // +0x48, 0x803B90B0
    int mUnk4C;                      // +0x4C, 0x803B90B8
    atn::LH_Binary mUnk50;           // +0x50, constructed at 0x803B90BC
    atn::LH_Binary mUnk58;           // +0x58, constructed at 0x803B90D4
    atn::LH_Binary mUnk60[8];        // +0x60, array built at 0x803B90F8, 0x8-byte elements
    int mUnkA0[8];                   // +0xA0, indexed at 0x803B9578; length up to the next known member
    int mUnkC0;                      // +0xC0, 0x803B90FC
    wchar_t mUnkC4[32];              // +0xC4, text, cleared by the constructor
    wchar_t mUnk104[32];             // +0x104, text, cleared by the constructor
    int mUnk144;                     // +0x144, 0x803B95F4
    int mUnk148;                     // +0x148, 0x803B9110
    unsigned char mUnk14C[0x1E154];  // +0x14C, unknown; the banner data for 0x800A49C4 starts at +0xF200
};

#endif  // GAMESAVEBANNER_H
