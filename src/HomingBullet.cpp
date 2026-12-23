#include "HomingBullet.h"

HomingBullet::HomingBullet() {}

void HomingBullet::vfunc3(const atn::Matrix3x4* matrix) {
    mMatrix = *matrix;
}

void HomingBullet::vfunc4() {}

CharaTask* HomingBullet::vfunc7() {
    return mHoming.mTarget;
}
