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
    atn::static_string<32, char> mFileName;   // +0x08, file in database/tutorial, or the layout of a popup
    atn::static_string<64, wchar_t> mUnk28;   // +0x28
    int mUnkA8;                               // +0xA8
    atn::static_string<64, char> mComment;    // +0xAC, name of the text in the layout
};

const TutorialInfo* GetTutorialInfo(int no);  // 0x8021F09C, 0 if there is none

}  // namespace db

extern "C" {
void fn_8021ED08();                              // reads the file
int fn_8021F094();                               // number of records
const db::TutorialInfo* fn_8021F0D4(int index);  // 0 if there is none
}

#endif  // DB_TUTORIALINFO_H
