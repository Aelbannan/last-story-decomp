#include "BattleCharaTask.h"

extern "C" {
extern const float lbl_808812D8;
extern const float lbl_808813AC;
void fn_800E2FE0(BattleCharaTask* task);
}

float BattleCharaTask::vfunc22() {
    return lbl_808812D8;
}

float BattleCharaTask::vfunc38() {
    return lbl_808813AC;
}



int BattleCharaTask::vfunc42() {
    return 0;
}

void BattleCharaTask::vfunc12() {}
void BattleCharaTask::vfunc8() {}
int BattleCharaTask::vfunc5() { return 0; }
void BattleCharaTask::LoopExecute() {
    fn_800E2FE0(this);
}
