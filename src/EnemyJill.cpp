#include "EnemyJill.h"

extern "C" void fn_800E41FC(EnemyJill* obj);

void EnemyJill::vfunc3() {
    fn_800E41FC(this);
}

extern "C" void fn_8013322C(int* field, int value);

void EnemyJill::vfunc15() {
    fn_8013322C(&mField7D4, 32);
}
