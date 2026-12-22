#include "BattleCharaTask.h"

#include "GimmickManager.h"

extern "C" {
void fn_80136138(BattleCharaTask* task, int flag);
}

BattleCharaTask::~BattleCharaTask() {
    if (mField1438 != 0 && GimmickManager::instance_ != 0) {
        mField1438->DeleteTask();
    }
    fn_80136138(this, 0);
}
