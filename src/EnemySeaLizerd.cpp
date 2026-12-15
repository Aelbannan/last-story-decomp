#include "EnemySeaLizerd.h"

extern "C" const float lbl_808854E0;
extern "C" const float lbl_8088550C;
extern "C" bool fn_8017BC58(EnemySeaLizerd* obj);
extern "C" bool fn_800EE4D8(EnemySeaLizerd* obj);

bool EnemySeaLizerd::vfunc47() {
    if (mField58C >= 6) {
        return false;
    }
    return fn_8017BC58(this);
}

bool EnemySeaLizerd::vfunc55() {
    if (mField58C == 7 && mField2E4 > lbl_808854E0 && mField2E4 < lbl_8088550C) {
        return true;
    }
    return fn_800EE4D8(this);
}
