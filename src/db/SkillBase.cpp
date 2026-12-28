#include "db/Skill.h"

#include <boost/tokenizer.hpp>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

#include "atn/Csv.h"
#include "atn/MatrixUtil.h"
#include "atn/StringUtil.h"
#include "db/CharaParam.h"

// The common part of skills and items. The file name is descriptive; it is a file of its own, because it has its own
// string pool (0x80742560) and SkillParam.cpp (0x80219C30) calls functions of it that would otherwise be inlined.

typedef boost::tokenizer<boost::char_separator<char> > Tokenizer;

namespace db {

void SkillBase::fn_80219F1C(atn::CsvU& csv, int& bufferSize, int& textSize) {
    textSize += wcslen(csv.GetNextCell()) + 2;
    textSize += wcslen(csv.GetNextCell()) + 2;
}

void SkillBase::fn_80219F84(atn::Csv& csv, int version, char* buffer, wchar_t* text, int& bufferSize, int& textSize) {
    mId = atoi(csv.GetNextCell());
    csv.GetNextCell();
    csv.GetNextCell();
    csv.GetNextCell();
    mType = atoi(csv.GetNextCell());
    mUnk10 = atoi(csv.GetNextCell());
    mUnk03 = atoi(csv.GetNextCell());
    mUnk02 = atoi(csv.GetNextCell());
    mEffect.mUnk00 = atoi(csv.GetNextCell());
    mEffect.mUnk04 = atoi(csv.GetNextCell());
    mEffect.mUnk08 = atoi(csv.GetNextCell());
    mEffect.mUnk0C = atoi(csv.GetNextCell());
    mEffect.mUnk14 = atn::atof(csv.GetNextCell());
    mEffect.mUnk18 = atn::atof(csv.GetNextCell());
    mEffect.mUnk1C = atn::atof(csv.GetNextCell());
    mEffect.mUnk20 = atn::atof(csv.GetNextCell());
    mEffect.mUnk24 = atn::atof(csv.GetNextCell());
    mEffect.mUnk28 = atoi(csv.GetNextCell());
    mEffect.mUnk2C = atn::atof(csv.GetNextCell());
    mEffect.mUnk30 = atn::atof(csv.GetNextCell());
    mEffect.mUnk34 = atoi(csv.GetNextCell());
    mEffect.mUnk38 = atn::atof(csv.GetNextCell());
    mEffect.mUnk3C = atn::math::DegreeToRadian(atn::atof(csv.GetNextCell()));
    mEffect.mUnk40 = atn::atof(csv.GetNextCell());
    mEffect.mUnk44 = atn::atof(csv.GetNextCell());
    mEffect.mUnk48 = atoi(csv.GetNextCell());
    mEffect.mUnk50 = atoi(csv.GetNextCell());
    mEffect.mUnk54 = atoi(csv.GetNextCell());
    mEffect.mUnk58 = atoi(csv.GetNextCell());

    std::string cell;
    cell = csv.GetNextCell();
    Tokenizer tokens(cell, boost::char_separator<char>(":"));
    int count = 0;
    memset(mUnk74, 0, sizeof(mUnk74));
    for (Tokenizer::iterator it = tokens.begin(); it != tokens.end() && count < 7; it++) {
        mUnk74[count] = atn::atof(it->c_str());
        count++;
    }

    cell = csv.GetNextCell();
    mCondition.mUnk00 = atoi(cell.c_str());
    const char* value = strchr(cell.c_str(), ':');
    if (value != 0) {
        mCondition.mUnk04 = atoi(value + 1);
    }

    memset(mUnk98, 0, sizeof(mUnk98));
    cell = csv.GetNextCell();
    tokens.assign(cell, boost::char_separator<char>(":"));
    count = 0;
    for (Tokenizer::iterator it = tokens.begin(); it != tokens.end() && count < 4; it++) {
        mUnk98[count] = atoi(it->c_str());
        count++;
    }

    // This column is split too, but nothing is kept.
    cell = csv.GetNextCell();
    tokens.assign(cell, boost::char_separator<char>(":"));
    for (Tokenizer::iterator it = tokens.begin(); it != tokens.end(); it++) {
    }

    mUnkA8 = atoi(csv.GetNextCell());
    csv.GetNextCell();
    csv.GetNextCell();
    csv.GetNextCell();
    mUnkAC = atoi(csv.GetNextCell());
    mUnkB0 = atoi(csv.GetNextCell());
    mEffect.mUnk10 = atoi(csv.GetNextCell());
}

SkillBase::SkillBase() {
    mKind = 2;
    mType = 12;
    mUnk02 = 10;
    mUnk03 = 100;
    mId = 0;
    mUnk10 = 0;
    mUnkA8 = 0;
    mUnkAC = 0;
    mUnkB0 = 0;
    mDoping.mUnk00 = 0;
    mDoping.mUnk04 = 0.0f;
    mEffect.mUnk00 = 0;
    mEffect.mUnk04 = 0;
    mEffect.mUnk08 = 0;
    mEffect.mUnk0C = 0;
    mEffect.mUnk10 = 0;
    mEffect.mUnk14 = 1.0f;
    mEffect.mUnk18 = 1.0f;
    mEffect.mUnk1C = 1.0f;
    mEffect.mUnk20 = 1.0f;
    mEffect.mUnk24 = 1.0f;
    mEffect.mUnk28 = 0;
    mEffect.mUnk2C = 1.0f;
    mEffect.mUnk30 = 0.0f;
    mEffect.mUnk34 = 0;
    mEffect.mUnk38 = 1.0f;
    mEffect.mUnk3C = 1.5707964f;
    mEffect.mUnk40 = 0.0f;
    mEffect.mUnk44 = 30.0f;
    mEffect.mUnk48 = 100;
    mEffect.mUnk4C = 0;
    mEffect.mUnk50 = 6;
    mEffect.mUnk54 = 0;
    mEffect.mUnk58 = 0;
    mEffect.mUnk5C = 0;
    memset(mUnk74, 0, sizeof(mUnk74));
    mCondition.mUnk00 = 0;
    mCondition.mUnk04 = 0;
    memset(mUnk98, 0, sizeof(mUnk98));
    mName = 0;
    mHelp = 0;
}

void SkillBase::fn_8021A5F8(atn::CsvU& csv, int version, char* buffer, wchar_t* text, int& bufferSize, int& textSize) {
    textSize = fn_802089C4(&mName, csv.GetNextCell(), text, textSize);
    textSize = fn_802089C4(&mHelp, csv.GetNextCell(), text, textSize);
}

}  // namespace db

