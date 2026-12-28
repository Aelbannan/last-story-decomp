// Which character's script runs, and waiting times for the scripts. The name of the file is descriptive.
#include "AI/Script/ScriptLibrary.h"
#include "CharaTask.h"
#include "Config.h"

#ifndef MIN
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#endif
#ifndef MAX
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#endif

CharaTask* lbl_8087EE60;
TeamAIManager::Team* lbl_8087EE64;

void SetScriptChara(CharaTask* chara) { lbl_8087EE60 = chara; }

void SetScriptTeam(TeamAIManager::Team* team) { lbl_8087EE64 = team; }

int GetSlowTimeFriend(const CharaTask* chara) {
    int time = 0;
    if ((chara->mStatus.mSkillFlags & 0x2000) == 0x2000) {
        time = Config::instance_->mUnk0A4;
    }
    if (0.0f < chara->mStatus.GetMotionSpeedRate() && chara->mStatus.GetMotionSpeedRate() < 1.0f) {
        time += (int)(30.0f * MIN(MAX(1.0f - (0.3f + chara->mStatus.GetMotionSpeedRate()), 0.0f), 1.0f));
    }
    return time;
}

int GetSlowTimeEnemy(const CharaTask* chara) {
    int time = 0;
    if ((chara->mStatus.mSkillFlags & 0x2000) == 0x2000) {
        time = Config::instance_->mUnk0A4;
    }
    if (0.0f < chara->mStatus.GetMotionSpeedRate() && chara->mStatus.GetMotionSpeedRate() < 1.0f) {
        time += (int)(60.0f * MIN(MAX(1.0f - (0.3f + chara->mStatus.GetMotionSpeedRate()), 0.0f), 1.0f));
    }
    return time;
}
