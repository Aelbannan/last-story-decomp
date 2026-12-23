#include "db/CharaParam.h"
#include "db/Growth.h"

// Reads /boot/player_param.csv (0x80218BD4). The file name is descriptive.

enum { NUM_PLAYER_TYPES = 7, NUM_LEVELS = 32 };

static PlayerSkillParam* sPlayerParams;

const PlayerSkillParam* fn_80219160(int playerType, int level) {
    if (playerType < 0 || playerType >= NUM_PLAYER_TYPES) {
        return 0;
    }
    const PlayerSkillParam* result = 0;
    for (int i = 0; i < NUM_LEVELS; i++) {
        const PlayerSkillParam* param = &sPlayerParams[playerType * NUM_LEVELS + i];
        if (param->mLevel >= 0) {
            if (level < param->mLevel) {
                break;
            }
            result = param;
        }
    }
    return result;
}

namespace db {

const Skill* GetPlayerSkill(int playerType, int level, int index) {
    const PlayerSkillParam* param = fn_80219160(playerType, level);
    if (param != 0) {
        return fn_8021AFF4(param->mSkills[index]);
    }
    return 0;
}

}  // namespace db