int fn_8021A684(const db::SkillBase* skill) {
    return fn_8021A77C(skill) || (fn_8021A888(skill) && !fn_8021A9CC(skill));
}

int fn_8021A77C(const db::SkillBase* skill) { return skill != 0 && skill->mType == 0; }

int fn_8021A7A0(const db::SkillBase* skill) {
    return fn_8021A888(skill) || fn_8021A8D0(skill) || fn_8021A918(skill);
}

int fn_8021A888(const db::SkillBase* skill) { return (skill != 0 && skill->mType == 1) || fn_8021A960(skill); }

int fn_8021A8D0(const db::SkillBase* skill) { return (skill != 0 && skill->mType == 2) || fn_8021A984(skill); }

int fn_8021A918(const db::SkillBase* skill) { return (skill != 0 && skill->mType == 3) || fn_8021A9A8(skill); }

int fn_8021A960(const db::SkillBase* skill) { return skill != 0 && skill->mType == 4; }

int fn_8021A984(const db::SkillBase* skill) { return skill != 0 && skill->mType == 5; }

int fn_8021A9A8(const db::SkillBase* skill) { return skill != 0 && skill->mType == 6; }

int fn_8021A9CC(const db::SkillBase* skill) {
    return fn_8021A960(skill) || fn_8021A984(skill) || fn_8021A9A8(skill);
}

int fn_8021AA48(const db::SkillBase* skill) {
    return fn_8021A8D0(skill) && skill != 0 && (skill->mUnkAC & 0x20) == 0x20;
}
