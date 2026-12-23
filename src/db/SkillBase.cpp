#include "db/Skill.h"

#include <boost/tokenizer.hpp>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

#include "atn/Csv.h"
#include "atn/MatrixUtil.h"
#include "atn/StringUtil.h"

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
    mUnk14 = atoi(csv.GetNextCell());
    mUnk18 = atoi(csv.GetNextCell());
    mUnk1C = atoi(csv.GetNextCell());
    mUnk20 = atoi(csv.GetNextCell());
    mUnk28 = atn::atof(csv.GetNextCell());
    mUnk2C = atn::atof(csv.GetNextCell());
    mUnk30 = atn::atof(csv.GetNextCell());
    mUnk34 = atn::atof(csv.GetNextCell());
    mUnk38 = atn::atof(csv.GetNextCell());
    mUnk3C = atoi(csv.GetNextCell());
    mUnk40 = atn::atof(csv.GetNextCell());
    mUnk44 = atn::atof(csv.GetNextCell());
    mUnk48 = atoi(csv.GetNextCell());
    mUnk4C = atn::atof(csv.GetNextCell());
    mUnk50 = atn::math::DegreeToRadian(atn::atof(csv.GetNextCell()));
    mUnk54 = atn::atof(csv.GetNextCell());
    mUnk58 = atn::atof(csv.GetNextCell());
    mUnk5C = atoi(csv.GetNextCell());
    mUnk64 = atoi(csv.GetNextCell());
    mUnk68 = atoi(csv.GetNextCell());
    mUnk6C = atoi(csv.GetNextCell());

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
    mUnk90 = atoi(cell.c_str());
    const char* value = strchr(cell.c_str(), ':');
    if (value != 0) {
        mUnk94 = atoi(value + 1);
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
    mUnk24 = atoi(csv.GetNextCell());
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
    mUnkB4 = 0;
    mUnkB8 = 0.0f;
    mUnk14 = 0;
    mUnk18 = 0;
    mUnk1C = 0;
    mUnk20 = 0;
    mUnk24 = 0;
    mUnk28 = 1.0f;
    mUnk2C = 1.0f;
    mUnk30 = 1.0f;
    mUnk34 = 1.0f;
    mUnk38 = 1.0f;
    mUnk3C = 0;
    mUnk40 = 1.0f;
    mUnk44 = 0.0f;
    mUnk48 = 0;
    mUnk4C = 1.0f;
    mUnk50 = 1.5707964f;
    mUnk54 = 0.0f;
    mUnk58 = 30.0f;
    mUnk5C = 100;
    mUnk60 = 0;
    mUnk64 = 6;
    mUnk68 = 0;
    mUnk6C = 0;
    mUnk70 = 0;
    memset(mUnk74, 0, sizeof(mUnk74));
    mUnk90 = 0;
    mUnk94 = 0;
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
