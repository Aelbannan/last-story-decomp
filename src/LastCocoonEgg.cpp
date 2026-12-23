#include "LastCocoonEgg.h"

LastCocoonEgg::~LastCocoonEgg() {}

void LastCocoonEgg::Damaged(AttackInfo& info, int a) {
    DamagedSub(info);
}

atn::Vector3 LastCocoonEgg::GetTargetPosition(int a) const {
    atn::Vector3 position = mPosition;
    if (a == 0) {
        position = mPosition;
    } else {
        position = mDamageSpheres[0].mPosition;
    }
    return position;
}
