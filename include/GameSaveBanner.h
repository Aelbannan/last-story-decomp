#pragma once
#ifndef GAMESAVEBANNER_H
#define GAMESAVEBANNER_H

#include <revolution/nand/nand.h>

#include "atn/LH_Binary.h"
#include "boost/array.h"
#include "atn/Task.h"
#include "atn/static_string.h"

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

    void ReadBannerList();  // 0x803B9324, name descriptive: reads the list
    void SaveBanner();      // 0x803B9638, name descriptive: saves the banner if it is not the same as before
    int SaveRequest(int& error);  // removed by the linker, see GameSaveBanner.cpp
    // Both inlined in 0x803B9638, the names are descriptive. The index there is converted from int for each access.
    void SetIcon(unsigned int index);
    void MakeBanner();  // fills in mUnk160
    int GetSize() const;    // 0x803B97C8: size of the file, the name is descriptive

    GameSaveBackground* mUnk48;      // +0x48, 0x803B90B0
    int mUnk4C;                      // +0x4C, 0x803B90B8
    atn::LH_Binary mUnk50;           // +0x50, constructed at 0x803B90BC
    atn::LH_Binary mUnk58;           // +0x58, constructed at 0x803B90D4
    atn::LH_Binary mUnk60[8];        // +0x60, array built at 0x803B90F8, 0x8-byte elements
    boost::array<int, 8> mUnkA0;                   // +0xA0, speeds of the icons
    int mUnkC0;                      // +0xC0, number of icons
    atn::static_string<32, wchar_t> mUnkC4;   // +0xC4, title
    atn::static_string<32, wchar_t> mUnk104;  // +0x104, comment
    int mUnk144;                     // +0x144, flag of the animation, 0x803B95F4
    int mUnk148;                     // +0x148, 1: mUnkF200 has the banner that was saved before
    unsigned char mUnk14C[0x14];     // +0x14C, unknown, may be alignment
    NANDBanner mUnk160;              // +0x160, the new banner
    NANDBanner mUnkF200;             // +0xF200, the banner of the last save
};

extern GameSaveBanner* lbl_8087F470;  // the instance, the original name is unknown

#endif  // GAMESAVEBANNER_H
