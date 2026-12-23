#include "db/Growth.h"

// Reads /boot/skill_growth.csv and its texts (0x8021AAB8). The file name is descriptive.
namespace db {

static SkillGrowth* sSkillGrowths;
static int sSkillGrowthNum;

const SkillGrowth* GetSkillGrowth(int id) {
    for (int i = 0; i < sSkillGrowthNum; i++) {
        if (id == sSkillGrowths[i].mId) {
            return &sSkillGrowths[i];
        }
    }
    return 0;
}

}  // namespace db

int fn_8021AF98(int growthId) {
    const db::SkillGrowth* growth = db::GetSkillGrowth(growthId);
    if (growth != 0) {
        return growth->mSkillId;
    }
    return 0;
}

const db::Skill* fn_8021AFF4(int growthId) {
    int skillId = fn_8021AF98(growthId);
    if (skillId > 0) {
        return db::GetSkill(skillId);
    }
    return 0;
}
