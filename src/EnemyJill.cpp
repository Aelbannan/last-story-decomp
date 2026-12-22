#include "EnemyJill.h"

extern "C" void fn_800E41FC(EnemyJill* obj);

void EnemyJill::vfunc3() {
    fn_800E41FC(this);
}

void EnemyJill::vfunc15() {
    mStatus.ClearCondition(32);
}
