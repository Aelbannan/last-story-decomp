#include "LastCocoonQuadruped.h"

bool LastCocoonQuadruped::vfunc55() {
    return mActionMode == 16 && mUnk14BC == 1;
}

float LastCocoonQuadruped::GetConditionEffScale() const {
    return 3.0f;
}

atn::Vector3 LastCocoonQuadruped::GetTargetPosition(int a) const {
    atn::Vector3 position = mPosition;
    position = mDamageSpheres[0].mPosition;
    return position;
}
