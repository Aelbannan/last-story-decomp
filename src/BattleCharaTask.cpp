#include "BattleCharaTask.h"

#include "GimmickManager.h"

BattleCharaTask::~BattleCharaTask() {
    if (mUnk1438 != 0 && GimmickManager::instance_ != 0) {
        mUnk1438->DeleteTask();
    }
}
