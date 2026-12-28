#pragma once
#ifndef GAMETEXTLIST_H
#define GAMETEXTLIST_H

#include "atn/ptr_string.h"

// Texts of the menus by number, sizeof 0x1018. The class name is descriptive, not recovered.
class GameTextList {
public:
    GameTextList();  // 0x8020C0BC, reads /boot/common_text_xx.u16 and /boot/shop_name_table_xx.u16
    ~GameTextList();  // removed by the linker

    // Inlined at every use.
    const wchar_t* GetText(int index) const { return mTexts[index].c_str(); }
    static GameTextList* GetInstance();  // 0x803D70A0, weak; the name is descriptive

private:
    atn::ptr_string_base<wchar_t, 0> mTexts[515];  // +0x0000
};

extern GameTextList* lbl_8087F1E4;  // the original name is unknown

inline GameTextList* GameTextList::GetInstance() { return lbl_8087F1E4; }

// Menu text by number: list 1 is lbl_8087F1E4, list 0 the texts of the D2A_Common object (0x801F3E20). The name is
// unknown.
extern "C" const wchar_t* fn_80116FC0(int list, int index);

extern "C" void fn_8020C028();  // creates lbl_8087F1E4

#endif  // GAMETEXTLIST_H
