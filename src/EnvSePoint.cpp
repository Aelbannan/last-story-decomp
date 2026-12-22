#include "EnvSePoint.h"

extern "C" {
void fn_80360EA4(EnvSePoint* obj);
}

bool EnvSePoint::Query() {
    return IsChildTaskAllQueried();
}

void EnvSePoint::LoopExecute() {
    if (mField64 == 0) {
        fn_80360EA4(this);
    }
}
