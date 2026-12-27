#pragma once
#ifndef DB_SKILL_H
#define DB_SKILL_H

// Type names are in LastWorld_tools.rso (db::Skill, db::SkillBase, db::SkillBase::Condition, ...).
// Member names other than the unknown ones are descriptive. Offsets and types come from the
// constructor 0x8021A4E0 and the parser 0x80219F84, which reads one column after the other.
namespace atn {
class Csv;
class CsvU;
}  // namespace atn

namespace db {

// Common part of skill_param.csv and item_param.csv, sizeof 0xBC.
struct SkillBase {
    struct Effect {  // sizeof 0x60, copied as a block at 0x80597880
        int mUnk00;                 // +0x00
        int mUnk04;                 // +0x04
        int mUnk08;                 // +0x08
        int mUnk0C;                 // +0x0C
        int mUnk10;                 // +0x10, last column of the common part
        float mUnk14;               // +0x14
        float mUnk18;               // +0x18
        float mUnk1C;               // +0x1C
        float mUnk20;               // +0x20
        float mUnk24;               // +0x24
        int mUnk28;                 // +0x28
        float mUnk2C;               // +0x2C
        float mUnk30;               // +0x30
        int mUnk34;                 // +0x34, added to CharaTask +0xFB4 for every shot
        float mUnk38;               // +0x38
        float mUnk3C;               // +0x3C, converted from degrees by 0x801125F8
        float mUnk40;               // +0x40
        float mUnk44;               // +0x44
        int mUnk48;                 // +0x48, 100 by default
        int mUnk4C;                 // +0x4C, only Skill has a column for it
        int mUnk50;                 // +0x50, 6 by default, 4 in a Skill, 0 in an Item
        int mUnk54;                 // +0x54, frames chr::ControlShoot waits after the shot
        int mUnk58;                 // +0x58
        int mUnk5C;                 // +0x5C, only Skill has a column for it

        float GetUnk18() const { return mUnk18; }  // inlined in 0x8003F538
    };

    struct Condition {  // one column "a:b"
        int mUnk00;                 // +0x00, one column "a:b" together with mUnk04
        int mUnk04;                 // +0x04
    };

    struct Doping {
        int mUnk00;                 // +0x00, only Item has a column for it
        float mUnk04;               // +0x04, only Item has a column for it
    };

    SkillBase();  // 0x8021A4E0

    // 0x80219F84: reads the common columns. buffer and text are the memory for the texts of all records, the
    // last two parameters count what is used of them.
    void fn_80219F84(atn::Csv& csv, int version, char* buffer, wchar_t* text, int& bufferSize, int& textSize);
    // 0x80219F1C: adds the space for the two texts of one record.
    static void fn_80219F1C(atn::CsvU& csv, int& bufferSize, int& textSize);
    // 0x8021A5F8: reads the two texts.
    void fn_8021A5F8(atn::CsvU& csv, int version, char* buffer, wchar_t* text, int& bufferSize, int& textSize);

    signed char mKind;          // +0x00, 0 in a Skill, 1 in an Item, 2 until one of them sets it
    signed char mType;          // +0x01, column 5; see the tests below
    signed char mUnk02;         // +0x02
    signed char mUnk03;         // +0x03, always 100 in an Item (0x80210ACC)
    int mId;                    // +0x04, column 1; the key of db::GetSkill and db::GetItem
    const wchar_t* mName;       // +0x08, first column of the text file; menus show it as the name
    const wchar_t* mHelp;       // +0x0C, second column; shown in the help line (0x801D80BC)
    int mUnk10;                 // +0x10
    Effect mEffect;             // +0x14
    float mUnk74[7];            // +0x74, one column, separated
    Condition mCondition;       // +0x90
    int mUnk98[4];              // +0x98, one column, separated
    int mUnkA8;                 // +0xA8
    int mUnkAC;                 // +0xAC, bit flags; 0x20: shakes the screen when a shot starts
    int mUnkB0;                 // +0xB0
    Doping mDoping;             // +0xB4
};

// Record of skill_param.csv, sizeof 0xD0.
struct Skill : public SkillBase {
    Skill();  // 0x80219EC4

    int mUnkBC;  // +0xBC
    int mUnkC0;  // +0xC0
    int mUnkC4;  // +0xC4, 1 by default, -1 if the column is empty
    int mUnkC8;  // +0xC8, the constructor leaves it out
    int mUnkCC;  // +0xCC
};

const Skill* GetSkillList();     // 0x80219EB4
int GetSkillNum();               // 0x80219EBC
const Skill* GetSkill(int id);   // 0x80219E6C, 0 if there is none

}  // namespace db

// Tests of SkillBase::mType, false for a null pointer. One of them is db::IsMagicSkill
// (LastWorld_tools.rso), but which one is not proven.
extern "C" {
void fn_8021996C();                           // reads skill_param.csv and its texts
void fn_80219C30();                           // reads the texts alone
int fn_8021A684(const db::SkillBase* skill);  // 0 or 1
int fn_8021A77C(const db::SkillBase* skill);  // 0
int fn_8021A7A0(const db::SkillBase* skill);  // 1 to 6
int fn_8021A888(const db::SkillBase* skill);  // 1 or 4
int fn_8021A8D0(const db::SkillBase* skill);  // 2 or 5
int fn_8021A918(const db::SkillBase* skill);  // 3 or 6
int fn_8021A960(const db::SkillBase* skill);  // 4
int fn_8021A984(const db::SkillBase* skill);  // 5
int fn_8021A9A8(const db::SkillBase* skill);  // 6
int fn_8021A9CC(const db::SkillBase* skill);  // 4 to 6
int fn_8021AA48(const db::SkillBase* skill);  // 2 or 5, with the flag 0x20 of mUnkAC

// 0x802089C4: copies at most 0x100 characters to buffer + position, stores the address and returns the next position.
int fn_802089C4(const wchar_t** text, const wchar_t* cell, wchar_t* buffer, int position);
}

#endif  // DB_SKILL_H
