#include "atn/LoadEfp.h"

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

} // namespace atn
