#pragma once
#ifndef GAMETEXTLIST_H
#define GAMETEXTLIST_H

extern const wchar_t lbl_808813D0[1];  // L""

struct GameTextEntry {
    int mUnk00;            // +0x00
    const wchar_t* mText;  // +0x04
};

// Texts of the menus by number, sizeof 0x1018. The class name is descriptive, not recovered.
class GameTextList {
public:
    // Inlined at every use.
    const wchar_t* GetText(int index) const {
        const wchar_t* text = mEntries[index].mText;
        if (text != 0) {
            return text;
        }
        return lbl_808813D0;
    }

private:
    GameTextEntry mEntries[515];  // +0x0000
};

extern GameTextList* lbl_8087F1E4;  // the original name is unknown

// Menu text by number: list 1 is lbl_8087F1E4, list 0 the texts of the D2A_Common object (0x801F3E20). The name is
// unknown.
extern "C" const wchar_t* fn_80116FC0(int list, int index);

#endif  // GAMETEXTLIST_H
