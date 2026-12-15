#include "EnvSePoint.h"

extern "C" {
void CheckCommonTask__13GimmickCommonFv(EnvSePoint* obj);
void fn_80360EA4(EnvSePoint* obj);
}

void EnvSePoint::vfunc1() {
    CheckCommonTask__13GimmickCommonFv(this);
}

void EnvSePoint::vfunc2() {
    if (mField64 == 0) {
        fn_80360EA4(this);
    }
}
