#include "EnemyQuarkStand.h"

float EnemyQuarkStand::GetKagenuiTargetRotate(const atn::Vector3& a) const {
    return 1.5707964f + mRotation.y;
}

float EnemyQuarkStand::GetKagenuiCameraAddScale() const {
    return 0.7f;
}

float EnemyQuarkStand::GetMeteorCameraAddScale() const {
    return 1.0f;
}
