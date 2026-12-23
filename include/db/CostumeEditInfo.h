#pragma once
#ifndef DB_COSTUMEEDITINFO_H
#define DB_COSTUMEEDITINFO_H

#include "CostumeEditParam.h"
#include "Inventory.h"
#include "atn/ModelBase.h"
#include "atn/static_string.h"

namespace db {

// Part of a model that can be switched off, sizeof 0x44. The names of this type and of CostumeEditInfo with its
// two types are in LastWorld_tools.rso; the names of the members are descriptive.
struct OptionInfo {
    atn::static_string<32, char> mUnk00;  // +0x00
    atn::static_string<32, char> mParts;  // +0x20, name of the part in the model
    int mUnk40;                           // +0x40, 0: it can not be shown
};

// Content of a file in /database/cosedit, sizeof 0x10E0 (0x80564344). Read by 0x8020C5D4.
struct CostumeEditInfo {
    // Line "color" of the file, sizeof 0x54.
    struct ColorInfo {
        atn::static_string<32, char> mUnk00;  // +0x00
        atn::static_string<32, char> mUnk20;  // +0x20
        float mUnk40[4];                      // +0x40
        signed char mUnk50;                   // +0x50, 0 "R", 1 "G", 2 all others
        signed char mUnk51;                   // +0x51
        signed char mUnk52;                   // +0x52
        signed char mUnk53;                   // +0x53
    };

    // Material that some of the parts hide, sizeof 0x64.
    struct HideInfo {
        atn::static_string<32, char> mMaterial;  // +0x00
        int mOptionNo[16];                       // +0x20, index in mOptions
        int mOptionNum;                          // +0x60
    };

    OptionInfo mOptions[16];  // +0x0000
    ColorInfo mColors[24];    // +0x0440
    HideInfo mHides[8];       // +0x0C20, materials of the armor
    HideInfo mBodyHides[4];   // +0x0F40, materials of the character
    int mOptionNum;           // +0x10D0
    int mColorNum;            // +0x10D4
    int mHideNum;             // +0x10D8
    int mBodyHideNum;         // +0x10DC
};

}  // namespace db

// Functions of src/unk/unk_8020C5D4.cpp and of the code before it.
extern "C" {
void fn_8020C4C8(const Inventory::UnkD380* colors, const db::CostumeEditInfo* info, CostumeEditParam* param);
void fn_8020C5D4(db::CostumeEditInfo* info, const char* text, unsigned int size);  // reads the file
void fn_8020CC64(atn::ModelBase* model, const db::CostumeEditInfo* info, const CostumeEditParam* param);
void fn_8020DE0C(db::CostumeEditInfo* info, const char* name);  // sets OptionInfo::mUnk40 for a piece of armor
}

#endif  // DB_COSTUMEEDITINFO_H
