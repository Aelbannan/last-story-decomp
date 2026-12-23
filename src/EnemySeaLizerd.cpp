#include "EnemySeaLizerd.h"

bool EnemySeaLizerd::IsEnableKyoro() const {
    if (mActionMode >= 6) {
        return false;
    }
    return EnemyTask::IsEnableKyoro();
}

bool EnemySeaLizerd::vfunc55() {
    if (mActionMode == 7 && mModel.GetMotionFrame(0) > 5.0f && mModel.GetMotionFrame(0) < 21.0f) {
        return true;
    }
    return EnemyTask::vfunc55();
}
