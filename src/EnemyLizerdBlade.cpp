#include "EnemyLizerdBlade.h"

extern "C" void fn_801437D0(EnemyLizerdBlade* obj);

void EnemyLizerdBlade::vfunc7() {
    if (mField58C == 7) {
        return;
    }
    fn_801437D0(this);
}

extern "C" void fn_800E854C(EnemyLizerdBlade* obj);
extern "C" bool fn_8017BC58(EnemyLizerdBlade* obj);

void EnemyLizerdBlade::vfunc14() {
    fn_800E854C(this);
    if (mField58C >= 6 && mField55C != 2) {
        mField58C = 0;
    }
}

bool EnemyLizerdBlade::vfunc47() {
    if (mField58C >= 6) {
        return false;
    }
    return fn_8017BC58(this);
}
