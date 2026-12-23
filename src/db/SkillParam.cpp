#include "db/Skill.h"

#include <string.h>

// Reads /boot/skill_param.csv (0x8021996C) and its texts (0x80219C30). The file name is descriptive.
namespace db {

static Skill* sSkills;
static int sSkillNum;

const Skill* GetSkill(int id) {
    for (int i = 0; i < sSkillNum; i++) {
        if (id == sSkills[i].mId) {
            return &sSkills[i];
        }
    }
    return 0;
}

const Skill* GetSkillList() { return sSkills; }

int GetSkillNum() { return sSkillNum; }

Skill::Skill() {
    mUnkBC = 0;
    mUnkC0 = 0;
    mUnkC4 = 1;
    mUnkCC = 0;
    mKind = 0;
    mType = 0;
    mUnk64 = 4;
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

}  // namespace db

int fn_8021A77C(const db::SkillBase* skill) { return skill != 0 && skill->mType == 0; }
int fn_8021A960(const db::SkillBase* skill) { return skill != 0 && skill->mType == 4; }
int fn_8021A984(const db::SkillBase* skill) { return skill != 0 && skill->mType == 5; }
int fn_8021A9A8(const db::SkillBase* skill) { return skill != 0 && skill->mType == 6; }

int fn_8021A888(const db::SkillBase* skill) { return (skill != 0 && skill->mType == 1) || fn_8021A960(skill); }
int fn_8021A8D0(const db::SkillBase* skill) { return (skill != 0 && skill->mType == 2) || fn_8021A984(skill); }
int fn_8021A918(const db::SkillBase* skill) { return (skill != 0 && skill->mType == 3) || fn_8021A9A8(skill); }

int fn_8021A9CC(const db::SkillBase* skill) {
    return fn_8021A960(skill) || fn_8021A984(skill) || fn_8021A9A8(skill);
}

int fn_8021A7A0(const db::SkillBase* skill) {
    return fn_8021A888(skill) || fn_8021A8D0(skill) || fn_8021A918(skill);
}

int fn_8021A684(const db::SkillBase* skill) {
    return !fn_8021A77C(skill) && fn_8021A888(skill) && !fn_8021A9CC(skill);
}

int fn_8021AA48(const db::SkillBase* skill) {
    return fn_8021A8D0(skill) && skill != 0 && (skill->mUnkAC & 0x20) == 0x20;
}
