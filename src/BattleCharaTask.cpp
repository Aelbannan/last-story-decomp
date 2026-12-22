#include "BattleCharaTask.h"

extern "C" {
void fn_80136138(BattleCharaTask* task, int flag);
extern int lbl_8087F4A0;
}

BattleCharaTask::~BattleCharaTask() {
    if (mField1438 != 0 && lbl_8087F4A0 != 0) {
        mField1438->DeleteTask();
    }
    fn_80136138(this, 0);
}
