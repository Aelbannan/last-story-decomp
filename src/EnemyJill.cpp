#include "EnemyJill.h"

void EnemyJill::Draw() {
    EnemyTask::Draw();
}

void EnemyJill::SetDead() {
    mStatus.ClearCondition(32);
}
