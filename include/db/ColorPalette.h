#pragma once
#ifndef DB_COLORPALETTE_H
#define DB_COLORPALETTE_H

#include "atn/Color.h"
#include "atn/static_string.h"

namespace db {

// Colour or effect of the costume edit, sizeof 0x54. Constructor 0x8020BAC0, destructor 0x8020BACC, parser 0x8020B2BC.
// The name is in LastWorld_tools.rso.
struct ColorPalette {
    int mNo;                                // +0x00, index of the short name ("ef001"), 0 for colours
    atn::Color mColor;                      // +0x04, not for effects
    atn::static_string<0x20, wchar_t> mName;  // +0x14
};

}  // namespace db

extern "C" {
void fn_8020B2BC();                                 // reads the four tables of database/cosedit/palette
void fn_8020BB0C();                                 // reads database/cosedit/preset/edit_preset.csv
const db::ColorPalette* fn_8020BCEC(int no);        // 0 if there is none, probably db::GetColorPalette
const db::ColorPalette* fn_8020BD14(int no);        // the same for the effects
const char* fn_8020BD3C(int no);                    // short name of the group of a colour ("sv00")
const char* fn_8020BD78(int no);                    // short name of an effect
int fn_8020BDE0(int position);                      // number of the colour at a position of the menu
int fn_8020BE10(int position);                      // the same for the effects
int fn_8020BE40(int no);                            // position of a colour
int fn_8020BF20(int no);                            // the same for the effects
const int* fn_8020C000(int no);                     // eight colours for a member of the party
}

namespace db {
const char* GetInvisibleName(int no);  // 0x8020BDAC: "inv_up" or "inv_low"
}  // namespace db

#endif  // DB_COLORPALETTE_H
