#include "EnemyLizerdBlade.h"

void EnemyLizerdBlade::ControlMotion() {
    if (mActionMode == 7) {
        return;
    }
    EnemyTask::ControlMotion();
}

void EnemyLizerdBlade::DamagedSub(AttackInfo& info) {
    EnemyTask::DamagedSub(info);
    if (mActionMode >= 6 && mCtrlMode != 2) {
        mActionMode = 0;
    }
}

bool EnemyLizerdBlade::IsEnableKyoro() const {
    if (mActionMode >= 6) {
        return false;
    }
    return EnemyTask::IsEnableKyoro();
}
