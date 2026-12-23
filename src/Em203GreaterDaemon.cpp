#include "Em203GreaterDaemon.h"

extern "C" void fn_80149A30(CharaTask* chara);

void Em203GreaterDaemon::Draw() {
    fn_80149A30(this);
}

float Em203GreaterDaemon::GetKagenuiTargetRotate(const atn::Vector3& a) const {
    return 0.9424779f + mRotation.y;
}

float Em203GreaterDaemon::GetKagenuiCameraAddScale() const {
    return 0.4f;
}

float Em203GreaterDaemon::GetMeteorCameraAddScale() const {
    return -6.0f;
}

float Em203GreaterDaemon::GetConditionEffScale() const {
    return 5.0f;
}
