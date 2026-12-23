#include "atn/LH_Xsca.h"

#include "atn/LoadXsca.h"
#include "atn/Loader.h"

namespace atn {

void LH_Xsca::VFunc01(const char* name) {
    Release();
    mCore = Loader::sInstance->Request<LoadXsca>(name, 1);
}

XSCAObject* LH_Xsca::GetXsca() {
    return mCore != 0 ? ((LoadXsca*)mCore)->mXscaData : 0;
}

} // namespace atn
