#include "BattleCharaTask.h"

extern "C" {
extern const float lbl_808812D8;
extern const float lbl_80881368;
extern const float lbl_808813A4;
extern const float lbl_808813AC;
}

float BattleCharaTask::vfunc34() {
    return lbl_808812D8;
}

float BattleCharaTask::vfunc51() {
    return (GetConditionEffScale() - lbl_808812D8) * lbl_808813A4;
}

float BattleCharaTask::vfunc38() {
    return lbl_808813AC;
}

float BattleCharaTask::vfunc53() {
    return (GetConditionEffScale() - lbl_808812D8) * lbl_80881368;
}

int BattleCharaTask::vfunc45() {
    return 1;
}

void BattleCharaTask::vfunc46() {}
