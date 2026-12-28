#pragma once
#ifndef DB_GROWTH_H
#define DB_GROWTH_H

#include "atn/Csv.h"
#include "atn/ParseFormula.h"
#include "atn/ptr_string.h"
#include "db/Skill.h"

namespace db {

class GrowthParseGlobal;

// One formula of growth_curve.csv, sizeof 0xC. The type name is in the typeinfo of its vtable 0x80783078.
struct GrowthParse {
    GrowthParse() : mLevel(0.0f) {}
    virtual ~GrowthParse();  // 0x8020FC8C

    void Read(atn::Csv& csv, GrowthParseGlobal& tree);  // reads the formula from the next cell
    // Inlined in 0x8012C6D4 and 0x80367A40, the name is descriptive.
    float Calculate(float level) {
        mLevel = level;
        return mFormula.Calculate();
    }

    atn::ParseFormula mFormula;  // +0x04
    float mLevel;                // +0x08, value of "Level" in the formula
};

// Record of growth_curve.csv, sizeof 0x4C. Constructor 0x8020FD30, destructor 0x8020FBC4, parser
// 0x8020F84C. The type name is in LastWorld_tools.rso, the names of the members are descriptive.
struct GrowthCurve {
    GrowthCurve();
    ~GrowthCurve();

    int mId;              // +0x00
    GrowthParse mAtk;     // +0x04, column 「物理攻撃力」, column 3
    GrowthParse mMAtk;    // +0x10, column 「魔法攻撃力」, column 4
    GrowthParse mDef;     // +0x1C, column 「物理防御力」, column 5
    GrowthParse mMDef;    // +0x28, column 「魔法防御力」, column 6
    GrowthParse mAgi;     // +0x34, column 「すばやさ」, column 7
    GrowthParse mMaxHP;   // +0x40, column 「HP」, column 2
};

// Record of skill_growth.csv and its texts, sizeof 0x18. Constructor 0x8021AEF0, parser
// 0x8021AAB8. The type name is in LastWorld_tools.rso.
struct SkillGrowth {
    int mId;                              // +0x00
    int mSkillId;                         // +0x04, column 「対応するスキルID」, for db::GetSkill (0x8021AFF4)
    atn::ptr_string_base<wchar_t, 0> mName;  // +0x08, first column of the text file
    atn::ptr_string_base<wchar_t, 0> mHelp;  // +0x10, second column of the text file
};

void LoadGrowthCurve();                                              // 0x8020F84C, /boot/growth_curve.csv
GrowthCurve* GetGrowthCurve(int id);                                 // 0x8020FCE8, 0 if there is none
const SkillGrowth* GetSkillGrowth(int id);                           // 0x8021AF50, 0 if there is none
const Skill* GetPlayerSkill(int playerType, int level, int index);   // 0x8021946C, 0 if there is none

}  // namespace db

void LoadSkillGrowth();                      // 0x8021AAB8, name descriptive: reads /boot/skill_growth.csv and skill_growth_text_xx.u16
int GetSkillIdFromGrowthId(int growthId);    // 0x8021AF98, name descriptive: id of the skill of a SkillGrowth, 0 if there is none
const db::Skill* GetSkillFromGrowthId(int growthId);  // 0x8021AFF4, name descriptive: the skill of a SkillGrowth, 0 if there is none

#endif  // DB_GROWTH_H
