#pragma once
#ifndef DB_TUTORIALINFO_H
#define DB_TUTORIALINFO_H

#include "atn/static_string.h"

namespace db {

// Record of /boot/tutorial_table_xx.u16, sizeof 0xEC. Constructor 0x8021F040, destructor 0x8021F054. The name comes
// from db::GetTutorialInfo in LastWorld_tools.rso.
struct TutorialInfo {
    int mNo;                                  // +0x00
    int mUnk04;                               // +0x04
    atn::static_string<32, char> mUnk08;      // +0x08
    atn::static_string<64, wchar_t> mUnk28;   // +0x28
    int mUnkA8;                               // +0xA8
    atn::static_string<64, char> mUnkAC;      // +0xAC
};

}  // namespace db

extern "C" {
void fn_8021ED08();                              // reads the file
int fn_8021F094();                               // number of records
const db::TutorialInfo* fn_8021F09C(int no);     // 0 if there is none
const db::TutorialInfo* fn_8021F0D4(int index);  // 0 if there is none
}

#endif  // DB_TUTORIALINFO_H
