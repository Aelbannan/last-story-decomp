#include "atn/LoadEfp.h"

extern "C" int fn_80243814(atn::EfpEntryHolder* holder, char* buffer, unsigned int size);

namespace atn {

LoadEfp::~LoadEfp() {}

void LoadEfp::VFunc01() {
    if (mState == 2) {
        if (fn_80243814(&mHolder, mBuffer, mBufferSize) == 0) {
            SetState(3);
            Clear();
        }
    }
}

} // namespace atn
