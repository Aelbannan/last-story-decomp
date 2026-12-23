#include "LastCocoonImago.h"

LastCocoonImago::~LastCocoonImago() {}

bool LastCocoonImago::EnableCharaInfo(atn::ColliBase* colli) const {
    return colli != &mUnk18FC;
}

float LastCocoonImago::GetKagenuiCameraAddScale() const {
    return 0.7f;
}

float LastCocoonImago::GetMeteorCameraAddScale() const {
    return 2.2f;
}

float LastCocoonImago::GetConditionEffScale() const {
    return 5.0f;
}

void LastCocoonImago::SetEnableExtraColli(int enable) {
    for (int i = 0; i < 11; i++) {
        if (enable != 0) {
            mCapsules[i].SetFlags(1);
        } else {
            mCapsules[i].ClearFlags(1);
        }
    }
}

bool LastCocoonImago::vfunc55() {
    if (mActionMode == 11 && mModel.GetMotionFrame(0) >= 80.0f && mModel.GetMotionFrame(0) <= 105.0f) {
        return true;
    }
    return false;
}

atn::Vector3 LastCocoonImago::GetTargetPosition(int a) const {
    atn::Vector3 position = mPosition;
    if (a == 0) {
        position = mPosition;
    } else if (mUnk18D0 != 0 && mActionMode != 12) {
        position = mDamageSpheres[mUnk18C8].mPosition;
    }
    return position;
}
