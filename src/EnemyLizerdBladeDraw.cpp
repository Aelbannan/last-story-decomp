#include "EnemyLizerdBlade.h"

extern "C" void fn_801437D0(EnemyLizerdBlade* obj);

void EnemyLizerdBlade::vfunc7() {
    if (mField58C == 7) {
        return;
    }
    fn_801437D0(this);
}
