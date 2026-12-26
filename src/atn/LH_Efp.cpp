#include "atn/LH_Efp.h"

#include "atn/LoadEfp.h"
#include "atn/Loader.h"

namespace atn {

LoadEfp::~LoadEfp() {}

void LoadEfp::VFunc01() {
    if (mState == 2) {
        if (mData.fn_80243814(mBuffer, mBufferSize) == 0) {
            SetState(3);
            Clear();
        }
    }
}

EfpData* LH_Efp::fn_80473C20() const {
    return mCore != 0 ? &((LoadEfp*)mCore)->mData : 0;
}

void LH_Efp::VFunc01(const char* name) {
    Release();
    mCore = Loader::sInstance->Request<LoadEfp>(name, 1);
}

} // namespace atn
