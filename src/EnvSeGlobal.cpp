#include "EnvSeGlobal.h"

extern "C" {
void fn_80360EA4(EnvSeGlobal* obj);
}

bool EnvSeGlobal::Query() {
    return IsChildTaskAllQueried();
}

void EnvSeGlobal::LoopExecute() {
    fn_80360EA4(this);
}
