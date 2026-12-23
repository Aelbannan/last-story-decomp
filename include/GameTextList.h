#pragma once
#ifndef GAMETEXTLIST_H
#define GAMETEXTLIST_H

#include "atn/ptr_string.h"

extern const wchar_t lbl_808813D0[1];  // L""

// Texts of the menus by number, sizeof 0x1018. The class name is descriptive, not recovered.
class GameTextList {
public:
    GameTextList();  // 0x8020C0BC, reads /boot/common_text_xx.u16 and /boot/shop_name_table_xx.u16

    // Inlined at every use.
    const wchar_t* GetText(int index) const { return HasText(index) ? mTexts[index].GetText() : lbl_808813D0; }
    // Inlined in 0x8011A454, where the text is read once; the name is descriptive.
    const wchar_t* GetTextOnce(int index) const { return mTexts[index].c_str(); }
    // Inlined in GetText, where the text is read twice (0x803E3468, 0x80598534); the name is descriptive.
    bool HasText(int index) const { return mTexts[index].GetText() != 0; }
    static GameTextList* GetInstance();  // 0x803D70A0, weak; the name is descriptive

private:
    atn::ptr_string_base<wchar_t, 0> mTexts[515];  // +0x0000
};

extern GameTextList* lbl_8087F1E4;  // the original name is unknown

inline GameTextList* GameTextList::GetInstance() { return lbl_8087F1E4; }

// Menu text by number: list 1 is lbl_8087F1E4, list 0 the texts of the D2A_Common object (0x801F3E20). The name is
// unknown.
extern "C" const wchar_t* fn_80116FC0(int list, int index);

#endif  // GAMETEXTLIST_H
