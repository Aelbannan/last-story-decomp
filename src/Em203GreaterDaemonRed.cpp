#include "Em203GreaterDaemonRed.h"

int Em203GreaterDaemonRed::GetAttackedSpecialType(CharaTask* attacker) {
    return mActionMode == 0x16 ? 9 : 0;
}

float Em203GreaterDaemonRed::GetKagenuiTargetRotate(const atn::Vector3& a) const {
    return 0.9424779f + mRotation.y;
}

float Em203GreaterDaemonRed::GetKagenuiCameraAddScale() const {
    return 0.7f;
}

float Em203GreaterDaemonRed::GetMeteorCameraAddScale() const {
    return -7.0f;
}

float Em203GreaterDaemonRed::GetConditionEffScale() const {
    return 4.0f;
}

float Em203GreaterDaemonRed::GetSpecialAttackLimit() {
    return 100.0f;
}
