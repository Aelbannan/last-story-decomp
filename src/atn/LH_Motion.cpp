#include "atn/LH_Motion.h"

#include "atn/LoadMotion.h"
#include "atn/Loader.h"

namespace atn {

void LH_Motion::VFunc01(const char* name) {
    Release();
    mCore = Loader::sInstance->Request<LoadMotion>(name, 1);
}

} // namespace atn
